#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FICHIER_DEMANDES "demandes.txt"

typedef struct {
    int id;
    int id_equipement;
    char date_demande[11]; // JJ/MM/AAAA + '\0'
    char type[15];         // Preventive ou corrective
    char statut[20];       // En attente, Acceptee, Refusee
    char priorite[20];     // Haute, Moyenne, Basse
} Demande;

typedef struct NoeudDemande {
    Demande val;
    struct NoeudDemande *suivant;
} NoeudDemande;

typedef struct NoeudFilePriorite {
    Demande val;
    struct NoeudFilePriorite *suivant;
} NoeudFilePriorite;

typedef struct {
    NoeudFilePriorite *tete;
    NoeudFilePriorite *queue;
} FilePriorite;

NoeudDemande* chargerDemandesTexte(NoeudDemande *tete, const char *nomFichier) {
    FILE *f = fopen(nomFichier, "r");
    if (f == NULL) {
        printf("\n\tAucun fichier \"%s\" trouve.\n", nomFichier);
        return tete;
    }

    while (tete != NULL) {
        NoeudDemande *temp = tete;
        tete = tete->suivant;
        free(temp);
    }

    Demande d;
    int nb = 0;

    while (fscanf(f, "%d;%d;%10[^;];%14[^;];%19[^;];%19[^\n]\n",
                  &d.id,
                  &d.id_equipement,
                  d.date_demande,
                  d.type,
                  d.statut,
                  d.priorite) == 6) {
        NoeudDemande *nouveau = (NoeudDemande*)malloc(sizeof(NoeudDemande));
        if (nouveau == NULL) {
            printf("\n\tErreur d'allocation memoire pendant le chargement !\n");
            break;
        }

        nouveau->val = d;
        nouveau->suivant = NULL;

        if (tete == NULL) {
            tete = nouveau;
        } else {
            NoeudDemande *courant = tete;
            while (courant->suivant != NULL) {
                courant = courant->suivant;
            }
            courant->suivant = nouveau;
        }
        nb++;
    }

    fclose(f);
    printf("\n\t%d demande(s) chargee(s) depuis \"%s\" avec succes !\n", nb, nomFichier);
    return tete;
}

int rangPriorite(const char *priorite) {
    if (strcmp(priorite, "Haute") == 0) {
        return 1;
    }
    if (strcmp(priorite, "Moyenne") == 0) {
        return 2;
    }
    if (strcmp(priorite, "Basse") == 0) {
        return 3;
    }
    return 4;
}

void afficherDetailsDemande(Demande d) {
    printf("\n\tID Demande      : %d", d.id);
    printf("\n\tID Equipement   : %d", d.id_equipement);
    printf("\n\tDate demande    : %s", d.date_demande);
    printf("\n\tType            : %s", d.type);
    printf("\n\tStatut          : %s", d.statut);
    printf("\n\tPriorite        : %s\n", d.priorite);
    printf("\t------------------------------------------\n");
}

void initialiserFilePriorite(FilePriorite *file) {
    file->tete = NULL;
    file->queue = NULL;
}

void viderFilePriorite(FilePriorite *file) {
    NoeudFilePriorite *courant = file->tete;
    NoeudFilePriorite *suivant;

    while (courant != NULL) {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }

    file->tete = NULL;
    file->queue = NULL;
}

void remplirFilePriorite(NoeudDemande *teteDemandes, FilePriorite *file) {
    NoeudDemande *currDem = teteDemandes;
    NoeudFilePriorite *nouveau, *courant, *precedent;
    int rangNouveau;

    viderFilePriorite(file);

    if (teteDemandes == NULL) {
        return;
    }

    while (currDem != NULL) {
        nouveau = (NoeudFilePriorite*)malloc(sizeof(NoeudFilePriorite));
        if (nouveau == NULL) {
            printf("\n\tErreur d'allocation memoire pour la file de priorite !\n");
            break;
        }

        nouveau->val = currDem->val;
        nouveau->suivant = NULL;
        rangNouveau = rangPriorite(nouveau->val.priorite);

        if (file->tete == NULL) {
            file->tete = nouveau;
            file->queue = nouveau;
        } else if (rangNouveau < rangPriorite(file->tete->val.priorite)) {
            nouveau->suivant = file->tete;
            file->tete = nouveau;
        } else {
            precedent = NULL;
            courant = file->tete;
            while (courant != NULL && rangPriorite(courant->val.priorite) <= rangNouveau) {
                precedent = courant;
                courant = courant->suivant;
            }

            precedent->suivant = nouveau;
            nouveau->suivant = courant;

            if (courant == NULL) {
                file->queue = nouveau;
            }
        }

        currDem = currDem->suivant;
    }
}

