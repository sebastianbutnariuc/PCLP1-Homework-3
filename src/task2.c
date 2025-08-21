#include "task2.h"

#define LINEMAX 100
#define BASE 100
#define EPSILON 0.05

#define INTEROGARI_SIMPLE 4
#define INTEROGARI_CU_FILTRE 5
#define INTEROGARI_CU_FILTRE_COMPLEXE 6
#define ACTUALIZARE 7
#define ACTUALIZARE_COMPLEXA 8
#define DELETE 9
#define DELETE_COMPLEX 10

void interogareSimpla(char* line, secretariat *s) {
    // Iau finalul
    char *p = strstr(line, "FROM");
    // Vad care e tabelul
    p = strtok(p, " ");
    p = strtok(NULL, " ");

    if (strcmp(p, "studenti") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", line);
        for (int j = 0; j < s->nr_studenti; j++) {
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Pentru spatiu
            int ok = 1;
            // Gaseste inceputul <campuri>
            p = strtok(line, ", ");
            p = strtok(NULL, ", ");
            do {
                if (strcmp(p, "*") == 0) {
                    printf("%d ", s->studenti[j].id);
                    printf("%s ", s->studenti[j].nume);
                    printf("%d ", s->studenti[j].an_studiu);
                    printf("%c ", s->studenti[j].statut);
                    printf("%.2f", s->studenti[j].medie_generala);
                }
                if (ok > 1) {
                    printf(" ");
                }
                if (strcmp(p, "id") == 0) {
                    printf("%d", s->studenti[j].id);
                }
                if (strcmp(p, "nume") == 0) {
                    printf("%s", s->studenti[j].nume);
                }
                if (strcmp(p, "an_studiu") == 0) {
                    printf("%d", s->studenti[j].an_studiu);
                }
                if (strcmp(p, "statut") == 0) {
                    printf("%c", s->studenti[j].statut);
                }
                if (strcmp(p, "medie_generala") == 0) {
                    printf("%.2f", s->studenti[j].medie_generala);
                }
                ok++;
                p = strtok(NULL, ", ");
            } while (strcmp(p, "FROM"));
            printf("\n");
        }
        free(new_line);
    }
    if (strcmp(p, "materii") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", line);
        for (int j = 0; j < s->nr_materii; j++) {
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Pentru spatiu
            int ok = 1;
            // Gaseste inceputul <campuri>
            p = strtok(line, ", ");
            p = strtok(NULL, ", ");
            do {
                if (strcmp(p, "*") == 0) {
                    printf("%d ", s->materii[j].id);
                    printf("%s ", s->materii[j].nume);
                    printf("%s", s->materii[j].nume_titular);
                }
                if (ok > 1) {
                    printf(" ");
                }
                if (strcmp(p, "id") == 0) {
                    printf("%d", s->materii[j].id);
                }
                if (strcmp(p, "nume") == 0) {
                    printf("%s", s->materii[j].nume);
                }
                if (strcmp(p, "nume_titular") == 0) {
                    printf("%s", s->materii[j].nume_titular);
                }
                ok++;
                p = strtok(NULL, ", ");
            } while (strcmp(p, "FROM"));
            printf("\n");
        }
        free(new_line);
    }
    if (strcmp(p, "inrolari") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", line);
        for (int j = 0; j < s->nr_inrolari; j++) {
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Pentru spatiu
            int ok = 1;
            // Gaseste inceputul <campuri>
            p = strtok(line, ", ");
            p = strtok(NULL, ", ");
            do {
                if (strcmp(p, "*") == 0) {
                    printf("%d ", s->inrolari[j].id_student);
                    printf("%d ", s->inrolari[j].id_materie);
                    for (int k = 0; k < 3; k++) {
                        printf("%.2f", s->inrolari[j].note[k]);
                        if (k < 2) {
                            printf(" ");
                        }
                    }
                }
                if (ok > 1) {
                    printf(" ");
                }
                if (strcmp(p, "id_student") == 0) {
                    printf("%d", s->inrolari[j].id_student);
                }
                if (strcmp(p, "id_materie") == 0) {
                    printf("%d", s->inrolari[j].id_materie);
                }
                if (strcmp(p, "note") == 0) {
                    for (int k = 0; k < 3; k++) {
                        printf("%.2f", s->inrolari[j].note[k]);
                        if (k < 2) {
                            printf(" ");
                        }
                    }
                }
                ok++;
                p = strtok(NULL, ", ");
            } while (strcmp(p, "FROM"));
            printf("\n");
        }
        free(new_line);
    }
}

