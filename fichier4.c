#include <stdio.h>

int main(void)
{
    int a, b;
    int somme;
    float moyenne;

    printf("Entrez le premier nombre : ");
    scanf("%d", &a);

    printf("Entrez le deuxieme nombre : ");
    scanf("%d", &b);

    somme = a + b;
    moyenne = somme / 2.0;

    printf("Somme = %d\n", somme);
    printf("Moyenne = %.2f\n", moyenne);

    if (somme > 0)
        printf("La somme est positive.\n");
    else if (somme < 0)
        printf("La somme est negative.\n");
    else
        printf("La somme est nulle.\n");

    return 0;
}