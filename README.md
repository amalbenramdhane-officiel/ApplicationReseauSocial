                                    RESEAU SOCIAL TN
                                    
Une application console développée en langage C qui simule le fonctionnement d'un réseau social simplifié.

Elle permet de gérer les utilisateurs, leurs relations (amitiés et abonnements), ainsi que la publication de messages et la consultation du fil d'actualité.

--- **Fonctionnalités** --------------------------------------------------------------------
    
    * Gestion des utilisateurs : ajouter, rechercher, supprimer et afficher les utilisateurs (recherche par ID).

    * Gestion des relations : 
    ajouter et gérer des amis (relation réciproque) et des abonnements (relation à sens unique).

    * Gestion des publications : 
    publier des messages, afficher et supprimer la dernière publication.

    * Fil d'actualité : 
    consulter les publications récentes des amis et des abonnements.

    * Persistance des données : 
    sauvegarde automatique à la fermeture et chargement automatique au démarrage.

    * Suggestions d'amis : 
    proposer de nouveaux amis en fonction des amis en commun.

    * Amis communs : 
    identifier les amis partagés entre deux utilisateurs.

    * Statistiques et profils : 
    consulter les statistiques globales du réseau et les profils détaillés des utilisateurs.

--- **Structure du projet** ----------------------------------------------------------------

    ApplicationReseauSocial/
    │
    ├── main.c              -> Menus et interaction avec l'utilisateur
    ├── utilisateurs.h      -> Structures de données et prototypes des fonctions
    ├── utilisateurs.c      -> Gestion des utilisateurs, relations et publications
    ├── file.h              -> Définition de la structure de la file
    ├── file.c              -> Opérations sur la file du fil d'actualité
    ├── README.md           -> Documentation du projet
    │
    ├── utilisateurs.bin    -> Fichier généré : stockage des utilisateurs (binaire)
    ├── relations.txt       -> Fichier généré : stockage des amis et abonnements
    └── publications.txt    -> Fichier généré : stockage des publications

--- **Compilation et exécution** -----------------------------------------------------------
    
    Prérequis:
        *Un compilateur C (GCC)
        *Un terminal
    Compilation:
        gcc main.c utilisateurs.c file.c -o main.exe
    Exécution:
        .\main.exe (sur windows PowerShell)
        ./main.exe (sur linux)

--- **Structures de données** -------------------------------------------------------------

   L'application repose sur plusieurs structures de données fondamentales :

        * Arbre binaire de recherche (ABR) : stockage et gestion des utilisateurs

            -> Chaque noeud de l'arbre contient les informations complètes d'un utilisateur. 
            -> L'ID constitue la clé de recherche.
            -> Les utilisateurs ayant un ID inférieur à celui du noeud courant sont placés dans le sous-arbre gauche.
            -> Les utilisateurs ayant un ID supérieur sont placés dans le sous-arbre droit.
            -> La recherche, l'insertion et la suppression s'effectuent par comparaison des ID.

        * Listes chaînées : gestion des amis et des abonnements

            -> Les relations entre utilisateurs sont représentées par des listes chaînées.
            -> Amis : relation réciproque. Lorsqu'un utilisateur A ajoute B comme ami, B devient automatiquement ami avec A.
            -> Abonnements : relation à sens unique. Lorsqu'un utilisateur A s'abonne à B, B ne devient pas automatiquement abonné à A.
            -> Les doublons et les relations avec soi-même sont interdits.

        * Pile: stockage des publications de chaque utilisateur
        
            -> Les publications de chaque utilisateur sont stockées dans une pile (LIFO : Last In, First Out).
            -> Publier : ajouter une nouvelle publication au sommet de la pile (empiler).
            -> Supprimer : retirer la dernière publication publiée (dépiler).
            -> Chaque publication possède un horodatage logique permettant de déterminer son ordre chronologique.

        * File: gestion du fil d'actualité
        
            -> Le fil d'actualité d'un utilisateur est construit en fusionnant les publications de ses amis et de ses abonnements.
            -> Un utilisateur présent à la fois dans la liste des amis et dans celle des abonnements n'est pris en compte qu'une seule fois.
            -> Algorithme de construction du fil d'actualité :
                    - Récupérer le sommet de la pile de publications de chaque utilisateur source (amis et abonnements).
                    - Comparer les horodatages des publications disponibles.
                    - Sélectionner la publication la plus récente et l'ajouter à la file.
                    - Passer à la publication suivante de la même pile.
                    - Répéter l'opération jusqu'à obtenir 10 publications ou jusqu'à épuisement des publications.
            -> La file fonctionne selon le principe FIFO (First In, First Out) : les publications sont affichées dans l'ordre dans lequel elles ont été ajoutées à la file.

