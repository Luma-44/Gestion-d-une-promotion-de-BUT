#include <stdio.h>
#include <stdlib.h>
#pragma warning(disable: 4996 6031 6262 6054)
#include <string.h>
#include <math.h>
#include <assert.h>

enum {MAX_PRENOM = 30, MAX_NOM = 30, MAX_COMMANDE = 30, MAX_ETU = 100, NB_UE = 6, NB_SEMES = 6, NB_AN = 3, MIN_NOTE = 0, MAX_NOTE = 20};

//AUTRES CONSTANTES
#define NON_RENSEIGNE -1.0f

//Statut de l'étudiant
typedef enum {EN_COURS = 1, DEMISSION, DEFAILLANCE, AJOURNE, DIPLOME} Statut;

//Mention de la note
typedef enum {ADM = - 5, AJ, AJB, ADC, ADS} Mnote;

//Structure des notes d'un étudiant
typedef struct {
    float valeur;
    Mnote code;	} Note;

//Structure d'un étudiant
typedef struct {
    Statut stat;
    char prenom[MAX_PRENOM];
    char nom[MAX_NOM];
    Note note_ue[NB_SEMES][NB_UE];
    Note moy_ue[NB_AN][NB_UE];
    int num;
    int num_semes;
    int nb_an;
    int nb_note;
    } Etudiant;

//Construit l'affichage des notes d'un étudiant par UE grâce à la boucle de la fonction curs
void buildnote(Etudiant etu[], int annee, int num_etu, int j, int i, int semestre_suivi){
    Etudiant *e = &etu[num_etu - 1];
    float noteetu = floorf(e->note_ue[i][j].valeur * 10.0f) / 10.0f;
    float moy = e->moy_ue[i / 2][j].valeur;
    
    int rcue_nplus1 = i / 2 + 1;
    
    if (noteetu == NON_RENSEIGNE){
        printf(" * (*) -");
    }
        if (noteetu != NON_RENSEIGNE && moy == NON_RENSEIGNE) {
            if (noteetu >= 10) {
                e->note_ue[i][j].code = ADM;
                printf(" %.1f (ADM) -", noteetu);
            }
                else {
                    e->note_ue[i][j].code = AJ;
                    printf(" %.1f (AJ) -", noteetu);
                }
    }
    
        else if (noteetu != NON_RENSEIGNE && moy != NON_RENSEIGNE) {

    if (noteetu >= 10) {

        e->note_ue[i][j].code = ADM;
        printf(" %.1f (ADM) -", noteetu);
    }

    else if (noteetu < 10 && moy >= 10) {
        e->note_ue[i][j].code = ADC;
        printf(" %.1f (ADC) -", noteetu);
    }

           
    else if (rcue_nplus1 < NB_AN && e->moy_ue[rcue_nplus1][j].code == ADM){
                e->note_ue[i][j].code = ADS;
                printf(" %.1f (ADS) -", noteetu);
    }

    else {
        e->note_ue[i][j].code = AJ;
        printf(" %.1f (AJ) -", noteetu);
    }
        }
    }

//Construit l'affichage de la moyenne d'un étudiant par UE grâce à la boucle de la fonction curs
void buildmoyenne(Etudiant etu[], int annee, int num_etu, int j, int i, int semestre_suivi){
    Etudiant *e = &etu[num_etu - 1];
    float moy = e->moy_ue[annee - 1][j].valeur;
    Mnote code = e->moy_ue[annee - 1][j].code;
    
    if (moy == NON_RENSEIGNE){
        printf(" * (*) -");
    }
    else if (code == ADM){
        printf(" %.1f (ADM) -", floorf(moy * 10) / 10);
    }
    else if (code == ADS){
        printf(" %.1f (ADS) -", floorf(moy * 10) / 10);
    }
    else if (code == AJ){
        printf(" %.1f (AJ) -", floorf(moy * 10) / 10);
    }
    else if (code == AJB){
        printf(" %.1f (AJB) -", floorf(moy * 10) / 10);
    }
    else {
        printf(" %.1f (AJ) -", floorf(moy * 10) / 10);
    }
}

