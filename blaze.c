/* blaze.c - Sistema de construcción ultraminimalista */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#define MAX_TARGETS 64
#define MAX_DEPS 16
#define MAX_CMD 512
#define MAX_NAME 64

typedef struct {
    char name[MAX_NAME];
    char deps[MAX_DEPS][MAX_NAME];
    int ndeps;
    char cmd[MAX_CMD];
    int built;
} Target;

static Target targets[MAX_TARGETS];
static int ntargets = 0;

static time_t get_mtime(const char *path) {
    struct stat st;
    if (stat(path, &st) != 0) return 0;
    return st.st_mtime;
}

static Target* find_target(const char *name) {
    for (int i = 0; i < ntargets; i++) {
        if (strcmp(targets[i].name, name) == 0)
            return &targets[i];
    }
    return NULL;
}

static int needs_rebuild(Target *t) {
    time_t target_time = get_mtime(t->name);
    
    if (target_time == 0) return 1;
    
    for (int i = 0; i < t->ndeps; i++) {
        time_t dep_time = get_mtime(t->deps[i]);
        if (dep_time > target_time) return 1;
    }
    
    return 0;
}

static int build(const char *name);

static int build_deps(Target *t) {
    for (int i = 0; i < t->ndeps; i++) {
        Target *dep = find_target(t->deps[i]);
        if (dep && !build(dep->name)) return 0;
    }
    return 1;
}

static int build(const char *name) {
    Target *t = find_target(name);
    
    if (!t) {
        fprintf(stderr, "error: objetivo '%s' no existe\n", name);
        return 0;
    }
    
    if (t->built) return 1;
    
    if (!build_deps(t)) return 0;
    
    if (!needs_rebuild(t)) {
        t->built = 1;
        return 1;
    }
    
    if (t->cmd[0]) {
        printf("• %s\n", name);
        
        int ret = system(t->cmd);
        if (ret != 0) {
            fprintf(stderr, "error: comando falló\n");
            return 0;
        }
    }
    
    t->built = 1;
    return 1;
}

static void target(const char *name, const char *deps[], int ndeps, const char *cmd) {
    if (ntargets >= MAX_TARGETS) {
        fprintf(stderr, "error: demasiados objetivos\n");
        exit(1);
    }
    
    Target *t = &targets[ntargets++];
    strncpy(t->name, name, MAX_NAME - 1);
    t->ndeps = 0;
    
    for (int i = 0; i < ndeps && i < MAX_DEPS; i++) {
        if (deps[i] && deps[i][0]) {
            strncpy(t->deps[t->ndeps++], deps[i], MAX_NAME - 1);
        }
    }
    
    if (cmd) {
        strncpy(t->cmd, cmd, MAX_CMD - 1);
    } else {
        t->cmd[0] = '\0';
    }
    
    t->built = 0;
}

static void load_blazefile(void) {
    FILE *f = fopen("Blazefile", "r");
    if (!f) {
        fprintf(stderr, "error: no existe Blazefile\n");
        exit(1);
    }
    
    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        char name[MAX_NAME] = {0};
        char deps_str[512] = {0};
        char cmd[MAX_CMD] = {0};
        
        if (line[0] == '#' || line[0] == '\n') continue;
        
        char *colon = strchr(line, ':');
        if (!colon) continue;
        
        *colon = '\0';
        sscanf(line, "%s", name);
        
        char *rest = colon + 1;
        char *pipe = strchr(rest, '|');
        
        if (pipe) {
            *pipe = '\0';
            sscanf(rest, "%[^\n]", deps_str);
            sscanf(pipe + 1, " %[^\n]", cmd);
        } else {
            sscanf(rest, "%[^\n]", deps_str);
        }
        
        const char *deps[MAX_DEPS];
        int ndeps = 0;
        char *tok = strtok(deps_str, " \t");
        while (tok && ndeps < MAX_DEPS) {
            deps[ndeps++] = tok;
            tok = strtok(NULL, " \t");
        }
        
        target(name, deps, ndeps, cmd[0] ? cmd : NULL);
    }
    
    fclose(f);
}

int main(int argc, char **argv) {
    load_blazefile();
    
    const char *objetivo = argc > 1 ? argv[1] : "default";
    
    if (!find_target(objetivo)) {
        printf("Objetivos disponibles:");
        for (int i = 0; i < ntargets; i++) {
            printf(" %s", targets[i].name);
        }
        printf("\n");
        return 1;
    }
    
    clock_t inicio = clock();
    int exito = build(objetivo);
    double tiempo = (double)(clock() - inicio) / CLOCKS_PER_SEC;
    
    if (exito) {
        printf("✓ listo (%.2fs)\n", tiempo);
    } else {
        printf("✗ falló\n");
        return 1;
    }
    
    return 0;
}