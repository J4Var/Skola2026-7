#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char meno[20];
    int diagnoza;
} Pacient;

int porovnaj_diagnozu(const void *a, const void *b) {
    const Pacient *p1 = (const Pacient *)a;
    const Pacient *p2 = (const Pacient *)b;

    if (p1->diagnoza > p2->diagnoza) return -1;
    if (p1->diagnoza < p2->diagnoza) return 1;
    return 0;
}


int main(void) {
    int pocet = 0;
    int kapacita = 10;

    Pacient *polePacientov = malloc((size_t)kapacita * sizeof(Pacient));
    if (polePacientov == NULL) {
        return 1;
    }

    int pokracovanie = 1;

    while (pokracovanie == 1) {
        if (pocet == kapacita) {
            kapacita *= 2;
            Pacient *docasne = realloc(polePacientov, (size_t)kapacita * sizeof(Pacient));
            if (docasne == NULL) {
                free(polePacientov);
                return 1;
            }
            polePacientov = docasne;
        }

        printf("Zadaj meno pacienta: ");
        scanf("%19s", polePacientov[pocet].meno);

        printf("Zadaj diagnozu pacienta: ");
        scanf("%d", &polePacientov[pocet].diagnoza);

        polePacientov[pocet].id = pocet + 1;
        pocet++;

        printf("Chces zadat dalsieho pacienta? (1 = ano, 0 = nie): ");
        scanf("%d", &pokracovanie);
    }

    qsort(polePacientov, (size_t)pocet, sizeof(Pacient), porovnaj_diagnozu);

    printf("\nPacienti zoradeni podla diagnozy:\n");
    for (int i = 0; i < pocet; i++) {
        printf("Pacient ID: %d, Meno: %s, Diagnoza: %d\n",
               polePacientov[i].id,
               polePacientov[i].meno,
               polePacientov[i].diagnoza);
    }

    free(polePacientov);
    return 0;
}
