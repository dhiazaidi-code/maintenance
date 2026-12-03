#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct equipement {
    int id;
    char nom[10];
    char etat[15];
} equipement;

typedef struct noeud {
    equipement eq;
    struct noeud *suiv;
} noeud;
#define FICHIER_EQUIPEMENT "equipement.txt"
#define FICHIER_DEMANDES   "demande.txt"
#define FICHIER_HISTORIQUE "historique.txt"
#define FICHIER_TECHNICIEN "technicien.txt"
#define  FICHIER_PREVENTIVE "maintenance_preventive.txt"



typedef struct {
    int id;
    int id_equipement;
    char date_demande[11]; 
    char type[15];         
    char statut[20];       
    char priorite[20];  //(Haute, Moyenne, Basse)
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

#define FICHIER_TECHNICIENS "techniciens.txt"

typedef struct {
    int id;
    char nom[30];
    char prenom[30];
    char specialite[50];
    char telephone[15];
    int disponibilite; // 1 : Disponible, 0 : Indisponible
} Technicien;

typedef struct NoeudTechnicien {
    Technicien val;
    struct NoeudTechnicien *suivant;
} NoeudTechnicien;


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



void sauvegarder_equipements_texte(noeud *tete, const char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "w");
    if (f == NULL) {
        printf("\n\tErreur lors de l'ouverture du fichier %s !\n", nom_fichier);
        return;
    }

    noeud *courant = tete;
    int nb = 0;

    while (courant != NULL) {
        fprintf(f, "%d;%s;%s\n",
                courant->eq.id,
                courant->eq.nom,
                courant->eq.etat);
        nb++;
        courant = courant->suiv;
    }

    fclose(f);
    printf("\n\t%d equipement(s) sauvegarde(s) dans \"%s\" avec succes !\n", nb, nom_fichier);
}

noeud* charger_equipements_texte(noeud *tete, const char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "r");
    if (f == NULL) {
        printf("\n\tAucun fichier \"%s\" trouve.\n", nom_fichier);
        return tete;
    }

    while (tete != NULL) {
        noeud *temp = tete;
        tete = tete->suiv;
        free(temp);
    }

    equipement eq;
    int nb = 0;

    while (fscanf(f, "%d;%9[^;];%14[^\n]\n",
                  &eq.id,
                  eq.nom,
                  eq.etat) == 3) {
        noeud *nouveau = (noeud *)malloc(sizeof(noeud));
        if (nouveau == NULL) {
            printf("\n\tErreur d'allocation memoire pendant le chargement !\n");
            break;
        }

        nouveau->eq = eq;
        nouveau->suiv = NULL;

        if (tete == NULL) {
            tete = nouveau;
        } else {
            noeud *courant = tete;
            while (courant->suiv != NULL) {
                courant = courant->suiv;
            }
            courant->suiv = nouveau;
        }
        nb++;
    }

    fclose(f);
    printf("\n\t%d equipement(s) charge(s) depuis \"%s\" avec succes !\n", nb, nom_fichier);
    return tete;
}

void remplir(noeud **tete) {
    int n;
    printf("\n\t--- REMPLIR LA LISTE DES EQUIPEMENTS ---\n");
    printf("\tDonnez le nombre d'equipements : ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("\n\t[!] Nombre d'equipements invalide.\n");
        return;
    }

    noeud *p, *q;
    for (int i = 0; i < n; i++) {
        p = (noeud *)malloc(sizeof(noeud));
        if (p == NULL) {
            printf("\n\tErreur d'allocation memoire.\n");
            return;
        }

        printf("\n\t--- EQUIPEMENT #%d ---\n", i + 1);
        printf("\tID de l'equipement : ");
        scanf("%d", &p->eq.id);

        printf("\tNom de l'equipement : ");
        scanf("%9s", p->eq.nom);

        printf("\tEtat de l'equipement(en-marche/en-mantenaince/en-panne) : ");
        scanf("%14s", p->eq.etat);

        p->suiv = NULL;

        if (*tete == NULL) {
            *tete = p;
        } else {
            q = *tete;
            while (q->suiv != NULL) {
                q = q->suiv;
            }
            q->suiv = p;
        }
    }

    printf("\n\t=============================================\n");
    printf("\t  Equipements ajoutes avec succes !\n");
    printf("\t=============================================\n");
}

