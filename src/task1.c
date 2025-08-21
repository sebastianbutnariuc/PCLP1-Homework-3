#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "task1.h"

#define LINEMAX 100
#define BASE 100
#define EPSILON 0.05

secretariat *citeste_secretariat(const char *nume_fisier) {
    // Fisier
    FILE* in = fopen(nume_fisier, "rt");
    if (!in) {
        fprintf(stderr, "eroare alocare\n");
        fclose(in);
        return NULL;
    }
    // Declarari
    int space = 1;
    char *p = NULL, *line = NULL;

    // Aloc secretariatul
    secretariat* h = malloc(sizeof(secretariat));
    if (!h) {
        fprintf(stderr, "eroare alocare\n");
        fclose(in);
        return NULL;
    }
    h->nr_materii = 0;
    h->nr_studenti = 0;
    h->nr_inrolari = 0;

    line = malloc(LINEMAX * sizeof(char));
    if (!line) {
        fprintf(stderr, "eroare alocare\n");
        free(h);
        fclose(in);
        return NULL;
    }
    // Citesc [STUDENTI]
    fgets(line, LINEMAX, in);
    line[strlen(line) - 1] = '\0';
    // Citesc prima linie
    fgets(line, LINEMAX, in);
    line[strlen(line) - 1] = '\0';
    // Studenti
    space = 1;
    h->studenti = malloc(space * sizeof(student));
    if (!h->studenti) {
        fprintf(stderr, "eroare alocare\n");
        free(h);
        free(line);
        fclose(in);
        return NULL;
    }
    while (strcmp(line, "[MATERII]") != 0) {
        // Aloc studentii
        if (h->nr_studenti >= space) {
            space *= 2;
            h->studenti = realloc(h->studenti,
            space * sizeof(student));
            if (!h->studenti) {
                fprintf(stderr, "eroare alocare\n");
                free(h);
                free(line);
                fclose(in);
                return NULL;
            }
        }
        // Id
        p = strtok(line, ",");
        h->studenti[h->nr_studenti].id = atoi(p);
        // Nume
        p = strtok(NULL, ",");
        snprintf(h->studenti[h->nr_studenti].nume, LINEMAX, "%s", p + 1);
        // An studiu
        p = strtok(NULL, ",");
        h->studenti[h->nr_studenti].an_studiu = atoi(p);
        // Statut
        p = strtok(NULL, ",");
        h->studenti[h->nr_studenti].statut = p[1];
        // NULL pointer
        p = strtok(NULL, ",");
        h->studenti[h->nr_studenti].medie_generala = 0;
        (h->nr_studenti)++;
        fgets(line, LINEMAX, in);
        line[strlen(line) - 1] = '\0';
    }
    // Aloc studenti doar cati sunt
    if (h->nr_studenti < space) {
        h->studenti = realloc(h->studenti,
        h->nr_studenti * sizeof(student));
        if (!h->studenti) {
            fprintf(stderr, "eroare alocare\n");
            free(h);
            free(line);
            fclose(in);
            return NULL;
        }
    }
    fgets(line, LINEMAX, in);
    line[strlen(line) - 1] = '\0';

    // Materii
    space = 1;
    h->materii = malloc(space * sizeof(materie));
    if (!h->materii) {
        fprintf(stderr, "eroare alocare\n");
        free(h);
        free(line);
        free(h->studenti);
        fclose(in);
        return NULL;
    }
    while (strcmp(line, "[INROLARI]")) {
        // Aloc materii
        if (h->nr_materii >= space) {
            space *= 2;
            h->materii = realloc(h->materii,
            space * sizeof(materie));
            if (!h->materii) {
                fprintf(stderr, "eroare alocare\n");
                free(h);
                free(line);
                free(h->studenti);
                fclose(in);
                return NULL;
            }
        }
        p = strtok(line, ",");
        h->materii[h->nr_materii].id = atoi(p);
        // Nume
        p = strtok(NULL, ",");
        h->materii[h->nr_materii].nume = malloc((strlen(p) + 1) * sizeof(char));
        if (!h->materii[h->nr_materii].nume) {
            fprintf(stderr, "eroare alocare\n");
            free(h);
            free(line);
            free(h->studenti);
            for (int i = 0; i < h->nr_materii; i++) {
                free(h->materii[i].nume);
            }
            for (int i = 0; i < h->nr_materii; i++) {
                free(h->materii[i].nume_titular);
            }
            free(h->materii);
            fclose(in);
            return NULL;
        }
        snprintf(h->materii[h->nr_materii].nume, LINEMAX, "%s", p + 1);
        // Nume titular
        p = strtok(NULL, ",");
        h->materii[h->nr_materii].nume_titular =
        malloc((strlen(p) + 1) * sizeof(char));
        if (!h->materii[h->nr_materii].nume_titular) {
            fprintf(stderr, "eroare alocare\n");
            free(h);
            free(line);
            free(h->studenti);
            for (int i = 0; i <= h->nr_materii; i++) {
                free(h->materii[i].nume);
            }
            for (int i = 0; i < h->nr_materii; i++) {
                free(h->materii[i].nume_titular);
            }
            free(h->materii);
            fclose(in);
            return NULL;
        }
        snprintf(h->materii[h->nr_materii].nume_titular, LINEMAX, "%s", p + 1);
        p = strtok(NULL, ",");
        h->nr_materii++;
        fgets(line, LINEMAX, in);
        line[strlen(line) - 1] = '\0';
    }
    // Aloc materii doar cate sunt
    if (h->nr_materii < space) {
        h->materii = realloc(h->materii,
        h->nr_materii * sizeof(materie));
        // Verific
    }
    fgets(line, LINEMAX, in);
    line[strlen(line) - 1] = '\0';

    // Inrolari
    space = 1;
    h->inrolari = malloc(space * sizeof(inrolare));
    // Verficare
    int nr = 0;
    do {
        // Aloc materii
        if (h->nr_inrolari >= space) {
            space *= 2;
            h->inrolari = realloc(h->inrolari,
            space * sizeof(inrolare));
            // Verific
        }
        p = strtok(line, ", ");
        h->inrolari[h->nr_inrolari].id_student = atoi(p);
        p = strtok(NULL, ", ");
        h->inrolari[h->nr_inrolari].id_materie = atoi(p);
        p = strtok(NULL, " ");
        h->inrolari[h->nr_inrolari].note[0] = (float)atof(p);
        p = strtok(NULL, " ");
        h->inrolari[h->nr_inrolari].note[1] = (float)atof(p);
        p = strtok(NULL, " ");
        h->inrolari[h->nr_inrolari].note[2] = (float)atof(p);
        // Media generala
        if (h->nr_inrolari == 0
        || h->inrolari[h->nr_inrolari - 1].id_student ==
        h->inrolari[h->nr_inrolari].id_student) {
            h->studenti[h->inrolari
            [h->nr_inrolari].id_student].medie_generala +=
            (float)((h->inrolari[h->nr_inrolari].note[0] +
            h->inrolari[h->nr_inrolari].note[1] +
            h->inrolari[h->nr_inrolari].note[2]) * BASE) / BASE;
            nr++;
        } else {
            char *temp = malloc(LINEMAX * sizeof(char));
            snprintf(temp, LINEMAX, "%.2f",
            ((h->studenti[h->inrolari[h->nr_inrolari - 1].
            id_student].medie_generala * BASE + EPSILON) / nr) / BASE);
            h->studenti[h->inrolari
            [h->nr_inrolari - 1].id_student].medie_generala =
            (float)atof(temp);
            free(temp);
            nr = 1;
            h->studenti[h->inrolari
            [h->nr_inrolari].id_student].medie_generala +=
            (float)((h->inrolari[h->nr_inrolari].note[0] +
            h->inrolari[h->nr_inrolari].note[1] +
            h->inrolari[h->nr_inrolari].note[2]) * BASE) / BASE;
        }
        h->nr_inrolari++;
    } while (fgets(line, LINEMAX, in) != NULL);
    // Rezolv pentru ultimul student
    char *temp = malloc(LINEMAX * sizeof(char));
    snprintf(temp, LINEMAX, "%.2f",
    ((h->studenti[h->inrolari[h->nr_inrolari - 1].id_student].medie_generala
    * BASE + EPSILON) / nr) / BASE);
    h->studenti[h->inrolari[h->nr_inrolari - 1].id_student].medie_generala =
    (float)atof(temp);
    free(temp);
    // Aloc inrolari doar cate sunt
    if (h->nr_inrolari < space) {
        h->inrolari = realloc(h->inrolari,
        h->nr_inrolari * sizeof(inrolare));
        // Verific
    }

    free(line);
    // Fisier
    fclose(in);
    return h;
}

void adauga_student(secretariat *s, int id, char *nume,
int an_studiu, char statut, float medie_generala) {
    s->nr_studenti += 1;
    s->studenti = realloc(s->studenti, s->nr_studenti * sizeof(student));
    // Verific
    s->studenti[s->nr_studenti - 1].id = id;
    s->studenti[s->nr_studenti - 1].an_studiu = an_studiu;
    s->studenti[s->nr_studenti - 1].statut = statut;
    s->studenti[s->nr_studenti - 1].medie_generala = medie_generala;
    snprintf(s->studenti[s->nr_studenti - 1].nume, LINEMAX, "%s", nume);
}

void elibereaza_secretariat(secretariat **s) {
    // Studenti
    free((*s)->studenti);

    // Materii
    for (int i = 0; i < (*s)->nr_materii; i++) {
        free((*s)->materii[i].nume);
        free((*s)->materii[i].nume_titular);
    }
    if ((*s)->nr_materii && (*s)->materii != NULL) {
        free((*s)->materii);
    }
    // Inrolari
    if ((*s)->nr_inrolari && (*s)->inrolari != NULL) {
        free((*s)->inrolari);
    }

    // Secretariat
    free(*s);
    *s = NULL;
}
