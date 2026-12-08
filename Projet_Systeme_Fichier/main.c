#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 20
#define MAX_DIRS 10
#define MAX_NAME 50
#define MAX_CONTENT 500

/* -------- STRUCTURE FICHIER -------- */

typedef struct
{
    char nom[MAX_NAME];
    char contenu[MAX_CONTENT];
    int taille;
} Fichier;

/* -------- STRUCTURE REPERTOIRE -------- */

typedef struct Repertoire
{
    char nom[MAX_NAME];

    Fichier fichiers[MAX_FILES];
    int nbFichiers;

    struct Repertoire *sousRep[MAX_DIRS];
    int nbSousRep;

    struct Repertoire *parent;

} Repertoire;

/* -------- CREATION REPERTOIRE -------- */

Repertoire* creerRepertoire(char nom[], Repertoire *parent)
{
    Repertoire *rep = malloc(sizeof(Repertoire));

    strcpy(rep->nom, nom);

    rep->nbFichiers = 0;
    rep->nbSousRep = 0;
    rep->parent = parent;

    return rep;
}

/* -------- CREER FICHIER -------- */

void creerFichier(Repertoire *rep)
{
    if(rep->nbFichiers >= MAX_FILES)
    {
        printf("Limite de fichiers atteinte.\n");
        return;
    }

    Fichier *f = &rep->fichiers[rep->nbFichiers];

    printf("Nom du fichier : ");
    scanf("%s", f->nom);

    getchar();

    printf("Contenu : ");
    fgets(f->contenu, MAX_CONTENT, stdin);

    f->taille = strlen(f->contenu);

    rep->nbFichiers++;

    printf("Fichier cree avec succes.\n");
}

/* -------- LIRE FICHIER -------- */

void lireFichier(Repertoire *rep)
{
    char nom[MAX_NAME];

    printf("Nom du fichier : ");
    scanf("%s", nom);

    for(int i=0;i<rep->nbFichiers;i++)
    {
        if(strcmp(nom, rep->fichiers[i].nom) == 0)
        {
            printf("\n--- CONTENU ---\n");
            printf("%s\n", rep->fichiers[i].contenu);
            return;
        }
    }

    printf("Fichier introuvable.\n");
}

/* -------- MODIFIER FICHIER -------- */

void modifierFichier(Repertoire *rep)
{
    char nom[MAX_NAME];

    printf("Nom du fichier : ");
    scanf("%s", nom);

    for(int i=0;i<rep->nbFichiers;i++)
    {
        if(strcmp(nom, rep->fichiers[i].nom)==0)
        {
            getchar();

            printf("Nouveau contenu : ");
            fgets(rep->fichiers[i].contenu,
                   MAX_CONTENT,
                   stdin);

            rep->fichiers[i].taille =
                strlen(rep->fichiers[i].contenu);

            printf("Fichier modifie.\n");
            return;
        }
    }

    printf("Fichier introuvable.\n");
}

/* -------- SUPPRIMER FICHIER -------- */

void supprimerFichier(Repertoire *rep)
{
    char nom[MAX_NAME];

    printf("Nom du fichier : ");
    scanf("%s", nom);

    for(int i=0;i<rep->nbFichiers;i++)
    {
        if(strcmp(nom, rep->fichiers[i].nom)==0)
        {
            for(int j=i;j<rep->nbFichiers-1;j++)
            {
                rep->fichiers[j] =
                rep->fichiers[j+1];
            }

            rep->nbFichiers--;

            printf("Fichier supprime.\n");
            return;
        }
    }

    printf("Fichier non trouve.\n");
}

/* -------- CREER DOSSIER -------- */

void creerDossier(Repertoire *rep)
{
    if(rep->nbSousRep >= MAX_DIRS)
    {
        printf("Limite atteinte.\n");
        return;
    }

    char nom[MAX_NAME];

    printf("Nom du dossier : ");
    scanf("%s", nom);

    rep->sousRep[rep->nbSousRep] =
        creerRepertoire(nom, rep);

    rep->nbSousRep++;

    printf("Dossier cree.\n");
}

/* -------- LISTER CONTENU -------- */

void listerContenu(Repertoire *rep)
{
    printf("\n=== Dossier : %s ===\n",
           rep->nom);

    printf("\nSous-dossiers :\n");

    for(int i=0;i<rep->nbSousRep;i++)
    {
        printf("[DIR] %s\n",
               rep->sousRep[i]->nom);
    }

    printf("\nFichiers :\n");

    for(int i=0;i<rep->nbFichiers;i++)
    {
        printf("[FILE] %s (%d octets)\n",
               rep->fichiers[i].nom,
               rep->fichiers[i].taille);
    }
}

/* -------- CHANGER DOSSIER -------- */

Repertoire* changerDossier(Repertoire *rep)
{
    char nom[MAX_NAME];

    printf("Nom du dossier (.. pour retour) : ");
    scanf("%s", nom);

    if(strcmp(nom, "..")==0)
    {
        if(rep->parent != NULL)
            return rep->parent;

        return rep;
    }

    for(int i=0;i<rep->nbSousRep;i++)
    {
        if(strcmp(nom,
                  rep->sousRep[i]->nom)==0)
        {
            return rep->sousRep[i];
        }
    }

    printf("Dossier introuvable.\n");

    return rep;
}

/* -------- CALCUL ESPACE -------- */

int calculEspace(Repertoire *rep)
{
    int total = 0;

    for(int i=0;i<rep->nbFichiers;i++)
    {
        total += rep->fichiers[i].taille;
    }

    for(int i=0;i<rep->nbSousRep;i++)
    {
        total += calculEspace(
                    rep->sousRep[i]);
    }

    return total;
}

/* -------- LIBERATION MEMOIRE -------- */

void liberer(Repertoire *rep)
{
    for(int i=0;i<rep->nbSousRep;i++)
    {
        liberer(rep->sousRep[i]);
    }

    free(rep);
}

/* -------- MAIN -------- */

int main()
{
    int choix;

    Repertoire *racine =
        creerRepertoire("RACINE", NULL);

    Repertoire *courant = racine;

    do
    {
        printf("\n============================\n");
        printf("DOSSIER ACTUEL : %s\n",
               courant->nom);
        printf("============================\n");

        printf("1. Creer fichier\n");
        printf("2. Lire fichier\n");
        printf("3. Modifier fichier\n");
        printf("4. Supprimer fichier\n");
        printf("5. Creer dossier\n");
        printf("6. Lister contenu\n");
        printf("7. Changer dossier\n");
        printf("8. Espace memoire\n");
        printf("0. Quitter\n");

        printf("Choix : ");
        scanf("%d", &choix);

        switch(choix)
        {
            case 1:
                creerFichier(courant);
                break;

            case 2:
                lireFichier(courant);
                break;

            case 3:
                modifierFichier(courant);
                break;

            case 4:
                supprimerFichier(courant);
                break;

            case 5:
                creerDossier(courant);
                break;

            case 6:
                listerContenu(courant);
                break;

            case 7:
                courant =
                  changerDossier(courant);
                break;

            case 8:
                printf("Espace utilise : %d octets\n",
                       calculEspace(racine));
                break;

            case 0:
                printf("Fin du programme.\n");
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while(choix != 0);

    liberer(racine);

    return 0;
}