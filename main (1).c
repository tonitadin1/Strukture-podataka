#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Direktorij {
    char ime[30];
    struct Direktorij *roditelj;
    struct Direktorij *prvoDijete;
    struct Direktorij *sljedeci;
} Direktorij;

int oslobodi(Direktorij *d)
{
    Direktorij *pomocni;

    while (d != NULL) {
        pomocni = d->sljedeci;

        oslobodi(d->prvoDijete);

        free(d);

        d = pomocni;
    }
}

int main()
{
    Direktorij *korijen, *trenutni, *novi, *pomocni;
    int izbor;
    char ime[30];

    korijen = malloc(sizeof(Direktorij));

    if (korijen == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return 1;
    }

    strcpy(korijen->ime, "C:");
    korijen->roditelj = NULL;
    korijen->prvoDijete = NULL;
    korijen->sljedeci = NULL;

    trenutni = korijen;

    do {
        printf("\nTrenutni direktorij: %s\n", trenutni->ime);

        printf("\n1 - md (novi direktorij)");
        printf("\n2 - cd dir (ulazak u direktorij)");
        printf("\n3 - cd.. (povratak)");
        printf("\n4 - dir (ispis direktorija)");
        printf("\n5 - izlaz");
        printf("\nOdabir: ");

        scanf("%d", &izbor);

        switch (izbor) {

            case 1:
                printf("Unesi ime direktorija: ");
                scanf("%29s", ime);

                pomocni = trenutni->prvoDijete;

                while (pomocni != NULL &&
                       strcmp(pomocni->ime, ime) != 0) {
                    pomocni = pomocni->sljedeci;
                }

                if (pomocni != NULL) {
                    printf("Direktorij vec postoji!\n");
                    break;
                }

                novi = malloc(sizeof(Direktorij));

                if (novi == NULL) {
                    printf("Greska pri alokaciji memorije!\n");
                    break;
                }

                strcpy(novi->ime, ime);
                novi->roditelj = trenutni;
                novi->prvoDijete = NULL;
                novi->sljedeci = NULL;

                if (trenutni->prvoDijete == NULL) {
                    trenutni->prvoDijete = novi;
                }
                else {
                    pomocni = trenutni->prvoDijete;

                    while (pomocni->sljedeci != NULL) {
                        pomocni = pomocni->sljedeci;
                    }

                    pomocni->sljedeci = novi;
                }

                printf("Direktorij je uspjesno stvoren!\n");
                break;

            case 2:
                printf("Unesi ime direktorija: ");
                scanf("%29s", ime);

                pomocni = trenutni->prvoDijete;

                while (pomocni != NULL &&
                       strcmp(pomocni->ime, ime) != 0) {
                    pomocni = pomocni->sljedeci;
                }

                if (pomocni != NULL) {
                    trenutni = pomocni;
                }
                else {
                    printf("Direktorij ne postoji!\n");
                }
                break;

            case 3:
                if (trenutni->roditelj != NULL) {
                    trenutni = trenutni->roditelj;
                }
                else {
                    printf("Vec si u pocetnom direktoriju!\n");
                }
                break;

            case 4:
                printf("\nSadrzaj direktorija %s:\n",
                       trenutni->ime);

                pomocni = trenutni->prvoDijete;

                if (pomocni == NULL) {
                    printf("Direktorij je prazan.\n");
                }

                while (pomocni != NULL) {
                    printf("%s\n", pomocni->ime);
                    pomocni = pomocni->sljedeci;
                }
                break;

            case 5:
                printf("Izlaz iz programa.\n");
                break;

            default:
                printf("Pogresan odabir!\n");
        }

    } while (izbor != 5);

    oslobodi(korijen);

    printf("Memorija je oslobodena!\n");

    return 0;
}
