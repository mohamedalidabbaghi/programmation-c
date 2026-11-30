#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================
   STRUCTURE DATE
   ========================================================= */

typedef struct date {
  int jour;
  int mois;
  int annee;
} date;

/* =========================================================
   STRUCTURE PILE
   ========================================================= */

typedef struct noeud noeud;
typedef noeud *pile;

struct noeud {
  date val;
  pile suiv;
};

/* =========================================================
   STRUCTURE PROBLEME
   ========================================================= */

typedef struct probleme {
  char type[256];
  int degree;
} probleme;

/* =========================================================
   STRUCTURE RAPPORT
   ========================================================= */

typedef struct rapport {
  probleme probleme;
  pile dates;
} rapport;

/* =========================================================
   STRUCTURE MACHINE
   ========================================================= */

typedef struct machine {
  long ID;
  char nom[256];
  char categorie[256];
  char etat[256];
  rapport rapport;
} machine;

/* =========================================================
   PILE VIDE
   ========================================================= */

void pile_vide(pile *P) { *P = NULL; }

/* =========================================================
   EMPILER
   ========================================================= */

void empiler(pile *P, date D) {
  pile nouv;

  nouv = malloc(sizeof(noeud));

  if (nouv == NULL) {
    printf("Erreur allocation memoire.\n");
    exit(1);
  }

  nouv->val = D;
  nouv->suiv = *P;
  *P = nouv;
}

/* =========================================================
   LIBERER PILE
   ========================================================= */

void liberer_pile(pile *P) {
  pile temp;

  while (*P != NULL) {
    temp = *P;
    *P = (*P)->suiv;
    free(temp);
  }
}

/* =========================================================
   COPIER PILE
   ========================================================= */

pile copier_pile(pile P) {
  pile resultat = NULL;
  pile fin = NULL;
  pile nouv;

  while (P != NULL) {
    nouv = malloc(sizeof(noeud));

    if (nouv == NULL) {
      liberer_pile(&resultat);
      exit(1);
    }

    nouv->val = P->val;
    nouv->suiv = NULL;

    if (resultat == NULL) {
      resultat = nouv;
    } else {
      fin->suiv = nouv;
    }

    fin = nouv;
    P = P->suiv;
  }

  return resultat;
}

/* =========================================================
   CONVERTIR DATE
   ========================================================= */

date convertir_date(char chaine[]) {
  date D;

  D.jour = 0;
  D.mois = 0;
  D.annee = 0;

  scanf(chaine, "%d/%d/%d", &D.jour, &D.mois, &D.annee);

  return D;
}

/* =========================================================
   LIRE MACHINES
   ========================================================= */

machine *lire_machines(char nomFichier[], int *N) {
  FILE *f;
  machine *T = NULL;
  machine *temp;

  char ligne[1000];
  char *token;

  int capacite = 10;
  int i = 0;

  f = fopen(nomFichier, "r");

  if (f == NULL) {
    printf("Erreur : impossible d'ouvrir %s\n", nomFichier);

    return NULL;
  }

  T = malloc(capacite * sizeof(machine));

  if (T == NULL) {
    fclose(f);
    return NULL;
  }

  /* Lecture jusqu'a la fin du fichier */

  while (fgets(ligne, sizeof(ligne), f) != NULL) {
    /* Ignorer les lignes vides */

    if (strlen(ligne) <= 1)
      continue;

    /* Agrandir le tableau si necessaire */

    if (i >= capacite) {
      capacite *= 2;

      temp = realloc(T, capacite * sizeof(machine));

      if (temp == NULL) {
        free(T);
        fclose(f);
        return NULL;
      }

      T = temp;
    }

    /* Initialisation */

    T[i].ID = 0;

    strcpy(T[i].nom, "");
    strcpy(T[i].categorie, "");
    strcpy(T[i].etat, "");

    strcpy(T[i].rapport.probleme.type, "");

    T[i].rapport.probleme.degree = 0;
    pile_vide(&T[i].rapport.dates);

    /* Supprimer retour a la ligne */

    ligne[strcspn(ligne, "\r\n")] = '\0';

    /* =========================
       ID
       ========================= */

    token = strtok(ligne, "|");

    if (token == NULL)
      continue;

    T[i].ID = atol(token);

    /* =========================
       NOM
       ========================= */

    token = strtok(NULL, "|");

    if (token != NULL) {
      strcpy(T[i].nom, token);
    }

    /* =========================
       CATEGORIE
       ========================= */

    token = strtok(NULL, "|");

    if (token != NULL) {
      strcpy(T[i].categorie, token);
    }

    /* =========================
       ETAT
       ========================= */

    token = strtok(NULL, "|");

    if (token != NULL) {
      strcpy(T[i].etat, token);
    }

    /* =========================
       PROBLEME
       ========================= */

    token = strtok(NULL, "|");

    if (token != NULL) {
      strcpy(T[i].rapport.probleme.type, token);
    }

    /* =========================
       DEGREE
       ========================= */

    token = strtok(NULL, "|");

    if (token != NULL) {
      T[i].rapport.probleme.degree = atoi(token);
    }

    /* =========================
       DATE
       ========================= */

    token = strtok(NULL, "|");

    if (token != NULL) {
      date D;

      D = convertir_date(token);

      /*
         Au debut, chaque machine
         possede une seule date.
      */

      empiler(&T[i].rapport.dates, D);
    }

    i++;
  }

  fclose(f);

  *N = i;

  return T;
}

