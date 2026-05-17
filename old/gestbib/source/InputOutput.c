#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../lib/InputOutput.h"

#define MAX_LIBRI 100
#define MAX_UTENTI 100
#define MAX_PRESTITI 100

void caricaLibriCSV(Libro* libri, int *libri_size){
    FILE* fp = fopen("data/books.csv", "r");
    if (fp == NULL){
        printf("Errore: non riesco ad aprire il file 'books.csv'.\n");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), fp) && *libri_size < MAX_LIBRI){
        Libro new_libro;
        if (sscanf(line, "%d,%99[^,\n],%99[^,\n],%99[^,\n],%d",
                   &new_libro.id, new_libro.titolo, new_libro.autore,
                   new_libro.genere, &new_libro.copie) == 5){
            libri[*libri_size] = new_libro;
            (*libri_size)++;
        }
    }

    fclose(fp);
}

void caricaUtentiCSV(Utente* utenti, int *utenti_size){
    FILE* fp = fopen("data/users.csv", "r");
    if (fp == NULL){
        printf("Errore: non riesco ad aprire il file 'users.csv'.\n");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), fp) && *utenti_size < MAX_UTENTI){
        Utente new_utente;
        if (sscanf(line, "%d,%99[^,\n]", &new_utente.id, new_utente.nome) == 2){
            utenti[*utenti_size] = new_utente;
            (*utenti_size)++;
        }
    }

    fclose(fp);
}

void caricaPrestitiCSV(Prestito* prestiti, int *prestiti_size,
                       Libro* libri, int libri_size,
                       Utente* utenti, int utenti_size){
    FILE* fp = fopen("data/lending.csv", "r");
    if (fp == NULL){
        printf("Errore: non riesco ad aprire il file 'lending.csv'.\n");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), fp) && *prestiti_size < MAX_PRESTITI){
        int idLibro, idUtente;
        long dataPrestito, dataScadenza;
        char stato[20];
        if (sscanf(line, "%d,%d,%ld,%ld,%19[^,\n]",
                   &idLibro, &idUtente, &dataPrestito, &dataScadenza, stato) == 5){
            Libro* libro = cercaLibro(idLibro, libri, libri_size);
            Utente* utente = cercaUtente(idUtente, utenti, utenti_size);
            if (libro && utente){
                Prestito p;
                p.libro = libro;
                p.utente = utente;
                p.dataPrestito = (time_t)dataPrestito;
                p.dataScadenza = (time_t)dataScadenza;
                strncpy(p.stato, stato, sizeof(p.stato) - 1);
                p.stato[sizeof(p.stato) - 1] = '\0';
                prestiti[*prestiti_size] = p;
                (*prestiti_size)++;
            }
        }
    }
    fclose(fp);
}

void salvaLibriCSV(Libro* libri, int libri_size){
    FILE* fp = fopen("data/books.csv", "w");
    if (fp == NULL){
        printf("Errore: non riesco a scrivere il file 'books.csv'.\n");
        return;
    }
    for (int i = 0; i < libri_size; i++){
        fprintf(fp, "%d,%s,%s,%s,%d\n",
                libri[i].id, libri[i].titolo, libri[i].autore,
                libri[i].genere, libri[i].copie);
    }
    fclose(fp);
}

void salvaUtentiCSV(Utente* utenti, int utenti_size){
    FILE* fp = fopen("data/users.csv", "w");
    if (fp == NULL){
        printf("Errore: non riesco a scrivere il file 'users.csv'.\n");
        return;
    }
    for (int i = 0; i < utenti_size; i++){
        fprintf(fp, "%d,%s\n", utenti[i].id, utenti[i].nome);
    }
    fclose(fp);
}

void salvaPrestitiCSV(Prestito* prestiti, int prestiti_size){
    FILE* fp = fopen("data/lending.csv", "w");
    if (fp == NULL){
        printf("Errore: non riesco a scrivere il file 'lending.csv'.\n");
        return;
    }
    for (int i = 0; i < prestiti_size; i++){
        fprintf(fp, "%d,%d,%ld,%ld,%s\n",
                prestiti[i].libro->id, prestiti[i].utente->id,
                (long)prestiti[i].dataPrestito,
                (long)prestiti[i].dataScadenza,
                prestiti[i].stato);
    }
    fclose(fp);
}