//Calcule la moyenne des UE de 2 semestres
int moyenne(Etudiant etu[], int num_etu) {
    Etudiant *e = &etu[num_etu - 1];

    for (int an = 0; an < NB_AN; ++an) {
        int sem1 = an * 2;
        int sem2 = sem1 + 1;

        for (int j = 0; j < NB_UE; ++j) {
            float note1 = e->note_ue[sem1][j].valeur;
            float note2 = e->note_ue[sem2][j].valeur;

            if (note1 == NON_RENSEIGNE || note2 == NON_RENSEIGNE) {
                e->moy_ue[an][j].valeur = NON_RENSEIGNE;
            }
            else {
                e->moy_ue[an][j].valeur = (note1 + note2) / 2.0f;
                
            }
        }
    }
    return 1;
}

//vérifie si un étudiant n'existe pas
int nexistepas(int num_etu, Etudiant etu[], int nb_inscrit) {
    for (int i = 0; i < nb_inscrit; ++i) {
        if (num_etu == etu[i].num) {
            return 0;
        }
    }
    return 1;
}

//Cherche si l'étudiant est déjà inscrit ou pas à l'aide de nom et prénom
int noninscrit(int nb_inscrit, Etudiant etu[], char nom[], char prenom[]) {
    for (int i = 0; i < nb_inscrit; ++i)
    if (strcmp(etu[i].prenom, prenom) == 0 && strcmp(etu[i].nom, nom) == 0) {
        return 1;
            
    }
    return 0;
}

