#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct stablo* poz;
typedef struct stablo {
    char* name;
    poz next;
    poz subdir;
} stablo;

typedef struct stack* spoz;
typedef struct stack {
    poz dir;
    spoz next;
} stack;

int napraviCvor(poz* novi, char* ime);
int dodajPoddirektorij(poz roditelj, char* ime);
int nadjiDijete(poz roditelj, char* ime, poz* pronadjen);
int push(spoz* vrh, poz dir);
int pop(spoz* vrh, poz* dir);
int ispisiSadrzaj(poz trenutni);
int oslobodiStablo(poz korijen);

int main() {
    poz korijen;
    napraviCvor(&korijen, "C:");

    poz trenutni = korijen;
    spoz povijest = NULL;

    int izbor;
    char ime[256];

    while (1) {
        printf("\n[Trenutni direktorij: %s]\n", trenutni->name);
        printf("1 - md\n");
        printf("2 - cd dir\n");
        printf("3 - cd..\n");
        printf("4 - dir\n");
        printf("5 - izlaz\n");
        printf("Odabir: ");
        scanf("%d", &izbor);

        if (izbor == 1) {
            printf("Unesite ime novog direktorija: ");
            scanf("%s", ime);

            poz pronadjen;
            if (nadjiDijete(trenutni, ime, &pronadjen) == 0) {
                printf("Greska: Direktorij vec postoji.\n");
            } else {
                dodajPoddirektorij(trenutni, ime);
            }
        }
        else if (izbor == 2) {
            printf("Unesite ime direktorija: ");
            scanf("%s", ime);

            poz cilj;
            if (nadjiDijete(trenutni, ime, &cilj) == 0) {
                if (push(&povijest, trenutni) == 0) {
                    trenutni = cilj;
                } else {
                    printf("Greska: Nedostatak memorije.\n");
                }
            } else {
                printf("Greska: Direktorij ne postoji.\n");
            }
        }
        else if (izbor == 3) {
            if (pop(&povijest, &trenutni) == 1) {
                printf("Vec ste u korijenskom direktoriju.\n");
            }
        }
        else if (izbor == 4) {
            ispisiSadrzaj(trenutni);
        }
        else if (izbor == 5) {
            oslobodiStablo(korijen);

            poz temp;
            while (povijest != NULL) {
                pop(&povijest, &temp);
            }

            printf("Izlaz iz programa.\n");
            break;
        }
        else {
            printf("Nepoznat odabir.\n");
        }
    }

    return 0;
}

int napraviCvor(poz* novi, char* ime) {
    *novi = (poz)malloc(sizeof(stablo));
    if (*novi == NULL) {
        return 1;
    }
    (*novi)->name = (char*)malloc(strlen(ime) + 1);
    if ((*novi)->name == NULL) {
        return 1;
    }
    strcpy((*novi)->name, ime);
    (*novi)->next = NULL;
    (*novi)->subdir = NULL;
    return 0;
}

int dodajPoddirektorij(poz roditelj, char* ime) {
    poz novi;
    if (napraviCvor(&novi, ime) != 0) {
        return 1;
    }

    if (roditelj->subdir == NULL) {
        roditelj->subdir = novi;
    } else {
        poz temp = roditelj->subdir;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = novi;
    }
    printf("Direktorij '%s' je kreiran.\n", ime);
    return 0;
}

int nadjiDijete(poz roditelj, char* ime, poz* pronadjen) {
    *pronadjen = NULL;
    poz temp = roditelj->subdir;
    while (temp != NULL) {
        if (strcmp(temp->name, ime) == 0) {
            *pronadjen = temp;
            return 0;
        }
        temp = temp->next;
    }
    return 1;
}

int push(spoz* vrh, poz dir) {
    spoz novi = (spoz)malloc(sizeof(stack));
    if (novi == NULL) {
        return 1;
    }
    novi->dir = dir;
    novi->next = *vrh;
    *vrh = novi;
    return 0;
}

int pop(spoz* vrh, poz* dir) {
    if (*vrh == NULL) {
        *dir = NULL;
        return 1;
    }
    spoz temp = *vrh;
    *dir = temp->dir;
    *vrh = (*vrh)->next;
    free(temp);
    return 0;
}

int ispisiSadrzaj(poz trenutni) {
    printf("\nSadrzaj direktorija '%s':\n", trenutni->name);
    if (trenutni->subdir == NULL) {
        printf("  (prazan direktorij)\n");
        return 0;
    }
    poz temp = trenutni->subdir;
    while (temp != NULL) {
        printf("  %s/\n", temp->name);
        temp = temp->next;
    }
    return 0;
}

int oslobodiStablo(poz korijen) {
    if (korijen == NULL) {
        return 0;
    }
    oslobodiStablo(korijen->subdir);
    oslobodiStablo(korijen->next);
    free(korijen->name);
    free(korijen);
    return 0;
}
