#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Pomocná funkcia pre qsort (vzostupné triedenie int)
int porovnaj_int(const void *a, const void *b) {
    int val_a = *(const int *)a;
    int val_b = *(const int *)b;
    if (val_a < val_b) return -1;
    if (val_a > val_b) return 1;
    return 0;
}

int main(void) {
    size_t kapacita = 4;
    size_t pocet = 0;

    int *cisla = malloc(kapacita * sizeof(int));
    if (cisla == NULL) {
        fprintf(stderr, "Chyba pri alokacii pamate.\n");
        return 1;
    }

    char vstup[128];
    printf("Zadajte cisla (pre ukoncenie napiste \"stop\"):\n");

    while (1) {
        if (scanf("%127s", vstup) != 1) {
            break;
        }

        // Kontrola hesla "stop"
        if (strcmp(vstup, "stop") == 0) {
            break;
        }

        // Pokus o prevod vstupu na celé číslo (long -> int)
        char *endptr;
        long hodnota = strtol(vstup, &endptr, 10);
        if (*endptr != '\0') {
            printf("Neplatny vstup \"%s\", zadajte cele cislo alebo \"stop\".\n", vstup);
            continue;
        }

        // Ak je pole plné, zdvojnásobíme jeho kapacitu pomocou realloc
        if (pocet == kapacita) {
            size_t nova_kapacita = kapacita * 2;
            int *docasne = realloc(cisla, nova_kapacita * sizeof(int));
            if (docasne == NULL) {
                fprintf(stderr, "Chyba pri realokacii pamate.\n");
                free(cisla);
                return 1;
            }
            cisla = docasne;
            kapacita = nova_kapacita;
        }

        cisla[pocet++] = (int)hodnota;
    }

    // [2b BONUS] Zmenšenie pôvodného poľa na najmenšiu možnú veľkosť
    if (pocet > 0) {
        int *zmensene = realloc(cisla, pocet * sizeof(int));
        if (zmensene != NULL) {
            cisla = zmensene;
            kapacita = pocet;
        }
    } else {
        // Ak nebolo zadané žiadne číslo, uvoľníme pole a nastavíme na NULL
        free(cisla);
        cisla = NULL;
        kapacita = 0;
    }

    // 1. Výpis pôvodných zadaných čísel
    printf("\nZadane cisla (pocet: %zu, kapacita po realloc: %zu):\n", pocet, kapacita);
    for (size_t i = 0; i < pocet; i++) {
        printf("%d ", cisla[i]);
    }
    printf("\n");

    // 2. Zoradenie pôvodného poľa a jeho výpis
    if (pocet > 0) {
        qsort(cisla, pocet, sizeof(int), porovnaj_int);
    }

    printf("\nZoradene cisla:\n");
    for (size_t i = 0; i < pocet; i++) {
        printf("%d ", cisla[i]);
    }
    printf("\n");

    // 3. Vytvorenie nového poľa bez duplikátov
    int *bez_duplikatov = NULL;
    size_t pocet_unikatnych = 0;

    if (pocet > 0) {
        bez_duplikatov = malloc(pocet * sizeof(int));
        if (bez_duplikatov == NULL) {
            fprintf(stderr, "Chyba pri alokacii pamate pre unikatne cisla.\n");
            free(cisla);
            return 1;
        }

        bez_duplikatov[pocet_unikatnych++] = cisla[0];
        for (size_t i = 1; i < pocet; i++) {
            if (cisla[i] != cisla[i - 1]) {
                bez_duplikatov[pocet_unikatnych++] = cisla[i];
            }
        }

        // Voliteľné zmenšenie aj nového poľa na presný počet unikátnych prvkov
        int *unikatne_zmensene = realloc(bez_duplikatov, pocet_unikatnych * sizeof(int));
        if (unikatne_zmensene != NULL) {
            bez_duplikatov = unikatne_zmensene;
        }
    }

    printf("\nZoradene cisla bez duplikatov:\n");
    for (size_t i = 0; i < pocet_unikatnych; i++) {
        printf("%d ", bez_duplikatov[i]);
    }
    printf("\n");

    // Uvoľnenie všetkej dynamicky alokovanej pamäte
    free(cisla);
    free(bez_duplikatov);

    return 0;
}