void ajouter_equipement(noeud **tete) {
    noeud *p, *q;
    p = (noeud *)malloc(sizeof(noeud));
    if (p == NULL) {
        printf("\n\tErreur d'allocation memoire.\n");
        return;
    }

    printf("\n\t--- AJOUTER UN EQUIPEMENT ---\n");
    printf("\tID de l'equipement : ");
    scanf("%d", &p->eq.id);

    printf("\tNom de l'equipement : ");
    scanf("%9s", p->eq.nom);

    printf("\tEtat de l'equipement (en-marche/en-mantenaince/en-panne) : ");
    scanf("%14s", p->eq.etat);

    p->suiv = NULL;

    if (*tete == NULL) {
        *tete = p;
    } else {
        q = *tete;
        while (q->suiv != NULL) {
            q = q->suiv;
        }
        q->suiv = p;
    }

    printf("\n\t=============================================\n");
    printf("\t  Equipement ajoute avec succes !\n");
    printf("\t=============================================\n");
}

void supprimer_equipement(noeud **tete) {
    if (tete == NULL || *tete == NULL) {
        printf("\n\tLa liste des equipements est vide. Rien a supprimer.\n");
        return;
    }

    int id;
    printf("\n\t--- SUPPRIMER UN EQUIPEMENT ---\n");
    printf("\tEntrez l'ID de l'equipement a supprimer : ");
    scanf("%d", &id);

    noeud *p = *tete;
    noeud *q = NULL;

    while (p != NULL && p->eq.id != id) {
        q = p;
        p = p->suiv;
    }

    if (p == NULL) {
        printf("\n\tAucun equipement trouve avec l'ID %d.\n", id);
        return;
    }

    if (q == NULL) {
        *tete = p->suiv;
    } else {
        q->suiv = p->suiv;
    }

    free(p);

    printf("\n\t+---------------------------------------------+\n");
    printf("\t|   Equipement supprime avec succes !         |\n");
    printf("\t+---------------------------------------------+\n");
}

void afficher_equipements(noeud *tete) {
    if (tete == NULL) {
        printf("\n\tLa liste des equipements est vide.\n");
        return;
    }

    noeud *p = tete;
    int compteur = 0;

    printf("\n\t=== Liste des equipements ===\n");

    while (p != NULL) {
        compteur++;
        printf("\n\t+-----------------------------------------------------+\n");
        printf("\t|  Equipement #%d                                      |\n", p->eq.id);
        printf("\t+-----------------------------------------------------+\n");
        printf("\t  ID   : %d\n", p->eq.id);
        printf("\t  Nom  : %s\n", p->eq.nom);
        printf("\t  Etat : %s\n", p->eq.etat);
        printf("\t+-----------------------------------------------------+\n");
        p = p->suiv;
    }

    printf("\n\tTotal : %d equipement(s) affiche(s).\n", compteur);
}

void changer_etat_equipement(noeud *tete) {
    if (tete == NULL) {
        printf("\n\tLa liste des equipements est vide.\n");
        return;
    }

    int id;
    printf("\n\t--- CHANGER L'ETAT D'UN EQUIPEMENT ---\n");
    printf("\tEntrez l'ID de l'equipement : ");
    scanf("%d", &id);

    noeud *p = tete;
    while (p != NULL && p->eq.id != id) {
        p = p->suiv;
    }

    if (p == NULL) {
        printf("\n\tAucun equipement trouve avec l'ID %d.\n", id);
        return;
    }

    printf("\tEtat actuel : %s\n", p->eq.etat);
    printf("\tEntrez le nouvel etat(en-marche/en-mantenaince/en-panne) : ");
    scanf("%14s", p->eq.etat);

    printf("\n\t+-------------------------------------------------------+\n");
    printf("\t|   Etat de l'equipement mis a jour avec succes         |\n");
    printf("\t+-------------------------------------------------------+\n");
}

