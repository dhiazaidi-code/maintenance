#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FICHIER_OPERATIONS "operations.txt"

typedef struct {
    int id_operation;
    int id_demande;
    int id_technicien;
    char date_operation[20];
} Operation;

typedef struct NoeudOperation {
    Operation val;
    struct NoeudOperation *suivant;
} NoeudOperation;

void sauvegarderOperationsTexte(NoeudOperation *tete, const char *nomFichier) {
    FILE *f = fopen(nomFichier, "w");
    if (f == NULL) {
        printf("\n\tErreur lors de l'ouverture du fichier %s !\n", nomFichier);
        return;
    }

    NoeudOperation *courant = tete;
    int nb = 0;

    while (courant != NULL) {
        fprintf(f, "%d;%d;%d;%s\n",
                courant->val.id_operation,
                courant->val.id_demande,
                courant->val.id_technicien,
                courant->val.date_operation);
        nb++;
        courant = courant->suivant;
    }

    fclose(f);
    printf("\n\t%d operation(s) sauvegardee(s) dans \"%s\" avec succes !\n", nb, nomFichier);
}

NoeudOperation* chargerOperationsTexte(NoeudOperation *tete, const char *nomFichier) {
    FILE *f = fopen(nomFichier, "r");
    if (f == NULL) {
        printf("\n\tAucun fichier \"%s\" trouve.\n", nomFichier);
        return tete;
    }

    while (tete != NULL) {
        NoeudOperation *temp = tete;
        tete = tete->suivant;
        free(temp);
    }

    Operation op;
    int nb = 0;

    while (fscanf(f, "%d;%d;%d;%19[^\n]\n",
                  &op.id_operation,
                  &op.id_demande,
                  &op.id_technicien,
                  op.date_operation) == 4) {
        NoeudOperation *nouveau = (NoeudOperation*)malloc(sizeof(NoeudOperation));
        if (nouveau == NULL) {
            printf("\n\tErreur d'allocation memoire pendant le chargement !\n");
            break;
        }

        nouveau->val = op;
        nouveau->suivant = NULL;

        if (tete == NULL) {
            tete = nouveau;
        } else {
            NoeudOperation *courant = tete;
            while (courant->suivant != NULL) {
                courant = courant->suivant;
            }
            courant->suivant = nouveau;
        }
        nb++;
    }

    fclose(f);
    printf("\n\t%d operation(s) chargee(s) depuis \"%s\" avec succes !\n", nb, nomFichier);
    return tete;
}

void ajouterOperation(NoeudOperation **tete) {
    NoeudOperation *nouveau, *courant;

    nouveau = (NoeudOperation*)malloc(sizeof(NoeudOperation));
    if (nouveau == NULL) {
        printf("\n\tErreur d'allocation memoire !\n");
        return;
    }

    printf("\n\t--- Ajout d'une operation de maintenance ---\n");
    printf("\tEntrez l'ID de l'operation : ");
    scanf("%d", &nouveau->val.id_operation);

    printf("\tEntrez l'ID de la demande : ");
    scanf("%d", &nouveau->val.id_demande);

    printf("\tEntrez l'ID du technicien : ");
    scanf("%d", &nouveau->val.id_technicien);

    printf("\tEntrez la date de l'operation (JJ/MM/AAAA) : ");
    scanf("%19s", nouveau->val.date_operation);

    nouveau->suivant = NULL;

    if (*tete == NULL) {
        *tete = nouveau;
    } else {
        courant = *tete;
        while (courant->suivant != NULL) {
            courant = courant->suivant;
        }
        courant->suivant = nouveau;
    }

    printf("\n\tL'operation est ajoutee avec succes !\n");
}

void afficherOperations(NoeudOperation *tete) {
    NoeudOperation *courant = tete;

    if (tete == NULL) {
        printf("\n\tAucune operation de maintenance enregistree.\n");
        return;
    }

    printf("\n\t=== Liste des operations de maintenance ===\n");
    while (courant != NULL) {
        printf("\n\tID Operation : %d", courant->val.id_operation);
        printf("\n\tID Demande   : %d", courant->val.id_demande);
        printf("\n\tID Technicien: %d", courant->val.id_technicien);
        printf("\n\tDate         : %s\n", courant->val.date_operation);
        printf("\t------------------------------------------\n");
        courant = courant->suivant;
    }
}

