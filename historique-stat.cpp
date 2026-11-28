#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    ajouter_historique(nouveau->val);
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
        printf("\t|  0. Retour au menu principal                       |\n");
        printf("\t+====================================================+\n");

        do {
            printf("\n\tVotre choix : ");
            scanf("%d", &choix);
            if (choix < 0 || choix > 5) {
                printf("\n\t[!] Choix non valide.\n");
            }
        } while (choix < 0 || choix > 5);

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
            case 0:
                printf("\n\tRetour au menu principal...\n");
                break;
        }
    } while (choix != 0);
}

int main() {

    NoeudOperation *teteOperation = NULL;

    gestionOperations(&teteOperation);

    return 0;
}

void ajouter_historique(Operation op)
{
    FILE *f;

    f = fopen("historique.txt", "a");

    if (f == NULL)
    {
        printf("\nErreur d'ouverture du fichier !\n");
        return;
    }

    fprintf(f, "%d;%d;%d;%d;%s\n",
            op.id_operation,
            op.id_demande,
            op.id_equipement,
            op.id_technicien,
            op.date_operation);

    fclose(f);

    printf("\nOperation enregistree dans l'historique !\n");
}
void afficher_historique()
{
    FILE *f;
    Operation op;

    f = fopen("historique.txt", "r");

    if (f == NULL)
    {
        printf("\nAucun historique disponible.\n");
        return;
    }

    printf("\n===== HISTORIQUE DES OPERATIONS =====\n");

    while (fscanf(f, "%d;%d;%d;%d;%19s",
                  &op.id_operation,
                  &op.id_demande,
                  &op.id_equipement,
                  &op.id_technicien,
                  op.date_operation) == 5)
    {
        printf("\nID Operation  : %d", op.id_operation);
        printf("\nID Demande    : %d", op.id_demande);
        printf("\nID Equipement : %d", op.id_equipement);
        printf("\nID Technicien : %d", op.id_technicien);
        printf("\nDate          : %s", op.date_operation);
        printf("\n----------------------------------\n");
    }

    fclose(f);
}
void rechercher_historique()
{
    FILE *f;
    Operation op;
    int id;
    int trouve = 0;

    f = fopen("historique.txt", "r");

    if (f == NULL)
    {
        printf("\nAucun historique disponible.\n");
        return;
    }

    printf("\nID de l'operation a rechercher : ");
    scanf("%d", &id);

    while (fscanf(f, "%d;%d;%d;%d;%19s",
                  &op.id_operation,
                  &op.id_demande,
                  &op.id_equipement,
                  &op.id_technicien,
                  op.date_operation) == 5)
    {
        if (op.id_operation == id)
        {
            printf("\nOperation trouvee !\n");
            printf("ID Demande    : %d\n", op.id_demande);
            printf("ID Equipement : %d\n", op.id_equipement);
            printf("ID Technicien : %d\n", op.id_technicien);
            printf("Date          : %s\n", op.date_operation);

            trouve = 1;
            break;
        }
    }

    if (trouve == 0)
        printf("\nOperation introuvable.\n");

    fclose(f);
}
void menuHistorique()
{
    int choix;

    do
    {
        printf("\n===== HISTORIQUE ET STATISTIQUES =====\n");
        printf("1. Ajouter une operation a l'historique\n");
        printf("2. Afficher l'historique\n");
        printf("3. Rechercher dans l'historique\n");
        printf("4. Afficher par equipement\n");
        printf("5. Afficher par periode\n");
        printf("6. Afficher les statistiques\n");
        printf("0. Retour au menu principal\n");

        printf("\nVotre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                /* ajouter_historique() */
                break;

            case 2:
                afficher_historique();
                break;

            case 3:
                rechercher_historique();
                break;

            case 4:
                /* afficher_historique_par_equipement() */
                break;

            case 5:
                /* afficher_historique_par_periode() */
                break;

            case 6:
                /* afficher_statistiques() */
                break;
        }

    } while (choix != 0);
}

void statistiqueTotal()
{
    FILE *f;
    Operation op;
    int total = 0;

    f = fopen("historique.txt", "r");

    if (f == NULL)
    {
        printf("\nAucun historique disponible.\n");
        return;
    }

    while (fscanf(f, "%d;%d;%d;%d;%19s",
                  &op.id_operation,
                  &op.id_demande,
                  &op.id_equipement,
                  &op.id_technicien,
                  op.date_operation) == 5)
    {
        total++;
    }

    fclose(f);

    printf("\nNombre total d'operations : %d\n", total);
}

void statistiqueEquipement()
{
    FILE *f;
    Operation op;
    int id;
    int compteur = 0;

    f = fopen("historique.txt", "r");

    if (f == NULL)
    {
        printf("\nAucun historique disponible.\n");
        return;
    }

    printf("\nEntrez l'ID de l'equipement : ");
    scanf("%d", &id);

    while (fscanf(f, "%d;%d;%d;%d;%19s",
                  &op.id_operation,
                  &op.id_demande,
                  &op.id_equipement,
                  &op.id_technicien,
                  op.date_operation) == 5)
    {
        if (op.id_equipement == id)
        {
            compteur++;
        }
    }

    fclose(f);

    printf("\nNombre d'interventions pour l'equipement %d : %d\n",
           id, compteur);
}

void statistiqueTechnicien()
{
    FILE *f;
    Operation op;
    int id;
    int compteur = 0;

    f = fopen("historique.txt", "r");

    if (f == NULL)
    {
        printf("\nAucun historique disponible.\n");
        return;
    }

    printf("\nEntrez l'ID du technicien : ");
    scanf("%d", &id);

    while (fscanf(f, "%d;%d;%d;%d;%19s",
                  &op.id_operation,
                  &op.id_demande,
                  &op.id_equipement,
                  &op.id_technicien,
                  op.date_operation) == 5)
    {
        if (op.id_technicien == id)
        {
            compteur++;
        }
    }

    fclose(f);

    printf("\nNombre d'interventions du technicien %d : %d\n",
           id, compteur);
}
void menuStatistiques()
{
    int choix;

    do
    {
        printf("\n");
        printf("\t+=======================================+\n");
        printf("\t|          STATISTIQUES                 |\n");
        printf("\t+=======================================+\n");
        printf("\t| 1. Nombre total d'operations          |\n");
        printf("\t| 2. Interventions par equipement       |\n");
        printf("\t| 3. Interventions par technicien       |\n");
        printf("\t| 0. Retour                             |\n");
        printf("\t+=======================================+\n");

        printf("\n\tVotre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                statistiqueTotal();
                break;

            case 2:
                statistiqueEquipement();
                break;

            case 3:
                statistiqueTechnicien();
                break;
            case 0:
                printf("\nRetour au menu historique...\n");
                break;

            default:
                printf("\nChoix invalide !\n");
        }

    } while (choix != 0);
}