void gestionequipement(noeud **tete) {
    int a;
    int valide;
    system("color 0B");

    do {
        printf("\n\n");
        printf("\t------------------------------------------------------------------\n");
        printf("\t|               SYSTEME DE GESTION DES EQUIPEMENTS               |\n");
        printf("\t------------------------------------------------------------------\n");
        printf("\t|                                                                |\n");
        printf("\t|  [1] Remplir la liste des equipements                          |\n");
        printf("\t|  [2] Ajouter un equipement                                     |\n");
        printf("\t|  [3] Supprimer un equipement                                   |\n");
        printf("\t|  [4] Afficher les equipements                                  |\n");
        printf("\t|  [5] Changer l'etat d'un equipement                            |\n");
        printf("\t|  [6] Sauvegarder les equipements                               |\n");
        printf("\t|  [0] Retour au menu principal                                  |\n");
        printf("\t|                                                                |\n");
        printf("\t------------------------------------------------------------------\n");

        do {
            printf("\n\t>>> Choisissez le numero correspondant a l'action souhaitee (0-6) : ");
            valide = scanf("%d", &a);
            if (valide != 1 || a < 0 || a > 6) {
                printf("\n\t[!] Choix non valide.\n");
            }
        } while (valide != 1 || a < 0 || a > 6);

        switch (a) {
            case 1:
                remplir(tete);
                break;
            case 2:
                ajouter_equipement(tete);
                break;
            case 3:
                supprimer_equipement(tete);
                break;
            case 4:
                afficher_equipements(*tete);
                break;
            case 5:
                changer_etat_equipement(*tete);
                break;
            case 6:
                sauvegarder_equipements_texte(*tete, FICHIER_EQUIPEMENT);
                break;
            case 0:
                printf("\n\tRetour au menu principal...\n");////////ajout fonction menu
                break;
        }
    } while (a != 0);
}

void sauvegarderDemandesTexte(NoeudDemande *tete, const char *nomFichier) {

    FILE *f = fopen(nomFichier, "w");
    if (f == NULL) {
        printf("\n\tErreur lors de l'ouverture du fichier %s !\n", nomFichier);
        return;
    }

    NoeudDemande *courant = tete;
    int nb = 0;

    while (courant != NULL) {
        fprintf(f, "%d;%d;%s;%s;%s;%s\n",
                courant->val.id,
                courant->val.id_equipement,
                courant->val.date_demande,
                courant->val.type,
                courant->val.statut,
                courant->val.priorite);
        nb++;
        courant = courant->suivant;
    }

    fclose(f);
    printf("\n\t%d demande(s) sauvegardee(s) dans \"%s\" avec succes !\n", nb, nomFichier);
}

