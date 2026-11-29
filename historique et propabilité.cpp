#include <stdio.h>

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

void sauvegarder(FILE *fichier, NoeudOperation *tete) { //doit etre met en ajouter operation pour enregisteer tous mem les qui vont etre supprimés
    if (fichier == NULL) {
        printf("Erreur : fichier invalide.\n");
        return;
    }

    if (tete != NULL) {
        fprintf(fichier, "%d;%d;%d;%s\n",
                tete->val.id_operation,
                tete->val.id_demande,
                tete->val.id_technicien,
                tete->val.date_operation);
    }
}


void afficher_historique(const char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "r");

    if (fichier == NULL) {
        printf("\n[ERREUR] Impossible d'ouvrir le fichier '%s' (fichier introuvable ou inaccessible).\n", nom_fichier);
        return;
    }

    Operation op;
    int compteur = 0;

    printf("\n============================================================\n");
    printf("                  HISTORIQUE DES OPERATIONS                 \n");
    printf("============================================================\n");

    while (fscanf(fichier, "%d;%d;%d;%19s\n",
                  &op.id_operation,
                  &op.id_demande,
                  &op.id_technicien,
                  op.date_operation) == 4) {
        compteur++;
        printf("Operation #%d\n", compteur);
        printf("  - ID Operation  : %d\n", op.id_operation);
        printf("  - ID Demande    : %d\n", op.id_demande);
        printf("  - ID Technicien : %d\n", op.id_technicien);
        printf("  - Date          : %s\n", op.date_operation);
        printf("------------------------------------------------------------\n");
    }

    if (compteur == 0) {
        printf("Aucune operation enregistree dans l'historique.\n");
        printf("============================================================\n");
    } else {
        printf("Total des operations affichees : %d\n", compteur);
        printf("============================================================\n");
    }

    fclose(fichier);
}



void rechercher_operation(const char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("\n[ERREUR] Impossible d'ouvrir le fichier '%s'.\n", nom_fichier);
        return;
    }

    int id_recherche;
    printf("\nEntrez l'ID de l'operation a rechercher : ");
    if (scanf("%d", &id_recherche) != 1) {
        printf("\n[ERREUR] Saisie invalide. Veuillez entrer un nombre entier.\n");
        while (getchar() != '\n'); // Nettoie le tampon d'entree
        fclose(fichier);
        return;
    }

    Operation op;
    int trouve = 0;

    while (fscanf(fichier, "%d;%d;%d;%19s\n",
                  &op.id_operation,
                  &op.id_demande,
                  &op.id_technicien,
                  op.date_operation) == 4) {
        if (op.id_operation == id_recherche) {
            trouve = 1;
            printf("\n============================================================\n");
            printf("                     OPERATION TROUVEE                      \n");
            printf("============================================================\n");
            printf("  - ID Operation  : %d\n", op.id_operation);
            printf("  - ID Demande    : %d\n", op.id_demande);
            printf("  - ID Technicien : %d\n", op.id_technicien);
            printf("  - Date          : %s\n", op.date_operation);
            printf("============================================================\n");
            break;
        }
    }

    if (!trouve) {
        printf("\n[RESULTAT] Aucune operation avec l'ID %d n'existe dans '%s'.\n", id_recherche, nom_fichier);
    }

    fclose(fichier);
}







static int compter_lignes(const char *nom_fichier, int *fichier_ok) {
    FILE *f = fopen(nom_fichier, "r");
    if (f == NULL) {
        *fichier_ok = 0;
        return 0;
    }

    *fichier_ok = 1;
    char ligne[256];
    int i = 0;

    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        i++;
    }

    fclose(f);
    return i;
}

void afficher_statistiques(const char *fichier_equipement,
                           const char *fichier_demande,
                           const char *fichier_operations,
                           const char *fichier_technicien) {
    int ok_eq = 0, ok_dem = 0, ok_op = 0, ok_tech = 0;

    int nb_equipements = compter_lignes(fichier_equipement, &ok_eq);
    int nb_demandes    = compter_lignes(fichier_demande, &ok_dem);
    int nb_operations  = compter_lignes(fichier_operations, &ok_op);
    int nb_techniciens = compter_lignes(fichier_technicien, &ok_tech);

    printf("\n============================================================\n");
    printf("                  TABLEAU DES STATISTIQUES                  \n");
    printf("============================================================\n");

    printf("  - Equipements  : %d %s\n",
           nb_equipements, ok_eq ? "" : "(fichier introuvable)");
    printf("  - Demandes     : %d %s\n",
           nb_demandes, ok_dem ? "" : "(fichier introuvable)");
    printf("  - Operations   : %d %s\n",
           nb_operations, ok_op ? "" : "(fichier introuvable)");
    printf("  - Techniciens  : %d %s\n",
           nb_techniciens, ok_tech ? "" : "(fichier introuvable)");

    printf("------------------------------------------------------------\n");
    printf("  INDICATEURS CALCULES\n");
    printf("------------------------------------------------------------\n");

    if (nb_demandes > 0) {
        printf("  - Moyenne operations / demande   : %.2f\n",
               (double)nb_operations / nb_demandes);
    } else {
        printf("  - Moyenne operations / demande   : N/A (0 demande)\n");
    }

    if (nb_techniciens > 0) {
        printf("  - Moyenne operations / technicien: %.2f\n",
               (double)nb_operations / nb_techniciens);
        printf("  - Moyenne demandes / technicien  : %.2f\n",
               (double)nb_demandes / nb_techniciens);
    } else {
        printf("  - Moyenne operations / technicien: N/A (0 technicien)\n");
        printf("  - Moyenne demandes / technicien  : N/A (0 technicien)\n");
    }

    if (nb_equipements > 0) {
        printf("  - Ratio demandes / equipement    : %.2f\n",
               (double)nb_demandes / nb_equipements);
    } else {
        printf("  - Ratio demandes / equipement    : N/A (0 equipement)\n");
    }

    printf("============================================================\n");
}



void menuHistoriqueStatistiques(const char *fichier_historique,
                                  const char *fichier_equipement,
                                  const char *fichier_demande,
                                  const char *fichier_technicien) {
    int choix;

    system("color 0B");

    do {
        printf("\n\t+====================================================+\n");
        printf("\t|           HISTORIQUE ET STATISTIQUES               |\n");
        printf("\t+====================================================+\n");
        printf("\t|  1. Afficher l'historique des operations           |\n");
        printf("\t|  2. Rechercher une operation par ID                |\n");
        printf("\t|  3. Afficher les statistiques globales             |\n");
        printf("\t|  0. Retour au menu principal                       |\n");
        printf("\t+====================================================+\n");

        do {
            printf("\n\tVotre choix : ");
            scanf("%d", &choix);
            if (choix < 0 || choix > 3) {
                printf("\n\t[!] Choix non valide.\n");
            }
        } while (choix < 0 || choix > 3);

        switch (choix) {
            case 1:
                afficher_historique("historique.txt");
                break;
            case 2:
                rechercher_operation("historique.txt");
                break;
            case 3:
                afficher_statistiques("equipement.txt",
                                      "demande.txt",
                                      "historique.txt",
                                      "technicien.txt");
                break;
            case 0:
                printf("\n\tRetour au menu principal...\n");
                break;
        }
    } while (choix != 0);
}
