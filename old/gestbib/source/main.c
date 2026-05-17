#include <stdio.h>
#include <stdlib.h>
#include "../lib/books.h"
#include "../lib/users.h"
#include "../lib/lending.h"
#include "../lib/InputOutput.h"
#include "../lib/utilis.h"

#define MAX_LIBRI 100
#define MAX_UTENTI 100
#define MAX_PRESTITI 100

int main(void){
    Libro libri[MAX_LIBRI];
    int libri_size = 0;

    Utente utenti[MAX_UTENTI];
    int utenti_size = 0;

    Prestito prestiti[MAX_PRESTITI];
    int prestiti_size = 0;

    caricaLibriCSV(libri, &libri_size);
    caricaUtentiCSV(utenti, &utenti_size);
    caricaPrestitiCSV(prestiti, &prestiti_size, libri, libri_size, utenti, utenti_size);

    int opt;
    do {
        printf("\nMenu:\n");
        printf("(1) Aggiungi Libro\n");
        printf("(2) Modifica Libro\n");
        printf("(3) Elimina Libro\n");
        printf("(4) Cerca Libro\n");
        printf("(5) Registra Utente\n");
        printf("(6) Elimina Utente\n");
        printf("(7) Stampa Utenti\n");
        printf("(8) Crea Prestito\n");
        printf("(9) Restituisci Prestito\n");
        printf("(10) Controlla Scadenze\n");
        printf("(11) Statistiche Libri\n");
        printf("(12) Esci\n");
        printf("Scelta: ");
        if (scanf("%d", &opt) != 1) {
            printf("Input non valido.\n");
            return 1;
        }

        switch (opt) {
            case 1:
                aggiungiLibro(libri, &libri_size);
                break;
            case 2:
                modificaLibro(libri, &libri_size);
                break;
            case 3:
                eliminaLibro(libri, &libri_size);
                break;
            case 4: {
                int id;
                printf("Inserisci ID del libro: ");
                scanf("%d", &id);
                Libro* trovato = cercaLibro(id, libri, libri_size);
                if (trovato){
                    printf("ID: %d, Titolo: %s, Autore: %s, Genere: %s, Copie: %d\n",
                           trovato->id, trovato->titolo, trovato->autore,
                           trovato->genere, trovato->copie);
                } else {
                    printf("Libro non trovato.\n");
                }
                break;
            }
            case 5:
                registraUtente(utenti, &utenti_size);
                break;
            case 6:
                eliminaUtente(utenti, &utenti_size);
                break;
            case 7:
                stampaUtenti(utenti, utenti_size);
                break;
            case 8: {
                int idLibro, idUtente;
                printf("Inserisci ID del libro: ");
                scanf("%d", &idLibro);
                printf("Inserisci ID dell'utente: ");
                scanf("%d", &idUtente);

                Libro* libro = cercaLibro(idLibro, libri, libri_size);
                Utente* utente = cercaUtente(idUtente, utenti, utenti_size);

                if (libro && utente) {
                    creaPrestito(prestiti, &prestiti_size, libro, utente);
                } else {
                    printf("Libro o utente non trovati.\n");
                }
                break;
            }
            case 9:
                restituisciPrestito(prestiti, &prestiti_size);
                break;
            case 10:
                controllaScadenze(prestiti, prestiti_size);
                break;
            case 11:
                statistiche(libri, &libri_size);
                break;
            case 12:
                printf("Uscita.\n");
                break;
            default:
                printf("Scelta non valida. Riprova.\n");
        }
    } while (opt != 12);

    salvaLibriCSV(libri, libri_size);
    salvaUtentiCSV(utenti, utenti_size);
    salvaPrestitiCSV(prestiti, prestiti_size);

    return 0;
}