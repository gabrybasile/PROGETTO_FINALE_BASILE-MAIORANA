#include <stdio.h>
#include <string.h>
#include <time.h>
#include "prototipi.h"

Watch lista[100];
int cont = 0;

void salva(int wd, char *path){

    lista[cont].wd = wd;
    strcpy(lista[cont].path, path);
    cont++;
}

char* cerca(int wd){

    for(int i = 0; i < cont; i++){
        if(lista[i].wd == wd){
            return lista[i].path;
        }
    }

    return "";
}

void scrivi(char *evento, int mask, char *path, FILE *f){

    time_t t;
    time(&t);

    struct tm *tm = localtime(&t);

    char data[100];

    strftime(data, 100, "%Y-%m-%d %H:%M:%S", tm);

    printf("[%s] %s (%d) - %s\n", data, evento, mask, path);

    fprintf(f, "[%s] %s (%d) - %s\n", data, evento, mask, path);
    fflush(f);
}
