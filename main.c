#include <stdio.h>
#include <unistd.h>
#include <sys/inotify.h>
#include <limits.h>
#include "prototipi.h"

// buffer per leggere gli eventi di inotift
#define BUF_LEN (1024 * (sizeof(struct inotify_event) + NAME_MAX + 1))

int main(int argc, char *argv[]){

    // controlla se è stata passata la directory
    if(argc != 2){
        printf("uso: %s dir\n", argv[0]);
        return 1;
    }

    // salva il percorso della directory
    char *path = argv[1];

    // stampa quale directory viene controllata
    printf("watch su %s\n", path);

    // apre il file di log dove salvare gli eventi
    FILE *f = fopen("log.txt", "w");

    // inizializza inotify (controllo dei file)
    int fd = inotify_init();
    if(fd < 0){
        perror("errore inotify");
        return 1;
    }

    // aggiunge la directory da monitorare e gli eventi da controllare
    int wd = inotify_add_watch(fd, path,
        IN_CREATE | IN_DELETE | IN_MOVED_FROM | IN_MOVED_TO);

    if(wd < 0){
        perror("errore watch");
        return 1;
    }

    // buffer dove arrivano gli eventi
    char buffer[BUF_LEN];

    // ciclo infinito: il programma resta sempre attivo
    while(1){

        // legge gli eventi dalla directort
        int length = read(fd, buffer, BUF_LEN);
        if(length < 0){
            perror("errore read");
            break;
        }

        int i = 0;

        // scorre tutti gli eventi ricevuti
        while(i < length){

            struct inotify_event *ev =
                (struct inotify_event *)&buffer[i];

            // controlla solo eventi con nome valido
            if(ev->len){

                // costruisce il percorso completo del file
                char fullpath[PATH_MAX];
                snprintf(fullpath, PATH_MAX, "%s/%s", path, ev->name);

                // creazione file o cartella
                if(ev->mask & IN_CREATE){
                    printf("CREATO - %s\n", fullpath);
                    fprintf(f, "CREATO - %s\n", fullpath);
                }

                //  cancellazione file o cartella
                if(ev->mask & IN_DELETE){
                    printf("CANCELLATO - %s\n", fullpath);
                    fprintf(f, "CANCELLATO - %s\n", fullpath);
                }

                //  spostamento da una posizione
                if(ev->mask & IN_MOVED_FROM){
                    printf("SPOSTATO DA - %s\n", fullpath);
                    fprintf(f, "SPOSTATO DA - %s\n", fullpath);
                }

                //  spostamento verso una nuova posizione
                if(ev->mask & IN_MOVED_TO){
                    printf("SPOSTATO A - %s\n", fullpath);
                    fprintf(f, "SPOSTATO A - %s\n", fullpath);
                }
            }

            // passa al prossimo evento nel buffer
            i += sizeof(struct inotify_event) + ev->len;
        }
    }

    // chiude il controllo degli eventk
    close(fd);

    // chiude il file di log
    fclose(f);

    return 0;
}


//lavoro svolto da gabriel basile e francesco maiorana 