void afficherSelonPriorite(FilePriorite file) {
    NoeudFilePriorite *courant = file.tete;
    int choixPrio, trouve = 0;
    const char *cible = NULL;

    if (file.tete == NULL) {
        printf("\n\tLa file de priorite est vide.\n");
        return;
    }

    printf("\n\t--- Affichage selon la priorite ---\n");
    printf("\t1. Haute\n");
    printf("\t2. Moyenne\n");
    printf("\t3. Basse\n");
    printf("\t4. Toutes les priorites (Haute -> Moyenne -> Basse)\n");

    do {
        printf("\n\tVotre choix : ");
        scanf("%d", &choixPrio);
        if (choixPrio < 1 || choixPrio > 4) {
            printf("\n\t[!] Choix non valide.\n");
        }
    } while (choixPrio < 1 || choixPrio > 4);

    if (choixPrio == 4) {
        printf("\n\t=== Interventions par ordre de priorite ===\n");
        while (courant != NULL) {
            afficherDetailsDemande(courant->val);
            courant = courant->suivant;
        }
        return;
    }

    if (choixPrio == 1) {
        cible = "Haute";
    } else if (choixPrio == 2) {
        cible = "Moyenne";
    } else {
        cible = "Basse";
    }

    printf("\n\t=== Interventions de priorite %s ===\n", cible);
    while (courant != NULL) {
        if (strcmp(courant->val.priorite, cible) == 0) {
            afficherDetailsDemande(courant->val);
            trouve = 1;
        }
        courant = courant->suivant;
    }

    if (!trouve) {
        printf("\n\tAucune demande trouvee avec la priorite %s.\n", cible);
    }
}

void gestionInterventionsPriorite(NoeudDemande **teteDemandes, FilePriorite *file) {
    int choix;

    system("color 0B");

    do {
        printf("\n\t+====================================================+\n");
        printf("\t|      GESTION DES INTERVENTIONS PAR PRIORITE        |\n");
        printf("\t+====================================================+\n");
        printf("\t|  1. Afficher selon la priorite                     |\n");
        printf("\t|  0. Retour au menu principal                       |\n");
        printf("\t+====================================================+\n");

        do {
            printf("\n\tVotre choix : ");
            scanf("%d", &choix);
            if (choix < 0 || choix > 1) {
                printf("\n\t[!] Choix non valide.\n");
            }
        } while (choix < 0 || choix > 1);

        switch (choix) {
            case 1:
                *teteDemandes = chargerDemandesTexte(*teteDemandes, FICHIER_DEMANDES);
                initialiserFilePriorite(file);
                remplirFilePriorite(*teteDemandes, file);
                afficherSelonPriorite(*file);
                break;
            case 0:
                printf("\n\tRetour au menu principal...\n");
                break;
        }
    } while (choix != 0);
}

void menu(NoeudDemande **teteDemandes, FilePriorite *file) {
    int a;
    int valide;
    system("color 0B");

    do {
        system("cls");
        printf("\n\n");
        printf("\t------------------------------------------------------------------\n");
        printf("\t|               SYSTEME DE GESTION DE LA MAINTENANCE             |\n");
        printf("\t------------------------------------------------------------------\n");
        printf("\t|                                                                |\n");
        printf("\t|  [1] Gestion de la file des interventions selon les priorites  |\n");
        printf("\t|  [2] Quitter                                                   |\n");
        printf("\t|                                                                |\n");
        printf("\t------------------------------------------------------------------\n");

        do {
            printf("\n\t>>> Choisissez le numero correspondant a la gestion souhaitee (1-2) : ");
            valide = scanf("%d", &a);
            if (valide != 1 || a < 1 || a > 2) {
                printf("\n\t[!] Choix non valide.\n");
            }
        } while (valide != 1 || a < 1 || a > 2);

        switch (a) {
            case 1:
                *teteDemandes = chargerDemandesTexte(*teteDemandes, FICHIER_DEMANDES);
                gestionInterventionsPriorite(teteDemandes, file);
                break;
            case 2:
                printf("\n\tFermeture du programme. Au revoir !\n");
                break;
        }
    } while (a != 2);
}

int main() {
    NoeudDemande *tete = NULL;
    FilePriorite file;
    initialiserFilePriorite(&file);

    menu(&tete, &file);

    viderFilePriorite(&file);

    while (tete != NULL) {
        NoeudDemande *temp = tete;
        tete = tete->suivant;
        free(temp);
    }

    return 0;
}