/* =========================================================
   CHERCHER CATEGORIE
   ========================================================= */

int chercher_categorie(char categories[][256], int nbCategories,
                       char categorie[]) {
  int i;

  for (i = 0; i < nbCategories; i++) {
    if (strcmp(categories[i], categorie) == 0) {
      return i;
    }
  }

  return -1;
}

/* =========================================================
   CALCULER DIMENSIONS
   ========================================================= */

void calculer_dimensions(machine T[], int N, int *lignes, int *colonnes,
                         char categories[][256]) {
  int compte[256];

  int nbCategories = 0;

  int i;
  int indice;

  *lignes = 0;

  for (i = 0; i < 256; i++) {
    compte[i] = 0;
  }

  for (i = 0; i < N; i++) {
    indice = chercher_categorie(categories, nbCategories, T[i].categorie);

    if (indice == -1) {
      strcpy(categories[nbCategories], T[i].categorie);

      indice = nbCategories;

      nbCategories++;
    }

    compte[indice]++;

    if (compte[indice] > *lignes) {
      *lignes = compte[indice];
    }
  }

  *colonnes = nbCategories;
}

/* =========================================================
   CREER MATRICE
   ========================================================= */

machine **creer_matrice(int lignes, int colonnes) {
  machine **M;

  int i;
  int j;

  M = malloc(lignes * sizeof(machine *));

  if (M == NULL)
    return NULL;

  for (i = 0; i < lignes; i++) {
    M[i] = malloc(colonnes * sizeof(machine));

    if (M[i] == NULL) {
      for (j = 0; j < i; j++) {
        free(M[j]);
      }

      free(M);

      return NULL;
    }
  }

  /* Initialisation */

  for (i = 0; i < lignes; i++) {
    for (j = 0; j < colonnes; j++) {
      M[i][j].ID = 0;

      strcpy(M[i][j].nom, "");
      strcpy(M[i][j].categorie, "");
      strcpy(M[i][j].etat, "");

      strcpy(M[i][j].rapport.probleme.type, "");

      M[i][j].rapport.probleme.degree = 0;

      pile_vide(&M[i][j].rapport.dates);
    }
  }

  return M;
}

/* =========================================================
   REMPLIR MATRICE
   ========================================================= */

