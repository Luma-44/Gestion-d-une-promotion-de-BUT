#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ETU 100
#define MAX_NOM 31
#define NB_UE 6
#define NB_SEM 6

typedef struct {
    float notes[NB_SEM][NB_UE];
    int semestre;
    char statut[20]; // "en cours", "demission", etc.
} Scolarite;

typedef struct {
    int id;
    char prenom[MAX_NOM];
    char nom[MAX_NOM];
    Scolarite sco;
} Etudiant;

int nbEtu = 0;
Etudiant etudiants[MAX_ETU];

//Fonctions de base
int chercher_etudiant(char *prenom, char *nom) {
    for (int i = 0; i < nbEtu; i++)
        if (strcmp(etudiants[i].prenom, prenom) == 0 && strcmp(etudiants[i].nom, nom) == 0)
            return i;
    return -1;
}

int chercher_id(int id) {
    for (int i = 0; i < nbEtu; i++)
        if (etudiants[i].id == id)
            return i;
    return -1;
}

void inscrire(void) {
    char prenom[MAX_NOM], nom[MAX_NOM];
    scanf("%s %s", prenom, nom);

    if (chercher_etudiant(prenom, nom) != -1) {
        printf("Nom incorrect\n");
        return;
    }

    Etudiant *e = &etudiants[nbEtu];
    e->id = nbEtu + 1;
    strcpy(e->prenom, prenom);
    strcpy(e->nom, nom);
    e->sco.semestre = 1;
    strcpy(e->sco.statut, "en cours");

    for (int s = 0; s < NB_SEM; s++)
        for (int u = 0; u < NB_UE; u++)
            e->sco.notes[s][u] = -1; // note inconnue

    nbEtu++;
    printf("Inscription enregistree (%d)\n", e->id);
}

void note(void) {
    int id, ue;
    float n;
    scanf("%d %d %f", &id, &ue, &n);

    int i = chercher_id(id);
    if (i == -1) {
        printf("Identifiant incorrect\n");
        return;
    }

    if (strcmp(etudiants[i].sco.statut, "en cours") != 0) {
        printf("Etudiant hors formation\n");
        return;
    }

    if (ue < 1 || ue > NB_UE) {
        printf("UE incorrecte\n");
        return;
    }

    if (n < 0 || n > 20) {
        printf("Note incorrecte\n");
        return;
    }

    etudiants[i].sco.notes[etudiants[i].sco.semestre - 1][ue - 1] = n;
    printf("Note enregistree\n");
}

void cursus(void) {
    int id;
    scanf("%d", &id);
    int i = chercher_id(id);

    if (i == -1) {
        printf("Identifiant incorrect\n");
        return;
    }

    Etudiant *e = &etudiants[i];
    printf("%d %s %s\n", e->id, e->prenom, e->nom);
    printf("S%d - ", e->sco.semestre);
    for (int u = 0; u < NB_UE; u++) {
        if (e->sco.notes[e->sco.semestre - 1][u] < 0)
            printf("* (*)");
        else {
            float note = floorf(e->sco.notes[e->sco.semestre - 1][u] * 10.f) / 10.f;
            if (note >= 10) printf("%.1f (ADM)", note);
            else printf("%.1f (AJ)", note);
        }
        if (u < NB_UE - 1) printf(" - ");
    }
    printf(" - %s\n", e->sco.statut);
}

void etudiants_cmd(void) {
    for (int i = 0; i < nbEtu; i++) {
        printf("%d - %s %s - S%d - %s\n",
               etudiants[i].id,
               etudiants[i].prenom,
               etudiants[i].nom,
               etudiants[i].sco.semestre,
               etudiants[i].sco.statut);
    }
}

int main(void) {
    char cmd[30];
    while (1) {
        scanf("%s", cmd);
        if (strcmp(cmd, "EXIT") == 0) break;
        else if (strcmp(cmd, "INSCRIRE") == 0) inscrire();
        else if (strcmp(cmd, "NOTE") == 0) note();
        else if (strcmp(cmd, "CURSUS") == 0) cursus();
        else if (strcmp(cmd, "ETUDIANTS") == 0) etudiants_cmd();
    }
    return 0;
}