---**Persistance des données** ------------------------------------------------------------

    * La gestion des fichiers permet de conserver les données du réseau social après plusieurs exécutions du programme.
    * Chargement automatique : au démarrage, le programme récupère les données enregistrées dans les fichiers.
    * Sauvegarde automatique : à la sortie du programme, les données sont enregistrées dans les fichiers.
    * Fichiers utilisés:
        - utilisateurs.bin -> Fichier de format binaire et contient la structure de l'ABR
        - relations.txt  -> Fichier de format texte et contient les relations Amis et abonnements
        - publications.txt  -> Fichier de format texte et contient les publications des utilisateurs

    * Contenu de chaque fichier:
        - Fichier utilisateurs.bin:
            L'arbre est sauvegardé en parcours préfixé.
            Chaque noeud est précédé d'un marqueur :
                1 : un noeud est présent.
                0 : le sous-arbre est vide.
            Les données du noeud (ID et nom) sont ensuite enregistrées.
            -> Cette méthode permet de reconstruire l'arbre avec sa structure initiale.
        
        - Fichier relations.txt:
            Ce fichier contient les amis et les abonnements de chaque utilisateur.

            Exemple :
            USER 100 AMIS 2 200 300 ABONNEMENTS 1 200

            Chaque ligne représente un utilisateur, suivi du nombre de ses amis, de leurs ID, puis du nombre de ses abonnements et de leurs ID.

        - Fichier publications.txt

            Les publications sont enregistrées de la plus ancienne à la plus récente afin de reconstruire correctement les piles lors du chargement.

            Exemple :
            PUB 100 1 Bonjour tout le monde

            Chaque ligne contient l'ID de l'auteur, l'horodatage logique et le contenu de la publication.

--- **Gestion des erreurs et limites** ----------------------------------------------------

    * Si le fichier utilisateurs.bin est corrompu, le programme affiche un avertissement et démarre avec un réseau vide.

    * Les données sont sauvegardées uniquement lors d'une sortie du programme (option 0 du menu principal).

    * Une fermeture brutale du programme peut entraîner la perte des modifications effectuées pendant la session.

--- **Analyses du réseau** ----------------------------------------------------------------

    Cette partie englobe les fonctionnalités d'analyse et d'exploitation des relations entre utilisateurs.

    * Suggestions d'amis: Propose des amis potentiels à partir des amis de l'utilisateur
        -> Identifie les amis des amis qui ne figurent pas déjà dans sa liste d'amis.
        -> Classe les suggestions selon le nombre d'amis en commun, du plus grand au plus petit.
        -> Permet d'ajouter directement un utilisateur proposé en saisissant son ID.
    * Amis en communs: Permet d'identifier les amis partagés entre deux utilisateurs
        -> Affiche la liste des amis communs aux deux utilisateurs.
        ->Si les deux utilisateurs ne sont pas amis, le programme propose de créer une relation d'amitié.

    * Statistiques et profils:
        -> Cette fonctionnalité fournit une vue d'ensemble du réseau social ainsi que des informations détaillées sur chaque utilisateur par son ID.
        -> Statistiques globales :
            * Nombre total d'utilisateurs
            * Nombre total d'amitiés
            * Nombre total d'abonnements
            * Nombre total de publications
            * Classements des utilisateurs :
                Plus populaires : utilisateurs ayant le plus d'amis.
                Plus suivis : utilisateurs ayant le plus d'abonnés.
                Plus actifs : utilisateurs ayant publié le plus de messages.
            En cas d'égalité, tous les utilisateurs concernés sont affichés.
        -> Profil détaillé :
            En saisissant l'ID d'un utilisateur, il est possible de consulter :
                Le nombre de publications
                La dernière publication
                La liste des amis
                La liste des abonnements
                La liste des abonnés

Ce projet a permis de mettre en pratique les principales structures de données dynamiques en langage C, notamment les arbres binaires de recherche, les listes chaînées, les piles et les files.

À travers le développement de Réseau Social TN, nous avons réalisé une application permettant de gérer les utilisateurs, leurs relations et leurs publications, tout en intégrant des fonctionnalités d'analyse du réseau et de sauvegarde des données.

Ce travail nous a également permis de renforcer nos compétences en programmation C, en gestion de la mémoire dynamique et en manipulation des fichiers.

--- Auteurs

Projet réalisé par :
    Amal Ben Ramdhane
    Nour Saghroun

Dans le cadre du projet de Programmation en langage C.