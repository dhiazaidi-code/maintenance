# maintenance
application de gestion des interventions de maintenance en C
## Fonctionnement de l'application

L'application développée en langage C  permet de gérer les différentes activités liées à la maintenance d'un parc d'équipements. sept modules permettant à l'utilisateur de choisir l'opération qu'il souhaite effectuer.

- **Gestion des équipements :** permet d'ajouter, afficher, rechercher, modifier et supprimer les équipements du parc.
- **Gestion des demandes de maintenance :** permet de créer et gérer les demandes de maintenance associées aux équipements.
- **Gestion de la file des interventions selon les priorités :** permet d'organiser les demandes selon leur niveau d'urgence afin de traiter les plus prioritaires en premier.
- **Gestion des opérations de maintenance :** permet d'enregistrer et de suivre les opérations de maintenance, notamment les dates, les techniciens affectés.
- **Gestion de l'historique et des statistiques :** permet de consulter les interventions précédentes et d'obtenir des informations statistiques sur les activités de maintenance.
- **Gestion des techniciens :** permet de gérer les informations des techniciens, leurs spécialités et leur disponibilité.
- **Gestion préventive :** permet de planifier et de suivre les opérations de maintenance préventive afin de réduire les risques de panne et d'assurer le bon fonctionnement des équipements.

Chaque module dispose de ses propres fonctionnalités et permet à l'utilisateur d'effectuer différentes opérations à travers des menus interactifs. L'utilisateur peut revenir au menu principal pour accéder à un autre module ou quitter l'application.

## Structure du projet

Le projet est organisé en plusieurs fichiers C, chacun correspondant à un module spécifique de l'application.

- **file de priorité.cpp :** Gestion de la file des interventions selon les priorités.
- **gestion des demandes (pret).cpp :** Gestion des demandes de maintenance.
- **gestion des equipements (pret).cpp :** Gestion des équipements.
- **gestion des techniciens (pret).cpp :** Gestion des techniciens.
- **gestion preventives des equipement 2.cpp :** Gestion préventive des équipements.
- **gestions des operatios (pret).cpp :** Gestion des opérations de maintenance.
- **historique et propabilité.cpp :** Gestion de l'historique et des statistiques.
- **programme principale.cpp :** Fichier principal contenant le menu général et touts les modules.
## Exécution du programme

Pour exécuter l'application :

1. Ouvrir le fichier **ProjetFinal.cpp** avec Dev-C++ (ou Vscode).
2. Compiler et exécuter le programme avec **Execute → Compile & Run**(ou compiler avec gcc et l'exécuter en cas de Vscode).
