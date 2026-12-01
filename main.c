
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Artikl {
    char naziv[50];
    int kolicina;
    float cijena;
    struct Artikl *sljedeci;
} Artikl;

typedef struct Racun {
    char datum[11];
    Artikl *artikli;
    struct Racun *sljedeci;
} Racun;

int dodajArtikl(Artikl **head, char naziv[], int kolicina, float cijena)
{
    Artikl *novi, *trenutni;

    novi = malloc(sizeof(Artikl));

    if (novi == NULL)
        return 0;

    strcpy(novi->naziv, naziv);
    novi->kolicina = kolicina;
    novi->cijena = cijena;
    novi->sljedeci = NULL;

    if (*head == NULL || strcmp(naziv, (*head)->naziv) < 0)
    {
        novi->sljedeci = *head;
        *head = novi;
    }
    else
    {
        trenutni = *head;

        while (trenutni->sljedeci != NULL &&
               strcmp(trenutni->sljedeci->naziv, naziv) < 0)
        {
            trenutni = trenutni->sljedeci;
        }

        novi->sljedeci = trenutni->sljedeci;
        trenutni->sljedeci = novi;
    }

    return 1;
}

int dodajRacun(Racun **head, char datum[], Artikl *artikli)
{
    Racun *novi, *trenutni;

    novi = malloc(sizeof(Racun));

    if (novi == NULL)
        return 0;

    strcpy(novi->datum, datum);
    novi->artikli = artikli;
    novi->sljedeci = NULL;

    if (*head == NULL || strcmp(datum, (*head)->datum) < 0)
    {
        novi->sljedeci = *head;
        *head = novi;
    }
    else
    {
        trenutni = *head;

        while (trenutni->sljedeci != NULL &&
               strcmp(trenutni->sljedeci->datum, datum) < 0)
        {
            trenutni = trenutni->sljedeci;
        }

        novi->sljedeci = trenutni->sljedeci;
        trenutni->sljedeci = novi;
    }

    return 1;
}

int ucitajRacun(Racun **head, char imeDatoteke[])
{
    FILE *f;
    char datum[11], red[100], naziv[50];
    int kolicina;
    float cijena;
    Artikl *artikli = NULL;

    f = fopen(imeDatoteke, "r");

    if (f == NULL)
        return 0;

    if (fgets(datum, sizeof(datum), f) == NULL)
    {
        fclose(f);
        return 0;
    }

    datum[strcspn(datum, "\n")] = '\0';

    while (fgets(red, sizeof(red), f) != NULL)
    {
        if (sscanf(red, " %49[^,], %d, %f", naziv, &kolicina, &cijena) == 3)
        {
            if (dodajArtikl(&artikli, naziv, kolicina, cijena) == 0)
            {
                fclose(f);
                
                while (artikli != NULL)
                {
                    Artikl *pom = artikli;
                    artikli = artikli->sljedeci;
                    free(pom);
                }

                return 0;
            }
        }
    }

    fclose(f);

    if (dodajRacun(head, datum, artikli) == 0)
    {
        while (artikli != NULL)
        {
            Artikl *pom = artikli;
            artikli = artikli->sljedeci;
            free(pom);
        }

        return 0;
    }

    return 1;
}

int ucitajSve(Racun **head)
{
    FILE *f;
    char imeDatoteke[100];

    f = fopen("racuni.txt", "r");

    if (f == NULL)
        return 0;

    while (fgets(imeDatoteke, sizeof(imeDatoteke), f) != NULL)
    {
        imeDatoteke[strcspn(imeDatoteke, "\n")] = '\0';

        if (ucitajRacun(head, imeDatoteke) == 0)
        {
            fclose(f);
            return 0;
        }
    }

    fclose(f);

    return 1;
}

int upit(Racun *head, char trazeniArtikl[],
         char datumOd[], char datumDo[])
{
    int ukupnaKolicina = 0;
    float ukupnoNovca = 0;
    Racun *r;
    Artikl *a;

    r = head;

    while (r != NULL)
    {
        if (strcmp(r->datum, datumOd) >= 0 &&
            strcmp(r->datum, datumDo) <= 0)
        {
            a = r->artikli;

            while (a != NULL)
            {
                if (strcmp(a->naziv, trazeniArtikl) == 0)
                {
                    ukupnaKolicina += a->kolicina;
                    ukupnoNovca += a->kolicina * a->cijena;
                }

                a = a->sljedeci;
            }
        }

        r = r->sljedeci;
    }

    printf("\nArtikl: %s\n", trazeniArtikl);
    printf("Ukupna kolicina: %d\n", ukupnaKolicina);
    printf("Ukupno potroseno: %.2f EUR\n", ukupnoNovca);

    return 1;
}

int oslobodiArtikle(Artikl *head)
{
    Artikl *pom;

    while (head != NULL)
    {
        pom = head;
        head = head->sljedeci;
        free(pom);
    }

    return 1;
}

int oslobodiRacune(Racun *head)
{
    Racun *pom;

    while (head != NULL)
    {
        pom = head;
        head = head->sljedeci;

        oslobodiArtikle(pom->artikli);
        free(pom);
    }

    return 1;
}

int main()
{
    Racun *racuni = NULL;
    char naziv[50], datumOd[11], datumDo[11];

    if (ucitajSve(&racuni) == 0)
    {
        printf("Greska pri ucitavanju racuna!\n");
        oslobodiRacune(racuni);
        return 1;
    }

    printf("Unesite naziv artikla: ");
    scanf(" %49[^\n]", naziv);

    printf("Unesite datum od (YYYY-MM-DD): ");
    scanf("%10s", datumOd);

    printf("Unesite datum do (YYYY-MM-DD): ");
    scanf("%10s", datumDo);

    upit(racuni, naziv, datumOd, datumDo);

    oslobodiRacune(racuni);

    return 0;
}