NoeudDemande* chargerDemandesTexte(NoeudDemande *tete, const char *nomFichier) {
    FILE *f = fopen(nomFichier, "r");
    if (f == NULL) {
        printf("\n\tAucun fichier \"%s\" trouve .\n", nomFichier);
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

NoeudDemande* ajouterDemande(NoeudDemande *tete) {
    NoeudDemande *nouveau = (NoeudDemande*) malloc(sizeof(NoeudDemande));

    Demande d; 

    printf("\n\t--- AJOUTER UNE DEMANDE DE MAINTENANCE ---\n");

    printf("\tID de la demande : ");
    scanf("%d", &d.id);

    printf("\tID de l'equipement concerne : ");
    scanf("%d", &d.id_equipement);

    printf("\tDate de la demande (JJ/MM/AAAA) : ");
    scanf("%10s", d.date_demande);

    printf("\tType (Preventive / corrective) : ");
    scanf("%14s", d.type);

    strcpy(d.statut, "En attente");

    printf("\tPriorite (Haute, Moyenne, Basse) : ");
    scanf("%19s", d.priorite);
    printf("\n\t=============================================\n");
    printf("\t  Demande de maintenance ajoutee avec succes !\n");
    printf("\t=============================================\n");

    nouveau->val = d;
    nouveau->suivant = tete;
    return nouveau;
}

NoeudDemande* supprimerDemande(NoeudDemande *tete) {
    if (tete == NULL) {
        printf("\n\tLa liste des demandes est vide. Rien a supprimer.\n");
        return NULL;
    }

    int id_cible;
    printf("\n\t--- SUPPRIMER UNE DEMANDE DE MAINTENANCE ---\n");
    printf("\tEntrez l'ID de la demande a supprimer : ");
    scanf("%d", &id_cible);

    NoeudDemande *courant = tete;
    NoeudDemande *precedent = NULL;

    while (courant != NULL && courant->val.id != id_cible) {
        precedent = courant;
        courant = courant->suivant;
    }
    if (courant == NULL) {
        printf("\n\tAucune demande trouvee avec l'ID %d.\n", id_cible);
        return tete;
    }
    if (precedent == NULL) {
        tete = courant->suivant;
    } else {
        precedent->suivant = courant->suivant;
    }

    free(courant);

    printf("\n\t+---------------------------------------------+\n");
    printf("\t|   Demande  supprimee avec succes !          |\n");
    printf("\t+---------------------------------------------+\n");

    return tete;
}

void changer_Statut_Demande(NoeudDemande *tete) {
    if (tete == NULL) {
        printf("\n\tLa liste des demandes est vide.\n");
        return;
    }

    int id_cible;
    printf("\n\t--- CHANGER LE STATUT D'UNE DEMANDE ---\n");
    printf("\tEntrez l'ID de la demande : ");
    scanf("%d", &id_cible);

    NoeudDemande *courant = tete;
    while (courant != NULL && courant->val.id != id_cible) {
        courant = courant->suivant;
    }

    if (courant == NULL) {
        printf("\n\tAucune demande trouvee avec l'ID %d.\n", id_cible);
        return;
    }

    printf("\tStatut actuel : %s\n", courant->val.statut);

    int choix;
    printf("\tChoisissez le nouveau statut :\n");
    printf("\t  1. En attente\n");
    printf("\t  2. Acceptee\n");
    printf("\t  3. Refusee\n");
    printf("\tVotre choix : ");
    scanf("%d", &choix);

    switch (choix) {
        case 1:
            strcpy(courant->val.statut, "En attente");
            break;
        case 2:
            strcpy(courant->val.statut, "Acceptee");
            break;
        case 3:
            strcpy(courant->val.statut, "Refusee");
            break;
        default:
            printf("\n\tChoix invalide. Le statut n'a pas ete modifie.\n");
            return;
    }

    printf("\n\t+-------------------------------------------------------+\n");
    printf("\t|   Statut de la demande  mis a jour avec succes     |\n");
    printf("\t+-------------------------------------------------------+\n");
}

void rechercherDemande(NoeudDemande *tete) {
    if (tete == NULL) {
        printf("\n\tLa demande n'existe pas (la liste des demandes est vide).\n");
        return;
    }

    int id_cible;
    printf("\n\t--- RECHERCHER UNE DEMANDE DE MAINTENANCE ---\n");
    printf("\tEntrez l'ID de la demande a rechercher : ");
    scanf("%d", &id_cible);

    NoeudDemande *courant = tete;
    while (courant != NULL && courant->val.id != id_cible) {
        courant = courant->suivant;
    }

    if (courant == NULL) {
        printf("\n\t+-----------------------------------------------------+\n");
        printf("\t|          La demande  n'existe pas.                  |\n");
        printf("\t+-----------------------------------------------------+\n");
        return;
    }

    printf("\n\t+-----------------------------------------------------+\n");
    printf("\t|           La demande  existe !                      |\n");
    printf("\t+-----------------------------------------------------+\n");
    printf("\t  ID demande     : %d\n", courant->val.id);
    printf("\t  ID equipement  : %d\n", courant->val.id_equipement);
    printf("\t  Date demande   : %s\n", courant->val.date_demande);
    printf("\t  Type           : %s\n", courant->val.type);
    printf("\t  Statut         : %s\n", courant->val.statut);
    printf("\t  Priorite       : %s\n", courant->val.priorite);
    printf("\t+-----------------------------------------------------+\n");
}

void afficher_Demandes_Par_Statut(NoeudDemande *tete) {
    if (tete == NULL) {
        printf("\n\tLa liste des demandes est vide.\n");
        return;
    }

    char statut_cible[20];
    int choix;

    printf("\n\t--- AFFICHER LES DEMANDES PAR STATUT ---\n");
    printf("\tChoisissez le statut a afficher :\n");
    printf("\t  1. En attente\n");
    printf("\t  2. Acceptee\n");
    printf("\t  3. Refusee\n");
    printf("\t  4. Toutes les demandes\n");
    printf("\tVotre choix : ");
    scanf("%d", &choix);

    switch (choix) {
        case 1:
            strcpy(statut_cible, "En attente");
            break;
        case 2:
            strcpy(statut_cible, "Acceptee");
            break;
        case 3:
            strcpy(statut_cible, "Refusee");
            break;
        case 4:
            strcpy(statut_cible, "Toutes");
            break;
        default:
            printf("\n\tChoix invalide.\n");
            return;
    }

    NoeudDemande *courant = tete;
    int compteur = 0;

    if (choix == 4) {
        printf("\n\t=== Toutes les demandes ===\n");
    } else {
        printf("\n\t=== Demandes avec le statut : %s ===\n", statut_cible);
    }

    while (courant != NULL) {
        if (choix == 4 || strcmp(courant->val.statut, statut_cible) == 0) {
            compteur++;
            printf("\n\t+-----------------------------------------------------+\n");
            printf("\t|  Demande #%d                                        |\n", courant->val.id);
            printf("\t+-----------------------------------------------------+\n");
            printf("\t  ID equipement  : %d\n", courant->val.id_equipement);
            printf("\t  Date demande   : %s\n", courant->val.date_demande);
            printf("\t  Type           : %s\n", courant->val.type);
            printf("\t  Statut         : %s\n", courant->val.statut);
            printf("\t  Priorite       : %s\n", courant->val.priorite);
            printf("\t+-----------------------------------------------------+\n");
        }
        courant = courant->suivant;
    }

    if (compteur == 0) {
        if (choix == 4) {
            printf("\n\tAucune demande trouvee.\n");
        } else {
            printf("\n\tAucune demande trouvee avec le statut \"%s\".\n", statut_cible);
        }
    } else {
        printf("\n\tTotal : %d demande(s) affichee(s).\n", compteur);
    }
}

void gestionDemandes(NoeudDemande **tete) {
    int choix;

    system("color 0B");

    do {
        printf("\n\t+====================================================+\n");
        printf("\t|        GESTION DES DEMANDES DE MAINTENANCE         |\n");
        printf("\t+====================================================+\n");
        printf("\t|  1. Ajouter une demande                            |\n");
        printf("\t|  2. Supprimer une demande                          |\n");
        printf("\t|  3. Changer le statut d'une demande                |\n");
        printf("\t|  4. Rechercher une demande par ID                  |\n");
        printf("\t|  5. Afficher les demandes                          |\n");
        printf("\t|  6. Sauvegarder les demandes                       |\n");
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
                *tete = ajouterDemande(*tete);
                break;
            case 2:
                *tete = supprimerDemande(*tete);
                break;
            case 3:
                changer_Statut_Demande(*tete);
                break;
            case 4:
                rechercherDemande(*tete);
                break;
            case 5:
                afficher_Demandes_Par_Statut(*tete);
                break;
            case 6:
                sauvegarderDemandesTexte(*tete, FICHIER_DEMANDES);
                break;
            case 0:
                printf("\n\tRetour au menu principal...\n");
                break;
        }
    } while (choix != 0);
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


void gestionInterventionsPriorite(NoeudDemande *teteDemandes, FilePriorite *file) {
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
                teteDemandes = chargerDemandesTexte(teteDemandes, FICHIER_DEMANDES);initialiserFilePriorite(file);remplirFilePriorite(teteDemandes, file);afficherSelonPriorite(*file);
                break;
            case 0:
                printf("\n\tRetour au menu principal...\n");
                break;
        }
    } while (choix != 0);
}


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
    FILE *fichier = fopen("historique.txt", "a");
    sauvegarder(fichier,*tete);
    fclose(fichier);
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


