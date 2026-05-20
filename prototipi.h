#ifndef PROTOTIPI_H
#define PROTOTIPI_H

#include <stdio.h>
#include <limits.h>

typedef struct {
    int wd;
    char path[PATH_MAX];
} Watch;

void salva(int wd, char *path);
char* cerca(int wd);
void scrivi(char *evento, int mask, char *path, FILE *f);

#endif
