#include <stdio.h>
#include "labyrinthe.h"

static int ajouter_ligne(char grille[MAX_TAILLE][MAX_TAILLE],
						const char ligne[MAX_TAILLE], int longueur, int *largeur,
						int *hauteur, int *nb_entrees, int *nb_sorties,
						int *entree_l, int *entree_c)
{
	int col;

	if (longueur == 0 || longueur > MAX_TAILLE)
							return (-1);
	if (*hauteur >= MAX_TAILLE)
		return (-1);
	if (*hauteur == 0)
		*largeur = longueur;
	else if (*largeur != longueur)
			return (-1);
	col = 0;
	while (col < longueur)
	{
		if (ligne[col] != '#' && ligne[col] != '.'
			&& ligne[col] != 'E' && ligne[col] != 'S')
				return (-1);
	grille[*hauteur][col] = ligne[col];
	if (ligne[col] == 'E')
	{
		(*nb_entrees)++;
		*entree_l = *hauteur;
		*entree_c = col;
	}
	if (ligne[col] == 'S')
		(*nb_sorties)++;
	col++;
	}
	(*hauteur)++;
		return (0);
	}
	int parse_labyrinthe(const char *chemin,
		char grille[MAX_TAILLE][MAX_TAILLE],
		int *largeur, int *hauteur,
		int *entree_l, int *entree_c)
	{
		FILE *fichier;
		char ligne[MAX_TAILLE];
		int longueur;
		int caractere;
		int nb_entrees;
		int nb_sorties;
		int erreur;

	if (!chemin || !grille || !hauteur
		|| !entree_l || !entree_c)
	*largeur = 0;
	*hauteur = 0;
	*entree_l = -1;
	*entree_c = -1;
	nb_entrees = 0;
	nb_sorties = 0;
	longueur = 0;
	erreur = 0;
	fichier = fopen(chemin, "r");
	if (!fichier)
		return (-1);
	while ((caractere = fgetc(fichier)) != EOF)
	{
		if (caractere == '\r')
			 continue ;
		if (caractere == '\n')
		{
		if (ajouter_ligne(grille, ligne, longueur, largeur, hauteur,
						&nb_entrees, &nb_sorties, entree_l, entree_c) == -1)
		{
			erreur = 1;
			break ;
		}
		longueur = 0;
		}
		else
		{
		if (longueur >= MAX_TAILLE)
		{
			erreur = 1;
			break ;
		}
		ligne[longueur] = (char)caractere;
							longueur++;
		}
		}
		if (ferror(fichier))
			erreur = 1;
		if (!erreur && longueur > 0)
		{
		if (ajouter_ligne(grille, ligne, longueur, largeur, hauteur,
			&nb_entrees, &nb_sorties, entree_l, entree_c) == -1)
				erreur = 1;
		}
		if (fclose(fichier) != 0)
			erreur = 1;
		if (erreur || *hauteur == 0 || nb_entrees != 1 || nb_sorties != 1)
			return (-1);
		return (0);
		}