void remplir_matrice(machine T[], int N, machine **M, int lignes, int colonnes,
                     char categories[][256]) {
  int position[256];

  int i;
  int j;
  int k;

  for (j = 0; j < colonnes; j++) {
    position[j] = 0;
  }

  for (i = 0; i < N; i++) {
    j = chercher_categorie(categories, colonnes, T[i].categorie);

    if (j != -1) {
      k = position[j];

      if (k < lignes) {
        /* Machine */

        M[k][j].ID = T[i].ID;

        strcpy(M[k][j].nom, T[i].nom);

        strcpy(M[k][j].categorie, T[i].categorie);

        strcpy(M[k][j].etat, T[i].etat);

        /* Rapport */

        strcpy(M[k][j].rapport.probleme.type, T[i].rapport.probleme.type);

        M[k][j].rapport.probleme.degree = T[i].rapport.probleme.degree;

        /* Pile dates */

        M[k][j].rapport.dates = copier_pile(T[i].rapport.dates);

        position[j]++;
      }
    }
  }
}

/* =========================================================
   AFFICHER DATES
   ========================================================= */

void afficher_dates(pile P) {
  while (P != NULL) {
    printf("%02d/%02d/%04d", P->val.jour, P->val.mois, P->val.annee);

    if (P->suiv != NULL) {
      printf(" -> ");
    }

    P = P->suiv;
  }
}

/* =========================================================
   AFFICHER MACHINE
   ========================================================= */

void afficher_machine(machine M) {
  printf("ID         : %ld\n", M.ID);

  printf("Nom        : %s\n", M.nom);

  printf("Categorie  : %s\n", M.categorie);

  printf("Etat       : %s\n", M.etat);

  printf("Probleme   : %s\n", M.rapport.probleme.type);

  printf("Degree     : %d\n", M.rapport.probleme.degree);

  printf("Dates      : ");

  afficher_dates(M.rapport.dates);

  printf("\n");
}

/* =========================================================
   AFFICHER MATRICE FINALE
   ========================================================= */

void afficher_matrice(machine **M, int lignes, int colonnes) {
  int i;
  int j;

  printf("\n");
  printf("============================================\n");
  printf("          MATRICE FINALE\n");
  printf("============================================\n");

  for (i = 0; i < lignes; i++) {
    printf("\nLIGNE %d\n", i + 1);
    printf("--------------------------------------------\n");

    for (j = 0; j < colonnes; j++) {
      printf("\nColonne %d :\n", j + 1);

      if (M[i][j].ID == 0) {
        printf("[VIDE]\n");
      } else {
        afficher_machine(M[i][j]);
      }
    }
  }

  printf("\n============================================\n");
}

/* =========================================================
   LIBERER MATRICE
   ========================================================= */

void liberer_matrice(machine **M, int lignes, int colonnes) {
  int i;
  int j;

  if (M == NULL)
    return;

  for (i = 0; i < lignes; i++) {
    for (j = 0; j < colonnes; j++) {
      liberer_pile(&M[i][j].rapport.dates);
    }

    free(M[i]);
  }

  free(M);
}

/* =========================================================
   MAIN
   ========================================================= */

int main() {
  machine *T;
  machine **M;

  int N;
  int lignes;
  int colonnes;

  char categories[256][256];

  int i;
  /* =========================
     LECTURE FICHIER
     ========================= */

  T = lire_machines("machines.txt", &N);

  if (T == NULL) {
    return 1;
  }

  if (N == 0) {
    printf("Aucune machine trouvee.\n");

    free(T);

    return 1;
  }

  /* =========================
     DIMENSIONS
     ========================= */

  calculer_dimensions(T, N, &lignes, &colonnes, categories);

  /* =========================
     CREATION MATRICE
     ========================= */

  M = creer_matrice(lignes, colonnes);

  if (M == NULL) {
    for (i = 0; i < N; i++) {
      liberer_pile(&T[i].rapport.dates);
    }

    free(T);

    return 1;
  }

  /* =========================
     REMPLISSAGE
     ========================= */

  remplir_matrice(T, N, M, lignes, colonnes, categories);

  /* =========================
     AFFICHAGE UNIQUE
     ========================= */

  afficher_matrice(M, lignes, colonnes);

  /* =========================
     LIBERATION
     ========================= */

  for (i = 0; i < N; i++) {
    liberer_pile(&T[i].rapport.dates);
  }

  free(T);

  liberer_matrice(M, lignes, colonnes);

  return 0;
}