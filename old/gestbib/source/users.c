#include <stdio.h>
#include <stdlib.h>
#include "../lib/users.h"

#define MAX_UTENTI 100

void registraUtente(Utente* utenti, int *utenti_size){
    if (*utenti_size == MAX_UTENTI){
        printf("Errore: numero massimo di utenti raggiunto.\n");
        return;
    }

    Utente new_utente;
    printf("Inserisci ID dell'utente: ");
    scanf("%d", &new_utente.id);
    printf("Inserisci nome dell'utente: ");
    scanf("%99s", new_utente.nome);

    utenti[*utenti_size] = new_utente;
    (*utenti_size)++;
}

void eliminaUtente(Utente* utenti, int *utenti_size){
    if (*utenti_size == 0){
        printf("Errore: nessun utente da eliminare.\n");
        return;
    }

    int id;
    printf("Inserisci ID dell'utente da eliminare: ");
    scanf("%d", &id);

    int found = -1;
    for (int i = 0; i < *utenti_size; i++){
        if (utenti[i].id == id){
            found = i;
            break;
        }
    }

    if (found == -1){
        printf("Utente non trovato.\n");
        return;
    }

    for (int k = found; k < *utenti_size - 1; k++){
        utenti[k] = utenti[k + 1];
    }
    (*utenti_size)--;
}

void stampaUtenti(Utente* utenti, int utenti_size){
    for (int i = 0; i < utenti_size; i++){
        printf("ID: %d, Nome: %s\n", utenti[i].id, utenti[i].nome);
    }
}

Utente* cercaUtente(int id, Utente* utenti, int utenti_size){
    for (int i = 0; i < utenti_size; i++){
        if (utenti[i].id == id){
            return &utenti[i];
        }
    }
    return NULL;
}