//vérifie s'il manque des notes à un Etudiant
int verif_notes(Etudiant etu[], int nb_inscrit, int semes) {
    for (int i = 0; i < nb_inscrit; ++i) {
        if (etu[i].num_semes == semes && etu[i].stat == EN_COURS) {
            for (int j = 0; j < NB_UE; j++) {
                if (etu[i].note_ue[semes - 1][j].valeur == NON_RENSEIGNE) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

//Vérifie si B1 est validé entièrement
int b1_valide(Etudiant* e) {
    for (int s_b1 = 0; s_b1 < 2; ++s_b1) {
        for (int j = 0; j < NB_UE; ++j) {
            float note_val = e->note_ue[s_b1][j].valeur;
            if (note_val == NON_RENSEIGNE) return 0;

            int est_adm = (note_val >= 10);
            int est_adc_b1 = (e->moy_ue[0][j].valeur >= 10);
            
            int est_ads_b2 = (e->moy_ue[1][j].valeur >= 10);

            if (!(est_adm || est_adc_b1 || est_ads_b2)) {
                return 0;
            }
        }
    }
    return 1;
}

//Pour les semestres pairs, attribue le statut des RCUE et les compensations
void rcue_compensation(Etudiant* e, int annee_rcue_index) {
    for (int j = 0; j < NB_UE; ++j) {
        float moy = e->moy_ue[annee_rcue_index][j].valeur;
        if (moy != NON_RENSEIGNE) {
            if (moy >= 10) {
                e->moy_ue[annee_rcue_index][j].code = ADM;
            } else if (moy >= 8) {
                e->moy_ue[annee_rcue_index][j].code = AJ;
            } else {
                e->moy_ue[annee_rcue_index][j].code = AJB;
            }
        }
    }
    if (annee_rcue_index > 0) {
        int annee_precedente_index = annee_rcue_index - 1;
        for (int j = 0; j < NB_UE; ++j) {
            if (e->moy_ue[annee_precedente_index][j].code == AJ && e->moy_ue[annee_rcue_index][j].code == ADM) {
                e->moy_ue[annee_precedente_index][j].code = ADS;
            }
        }
    }
}

//vérifie si un étudiant es diplômé
int est_diplome(Etudiant* e) {
    for (int s = 0; s < NB_SEMES; ++s) {
        for (int j = 0; j < NB_UE; ++j) {
            float note_val = e->note_ue[s][j].valeur;
            if (note_val == NON_RENSEIGNE) return 0;
            
            int an_rcue = s / 2;
            int an_rcue_suiv = (s / 2) + 1;
            
            int est_adm = (note_val >= 10);
            int est_adc = (e->moy_ue[an_rcue][j].valeur >= 10);
            
            int est_ads = (an_rcue_suiv < NB_AN && e->moy_ue[an_rcue_suiv][j].valeur >= 10);

            if (!(est_adm || est_adc || est_ads)) {
                return 0;
            }
        }
    }
    return 1;
}

//A partir d'un semestre donné impair, gère le passage ou non d'un étudiant
void jury_impair(Etudiant etu[], int nb_inscrit, int semes) {
    int nb_etu = 0;
    for (int i = 0; i < nb_inscrit; ++i) {
        if (etu[i].num_semes == semes && etu[i].stat == EN_COURS) {
            ++etu[i].num_semes;
            etu[i].nb_note = 0;
            ++nb_etu;
        }
    }
    printf("Semestre termine pour %d etudiant(s)\n", nb_etu);
}

//A partir d'un semestre donné pair, gère le passage ou non d'un étudiant
void jury_pair(Etudiant etu[], int nb_inscrit, int semes) {
    int nb_etu = 0;
    for (int i = 0; i < nb_inscrit; ++i) {
        if (etu[i].num_semes == semes && etu[i].stat == EN_COURS) {
            Etudiant* e = &etu[i];
            int annee_rcue_index = semes / 2 - 1;
            
            moyenne(etu, e->num);
            rcue_compensation(e, annee_rcue_index);

            int dixouplus = 0;
            int moinsde8 = 0;
            for (int j = 0; j < NB_UE; ++j) {
                Mnote code = e->moy_ue[annee_rcue_index][j].code;
                if (e->moy_ue[annee_rcue_index][j].valeur != NON_RENSEIGNE) {
                    if (code == ADM || code == ADS)
                        dixouplus++;
                    else if (code == AJB)
                        moinsde8++;
                }
            }
            int annee_validee = (dixouplus >= 4 && moinsde8 == 0);

            if (semes == 2) {
                if (annee_validee) {
                    e->num_semes++;
                    e->nb_note = 0;
                    e->nb_an++;
                }
                else { e->stat = AJOURNE; }
            }
            else if (semes == 4) {
                if (annee_validee && b1_valide(e)) {
                    e->num_semes++;
                    e->nb_note = 0;
                    e->nb_an++;
                }
                else {
                    e->stat = AJOURNE;
                }
            }
            else if (semes == 6) {
                if (est_diplome(e)) { e->stat = DIPLOME; }
                else { e->stat = AJOURNE; }
            }
            nb_etu++;
        }
    }
    printf("Semestre termine pour %d etudiant(s)\n", nb_etu);
}


//Inscris un nouvel étudiant
void insc(Etudiant etu[], int* nb_inscrit){
    etu[*nb_inscrit].nb_note = 0;
    char nom[MAX_NOM], prenom[MAX_PRENOM];
        
        scanf("%s", prenom);
        scanf("%s", nom);
        
        if (noninscrit(*nb_inscrit, etu, nom, prenom)) {
            printf("Nom incorrect\n");
            return;
        }
    
            strcpy(etu[*nb_inscrit].prenom, prenom);
            strcpy(etu[*nb_inscrit].nom, nom);
            
            etu[*nb_inscrit].num = *nb_inscrit + 1;
            etu[*nb_inscrit].num_semes = 1;
    
    for (int i = 0; i < NB_SEMES; ++i)
            for (int j = 0; j < NB_UE; ++j)
                etu[*nb_inscrit].note_ue[i][j].valeur = NON_RENSEIGNE; // par défaut toutes les notes valent -1
    
    for (int i = 0; i < NB_AN; ++i) {
            for (int j = 0; j < NB_UE; ++j) {
                etu[*nb_inscrit].moy_ue[i][j].valeur = NON_RENSEIGNE;
                etu[*nb_inscrit].moy_ue[i][j].code = AJ;
            }
    }
            
            
            printf("Inscription enregistree (%d)\n", etu[*nb_inscrit].num);
            etu[*nb_inscrit].stat = EN_COURS;
    etu[*nb_inscrit].nb_an = 1;

            ++*nb_inscrit;
    
    }

// Enregistrer une nouvelle note d'un UE pour un étudiant
void note(Etudiant etu[], int nb_inscrit){
    int num_ue;
    int num_etu;
    float noteetu;
    
    scanf("%d %d %f", &num_etu, &num_ue, &noteetu);
    
    if (num_ue < 1 || num_ue > NB_UE) {
        printf("UE incorrecte\n");
        return;
    }
    
    for (int i = 0; i < nb_inscrit; ++i) {
        if (etu[i].num == num_etu) {
            if (etu[i].stat != EN_COURS) {
                        printf("Etudiant hors formation\n");
                        return;
                    }
            
    if (noteetu < MIN_NOTE || noteetu > MAX_NOTE) {
        printf("Note incorrecte\n");
        return;
    }
    
    
            etu[i].note_ue[etu[i].num_semes - 1][num_ue - 1].valeur = noteetu;
            printf("Note enregistree\n");
            if (noteetu >= 10){
                etu[i].note_ue[etu[i].num_semes - 1][num_ue - 1].code = ADM;
            }
            else {
                etu[i].note_ue[etu[i].num_semes - 1][num_ue - 1].code = AJ;
            }
            if (etu[i].note_ue[etu[i].num_semes - 1][num_ue - 1].valeur == NON_RENSEIGNE) {
                ++etu[i].nb_note;
            }
            
            return;
        }
    }

    printf("Identifiant incorrect\n");
}

//Affiche le cursus d'un étudiant (Ancien semestre, semestre en cours, notes des UE et statut du semestre)
void curs(Etudiant etu[], int nb_inscrit){
    int num_etu;
    scanf("%d", &num_etu);
    if (nexistepas(num_etu, etu, nb_inscrit)) {
        printf("Identifiant incorrect\n");
        return;
    }
    Etudiant *e = &etu[num_etu - 1];
    printf("%d %s %s\n",e->num, e->prenom, e->nom);
    
    for (int i = 0; i < NB_SEMES; ++i){
        int semestre_suivi = i + 1;
        int annee = (semestre_suivi + 1) / 2; // (1/2=1, 3/4=2, 5/6=3)
        
        if (semestre_suivi > e->num_semes)
            break;
        
        printf("S%d -", semestre_suivi);
        for (int j = 0; j < NB_UE; ++j){
            buildnote(etu, annee, num_etu, j, i, semestre_suivi);
        }
        
        if (semestre_suivi == e->num_semes){
            switch (e->stat){
                case EN_COURS: printf(" en cours"); break;
                case DEMISSION: printf(" demission"); break;
                case DEFAILLANCE: printf(" defaillance"); break;
                default : break;
            }
        }
        printf("\n");
    
        if (semestre_suivi % 2 == 0 && e->moy_ue[annee - 1][0].valeur != NON_RENSEIGNE) {
            printf("B%d -", annee);
            for (int j = 0; j < NB_UE; ++j) {
                buildmoyenne(etu, annee, num_etu, j, i, semestre_suivi);
            }

            if (semestre_suivi == e->num_semes && (e->stat == AJOURNE || e->stat == DIPLOME)) {
                switch (e->stat){
                        case AJOURNE: printf(" ajourne"); break;
                        case DIPLOME: printf(" diplome"); break;
                        default: break;
                }
            }
            printf("\n");
        }
    }
}


//Enregistre le fait qu'un étudiant soit démissionnaire ou défaillant
void dem (Etudiant etu[], int nb_inscrit, char commande[]){
    int num_etu;
    scanf("%d", &num_etu);

    if (nexistepas(num_etu, etu, nb_inscrit)) {
        printf("Identifiant incorrect\n");
        return;
    }

    if (etu[num_etu - 1].stat != EN_COURS) {
        printf("Etudiant hors formation\n");
        return;
    }

    if (strcmp(commande, "DEMISSION") == 0){
        printf("Demission enregistree\n");
        etu[num_etu - 1].stat = DEMISSION;
    }
    else if (strcmp(commande, "DEFAILLANCE") == 0){
        printf("Defaillance enregistree\n");
        etu[num_etu - 1].stat = DEFAILLANCE;
    }
}

// Jury de fin d'année (fonction jury impair si année = 1 3 5 et jury pair si année = 2 4 6)
void jury(Etudiant etu[], int nb_inscrit){
    int semes;
    scanf("%d", &semes);
    if (semes < 1 || semes > 6) {
        printf("Semestre incorrect\n");
        return;
    }

    if (verif_notes(etu, nb_inscrit, semes)) {
        printf("Des notes sont manquantes\n");
        return;
    }

    if (semes % 2 != 0) {
        jury_impair(etu, nb_inscrit, semes);
    } else {
        jury_pair(etu, nb_inscrit, semes);
    }
}

//Affiche les étudiants et leurs infos
void etudiant(Etudiant etu[], int nb_inscrit){
    for (int i = 0; i < nb_inscrit; ++i) {
        printf("%d - %s %s - S%d", etu[i].num, etu[i].prenom, etu[i].nom, etu[i].num_semes);
        if (etu[i].stat == EN_COURS) {
            printf(" - en cours\n");
        }
        else if (etu[i].stat == DEMISSION) {
            printf(" - demission\n");
        }
        else if (etu[i].stat == AJOURNE) {
            printf(" - ajourne\n");
        }
        else if (etu[i].stat == DIPLOME) {
            printf(" - diplome\n");
        }
        else if (etu[i].stat == DEFAILLANCE) {
            printf(" - defaillance\n");
        }
    }
}

//affiche le bilan d'une année
void bilan(Etudiant etu[], const int* nb_etu){
    int dem = 0;
    int def = 0;
    int en_cours = 0;
    int aj = 0;
    int passe = 0;
    
    int num_annee;
    scanf("%d", &num_annee);
    
    if (num_annee < 1 ||num_annee > 3) {
        printf("Annee incorrecte\n");
    }
    
    else {
        
        for (int i = 0; i < *nb_etu; ++i){
            
            if (etu[i].nb_an == num_annee) {
                if (etu[i].stat == DEMISSION) {
                    ++dem;
                }
                else if (etu[i].stat == DEFAILLANCE) {
                    ++def;
                }
                else if (etu[i].stat == EN_COURS) {
                    ++en_cours;
                }
                else if (etu[i].stat == AJOURNE) {
                    ++aj;
                }
            }
            if ((etu[i].stat == EN_COURS && etu[i].nb_an > num_annee) || ((etu[i].stat == DIPLOME && etu[i].nb_an == num_annee) || etu[i].nb_an > num_annee)) {
                ++passe;
            }
        }
        printf("%d demission(s)\n", dem);
        printf("%d defaillance(s)\n", def);
        printf("%d en cours\n", en_cours);
        printf("%d ajourne(s)\n", aj);
        printf("%d passe(s)\n", passe);
    }
}

int main (void){
    Etudiant etu[MAX_ETU];
    char commande[MAX_COMMANDE];
    int nb_inscrit = 0;
    
    do {
        
        scanf("%s", commande);
        
        if (strcmp(commande, "INSCRIRE")==0){
            
            insc(etu, &nb_inscrit);
            
        }
        else if (strcmp(commande, "CURSUS")==0){
            
            curs(etu, nb_inscrit);
        }
        else if (strcmp(commande, "NOTE")==0){
            
            note(etu, nb_inscrit);
        }
        else if (strcmp(commande, "DEMISSION")==0 || strcmp(commande, "DEFAILLANCE")==0) {
            dem(etu, nb_inscrit, commande);
        }
        
        else if (strcmp(commande, "ETUDIANTS")==0){
            
            etudiant(etu, nb_inscrit);
        }
        else if (strcmp(commande, "JURY")==0){
            
            jury(etu, nb_inscrit);
        }
        else if (strcmp(commande, "BILAN")==0){
            
            bilan(etu, &nb_inscrit);
        }
    }
        while (strcmp(commande, "EXIT")!=0);
        return 0;
    }