void sauvegarderTechniciensTexte(NoeudTechnicien *tete, const char *nomFichier) {
    FILE *f = fopen(nomFichier, "w");
    if (f == NULL) {
        printf("\n\tErreur lors de l'ouverture du fichier %s !\n", nomFichier);
        return;
    }

    NoeudTechnicien *courant = tete;
    int nb = 0;

    while (courant != NULL) {
        fprintf(f, "%d;%s;%s;%s;%s;%d\n",
                courant->val.id,
                courant->val.nom,
                courant->val.prenom,
                courant->val.specialite,
                courant->val.telephone,
                courant->val.disponibilite);
        nb++;
        courant = courant->suivant;
    }

    fclose(f);
    printf("\n\t%d technicien(s) sauvegarde(s) dans \"%s\" avec succes !\n", nb, nomFichier);
}

NoeudTechnicien* chargerTechniciensTexte(NoeudTechnicien *tete, const char *nomFichier) {
    FILE *f = fopen(nomFichier, "r");
    if (f == NULL) {
        printf("\n\tAucun fichier \"%s\" trouve.\n", nomFichier);
        return tete;
    }

    while (tete != NULL) {
        NoeudTechnicien *temp = tete;
        tete = tete->suivant;
        free(temp);
    }

    Technicien tech;
    int nb = 0;

    while (fscanf(f, "%d;%29[^;];%29[^;];%49[^;];%14[^;];%d\n",
                  &tech.id,
                  tech.nom,
                  tech.prenom,
                  tech.specialite,
                  tech.telephone,
                  &tech.disponibilite) == 6) {
        NoeudTechnicien *nouveau = (NoeudTechnicien*)malloc(sizeof(NoeudTechnicien));
        if (nouveau == NULL) {
            printf("\n\tErreur d'allocation memoire pendant le chargement !\n");
            break;
        }

        nouveau->val = tech;
        nouveau->suivant = NULL;

        if (tete == NULL) {
            tete = nouveau;
        } else {
            NoeudTechnicien *courant = tete;
            while (courant->suivant != NULL) {
                courant = courant->suivant;
            }
            courant->suivant = nouveau;
        }
        nb++;
    }

    fclose(f);
    printf("\n\t%d technicien(s) charge(s) depuis \"%s\" avec succes !\n", nb, nomFichier);
    return tete;
}

