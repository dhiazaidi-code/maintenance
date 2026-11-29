#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int jour;
    int mois;
    int annee;
} Date;

typedef struct {
    int idEquipement;
    int duree;
    Date d;
} Maintenance;

typedef struct Noeud {
    Maintenance val;
    struct Noeud *suiv;
} Noeud;

void sauvegarder(Noeud *tete, const char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "w");
    if (f == NULL) {
        printf("\n\t[!] Erreur : impossible d'ouvrir '%s' en ecriture.\n", nom_fichier);
        return;
    }

    Noeud *p = tete;
    int compteur = 0;

    while (p != NULL) {
        fprintf(f, "%d;%d;%d;%d;%d\n",
                p->val.idEquipement,
                p->val.duree,
                p->val.d.jour,
                p->val.d.mois,
                p->val.d.annee);
        compteur++;
        p = p->suiv;
    }

    fclose(f);
    printf("\n\t[OK] %d maintenance(s) sauvegardee(s) dans '%s'.\n", compteur, nom_fichier);
}

void charger(Noeud **tete, const char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "r");
    if (f == NULL) {
        printf("\n\t[!] Fichier '%s' introuvable ou impossible a ouvrir.\n", nom_fichier);
        return;
    }

    *tete = NULL;

    Noeud *queue = NULL;
    Maintenance m;

    while (fscanf(f, "%d;%d;%d;%d;%d\n",
                  &m.idEquipement,
                  &m.duree,
                  &m.d.jour,
                  &m.d.mois,
                  &m.d.annee) == 5) {
        Noeud *n = (Noeud *)malloc(sizeof(Noeud));
        if (n == NULL) {
            printf("\n\t[!] Erreur d'allocation memoire lors du chargement.\n");
            break;
        }
        n->val = m;
        n->suiv = NULL;

        if (*tete == NULL) {
            *tete = n;
            queue = n;
        } else {
            queue->suiv = n;
            queue = n;
        }
    }

    fclose(f);
    printf("\n\t[OK] Maintenances chargees depuis '%s'.\n", nom_fichier);
}

