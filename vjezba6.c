#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct racun * rPoz;
typedef struct artikl * aPoz;

typedef struct racun{
    char ime[20];
    rPoz NextRacun;
    aPoz NextArtikl;
}racun;

typedef struct datum {
    int g;
    int m;
    int d;
}datum;

typedef struct artikl{
    char Aime[20];
    int Akolicina;
    float cijena;
    datum datum;
    aPoz NextArtikl;
}artikl;


int RUnos(rPoz,rPoz);
int AUnos(aPoz NewArtikl,aPoz head);
int IspisRacuna(rPoz head);
int UsporediDatume(datum prvi, datum drugi);
int UpitArtikla(rPoz head, char naziv[], datum od, datum krajni,
                int *ukupnaKolicina, double *ukupnoNovca);

int main (){
    /*Inicializacija varijabli prebrojavanje redaka u glavnoj datoteci*/
    racun head={0};
    head.NextRacun=NULL;

    datum Adatum;
    char buf[50];
    int i=0,j=0,k=1;

    FILE *f=fopen("racuni.txt", "r");

    if (f==NULL) {printf("Ne postoji datoteka racuna"); return 1;}

    while (!feof(f)) {
        fgets(buf, sizeof(buf), f);
        i++;
    }


    fclose(f);


    /*iteriramo po svakom redku glavne datoteke, pamtimo gdje smo stali zatvorimo glavnu datoteku i otvorimo odgovarajucu datoteku te unosimo podatke u vezane liste*/
    while (k<i) {

        f=fopen("racuni.txt", "r");

        for (j=0; j<k; j++) {
            fgets(buf, sizeof(buf), f);
        }
        
        /*Alokacija  i postavljanje novog racuna i head artikla*/
        rPoz NewRacun=malloc(sizeof(racun));
        aPoz NewHead=malloc(sizeof(artikl));
        if (NewRacun==NULL|| NewHead==NULL) {printf("Greska u alokaciji\n");return 1;}

        NewHead->NextArtikl=NULL;
        strcpy(NewRacun->ime, buf);

        printf("IME DATOTEKE: %s\n",buf);

        fclose(f);


        
        f=fopen(strtok(buf, "\n"), "r");
        if (f==NULL) {printf("Ne postoji racun"); return 1;}


        /*Provjera jeli tocno formatirana datoteka i postavljanje datuma arikla*/
        fgets(buf, sizeof(buf), f);
        if (sscanf(buf, "%d-%d-%d",&Adatum.g,&Adatum.m,&Adatum.d)!=3) {
            printf("Greska formatiranja datuma u datoteci");
            return 1;
        }

        while (fgets(buf, sizeof(buf), f) != NULL) {

        aPoz NewArtikl=malloc(sizeof(artikl));
        if (NewArtikl==NULL) {printf("Greska u alokaciji novog artikla\n");return 1;}

        if(sscanf(buf, "%49[^,], %d, %f", NewArtikl->Aime,&NewArtikl->Akolicina,&NewArtikl->cijena)!=3){
            printf("Greska formatiranja artikla");
            free(NewArtikl);
            return 1;
        }

        NewArtikl->datum=Adatum;

        AUnos(NewArtikl,NewHead);
    }

        NewRacun->NextArtikl=NewHead->NextArtikl;
        RUnos(NewRacun, &head);
        
        free(NewHead);


        k++;
    }
    IspisRacuna(&head);

        
    char naziv[20];
    datum od, doDatuma;
    int ukupnaKolicina = 0;
    double ukupnoNovca = 0.0;

    printf("Unesite naziv artikla: ");
    scanf("%19s", naziv);

    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    scanf("%d-%d-%d", &od.g, &od.m, &od.d);

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    scanf("%d-%d-%d", &doDatuma.g, &doDatuma.m, &doDatuma.d);

    if (UpitArtikla(&head, naziv, od, doDatuma,
                    &ukupnaKolicina, &ukupnoNovca)) {
        printf("Artikl: %s\n", naziv);
        printf("Ukupna kolicina: %d\n", ukupnaKolicina);
        printf("Ukupno potroseno: %.2f\n", ukupnoNovca);
    } else {
        printf("Artikl nije pronaden u zadanom razdoblju.\n");
    }
    

}


int RUnos(rPoz novi, rPoz head)
{
    rPoz trenutni = head;

    while (trenutni->NextRacun != NULL && UsporediDatume(trenutni->NextRacun->NextArtikl->datum, novi->NextArtikl->datum) <= 0) {
    trenutni = trenutni->NextRacun;
    }

    novi->NextRacun = trenutni->NextRacun;
    trenutni->NextRacun = novi;

    return 0;
}

int AUnos(aPoz novi, aPoz head)
{
    aPoz trenutni = head;

    while (trenutni->NextArtikl != NULL &&
           strcmp(trenutni->NextArtikl->Aime, novi->Aime) <= 0) {
        trenutni = trenutni->NextArtikl;
    }

    novi->NextArtikl = trenutni->NextArtikl;
    trenutni->NextArtikl = novi;

    return 0;
}

int IspisRacuna(rPoz head)
{
    for (rPoz r = head->NextRacun; r != NULL; r = r->NextRacun) {
        printf("Racun: %s\n", r->ime);

        for (aPoz a = r->NextArtikl; a != NULL; a = a->NextArtikl) {
            printf("  Artikl: %s | kolicina: %d | cijena: %.2f"
                   " | datum: %04d-%02d-%02d\n",
                   a->Aime, a->Akolicina, a->cijena,
                   a->datum.g, a->datum.m, a->datum.d);
        }
    }

    return 0;
}

int UsporediDatume(datum prvi, datum drugi)
{
    if (prvi.g < drugi.g) return -1;
    if (prvi.g > drugi.g) return 1;

    if (prvi.m < drugi.m) return -1;
    if (prvi.m > drugi.m) return 1;

    if (prvi.d < drugi.d) return -1;
    if (prvi.d > drugi.d) return 1;

    return 0;
}

int UpitArtikla(rPoz head, char naziv[],datum od, datum krajni,int *ukupnaKolicina, double *ukupnoNovca)
{
    int pronadjen = 0;

    *ukupnaKolicina = 0;
    *ukupnoNovca = 0.0;

    rPoz racun = head->NextRacun;

    while (racun != NULL) {
        int Pocetak = UsporediDatume(racun->NextArtikl->datum, od);
        int Kraj = UsporediDatume(racun->NextArtikl->datum, krajni);

        if (Pocetak >= 0 && Kraj <= 0) {
            aPoz artikl = racun->NextArtikl;

            while (artikl != NULL) {
                if (strcmp(artikl->Aime, naziv) == 0) {
                    *ukupnaKolicina += artikl->Akolicina;
                    *ukupnoNovca += artikl->Akolicina * artikl->cijena;
                    pronadjen = 1;
                }

                artikl = artikl->NextArtikl;
            }
        }

        racun = racun->NextRacun;
    }

    return pronadjen;
}