void ajouterTechnicien(NoeudTechnicien **tete) {
    NoeudTechnicien *nouveau, *courant;

    nouveau = (NoeudTechnicien*)malloc(sizeof(NoeudTechnicien));
    if (nouveau == NULL) {
        printf("\n[Erreur] Allocation memoire impossible !\n");
        return;
    }

    printf("\n--- Ajout d'un technicien ---\n");
    printf("Entrez l'ID du technicien : ");
    scanf("%d", &nouveau->val.id);

    printf("Entrez le nom : ");
    scanf("%29s", nouveau->val.nom);

    printf("Entrez le prenom : ");
    scanf("%29s", nouveau->val.prenom);

    printf("Entrez la specialite : ");
    scanf("%49s", nouveau->val.specialite);

    printf("Entrez le telephone : ");
    scanf("%14s", nouveau->val.telephone);

    nouveau->val.disponibilite = 1;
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

    printf("\n[Succes] Le technicien est ajoute avec succes !\n");
}

void afficherTechniciens(NoeudTechnicien *tete) {
    NoeudTechnicien *courant = tete;

    if (tete == NULL) {
        printf("\n[Info] Aucun technicien enregistre pour le moment.\n");
        return;
    }

    printf("\n=== Liste des techniciens ===\n");
    while (courant != NULL) {
        printf("\nID           : %d", courant->val.id);
        printf("\nNom          : %s", courant->val.nom);
        printf("\nPrenom       : %s", courant->val.prenom);
        printf("\nSpecialite   : %s", courant->val.specialite);
        printf("\nTelephone    : %s", courant->val.telephone);
        printf("\nDisponibilite: %s\n",
               courant->val.disponibilite == 1 ? "Disponible" : "Indisponible");
        printf("----------------------------------\n");
        courant = courant->suivant;
    }
}

void rechercherTechnicien(NoeudTechnicien *tete) {
    NoeudTechnicien *courant = tete;
    int id;

    if (tete == NULL) {
        printf("\n[Info] Aucun technicien enregistre.\n");
        return;
    }

    printf("\n--- Recherche d'un technicien ---\n");
    printf("Entrez l'ID du technicien a rechercher : ");
    scanf("%d", &id);

    while (courant != NULL) {
        if (courant->val.id == id) {
            printf("\n[Succes] Technicien trouve :\n");
            printf("ID           : %d\n", courant->val.id);
            printf("Nom          : %s\n", courant->val.nom);
            printf("Prenom       : %s\n", courant->val.prenom);
            printf("Specialite   : %s\n", courant->val.specialite);
            printf("Telephone    : %s\n", courant->val.telephone);
            printf("Disponibilite: %s\n",
                   courant->val.disponibilite == 1 ? "Disponible" : "Indisponible");
            return;
        }
        courant = courant->suivant;
    }

    printf("\n[Attention] Aucun technicien trouve avec l'ID %d.\n", id);
}

