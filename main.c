#include <stdio.h>
#include "labyrinthe.h"

static void afficher_grille(char grille[MAX_TAILLE][MAX_TAILLE],
	int largeur, int hauteur)
{
	int ligne;
	int col;

	ligne = 0;
	while (ligne < hauteur)
	{
		col = 0;
		while (col < largeur)
		{
			printf("%c", grille[ligne][col]);
			col++;
		}
		printf("\n");
		ligne++;
	}
}

static int compter_cases_chemin(char grille[MAX_TAILLE][MAX_TAILLE],
	int largeur, int hauteur)
{
	int ligne;
	int col;
	int compteur;

	ligne = 0;
	compteur = 0;
	while (ligne < hauteur)
	{
		col = 0;
		while (col < largeur)
		{
			if (grille[ligne][col] == '*' || grille[ligne][col] == 'E'
				|| grille[ligne][col] == 'S')
					compteur++;
			col++;
		}
		ligne++;
	}
	return (compteur);
}

int main(int argc, char **argv)
{
	char grille[MAX_TAILLE][MAX_TAILLE];
	int largeur;
	int hauteur;
	int entree_l;
	int entree_c;

	if (argc != 2)
	{
		fprintf(stderr, "Usage : %s chemin/vers/labyrinthe.txt\n", argv[0]);
		return (1);
	}
	if (parse_labyrinthe(argv[1], grille, &largeur, &hauteur,
			&entree_l, &entree_c) == -1)
	{
		fprintf(stderr, "Erreur : fichier illisible ou labyrinthe invalide. "
			"Verifiez le format, la taille, l'entree et la sortie.\n");
		return (1);
	}
	if (resoudre(grille, largeur, hauteur, entree_l, entree_c) == 1)
	{
		afficher_grille(grille, largeur, hauteur);
		printf("Chemin trouve (%d cases).\n",
				compter_cases_chemin(grille, largeur, hauteur));
	}
	else
	{
		afficher_grille(grille, largeur, hauteur);
		printf("Aucun chemin trouve.\n");
	}
	return (0);
}
