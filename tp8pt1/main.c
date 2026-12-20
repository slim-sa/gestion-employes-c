#include <stdio.h>
#include <stdlib.h>

typedef struct employe {
    int id;
    char nom[30];
    float salaire_base;
    int nb_absence;
    float remu_jours;

    struct employe *suivant;
} employe;


employe* insert_tete(employe *l)
{
    employe *nouveau;

    nouveau = (employe*) malloc(sizeof(employe));

    if (nouveau == NULL)
        return l;

    printf("Donner l'identifiant : ");
    scanf("%d", &nouveau->id);

    printf("Donner le nom : ");
    scanf("%29s", nouveau->nom);

    printf("Donner salaire de base : ");
    scanf("%f", &nouveau->salaire_base);

    printf("Donner nb d'absence : ");
    scanf("%d", &nouveau->nb_absence);

    printf("Donner remuneration par jour : ");
    scanf("%f", &nouveau->remu_jours);

    nouveau->suivant = l;
    l = nouveau;

    return l;
}


employe* inserer_queu(employe *l)
{
    employe *nouveau;
    employe *courant;

    nouveau = (employe*) malloc(sizeof(employe));

    if (nouveau == NULL)
        return l;

    printf("Donner l'identifiant : ");
    scanf("%d", &nouveau->id);

    printf("Donner le nom : ");
    scanf("%29s", nouveau->nom);

    printf("Donner salaire de base : ");
    scanf("%f", &nouveau->salaire_base);

    printf("Donner nb d'absence : ");
    scanf("%d", &nouveau->nb_absence);

    printf("Donner remuneration par jour : ");
    scanf("%f", &nouveau->remu_jours);

    nouveau->suivant = NULL;

    if (l == NULL)
        return nouveau;

    courant = l;

    while (courant->suivant != NULL)
    {
        courant = courant->suivant;
    }

    courant->suivant = nouveau;

    return l;
}


void parcours(employe *l)
{
    while (l != NULL)
    {
        printf("ID : %d\n", l->id);
        printf("Nom : %s\n", l->nom);
        printf("Salaire de base : %.2f\n", l->salaire_base);
        printf("Nombre d'absences : %d\n", l->nb_absence);
        printf("Remuneration par jour : %.2f\n", l->remu_jours);

        printf("-------------------------\n");

        l = l->suivant;
    }
}
employe* supprimer_tete(employe *l)
{
    employe *temp;

    if (l == NULL)
    {
        printf("La liste est vide !\n");
        return l;
    }

    temp = l;

    l = l->suivant;

    free(temp);

    return l;
}
employe* SuppK(employe *l)
{
    int k, i = 1;
    employe *p, *pk;

    printf("Donner la position k : ");
    scanf("%d", &k);

    if (l == NULL)
        return NULL;

    if (k <= 0)
    {
        printf("Position invalide\n");
        return l;
    }

    if (k == 1)
        return supprimer_tete(l);

    p = l;

    while (i < k-1 && p->suivant != NULL)
    {
        p = p->suivant;
        i++;
    }

    if (p->suivant == NULL)
    {
        printf("Position invalide\n");
        return l;
    }

    pk = p->suivant;
    p->suivant = pk->suivant;
    free(pk);

    return l;
}