int studCondVerification(char* camp, char* operator, char* valoare, secretariat* s, int j) {
    if (strcmp(operator, "=") == 0) {
        if (strcmp(camp, "id") == 0) {
            if (!(s->studenti[j].id == atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "an_studiu") == 0) {
            if (!(s->studenti[j].an_studiu == atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "statut") == 0) {
            if (!(s->studenti[j].statut == valoare[0])) {
                return 0;
            }
        }
        if (strcmp(camp, "medie_generala") == 0) {
            if (!(s->studenti[j].medie_generala
            == (float)(atof(valoare)))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, "<") == 0) {
        if (strcmp(camp, "id") == 0) {
            if (!(s->studenti[j].id < atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "an_studiu") == 0) {
            if (!(s->studenti[j].an_studiu < atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "medie_generala") == 0) {
            if (!(s->studenti[j].medie_generala
            < (float)(atof(valoare)))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, ">") == 0) {
        if (strcmp(camp, "id") == 0) {
            if (!(s->studenti[j].id > atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "an_studiu") == 0) {
            if (!(s->studenti[j].an_studiu > atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "medie_generala") == 0) {
            if (!(s->studenti[j].medie_generala
            > (float)(atof(valoare)))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, "<=") == 0) {
        if (strcmp(camp, "id") == 0) {
            if (!(s->studenti[j].id <= atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "an_studiu") == 0) {
            if (!(s->studenti[j].an_studiu <= atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "medie_generala") == 0) {
            if (!(s->studenti[j].medie_generala
            <= (float)(atof(valoare)))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, ">=") == 0) {
        if (strcmp(camp, "id") == 0) {
            if (!(s->studenti[j].id >= atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "an_studiu") == 0) {
            if (!(s->studenti[j].an_studiu >= atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "medie_generala") == 0) {
            if (!(s->studenti[j].medie_generala
            >= (float)(atof(valoare)))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, "!=") == 0) {
        if (strcmp(camp, "id") == 0) {
            if (!(s->studenti[j].id != atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "an_studiu") == 0) {
            if (!(s->studenti[j].an_studiu != atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "statut") == 0) {
            if (!(s->studenti[j].statut != valoare[0])) {
                return 0;
            }
        }
        if (strcmp(camp, "medie_generala") == 0) {
            if (!(s->studenti[j].medie_generala
            != (float)(atof(valoare)))) {
                return 0;
            }
        }
    }
    return 1;
}

int matCondVerification(char* camp, char* operator, char* valoare, secretariat* s, int j) {
    if (strcmp(operator, "=") == 0) {
        if (strcmp(camp, "id") == 0) {
            if (!(s->materii[j].id == atoi(valoare))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, "<") == 0) {
        if (strcmp(camp, "id") == 0) {
            if (!(s->materii[j].id < atoi(valoare))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, ">") == 0) {
        if (strcmp(camp, "id") == 0) {
            if (!(s->materii[j].id > atoi(valoare))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, "<=") == 0) {
        if (strcmp(camp, "id") == 0) {
            if (!(s->materii[j].id <= atoi(valoare))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, ">=") == 0) {
        if (strcmp(camp, "id") == 0) {
            if (!(s->materii[j].id >= atoi(valoare))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, "!=") == 0) {
        if (strcmp(camp, "id") == 0) {
            if (!(s->materii[j].id != atoi(valoare))) {
                return 0;
            }
        }
    }
    return 1;
}

int inrCondVerification(char* camp, char* operator, char* valoare, secretariat* s, int j) {
    if (strcmp(operator, "=") == 0) {
        if (strcmp(camp, "id_student") == 0) {
            if (!(s->inrolari[j].id_student == atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "id_materie") == 0) {
            if (!(s->inrolari[j].id_materie == atoi(valoare))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, "<") == 0) {
        if (strcmp(camp, "id_student") == 0) {
            if (!(s->inrolari[j].id_student < atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "id_materie") == 0) {
            if (!(s->inrolari[j].id_materie < atoi(valoare))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, ">") == 0) {
        if (strcmp(camp, "id_student") == 0) {
            if (!(s->inrolari[j].id_student > atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "id_materie") == 0) {
            if (!(s->inrolari[j].id_materie > atoi(valoare))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, "<=") == 0) {
        if (strcmp(camp, "id_student") == 0) {
            if (!(s->inrolari[j].id_student <= atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "id_materie") == 0) {
            if (!(s->inrolari[j].id_materie <= atoi(valoare))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, ">=") == 0) {
        if (strcmp(camp, "id_student") == 0) {
            if (!(s->inrolari[j].id_student >= atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "id_materie") == 0) {
            if (!(s->inrolari[j].id_materie >= atoi(valoare))) {
                return 0;
            }
        }
    }
    if (strcmp(operator, "!=") == 0) {
        if (strcmp(camp, "id_student") == 0) {
            if (!(s->inrolari[j].id_student != atoi(valoare))) {
                return 0;
            }
        }
        if (strcmp(camp, "id_materie") == 0) {
            if (!(s->inrolari[j].id_materie != atoi(valoare))) {
                return 0;
            }
        }
    }
    return 1;
}

void interogareCuFiltrare(char* line, secretariat* s) {
    // Declarari
    char *lineForCondition = strdup(line);
    // Iau WHERE
    char *p = strstr(line, "WHERE");
    // Vad care e conditia
    p = strtok(p, " ");
    p = strtok(NULL, " ");
    char *camp = strdup(p);
    p = strtok(NULL, " ");
    char *operator = strdup(p);
    p = strtok(NULL, " ");
    char *valoare = strdup(p);
    // Trebuie sa transform valoare in numar in functie de tipul <campului>

    snprintf(line, LINEMAX, "%s", lineForCondition);
    // Iau FROM
    p = strstr(line, "FROM");
    // Vad care e tabelul
    p = strtok(p, " ");
    p = strtok(NULL, " ");

    if (strcmp(p, "studenti") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", line);
        for (int j = 0; j < s->nr_studenti; j++) {
            // Verific conditia
            if (studCondVerification(camp, operator, valoare, s, j) == 0) {
                continue;
            }
            // Rezolv spatiu
            int ok = 1;
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Gaseste inceputul <campuri>
            p = strtok(line, ", ");
            p = strtok(NULL, ", ");
            do {
                if (strcmp(p, "*") == 0) {
                    printf("%d ", s->studenti[j].id);
                    printf("%s ", s->studenti[j].nume);
                    printf("%d ", s->studenti[j].an_studiu);
                    printf("%c ", s->studenti[j].statut);
                    printf("%.2f", s->studenti[j].medie_generala);
                }
                if (ok > 1) {
                    printf(" ");
                }
                if (strcmp(p, "id") == 0) {
                    printf("%d", s->studenti[j].id);
                }
                if (strcmp(p, "nume") == 0) {
                    printf("%s", s->studenti[j].nume);
                }
                if (strcmp(p, "an_studiu") == 0) {
                    printf("%d", s->studenti[j].an_studiu);
                }
                if (strcmp(p, "statut") == 0) {
                    printf("%c", s->studenti[j].statut);
                }
                if (strcmp(p, "medie_generala") == 0) {
                    printf("%.2f", s->studenti[j].medie_generala);
                }
                ok++;
                p = strtok(NULL, ", ");
            } while (strcmp(p, "FROM"));
            printf("\n");
        }
        free(new_line);
    }
    if (strcmp(p, "materii") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", line);
        for (int j = 0; j < s->nr_materii; j++) {
            // Verific conditia
            if (matCondVerification(camp, operator, valoare, s, j) == 0) {
                continue;
            }
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Pentru spatiu
            int ok = 1;
            // Gaseste inceputul <campuri>
            p = strtok(line, ", ");
            p = strtok(NULL, ", ");
            do {
                if (strcmp(p, "*") == 0) {
                    printf("%d ", s->materii[j].id);
                    printf("%s ", s->materii[j].nume);
                    printf("%s", s->materii[j].nume_titular);
                }
                if (ok > 1) {
                    printf(" ");
                }
                if (strcmp(p, "id") == 0) {
                    printf("%d", s->materii[j].id);
                }
                if (strcmp(p, "nume") == 0) {
                    printf("%s", s->materii[j].nume);
                }
                if (strcmp(p, "nume_titular") == 0) {
                    printf("%s", s->materii[j].nume_titular);
                }
                ok++;
                p = strtok(NULL, ", ");
            } while (strcmp(p, "FROM"));
            printf("\n");
        }
        free(new_line);
    }
    if (strcmp(p, "inrolari") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", line);
        for (int j = 0; j < s->nr_inrolari; j++) {
            // Verific conditia
            if (inrCondVerification(camp, operator, valoare, s, j) == 0) {
                continue;
            }
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Pentru spatiu
            int ok = 1;
            // Gaseste inceputul <campuri>
            p = strtok(line, ", ");
            p = strtok(NULL, ", ");
            do {
                if (strcmp(p, "*") == 0) {
                    printf("%d ", s->inrolari[j].id_student);
                    printf("%d ", s->inrolari[j].id_materie);
                    for (int k = 0; k < 3; k++) {
                        printf("%.2f", s->inrolari[j].note[k]);
                        if (k < 2) {
                            printf(" ");
                        }
                    }
                }
                if (ok > 1) {
                    printf(" ");
                }
                if (strcmp(p, "id_student") == 0) {
                    printf("%d", s->inrolari[j].id_student);
                }
                if (strcmp(p, "id_materie") == 0) {
                    printf("%d", s->inrolari[j].id_materie);
                }
                if (strcmp(p, "note") == 0) {
                    for (int k = 0; k < 3; k++) {
                        printf("%.2f", s->inrolari[j].note[k]);
                        if (k < 2) {
                            printf(" ");
                        }
                    }
                }
                ok++;
                p = strtok(NULL, ", ");
            } while (strcmp(p, "FROM"));
            printf("\n");
        }
        free(new_line);
    }
    free(lineForCondition);
    free(camp);
    free(operator);
    free(valoare);
}

void interogareCuFiltrareComplexa(char* line, secretariat* s) {
    // Declarari
    char *lineForCondition = strdup(line);
    // Iau AND (o conditie)
    char *p = strstr(line, "AND");
    p = strtok(p, " ");
    p = strtok(NULL, " ");
    char *camp1 = strdup(p);
    p = strtok(NULL, " ");
    char *operator1 = strdup(p);
    p = strtok(NULL, " ");
    char *valoare1 = strdup(p);
    // Iau WHERE (a doua conditie)
    snprintf(line, LINEMAX, "%s", lineForCondition);
    p = strstr(line, "WHERE");
    p = strtok(p, " ");
    p = strtok(NULL, " ");
    char *camp2 = strdup(p);
    p = strtok(NULL, " ");
    char *operator2 = strdup(p);
    p = strtok(NULL, " ");
    char *valoare2 = strdup(p);
    // Trebuie sa transform valoare in numar in functie de tipul <campului>

    snprintf(line, LINEMAX, "%s", lineForCondition);
    // Iau FROM
    p = strstr(line, "FROM");
    // Vad care e tabelul
    p = strtok(p, " ");
    p = strtok(NULL, " ");

    if (strcmp(p, "studenti") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", line);
        for (int j = 0; j < s->nr_studenti; j++) {
            // Verific conditia 1
            if (studCondVerification(camp1, operator1, valoare1, s, j) == 0) {
                continue;
            }
            // Verific conditia 2
            if (studCondVerification(camp2, operator2, valoare2, s, j) == 0) {
                continue;
            }
            // Rezolv spatiu
            int ok = 1;
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Gaseste inceputul <campuri>
            p = strtok(line, ", ");
            p = strtok(NULL, ", ");
            do {
                if (strcmp(p, "*") == 0) {
                    printf("%d ", s->studenti[j].id);
                    printf("%s ", s->studenti[j].nume);
                    printf("%d ", s->studenti[j].an_studiu);
                    printf("%c ", s->studenti[j].statut);
                    printf("%.2f", s->studenti[j].medie_generala);
                }
                if (ok > 1) {
                    printf(" ");
                }
                if (strcmp(p, "id") == 0) {
                    printf("%d", s->studenti[j].id);
                }
                if (strcmp(p, "nume") == 0) {
                    printf("%s", s->studenti[j].nume);
                }
                if (strcmp(p, "an_studiu") == 0) {
                    printf("%d", s->studenti[j].an_studiu);
                }
                if (strcmp(p, "statut") == 0) {
                    printf("%c", s->studenti[j].statut);
                }
                if (strcmp(p, "medie_generala") == 0) {
                    printf("%.2f", s->studenti[j].medie_generala);
                }
                ok++;
                p = strtok(NULL, ", ");
            } while (strcmp(p, "FROM"));
            printf("\n");
        }
        free(new_line);
    }
    if (strcmp(p, "materii") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", line);
        for (int j = 0; j < s->nr_materii; j++) {
            // Verific conditia 1
            if (matCondVerification(camp1, operator1, valoare1, s, j) == 0) {
                continue;
            }
            // Verific conditia 2
            if (matCondVerification(camp2, operator2, valoare2, s, j) == 0) {
                continue;
            }
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Pentru spatiu
            int ok = 1;
            // Gaseste inceputul <campuri>
            p = strtok(line, ", ");
            p = strtok(NULL, ", ");
            do {
                if (strcmp(p, "*") == 0) {
                    printf("%d ", s->materii[j].id);
                    printf("%s ", s->materii[j].nume);
                    printf("%s", s->materii[j].nume_titular);
                }
                if (ok > 1) {
                    printf(" ");
                }
                if (strcmp(p, "id") == 0) {
                    printf("%d", s->materii[j].id);
                }
                if (strcmp(p, "nume") == 0) {
                    printf("%s", s->materii[j].nume);
                }
                if (strcmp(p, "nume_titular") == 0) {
                    printf("%s", s->materii[j].nume_titular);
                }
                ok++;
                p = strtok(NULL, ", ");
            } while (strcmp(p, "FROM"));
            printf("\n");
        }
        free(new_line);
    }
    if (strcmp(p, "inrolari") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", line);
        for (int j = 0; j < s->nr_inrolari; j++) {
            // Verific conditia 1
            if (inrCondVerification(camp1, operator1, valoare1, s, j) == 0) {
                continue;
            }
            // Verific conditia 2
            if (inrCondVerification(camp2, operator2, valoare2, s, j) == 0) {
                continue;
            }
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Pentru spatiu
            int ok = 1;
            // Gaseste inceputul <campuri>
            p = strtok(line, ", ");
            p = strtok(NULL, ", ");
            do {
                if (strcmp(p, "*") == 0) {
                    printf("%d ", s->inrolari[j].id_student);
                    printf("%d ", s->inrolari[j].id_materie);
                    for (int k = 0; k < 3; k++) {
                        printf("%.2f", s->inrolari[j].note[k]);
                        if (k < 2) {
                            printf(" ");
                        }
                    }
                }
                if (ok > 1) {
                    printf(" ");
                }
                if (strcmp(p, "id_student") == 0) {
                    printf("%d", s->inrolari[j].id_student);
                }
                if (strcmp(p, "id_materie") == 0) {
                    printf("%d", s->inrolari[j].id_materie);
                }
                if (strcmp(p, "note") == 0) {
                    for (int k = 0; k < 3; k++) {
                        printf("%.2f", s->inrolari[j].note[k]);
                        if (k < 2) {
                            printf(" ");
                        }
                    }
                }
                ok++;
                p = strtok(NULL, ", ");
            } while (strcmp(p, "FROM"));
            printf("\n");
        }
        free(new_line);
    }
    // Eliberez memoria
    free(lineForCondition);
    free(camp1);
    free(operator1);
    free(valoare1);
    free(camp2);
    free(operator2);
    free(valoare2);
}

float media(secretariat* s, int id, int poz) {
    float sum = 0;
    int nr = 0;
    for (int i = 0; i < s->nr_inrolari; i++) {
        if (s->inrolari[i].id_student == id) {
            sum += s->inrolari[i].note[0] +
            s->inrolari[i].note[1] +
            s->inrolari[i].note[2];
            nr++;
        }
    }
    if (sum) {
        return (float)((sum * BASE + EPSILON) / nr) / BASE;
    } else {
        return sum;
    }
}

void refacereMedie(secretariat* s) {
    for (int i = 0; i < s->nr_studenti; i++) {
        s->studenti[i].medie_generala = media(s, s->studenti[i].id, i);
    }
}

void deleteStudentiFromInrolari(secretariat* s, int id) {
    for (int j = 0; j < s->nr_inrolari; j++) {
        if (s->inrolari[j].id_student == id) {
            for (int k = j; k < s->nr_inrolari - 1; k++) {
                s->inrolari[k] = s->inrolari[k + 1];
            }
            s->nr_inrolari--;
            j--;
            if (s->nr_inrolari && s->inrolari) {
                s->inrolari = realloc(s->inrolari,
                s->nr_inrolari * sizeof(inrolare));
            } else {
                free(s->inrolari);
            }
        }
    }
}

void deleteMaterieFromInrolari(secretariat* s, int id) {
    for (int j = 0; j < s->nr_inrolari; j++) {
        if (s->inrolari[j].id_materie == id) {
            for (int k = j; k < s->nr_inrolari - 1; k++) {
                s->inrolari[k] = s->inrolari[k + 1];
            }
            s->nr_inrolari--;
            j--;
            if (s->nr_inrolari && s->inrolari) {
                s->inrolari = realloc(s->inrolari,
                s->nr_inrolari * sizeof(inrolare));
            } else {
                free(s->inrolari);
                s->inrolari = NULL;
            }
        }
    }
    refacereMedie(s);
}

void update(char* line, secretariat* s) {
    // Declarari
    char *lineForCondition = strdup(line);
    // Iau WHERE
    char *p = strstr(line, "WHERE");
    // Vad care e conditia
    p = strtok(p, " ");
    p = strtok(NULL, " ");
    char *camp = strdup(p);
    p = strtok(NULL, " ");
    char *operator = strdup(p);
    p = strtok(NULL, " ");
    char *valoare = strdup(p);
    // Trebuie sa transform valoare in numar in functie de tipul <campului>

    snprintf(line, LINEMAX, "%s", lineForCondition);
    // Vad care e tabelul
    p = strtok(line, " ");
    p = strtok(NULL, " ");

    if (strcmp(p, "studenti") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", lineForCondition);
        for (int j = 0; j < s->nr_studenti; j++) {
            // Verific conditia
            if (studCondVerification(camp, operator, valoare, s, j) == 0) {
                continue;
            }
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Gaseste <camp>
            p = strstr(line, "SET");
            p = strtok(p, " ");
            p = strtok(NULL, " ");
            if (strcmp(p, "nume") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, "\"");
                p = strtok(NULL, "\"");
                snprintf(s->studenti[j].nume, LINEMAX, "%s", p);
            }
            if (strcmp(p, "an_studiu") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, " ");
                p = strtok(NULL, " ");
                s->studenti[j].an_studiu = atoi(p);
            }
            if (strcmp(p, "statut") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, " ");
                p = strtok(NULL, " ");
                s->studenti[j].statut = p[0];
            }
            if (strcmp(p, "medie_generala") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, " ");
                p = strtok(NULL, " ");
                s->studenti[j].medie_generala = (float)atof(p);
            }
        }
        free(new_line);
    }
    if (strcmp(p, "materii") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", lineForCondition);
        for (int j = 0; j < s->nr_materii; j++) {
            // Verific conditia
            if (matCondVerification(camp, operator, valoare, s, j) == 0) {
                continue;
            }
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Gaseste <camp>
            p = strstr(line, "SET");
            p = strtok(p, " ");
            p = strtok(NULL, " ");
            if (strcmp(p, "nume") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, "\"");
                p = strtok(NULL, "\"");
                snprintf(s->materii[j].nume, LINEMAX, "%s", p);
            }
            if (strcmp(p, "nume_titular") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, "\"");
                p = strtok(NULL, "\"");
                snprintf(s->materii[j].nume_titular, LINEMAX, "%s", p);
            }
        }
        free(new_line);
    }
    if (strcmp(p, "inrolari") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", lineForCondition);
        for (int j = 0; j < s->nr_inrolari; j++) {
            // Verific conditia
            if (inrCondVerification(camp, operator, valoare, s, j) == 0) {
                continue;
            }
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Gaseste <camp>
            p = strstr(line, "SET");
            p = strtok(p, " ");
            p = strtok(NULL, " ");
            if (strcmp(p, "id_student") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, " ");
                p = strtok(NULL, " ");
                s->inrolari[j].id_student = atoi(p);
            }
            if (strcmp(p, "id_materie") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, " ");
                p = strtok(NULL, " ");
                s->inrolari[j].id_materie = atoi(p);
            }
            if (strcmp(p, "note") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, " ");
                p = strtok(NULL, " ");
                s->inrolari[j].note[0] = (float)atof(p);
                p = strtok(NULL, " ");
                s->inrolari[j].note[1] = (float)atof(p);
                p = strtok(NULL, " ");
                s->inrolari[j].note[2] = (float)atof(p);
                // Refac media_generala
                refacereMedie(s);
            }
        }
        free(new_line);
    }
    free(lineForCondition);
    free(camp);
    free(operator);
    free(valoare);
}

void updateComplex(char* line, secretariat* s) {
    // Declarari
    char *lineForCondition = strdup(line);
    char *p = strstr(line, "AND");
    p = strtok(p, " ");
    p = strtok(NULL, " ");
    char *camp1 = strdup(p);
    p = strtok(NULL, " ");
    char *operator1 = strdup(p);
    p = strtok(NULL, " ");
    char *valoare1 = strdup(p);
    // Iau WHERE (a doua conditie)
    snprintf(line, LINEMAX, "%s", lineForCondition);
    p = strstr(line, "WHERE");
    p = strtok(p, " ");
    p = strtok(NULL, " ");
    char *camp2 = strdup(p);
    p = strtok(NULL, " ");
    char *operator2 = strdup(p);
    p = strtok(NULL, " ");
    char *valoare2 = strdup(p);
    // Trebuie sa transform valoare in numar in functie de tipul <campului>

    snprintf(line, LINEMAX, "%s", lineForCondition);
    // Vad care e tabelul
    p = strtok(line, " ");
    p = strtok(NULL, " ");

    if (strcmp(p, "studenti") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", lineForCondition);
        for (int j = 0; j < s->nr_studenti; j++) {
            // Verific conditia 1
            if (studCondVerification(camp1, operator1, valoare1, s, j) == 0) {
                continue;
            }
            // Verific conditia 2
            if (studCondVerification(camp2, operator2, valoare2, s, j) == 0) {
                continue;
            }
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Gaseste <camp>
            p = strstr(line, "SET");
            p = strtok(p, " ");
            p = strtok(NULL, " ");
            if (strcmp(p, "nume") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, "\"");
                p = strtok(NULL, "\"");
                snprintf(s->studenti[j].nume, LINEMAX, "%s", p);
            }
            if (strcmp(p, "an_studiu") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, " ");
                p = strtok(NULL, " ");
                s->studenti[j].an_studiu = atoi(p);
            }
            if (strcmp(p, "statut") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, " ");
                p = strtok(NULL, " ");
                s->studenti[j].statut = p[0];
            }
            if (strcmp(p, "medie_generala") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, " ");
                p = strtok(NULL, " ");
                s->studenti[j].medie_generala = (float)atof(p);
            }
        }
        free(new_line);
    }
    if (strcmp(p, "materii") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", lineForCondition);
        for (int j = 0; j < s->nr_materii; j++) {
            // Verific conditia 1
            if (matCondVerification(camp1, operator1, valoare1, s, j) == 0) {
                continue;
            }
            // Verific conditia 2
            if (matCondVerification(camp2, operator2, valoare2, s, j) == 0) {
                continue;
            }
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Gaseste <camp>
            p = strstr(line, "SET");
            p = strtok(p, " ");
            p = strtok(NULL, " ");
            if (strcmp(p, "nume") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, "\"");
                p = strtok(NULL, "\"");
                snprintf(s->materii[j].nume, LINEMAX, "%s", p);
            }
            if (strcmp(p, "nume_titular") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, "\"");
                p = strtok(NULL, "\"");
                snprintf(s->materii[j].nume_titular, LINEMAX, "%s", p);
            }
        }
        free(new_line);
    }
    if (strcmp(p, "inrolari") == 0) {
        char *new_line = malloc(LINEMAX * sizeof(char));
        // Verific
        snprintf(new_line, LINEMAX, "%s", line);
        for (int j = 0; j < s->nr_inrolari; j++) {
            // Verific conditia 1
            if (inrCondVerification(camp1, operator1, valoare1, s, j) == 0) {
                continue;
            }
            // Verific conditia 2
            if (inrCondVerification(camp2, operator2, valoare2, s, j) == 0) {
                continue;
            }
            // Line se modifica dupa utilizarea strtok
            snprintf(line, LINEMAX, "%s", new_line);
            // Gaseste <camp>
            p = strstr(line, "SET");
            p = strtok(p, " ");
            p = strtok(NULL, " ");
            if (strcmp(p, "id_student") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, " ");
                p = strtok(NULL, " ");
                s->inrolari[j].id_student = atoi(p);
            }
            if (strcmp(p, "id_materie") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, " ");
                p = strtok(NULL, " ");
                s->inrolari[j].id_materie = atoi(p);
            }
            if (strcmp(p, "note") == 0) {
                // Gasesc <valoare>
                p = strtok(NULL, " ");
                p = strtok(NULL, " ");
                s->inrolari[j].note[0] = (float)atof(p);
                p = strtok(NULL, " ");
                s->inrolari[j].note[1] = (float)atof(p);
                p = strtok(NULL, " ");
                s->inrolari[j].note[2] = (float)atof(p);
                // Refacere medie
                refacereMedie(s);
            }
        }
        free(new_line);
    }
    // Eliberez memoria
    free(lineForCondition);
    free(camp1);
    free(operator1);
    free(valoare1);
    free(camp2);
    free(operator2);
    free(valoare2);
}

void delete(char* line, secretariat** s) {
    // Declarari
    char *lineForCondition = strdup(line);
    // Iau WHERE
    char *p = strstr(line, "WHERE");
    // Vad care e conditia
    p = strtok(p, " ");
    p = strtok(NULL, " ");
    char *camp = strdup(p);
    p = strtok(NULL, " ");
    char *operator = strdup(p);
    p = strtok(NULL, " ");
    char *valoare = strdup(p);
    // Trebuie sa transform valoare in numar in functie de tipul <campului>

    snprintf(line, LINEMAX, "%s", lineForCondition);
    // Vad care e tabelul
    p = strtok(line, " ");
    p = strtok(NULL, " ");
    p = strtok(NULL, " ");

    if (strcmp(p, "studenti") == 0) {
        for (int j = 0; j < (*s)->nr_studenti; j++) {
            // Verific conditia
            if (studCondVerification(camp, operator, valoare, *s, j) == 0) {
                continue;
            }
            // Delete students from inrolari
            deleteStudentiFromInrolari(*s, (*s)->studenti[j].id);
            // Fac stergerea
            for (int k = j; k < (*s)->nr_studenti - 1; k++) {
                (*s)->studenti[k] = (*s)->studenti[k + 1];
            }
            (*s)->nr_studenti--;
            j--;
            if ((*s)->nr_studenti && (*s)->studenti) {
                (*s)->studenti = realloc((*s)->studenti,
                (*s)->nr_studenti * sizeof(student));
            } else {
                free((*s)->studenti);
            }
        }
    }
    if (strcmp(p, "materii") == 0) {
        for (int j = 0; j < (*s)->nr_materii; j++) {
            // Verific conditia
            if (matCondVerification(camp, operator, valoare, *s, j) == 0) {
                continue;
            }
            // Delete materie from inrolari
            deleteMaterieFromInrolari(*s, (*s)->materii[j].id);
            // Fac stergerea
            free((*s)->materii[j].nume);
            free((*s)->materii[j].nume_titular);
            for (int k = j; k < (*s)->nr_materii - 1; k++) {
                (*s)->materii[k] = (*s)->materii[k + 1];
            }
            (*s)->nr_materii--;
            j--;
            if ((*s)->nr_materii && (*s)->materii) {
                (*s)->materii = realloc((*s)->materii,
                (*s)->nr_materii * sizeof(materie));
            } else {
                free((*s)->materii);
                (*s)->materii = NULL;
            }
        }
    }
    if (strcmp(p, "inrolari") == 0) {
        for (int j = 0; j < (*s)->nr_inrolari; j++) {
            // Verific conditia
            if (inrCondVerification(camp, operator, valoare, *s, j) == 0) {
                continue;
            }
            // Fac stergerea
            for (int k = j; k < (*s)->nr_inrolari - 1; k++) {
                (*s)->inrolari[k] = (*s)->inrolari[k + 1];
            }
            (*s)->nr_inrolari--;
            j--;
            if ((*s)->nr_inrolari && (*s)->inrolari) {
                (*s)->inrolari = realloc((*s)->inrolari,
                (*s)->nr_inrolari * sizeof(inrolare));
            } else {
                free((*s)->inrolari);
            }
            // Refac media_generala
            refacereMedie(*s);
        }
    }
    free(lineForCondition);
    free(camp);
    free(operator);
    free(valoare);
}

void deleteComplex(char* line, secretariat** s) {
    // Declarari
    char *lineForCondition = strdup(line);
    char *p = strstr(line, "AND");
    p = strtok(p, " ");
    p = strtok(NULL, " ");
    char *camp1 = strdup(p);
    p = strtok(NULL, " ");
    char *operator1 = strdup(p);
    p = strtok(NULL, " ");
    char *valoare1 = strdup(p);
    // Iau WHERE (a doua conditie)
    snprintf(line, LINEMAX, "%s", lineForCondition);
    p = strstr(line, "WHERE");
    p = strtok(p, " ");
    p = strtok(NULL, " ");
    char *camp2 = strdup(p);
    p = strtok(NULL, " ");
    char *operator2 = strdup(p);
    p = strtok(NULL, " ");
    char *valoare2 = strdup(p);
    // Trebuie sa transform valoare in numar in functie de tipul <campului>

    snprintf(line, LINEMAX, "%s", lineForCondition);
    // Vad care e tabelul
    p = strtok(line, " ");
    p = strtok(NULL, " ");
    p = strtok(NULL, " ");

    if (strcmp(p, "studenti") == 0) {
        for (int j = 0; j < (*s)->nr_studenti; j++) {
            // Verific conditii
            if (studCondVerification(camp1, operator1, valoare1, *s, j) == 0) {
                continue;
            }
            if (studCondVerification(camp2, operator2, valoare2, *s, j) == 0) {
                continue;
            }
            // Delete students from inrolari
            deleteStudentiFromInrolari(*s, (*s)->studenti[j].id);
            // Fac stergerea
            for (int k = j; k < (*s)->nr_studenti - 1; k++) {
                (*s)->studenti[k] = (*s)->studenti[k + 1];
            }
            (*s)->nr_studenti--;
            j--;
            if ((*s)->nr_studenti && (*s)->studenti) {
                (*s)->studenti = realloc((*s)->studenti,
                (*s)->nr_studenti * sizeof(student));
            } else {
                free((*s)->studenti);
            }
        }
    }
    if (strcmp(p, "materii") == 0) {
        for (int j = 0; j < (*s)->nr_materii; j++) {
            // Verific conditii
            if (matCondVerification(camp1, operator1, valoare1, *s, j) == 0) {
                continue;
            }
            if (matCondVerification(camp2, operator2, valoare2, *s, j) == 0) {
                continue;
            }
            // Delete materie from inrolari
            deleteMaterieFromInrolari(*s, (*s)->materii[j].id);
            // Fac stergerea
            for (int k = j; k < (*s)->nr_materii - 1; k++) {
                (*s)->materii[k] = (*s)->materii[k + 1];
            }
            (*s)->nr_materii--;
            j--;
            if ((*s)->nr_materii && (*s)->materii) {
                (*s)->materii = realloc((*s)->materii,
                (*s)->nr_materii * sizeof(materie));
            } else {
                free((*s)->materii);
                (*s)->materii = NULL;
            }
        }
    }
    if (strcmp(p, "inrolari") == 0) {
        for (int j = 0; j < (*s)->nr_inrolari; j++) {
            // Verific conditii
            if (inrCondVerification(camp1, operator1, valoare1, *s, j) == 0) {
                continue;
            }
             if (inrCondVerification(camp2, operator2, valoare2, *s, j) == 0) {
                continue;
            }
            // Fac stergerea
            for (int k = j; k < (*s)->nr_inrolari - 1; k++) {
                (*s)->inrolari[k] = (*s)->inrolari[k + 1];
            }
            (*s)->nr_inrolari--;
            j--;
            if ((*s)->nr_inrolari && (*s)->inrolari) {
                (*s)->inrolari = realloc((*s)->inrolari,
                (*s)->nr_inrolari * sizeof(inrolare));
            } else {
                free((*s)->inrolari);
            }
             // Refac media_generala
            refacereMedie(*s);
        }
    }
    free(lineForCondition);
    free(camp1);
    free(operator1);
    free(valoare1);
    free(camp2);
    free(operator2);
    free(valoare2);
}

int actionCheck(char* line) {
    char *p = strstr(line, "SELECT");
    if (p) {
        p = strstr(line, "WHERE");
        if (p) {
            p = strstr(line, "AND");
            if (p) {
                return INTEROGARI_CU_FILTRE_COMPLEXE;
            }
            return INTEROGARI_CU_FILTRE;
        }
        return INTEROGARI_SIMPLE;
    }
    p = strstr(line, "UPDATE");
    if (p) {
        p = strstr(line, "AND");
        if (p) {
            return ACTUALIZARE_COMPLEXA;
        }
        return ACTUALIZARE;
    }
    p = strstr(line, "DELETE");
    if (p) {
        p = strstr(line, "AND");
        if (p) {
            return DELETE_COMPLEX;
        }
        return DELETE;
    }
    return 0;
}

int main(int argc, char *argv[]) {
    // TODO(student): Task 2
    // Citesc linie si vad daca gasesc string in
    // string ca sa le diferentiez apoi utilizez functiile

    char* line = malloc(LINEMAX * sizeof(char));

    secretariat* s = citeste_secretariat(argv[1]);

    char enter = 0;
    int nr_comenzi = 0;
    scanf("%d", &nr_comenzi);
    scanf("%c", &enter);

    for (int i = 0; i < nr_comenzi; i++) {
        fgets(line, LINEMAX, stdin);
        if (i < nr_comenzi - 1) {
            line[strlen(line) - 2] = '\0';
        } else {
            line[strlen(line) - 1] = '\0';
        }
        // Vad de care comanda e
        switch (actionCheck(line)) {
        case INTEROGARI_SIMPLE:
            interogareSimpla(line, s);
            break;

        case INTEROGARI_CU_FILTRE:
            interogareCuFiltrare(line, s);
            break;

        case INTEROGARI_CU_FILTRE_COMPLEXE:
            interogareCuFiltrareComplexa(line, s);
            break;

        case ACTUALIZARE:
            update(line, s);
            break;

        case ACTUALIZARE_COMPLEXA:
            updateComplex(line, s);
            break;

        case DELETE:
            delete(line, &s);
            break;

        case DELETE_COMPLEX:
            deleteComplex(line, &s);
            break;
        default:
            fprintf(stderr, "comanda incorecta\n");
            break;
        }
    }

    free(line);
    elibereaza_secretariat(&s);
    return 0;
}
