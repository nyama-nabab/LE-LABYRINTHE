#include "labyrinthe.h"

int resoudre(char grille[MAX_TAILLE][MAX_TAILLE],
			int largeur, int hauteur, int ligne, int col)
{
	static const int deplacement_l[4] = {-1, 1, 0, 0};
	static const int deplacement_c[4] = {0, 0, -1, 1};
	char case_depart;
	int direction;
	int nouvelle_ligne;
	int nouvelle_col;

	if (ligne < 0 || ligne >= hauteur || col < 0 || col >= largeur)
		return (0);
	if (grille[ligne][col] == 'S')
		return (1);
	if (grille[ligne][col] == '#' || grille[ligne][col] == 'v'
		|| grille[ligne][col] == '*')
		return (0);
	case_depart = grille[ligne][col];
	grille[ligne][col] = 'v';
	direction = 0;
	while (direction < 4)
	{
		nouvelle_ligne = ligne + deplacement_l[direction];
		nouvelle_col = col + deplacement_c[direction];

		if (resoudre(grille, largeur, hauteur,
				nouvelle_ligne, nouvelle_col) == 1)
		{
			if (case_depart == '.')
				grille[ligne][col] = '*';
			else
				grille[ligne][col] = case_depart;
			return (1);
		}
		direction++;
	}
	grille[ligne][col] = case_depart;
	return (0);
}