int jours_depuis_origine(Date dt) {
    int jours_mois[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int total = dt.annee * 365 + dt.jour;
    for (int m = 1; m < dt.mois && m <= 12; m++) {
        total += jours_mois[m - 1];
    }
    return total;
}

void saisir_date_actuelle(Date *actuelle) {
    printf("\n\tDonner le jour actuel   : ");
    scanf("%d", &actuelle->jour);

    printf("\tDonner le mois actuel   : ");
    scanf("%d", &actuelle->mois);

    printf("\tDonner l'annee actuelle : ");
    scanf("%d", &actuelle->annee);
}

static void afficher_detail_maintenance(Maintenance m, Date actuelle) {
    int ecoulee = jours_depuis_origine(actuelle) - jours_depuis_origine(m.d);
    int restante = m.duree - ecoulee;

    printf("\n\t----------------------------------------------------\n");
    printf("\tID Equipement        : %d\n", m.idEquipement);
    printf("\tDerniere maintenance : %02d/%02d/%04d\n", m.d.jour, m.d.mois, m.d.annee);
    printf("\tDuree prevue         : %d jours\n", m.duree);
    printf("\tJours ecoules        : %d jours\n", ecoulee);

    if (restante >= 0) {
        printf("\tTemps restant        : %d jours\n", restante);
    } else {
        printf("\tEn retard de         : %d jours\n", -restante);
    }
}

void ajouter(Noeud **tete) {
    Noeud *n = (Noeud *)malloc(sizeof(Noeud));
    if (n == NULL) {
        printf("\n\t[!] Erreur d'allocation memoire.\n");
        return;
    }

    printf("\n\tDonner id equipement       : ");
    scanf("%d", &n->val.idEquipement);

    printf("\tDonner la duree en jours   : ");
    scanf("%d", &n->val.duree);

    printf("\tJour                       : ");
    scanf("%d", &n->val.d.jour);

    printf("\tMois                       : ");
    scanf("%d", &n->val.d.mois);

    printf("\tAnnee                      : ");
    scanf("%d", &n->val.d.annee);

    n->suiv = NULL;

    if (*tete == NULL) {
        *tete = n;
    } else {
        Noeud *p = *tete;
        while (p->suiv != NULL) {
            p = p->suiv;
        }
        p->suiv = n;
    }

    printf("\n\t[OK] Maintenance preventive ajoutee avec succes.\n");
}

void afficher(Noeud *tete) {
    Noeud *p = tete;
    Date actuelle;

    if (p == NULL) {
        printf("\n\tLa liste des maintenances est vide.\n");
        return;
    }

    saisir_date_actuelle(&actuelle);

    printf("\n\t+====================================================+\n");
    printf("\t|        TOUTES LES MAINTENANCES PREVENTIVES         |\n");
    printf("\t+====================================================+\n");

    while (p != NULL) {
        afficher_detail_maintenance(p->val, actuelle);
        p = p->suiv;
    }

    printf("\n\t+====================================================+\n");
}

Noeud *rechercher(Noeud *tete) {
    Noeud *p = tete;
    Date actuelle;
    int id;

    if (p == NULL) {
        printf("\n\tLa liste est vide.\n");
        return NULL;
    }

    printf("\n\tDonner l'ID de l'equipement a rechercher : ");
    scanf("%d", &id);

    while (p != NULL) {
        if (p->val.idEquipement == id) {
            saisir_date_actuelle(&actuelle);
            afficher_detail_maintenance(p->val, actuelle);
            return p;
        }
        p = p->suiv;
    }

    printf("\n\t[!] Maintenance introuvable pour l'ID %d.\n", id);
    return NULL;
}

void supprimer(Noeud **tete, int id) {
    Noeud *p = *tete;
    Noeud *prec = NULL;

    while (p != NULL) {
        if (p->val.idEquipement == id) {
            if (prec == NULL) {
                *tete = p->suiv;
            } else {
                prec->suiv = p->suiv;
            }
            free(p);
            printf("\n\t[OK] Maintenance de l'equipement %d supprimee.\n", id);
            return;
        }
        prec = p;
        p = p->suiv;
    }

    printf("\n\t[!] Maintenance introuvable pour l'ID %d.\n", id);
}

void menuGestionPreventive(Noeud **tete) {
    int choix;
    int id;
    const char *fichier_preventif = "maintenance_preventive.txt";

    system("color 0B");

    do {
        printf("\n\t+====================================================+\n");
        printf("\t|         GESTION PREVENTIVE DES EQUIPEMENTS         |\n");
        printf("\t+====================================================+\n");
        printf("\t|  1. Ajouter une maintenance preventive             |\n");
        printf("\t|  2. Afficher toutes les maintenances               |\n");
        printf("\t|  3. Rechercher une maintenance par ID              |\n");
        printf("\t|  4. Supprimer une maintenance par ID               |\n");
        printf("\t|  5. Sauvegarder les maintenances                   |\n");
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
                ajouter(tete);
                break;
            case 2:
                afficher(*tete);
                break;
            case 3:
                rechercher(*tete);
                break;
            case 4:
                printf("\n\tDonner l'ID de l'equipement a supprimer : ");
                scanf("%d", &id);
                supprimer(tete, id);
                break;
            case 5:
                sauvegarder(*tete, fichier_preventif);
                break;
            case 0:
                printf("\n\tRetour au menu principal...\n");
                break;
        }
    } while (choix != 0);
}

int main(void) {
    Noeud *noeud = NULL;
    const char *fichier_preventif = "maintenance_preventive.txt";

    // Chargement avant d'entrer dans le menu du module (a placer dans votre menu principal)
    charger(&noeud, fichier_preventif);
    menuGestionPreventive(&noeud);

    return 0;
}