void rechercheid(employe *l, int id)
{
    printf("Entrer l'id que vous voulez chercher : ");
    scanf("%d", &id);

    while (l != NULL)
    {
        if (l->id == id)
        {
            printf("ID trouve\n");
            return;
        }

        l = l->suivant;
    }

    printf("ID n'existe pas\n");
}
float mass_salariale(employe *l){
    float res ;
    float mass ;
    int i  ;
    while(l != NULL)
    {
      mass = mass + l->salaire_base;
      i++ ;



    }

    if (i == 0)
    return 0;
res = mass / i ;
return res ;
}
void filtrerAbsences(employe *l, int seuil)
{
    printf("Entrez le seuil selon lequel vous souhaitez filtrer les employes : ");
    scanf("%d", &seuil);

    while (l != NULL) {
        if (l->nb_absence > seuil) {
            printf("\nNom : %s\n", l->nom);
            printf("Nombre d'absences : %d\n", l->nb_absence);
        }

        l = l->suivant;
    }
}
void statistiquesAbsences(employe *l)
{
    int nb_absences_total = 0;
    float moyenne = 0;
    int max;
    int i = 0;

    if (l == NULL)
    {
        printf("La liste est vide\n");
        return;
    }

    max = l->nb_absence;

    while (l != NULL)
    {
        nb_absences_total = nb_absences_total + l->nb_absence;

        if (l->nb_absence > max)
        {
            max = l->nb_absence;
        }

        i++;
        l = l->suivant;
    }

    moyenne = (float)nb_absences_total / i;

    printf("Nombre total des absences : %d\n", nb_absences_total);
    printf("Moyenne des absences : %.2f\n", moyenne);
    printf("Maximum des absences : %d\n", max);
}
void TrierAbsencesRec(employe *l)
{
    int temp;
    employe *p;
    employe *courant;

    if (l == NULL)
        return;

    courant = l;

    while (courant->suivant != NULL)
    {
        p = courant;

        while (p->suivant != NULL)
        {
            if (p->suivant->nb_absence < p->nb_absence)
            {
                temp = p->nb_absence;
                p->nb_absence = p->suivant->nb_absence;
                p->suivant->nb_absence = temp;
            }

            p = p->suivant;
        }

        courant = courant->suivant;
    }

    courant = l;

    printf("\n--- Employes tries par nombre d'absences ---\n");

    while (courant != NULL)
    {
        printf("Nom : %s\n", courant->nom);
        printf("Nombre d'absences : %d\n", courant->nb_absence);
        printf("----------------------\n");

        courant = courant->suivant;
    }
}
void ArchiverListe(employe *l, const char *nomFichier)
{
    FILE *f;
    float salaire_net;

    f = fopen(nomFichier, "w");

    if (f == NULL)
    {
        printf("Erreur lors de l'ouverture du fichier\n");
        return;
    }

    while (l != NULL)
    {
        salaire_net = l->salaire_base -
                      (l->nb_absence * l->remu_jours);

        fprintf(f, "%d %s %.2f %d %.2f\n",
                l->id,
                l->nom,
                l->salaire_base,
                l->nb_absence,
                salaire_net);

        l = l->suivant;
    }

    fclose(f);
}


int main()
{
    employe *premier = NULL;
    int choix;
    char nomFichier[50];

    do
    {
        printf("\n========== MENU LISTE EMPLOYES s==========\n");
        printf("1. Insertion en tete\n");
        printf("2. Insertion en queue\n");
        printf("3. Afficher la liste\n");
        printf("4. Suppression en tete\n");
        printf("5. Suppression du keme employe\n");
        printf("6. Recherche par ID\n");
        printf("7. Moyenne des salaires de base\n");
        printf("8. Filtrer par absences\n");
        printf("9. Statistiques sur les absences\n");
        printf("10. Trier la liste par absences\n");
        printf("11. Archiver la liste dans un fichier\n");
        printf("0. Quitter\n");

        printf("-----------------------------------------\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                premier = insert_tete(premier);
                break;

            case 2:
                premier = inserer_queu(premier);
                break;

            case 3:
                parcours(premier);
                break;

            case 4:
                premier = supprimer_tete(premier);
                break;

            case 5:
                premier = SuppK(premier);
                break;

            case 6:
                rechercheid(premier, 0);
                break;

            case 7:
                printf("Moyenne des salaires = %.2f\n",
                       mass_salariale(premier));
                break;

            case 8:
                filtrerAbsences(premier, 0);
                break;

            case 9:
                statistiquesAbsences(premier);
                break;

            case 10:
                TrierAbsencesRec(premier);
                break;

            case 11:
                printf("Donner le nom du fichier : ");
                scanf("%49s", nomFichier);
                ArchiverListe(premier, nomFichier);
                printf("Archivage termine.\n");
                break;

            case 0:
                printf("Fin du programme.\n");
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);

    return 0;
}