void modifierTechnicien(NoeudTechnicien *tete) {
    NoeudTechnicien *courant = tete;
    int id;

    if (tete == NULL) {
        printf("\n[Info] Aucun technicien enregistre.\n");
        return;
    }

    printf("\n--- Modification d'un technicien ---\n");
    printf("Entrez l'ID du technicien a modifier : ");
    scanf("%d", &id);

    while (courant != NULL && courant->val.id != id) {
        courant = courant->suivant;
    }

    if (courant == NULL) {
        printf("\n[Attention] Aucun technicien trouve avec l'ID %d.\n", id);
        return;
    }

    printf("Entrez le nouveau nom : ");
    scanf("%29s", courant->val.nom);

    printf("Entrez le nouveau prenom : ");
    scanf("%29s", courant->val.prenom);

    printf("Entrez la nouvelle specialite : ");
    scanf("%49s", courant->val.specialite);

    printf("Entrez le nouveau telephone : ");
    scanf("%14s", courant->val.telephone);

    printf("\n[Succes] Le technicien est modifie avec succes !\n");
}

void supprimerTechnicien(NoeudTechnicien **tete) {
    NoeudTechnicien *courant = *tete;
    NoeudTechnicien *precedent = NULL;
    int id;

    if (*tete == NULL) {
        printf("\n[Info] Aucun technicien enregistre.\n");
        return;
    }

    printf("\n--- Suppression d'un technicien ---\n");
    printf("Entrez l'ID du technicien a supprimer : ");
    scanf("%d", &id);

    while (courant != NULL && courant->val.id != id) {
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant == NULL) {
        printf("\n[Attention] Aucun technicien trouve avec l'ID %d.\n", id);
        return;
    }

    if (precedent == NULL) {
        *tete = courant->suivant;
    } else {
        precedent->suivant = courant->suivant;
    }

    free(courant);
    printf("\n[Succes] Le technicien est supprime avec succes !\n");
}

void afficherTechniciensDisponibles(NoeudTechnicien *tete) {
    NoeudTechnicien *courant = tete;
    int trouve = 0;

    printf("\n=== Techniciens disponibles ===\n");
    while (courant != NULL) {
        if (courant->val.disponibilite == 1) {
            printf("\nID         : %d", courant->val.id);
            printf("\nNom        : %s %s", courant->val.nom, courant->val.prenom);
            printf("\nSpecialite : %s\n", courant->val.specialite);
            printf("----------------------------------\n");
            trouve = 1;
        }
        courant = courant->suivant;
    }

    if (trouve == 0) {
        printf("[Info] Aucun technicien disponible pour le moment.\n");
    }
}

void changerDisponibilite(NoeudTechnicien *tete) {
    NoeudTechnicien *courant = tete;
    int id;

    if (tete == NULL) {
        printf("\n[Info] Aucun technicien enregistre.\n");
        return;
    }

    printf("\n--- Changement de disponibilite ---\n");
    printf("Entrez l'ID du technicien : ");
    scanf("%d", &id);

    while (courant != NULL && courant->val.id != id) {
        courant = courant->suivant;
    }

    if (courant == NULL) {
        printf("\n[Attention] Aucun technicien trouve avec l'ID %d.\n", id);
        return;
    }

    courant->val.disponibilite = !courant->val.disponibilite;
    printf("\n[Succes] Disponibilite mise a jour : %s !\n",
           courant->val.disponibilite == 1 ? "Disponible" : "Indisponible");
}

