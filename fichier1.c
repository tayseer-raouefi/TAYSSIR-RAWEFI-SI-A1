#include <stdio.h>

#define N 5
/*fichier1 aprés la modification */

typedef struct Produit {
    int reference;
    float prix;
    int quantite;
}Produit;



void afficherProduit(Produit p)
{
    printf("Reference : %d | Prix : %.2f | Quantite : %d\n",
           p.reference, p.prix, p.quantite);
}


int rechercherProduit( Produit tab[], int n, int ref)
{
    int i;
    for (i = 0; i < n; i++)
        if (tab[i].reference == ref)
            return i;
    return -1;
}


void produitsEntrePrix(Produit tab[], int n, float pmin, float pmax)
{
    int i, trouve = 0;
    for (i = 0; i < n; i++) {
        if (tab[i].prix >= pmin && tab[i].prix <= pmax) {
            printf("Reference : %d\n", tab[i].reference);
            trouve = 1;
        }
    }
    if (!trouve)
        printf("Aucun produit dans cet intervalle de prix.\n");
}


int produitLePlusCher(struct Produit tab[], int n)
{
    int i, imax = 0;
    for (i = 1; i < n; i++)
        if (tab[i].prix > tab[imax].prix)
            imax = i;
    return imax;
}


float valeurStock(Produit tab[], int n)
{
    int i;
    float total = 0;
    for (i = 0; i < n; i++)
        total += tab[i].prix * tab[i].quantite;
    return total;
}


int main(void)
{
    struct Produit tab[N];
    int i, choix, ref, pos, trouve;
    float pmin, pmax, tmp;

    for (i = 0; i < N; i++) {
        printf("\n--- Produit %d ---\n", i + 1);

        do {
            printf("Reference : ");
            scanf("%d", &tab[i].reference);
            if (rechercherProduit(tab, i, tab[i].reference) != -1)
                printf("Reference deja utilisee !\n");
        } while (rechercherProduit(tab, i, tab[i].reference) != -1);

        do {
            printf("Prix (> 0) : ");
            scanf("%f", &tab[i].prix);
        } while (tab[i].prix <= 0);

        do {
            printf("Quantite (>= 0) : ");
            scanf("%d", &tab[i].quantite);
        } while (tab[i].quantite < 0);
    }

    do {
        printf("\n=========== MENU ===========\n");
        printf("1. Afficher tous les produits\n");
        printf("2. Afficher les produits en rupture de stock\n");
        printf("3. Rechercher un produit par reference\n");
        printf("4. Produits entre deux prix\n");
        printf("5. Afficher le produit le plus cher\n");
        printf("6. Majorer de 10%% les produits (quantite > 100)\n");
        printf("7. Afficher la valeur totale du stock\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
        case 1:
            for (i = 0; i < N; i++)
                afficherProduit(tab[i]);
            break;

        case 2:
            trouve = 0;
            for (i = 0; i < N; i++) {
                if (tab[i].quantite == 0) {
                    afficherProduit(tab[i]);
                    trouve = 1;
                }
            }
            if (!trouve)
                printf("Aucun produit en rupture de stock.\n");
            break;

        case 3:
            printf("Reference recherchee : ");
            scanf("%d", &ref);
            pos = rechercherProduit(tab, N, ref);
            if (pos == -1)
                printf("Produit introuvable.\n");
            else
                printf("Prix du produit %d : %.2f\n", ref, tab[pos].prix);
            break;

        case 4:
            printf("Prix minimum : ");
            scanf("%f", &pmin);
            printf("Prix maximum : ");
            scanf("%f", &pmax);
            if (pmin > pmax) {          
                tmp = pmin;
                pmin = pmax;
                pmax = tmp;
            }
            produitsEntrePrix(tab, N, pmin, pmax);
            break;

        case 5:
            printf("Produit le plus cher :\n");
            afficherProduit(tab[produitLePlusCher(tab, N)]);
            break;

        case 6:
            trouve = 0;
            for (i = 0; i < N; i++) {
                if (tab[i].quantite > 100) {
                    tab[i].prix *= 1.10;
                    afficherProduit(tab[i]);
                    trouve = 1;
                }
            }
            if (!trouve)
                printf("Aucun produit avec une quantite > 100.\n");
            break;

        case 7:
            printf("Valeur totale du stock : %.2f\n", valeurStock(tab, N));
            break;

        case 0:
            printf("Au revoir !\n");
            break;

        default:
            printf("Choix invalide.\n");
        }
    } while (choix != 0);

    return 0;
}