void rechercherOperation(NoeudOperation *tete) {
    NoeudOperation *courant = tete;
    int id;

    if (tete == NULL) {
        printf("\n\tAucune operation de maintenance enregistree.\n");
        return;
    }

    printf("\n\t--- Recherche d'une operation ---\n");
    printf("\tEntrez l'ID de l'operation a rechercher : ");
    scanf("%d", &id);

    while (courant != NULL) {
        if (courant->val.id_operation == id) {
            printf("\n\tOperation trouvee :\n");
            printf("\tID Operation : %d\n", courant->val.id_operation);
            printf("\tID Demande   : %d\n", courant->val.id_demande);
            printf("\tID Technicien: %d\n", courant->val.id_technicien);
            printf("\tDate         : %s\n", courant->val.date_operation);
            return;
        }
        courant = courant->suivant;
    }

    printf("\n\tAucune operation trouvee avec l'ID %d.\n", id);
}

void modifierOperation(NoeudOperation *tete) {
    NoeudOperation *courant = tete;
    int id;

    if (tete == NULL) {
        printf("\n\tAucune operation de maintenance enregistree.\n");
        return;
    }

    printf("\n\t--- Modification d'une operation ---\n");
    printf("\tEntrez l'ID de l'operation a modifier : ");
    scanf("%d", &id);

    while (courant != NULL && courant->val.id_operation != id) {
        courant = courant->suivant;
    }

    if (courant == NULL) {
        printf("\n\tAucune operation trouvee avec l'ID %d.\n", id);
        return;
    }

    printf("\tEntrez le nouvel ID de la demande : ");
    scanf("%d", &courant->val.id_demande);

    printf("\tEntrez le nouvel ID du technicien : ");
    scanf("%d", &courant->val.id_technicien);

    printf("\tEntrez la nouvelle date (JJ/MM/AAAA) : ");
    scanf("%19s", courant->val.date_operation);

    printf("\n\tL'operation est modifiee avec succes !\n");
}

void supprimerOperation(NoeudOperation **tete) {
    NoeudOperation *courant = *tete;
    NoeudOperation *precedent = NULL;
    int id;

    if (*tete == NULL) {
        printf("\n\tAucune operation de maintenance enregistree.\n");
        return;
    }

    printf("\n\t--- Suppression d'une operation ---\n");
    printf("\tEntrez l'ID de l'operation a supprimer : ");
    scanf("%d", &id);

    while (courant != NULL && courant->val.id_operation != id) {
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant == NULL) {
        printf("\n\tAucune operation trouvee avec l'ID %d.\n", id);
        return;
    }

    if (precedent == NULL) {
        *tete = courant->suivant;
    } else {
        precedent->suivant = courant->suivant;
    }

    free(courant);
    printf("\n\tL'operation est supprimee avec succes !\n");
}

void gestionOperations(NoeudOperation **tete) {
    int choix;

    system("color 0B");

    do {
        printf("\n\t+====================================================+\n");
        printf("\t|         GESTION DES OPERATIONS DE MAINTENANCE      |\n");
        printf("\t+====================================================+\n");
        printf("\t|  1. Ajouter une operation                          |\n");
        printf("\t|  2. Afficher les operations                        |\n");
        printf("\t|  3. Rechercher une operation par ID                |\n");
        printf("\t|  4. Modifier une operation                         |\n");
        printf("\t|  5. Supprimer une operation                        |\n");
        printf("\t|  6. Sauvegarder les operations                     |\n");
        printf("\t|  0. Retour au menu principal                       |\n");
        printf("\t+====================================================+\n");

        do {
            printf("\n\tVotre choix : ");
            scanf("%d", &choix);
            if (choix < 0 || choix > 6) {
                printf("\n\t[!] Choix non valide.\n");
            }
        } while (choix < 0 || choix > 6);

        switch (choix) {
            case 1:
                ajouterOperation(tete);
                break;
            case 2:
                afficherOperations(*tete);
                break;
            case 3:
                rechercherOperation(*tete);
                break;
            case 4:
                modifierOperation(*tete);
                break;
            case 5:
                supprimerOperation(tete);
                break;
            case 6:
                sauvegarderOperationsTexte(*tete, FICHIER_OPERATIONS);
                break;
            case 0:
                printf("\n\tRetour au menu principal...\n");
                break;
        }
    } while (choix != 0);
}

void menu(NoeudOperation **teteOperation) {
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
        printf("\t|  [1] Gestion des operations de maintenance                     |\n");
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
                *teteOperation = chargerOperationsTexte(*teteOperation, FICHIER_OPERATIONS);
                gestionOperations(teteOperation);
                break;
            case 2:
                printf("\n\tFermeture du programme. Au revoir !\n");
                break;
        }
    } while (a != 2);
}

int main() {
    NoeudOperation *teteOperation = NULL;

    menu(&teteOperation);

    while (teteOperation != NULL) {
        NoeudOperation *temp = teteOperation;
        teteOperation = teteOperation->suivant;
        free(temp);
    }

    return 0;
}