void menuTechniciens(NoeudTechnicien **tete) {
    int choix;

    system("color 0B");

    do {
        printf("\n\t+====================================================+\n");
        printf("\t|             GESTION DES TECHNICIENS                |\n");
        printf("\t+====================================================+\n");
        printf("\t|  1. Ajouter un technicien                          |\n");
        printf("\t|  2. Afficher tous les techniciens                  |\n");
        printf("\t|  3. Rechercher un technicien par ID                |\n");
        printf("\t|  4. Modifier un technicien                         |\n");
        printf("\t|  5. Supprimer un technicien                        |\n");
        printf("\t|  6. Afficher les techniciens disponibles           |\n");
        printf("\t|  7. Changer la disponibilite d'un technicien       |\n");
        printf("\t|  8. Sauvegarder les techniciens                    |\n");
        printf("\t|  0. Retour au menu principal                       |\n");
        printf("\t+====================================================+\n");

        do {
            printf("\n\tVotre choix : ");
            scanf("%d", &choix);
            if (choix < 0 || choix > 8) {
                printf("\n\t[!] Choix non valide.\n");
            }
        } while (choix < 0 || choix > 8);

        switch (choix) {
            case 1:
                ajouterTechnicien(tete);
                break;
            case 2:
                afficherTechniciens(*tete);
                break;
            case 3:
                rechercherTechnicien(*tete);
                break;
            case 4:
                modifierTechnicien(*tete);
                break;
            case 5:
                supprimerTechnicien(tete);
                break;
            case 6:
                afficherTechniciensDisponibles(*tete);
                break;
            case 7:
                changerDisponibilite(*tete);
                break;
            case 8:
                sauvegarderTechniciensTexte(*tete, FICHIER_TECHNICIENS);
                break;
            case 0:
                printf("\n\tRetour au menu principal...\n");
                break;
        }
    } while (choix != 0);
}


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
        printf("\n[ERREUR] Saisie invalide. \n");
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


void menu() {
    int a;
    int valide;
    NoeudDemande *tete = NULL;
	noeud *teteEquipements = NULL;
    NoeudOperation *teteOperations = NULL;
    NoeudTechnicien *teteTechniciens = NULL;
    Noeud *tetePreventive = NULL;
    FilePriorite filePriorite ; 

    system("color 0B"); 

    do {
        system("cls"); 
        printf("\n\n");
        printf("\t------------------------------------------------------------------\n");
        printf("\t|               SYSTEME DE GESTION DE LA MAINTENANCE             |\n");
        printf("\t------------------------------------------------------------------\n");
        printf("\t|                                                                |\n");
        printf("\t|  [1] Gestion des equipements                                   |\n");
        printf("\t|  [2] Gestion des demandes de maintenance                       |\n");
        printf("\t|  [3] Gestion de la file des interventions selon les priorites  |\n");
        printf("\t|  [4] Gestion des operations de maintenance                     |\n");
        printf("\t|  [5] Gestion de l'historique et des statistiques               |\n");
        printf("\t|  [6] Gestion des techniciens                                   |\n");
        printf("\t|  [7] Gestion preventive                                        |\n");
        printf("\t|  [8] Quitter                                                   |\n");
        printf("\t|                                                                |\n");
        printf("\t------------------------------------------------------------------\n");

        do {
            printf("\n\t>>> Choisissez le numero correspondant a la gestion souhaitee (1-8) : ");
            valide = scanf("%d", &a);
            if (valide != 1 || a < 1 || a > 8) {
                printf("\n\t[!] Choix non valide.\n");
            }
        } while (valide != 1 || a < 1 || a > 8);

        switch (a) {
            case 1:
                teteEquipements = charger_equipements_texte(teteEquipements, FICHIER_EQUIPEMENT);
                gestionequipement(&teteEquipements);
                break;

            case 2:
                tete = chargerDemandesTexte(tete, FICHIER_DEMANDES);
                gestionDemandes(&tete);
                break;

            case 3:
                tete = chargerDemandesTexte(tete, FICHIER_DEMANDES);
                gestionInterventionsPriorite(tete, &filePriorite);
                break;

            case 4:
                teteOperations = chargerOperationsTexte(teteOperations, FICHIER_OPERATIONS);
                gestionOperations(&teteOperations);
                break;

            case 5:
                menuHistoriqueStatistiques(
                    FICHIER_HISTORIQUE,
                    FICHIER_EQUIPEMENT,
                    FICHIER_DEMANDES,
                    FICHIER_TECHNICIEN
                );
                break;

            case 6:
                teteTechniciens = chargerTechniciensTexte(teteTechniciens, FICHIER_TECHNICIEN);
                menuTechniciens(&teteTechniciens);
                break;

            case 7:
                charger(&tetePreventive, FICHIER_PREVENTIVE);
                menuGestionPreventive(&tetePreventive);
                break;

            case 8:
                printf("\n\tFermeture du programme. Au revoir !\n");
                break;
        }
    } while (a != 8);
}

int main()
{menu();

return 0;
}







