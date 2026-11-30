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
   (correction : sscanf au lieu de scanf)
   ========================================================= */

date convertir_date(char chaine[]) {
  date D;

  D.jour = 0;
  D.mois = 0;
  D.annee = 0;

  sscanf(chaine, "%d/%d/%d", &D.jour, &D.mois, &D.annee);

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

  (void)lignes;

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

/* #########################################################
   ###                                                   ###
   ###   PARTIE AJOUTEE : MODULES DE MAINTENANCE         ###
   ###                                                   ###
   ######################################################### */

/* =========================================================
   NOUVELLES STRUCTURES
   ========================================================= */

#define MAX_DEMANDES 100
#define NB_TECH 3
#define NB_PIECES 6

/* Technicien */

typedef struct technicien {
  int id;
  char nom[64];
  char specialite[64];
  int disponible; /* 1 = libre, 0 = occupe */
  int nb_interventions;
} technicien;

/* Piece de rechange (stock) */

typedef struct piece {
  int ref;
  char nom[64];
  int quantite;
  int seuil; /* en dessous : recharge necessaire */
} piece;

/* Demande d'intervention */

typedef struct demande {
  int id;
  long id_machine;
  char probleme[256];
  int priorite;
  date date_signalement;
} demande;

/* File (FIFO) de pointeurs vers les machines a reparer */

typedef struct maillon maillon;

struct maillon {
  machine *m;
  maillon *suiv;
};

typedef struct file {
  maillon *tete;
  maillon *queue;
  int taille;
} file;

/* =========================================================
   PROTOTYPES DES 10 FONCTIONS DEMANDEES
   ========================================================= */

void remplissage_des_machines(machine tab[], int n);
void gestion_de_demande(void);
void tri_priorite(machine tab[], int n);
void transferer_dans_une_file(machine tab[], int n, file *f);
void gestion_de_maintenance(void);
void affectation_technicien(technicien tech[], int nt, machine *m);
void gestion_des_recharges(piece stock[], int np);
void changer_etat(machine *m, const char *nouvel_etat);
void remplissage_historique(machine *m);
void afficher_historique(const machine *m);

/* =========================================================
   VARIABLES GLOBALES DU SYSTEME
   ========================================================= */

static machine *g_tab = NULL; /* parc d'equipements */
static int g_n = 0;

static demande g_demandes[MAX_DEMANDES];
static int g_nb_demandes = 0;

static file g_file; /* file des interventions */

static technicien g_tech[NB_TECH];
static piece g_stock[NB_PIECES];

static int g_tech_affecte = -1; /* dernier technicien affecte */
static int g_nb_reparations = 0;

static date g_date_courante = {30, 11, 2026}; /* date de simulation */

static FILE *g_sortie = NULL; /* fichier de l'historique (NULL = ecran) */

/* Degre d'urgence : 1 = faible, 2 = moyen, 3 = urgent */

#define DEGRE_MIN 1
#define DEGRE_MAX 3

/* =========================================================
   OUTILS : AFFICHAGE D'UN TITRE
   ========================================================= */

void titre(const char *texte) {
  printf("\n============================================\n");
  printf("  %s\n", texte);
  printf("============================================\n");
}

/* =========================================================
   OUTILS : FILE (FIFO)
   ========================================================= */

void file_vide(file *f) {
  f->tete = NULL;
  f->queue = NULL;
  f->taille = 0;
}

void enfiler(file *f, machine *m) {
  maillon *nouv;

  nouv = malloc(sizeof(maillon));

  if (nouv == NULL) {
    printf("Erreur allocation memoire.\n");
    exit(1);
  }

  nouv->m = m;
  nouv->suiv = NULL;

  if (f->queue == NULL) {
    f->tete = nouv;
  } else {
    f->queue->suiv = nouv;
  }

  f->queue = nouv;
  f->taille++;
}

machine *defiler(file *f) {
  maillon *temp;
  machine *m;

  if (f->tete == NULL)
    return NULL;

  temp = f->tete;
  m = temp->m;

  f->tete = temp->suiv;

  if (f->tete == NULL) {
    f->queue = NULL;
  }

  free(temp);
  f->taille--;

  return m;
}

void liberer_file(file *f) {
  while (f->taille > 0) {
    defiler(f);
  }
}

/* =========================================================
   OUTILS : DATE DE SIMULATION
   ========================================================= */

int jours_dans_mois(int mois, int annee) {
  int j[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

  if (mois == 2 && ((annee % 4 == 0 && annee % 100 != 0) || annee % 400 == 0)) {
    return 29;
  }

  return j[mois - 1];
}

void jour_suivant(date *d) {
  d->jour++;

  if (d->jour > jours_dans_mois(d->mois, d->annee)) {
    d->jour = 1;
    d->mois++;

    if (d->mois > 12) {
      d->mois = 1;
      d->annee++;
    }
  }
}

/* =========================================================
   OUTILS : SPECIALITE ET STOCK
   ========================================================= */

const char *specialite_requise(const char *probleme) {
  if (strcmp(probleme, "Moteur") == 0 || strcmp(probleme, "Courroie") == 0)
    return "Mecanique";

  if (strcmp(probleme, "Capteur") == 0 || strcmp(probleme, "Circuit") == 0)
    return "Electronique";

  if (strcmp(probleme, "Pompe") == 0 || strcmp(probleme, "Filtre") == 0)
    return "Hydraulique";

  return "Mecanique";
}

int chercher_piece(piece stock[], int np, const char *nom) {
  int i;

  for (i = 0; i < np; i++) {
    if (strcmp(stock[i].nom, nom) == 0) {
      return i;
    }
  }

  return -1;
}

const char *libelle_degre(int degre) {
  if (degre >= 3)
    return "Urgent";

  if (degre == 2)
    return "Moyen";

  if (degre == 1)
    return "Faible";

  return "Aucun";
}

/* =========================================================
   1) REMPLISSAGE DES MACHINES
   Verifie le parc et complete les champs manquants ou
   invalides, puis l'enregistre comme parc du systeme.
   Le degre d'une machine en panne doit etre entre 1
   (le moins urgent) et 3 (le plus urgent).
   ========================================================= */

void remplissage_des_machines(machine tab[], int n) {
  int i;
  int completes = 0;

  for (i = 0; i < n; i++) {
    if (tab[i].nom[0] == '\0') {
      snprintf(tab[i].nom, sizeof(tab[i].nom), "Machine%ld", tab[i].ID);
      completes++;
    }

    if (tab[i].categorie[0] == '\0') {
      strcpy(tab[i].categorie, "Inconnue");
      completes++;
    }

    if (tab[i].rapport.probleme.type[0] == '\0') {
      strcpy(tab[i].rapport.probleme.type, "Aucun");
      completes++;
    }

    if (strcmp(tab[i].etat, "En panne") != 0 &&
        strcmp(tab[i].etat, "En marche") != 0 &&
        strcmp(tab[i].etat, "En maintenance") != 0) {
      if (tab[i].rapport.probleme.degree > 0) {
        strcpy(tab[i].etat, "En panne");
      } else {
        strcpy(tab[i].etat, "En marche");
      }

      completes++;
    }

    /* Degre d'urgence : borne entre 1 et 3 pour une machine en panne */

    if (strcmp(tab[i].etat, "En panne") == 0) {
      if (tab[i].rapport.probleme.degree < DEGRE_MIN) {
        tab[i].rapport.probleme.degree = DEGRE_MIN;
        completes++;
      } else if (tab[i].rapport.probleme.degree > DEGRE_MAX) {
        tab[i].rapport.probleme.degree = DEGRE_MAX;
        completes++;
      }
    }
  }

  g_tab = tab;
  g_n = n;

  printf("%d machines enregistrees dans le parc, %d champ(s) complete(s).\n", n,
         completes);
}

/* =========================================================
   2) GESTION DE DEMANDE
   Cree une demande d'intervention pour chaque machine
   en panne du parc.
   ========================================================= */

void gestion_de_demande(void) {
  int i;
  demande *d;

  g_nb_demandes = 0;

  for (i = 0; i < g_n && g_nb_demandes < MAX_DEMANDES; i++) {
    if (strcmp(g_tab[i].etat, "En panne") == 0) {
      d = &g_demandes[g_nb_demandes];

      d->id = g_nb_demandes + 1;
      d->id_machine = g_tab[i].ID;

      snprintf(d->probleme, sizeof(d->probleme), "%s",
               g_tab[i].rapport.probleme.type);

      d->priorite = g_tab[i].rapport.probleme.degree;

      if (g_tab[i].rapport.dates != NULL) {
        d->date_signalement = g_tab[i].rapport.dates->val;
      } else {
        d->date_signalement = g_date_courante;
      }

      g_nb_demandes++;
    }
  }

  printf("%d demande(s) d'intervention creee(s) :\n\n", g_nb_demandes);

  printf("%-4s %-8s %-10s %-10s %s\n", "N", "Machine", "Probleme", "Priorite",
         "Signalee le");
  printf("--------------------------------------------------\n");

  for (i = 0; i < g_nb_demandes; i++) {
    printf("%-4d %-8ld %-10s %d-%-8s %02d/%02d/%04d\n", g_demandes[i].id,
           g_demandes[i].id_machine, g_demandes[i].probleme,
           g_demandes[i].priorite, libelle_degre(g_demandes[i].priorite),
           g_demandes[i].date_signalement.jour,
           g_demandes[i].date_signalement.mois,
           g_demandes[i].date_signalement.annee);
  }
}

/* =========================================================
   3) TRI PAR PRIORITE
   Tri par insertion, degre decroissant (le plus urgent
   en premier).
   ========================================================= */

void tri_priorite(machine tab[], int n) {
  int i;
  int j;
  machine cle;

  for (i = 1; i < n; i++) {
    cle = tab[i];
    j = i - 1;

    while (j >= 0 &&
           tab[j].rapport.probleme.degree < cle.rapport.probleme.degree) {
      tab[j + 1] = tab[j];
      j--;
    }

    tab[j + 1] = cle;
  }

  printf("Machines triees du plus urgent (3) au moins urgent (1) :\n\n");

  for (i = 0; i < n; i++) {
    printf("  %d. %-9s (ID %ld)  degre %d (%-6s)  %s\n", i + 1, tab[i].nom,
           tab[i].ID, tab[i].rapport.probleme.degree,
           libelle_degre(tab[i].rapport.probleme.degree), tab[i].etat);
  }
}

/* =========================================================
   4) TRANSFERER DANS UNE FILE
   Place les machines en panne dans la file, dans l'ordre
   du tableau (deja trie par priorite).
   ========================================================= */

void transferer_dans_une_file(machine tab[], int n, file *f) {
  int i;

  for (i = 0; i < n; i++) {
    if (strcmp(tab[i].etat, "En panne") == 0) {
      enfiler(f, &tab[i]);

      printf("  -> %-9s (priorite %d - %s) ajoutee a la file\n", tab[i].nom,
             tab[i].rapport.probleme.degree,
             libelle_degre(tab[i].rapport.probleme.degree));
    }
  }

  printf("\nFile des interventions : %d machine(s) en attente.\n", f->taille);
}

/* =========================================================
   5) GESTION DES RECHARGES
   Reapprovisionne les pieces dont le stock est sous
   le seuil.
   ========================================================= */

void gestion_des_recharges(piece stock[], int np) {
  int i;
  int nouvelle;
  int recharges = 0;

  for (i = 0; i < np; i++) {
    if (stock[i].quantite < stock[i].seuil) {
      nouvelle = stock[i].seuil + 3;

      printf("  Recharge : %-9s %d -> %d\n", stock[i].nom, stock[i].quantite,
             nouvelle);

      stock[i].quantite = nouvelle;
      recharges++;
    }
  }

  if (recharges == 0) {
    printf("  Stock suffisant, aucune recharge necessaire.\n");
  }
}

/* =========================================================
   6) AFFECTATION D'UN TECHNICIEN
   Choisit un technicien libre de la bonne specialite
   (sinon n'importe quel technicien libre).
   ========================================================= */

void affectation_technicien(technicien tech[], int nt, machine *m) {
  int i;
  int choix = -1;
  const char *requise = specialite_requise(m->rapport.probleme.type);

  g_tech_affecte = -1;

  for (i = 0; i < nt && choix == -1; i++) {
    if (tech[i].disponible && strcmp(tech[i].specialite, requise) == 0) {
      choix = i;
    }
  }

  for (i = 0; i < nt && choix == -1; i++) {
    if (tech[i].disponible) {
      choix = i;
    }
  }

  if (choix == -1) {
    printf("   Aucun technicien disponible pour %s.\n", m->nom);
    return;
  }

  tech[choix].disponible = 0;
  g_tech_affecte = choix;

  printf("   Technicien affecte : %s (%s)\n", tech[choix].nom,
         tech[choix].specialite);
}

/* =========================================================
   7) CHANGER L'ETAT D'UNE MACHINE
   ========================================================= */

void changer_etat(machine *m, const char *nouvel_etat) {
  printf("   Etat de %s : %s -> %s\n", m->nom, m->etat, nouvel_etat);

  snprintf(m->etat, sizeof(m->etat), "%s", nouvel_etat);
}

/* =========================================================
   8) REMPLISSAGE DE L'HISTORIQUE
   Empile la date de l'intervention dans la pile des
   dates de la machine.
   ========================================================= */

void remplissage_historique(machine *m) {
  empiler(&m->rapport.dates, g_date_courante);

  printf("   Historique : intervention enregistree le %02d/%02d/%04d\n",
         g_date_courante.jour, g_date_courante.mois, g_date_courante.annee);
}

/* =========================================================
   9) AFFICHER L'HISTORIQUE
   Ecrit l'historique d'une machine dans le fichier
   g_sortie (ou a l'ecran si aucun fichier n'est ouvert).
   La date la plus recente est ecrite en premier.
   ========================================================= */

void afficher_historique(const machine *m) {
  FILE *out = (g_sortie != NULL) ? g_sortie : stdout;
  pile p;

  fprintf(out, "%-9s (ID %ld) : ", m->nom, m->ID);

  for (p = m->rapport.dates; p != NULL; p = p->suiv) {
    fprintf(out, "%02d/%02d/%04d", p->val.jour, p->val.mois, p->val.annee);

    if (p->suiv != NULL) {
      fprintf(out, " -> ");
    }
  }

  fprintf(out, "\n");
}

/* =========================================================
   10) GESTION DE MAINTENANCE
   Traite la file : affectation, consommation de piece,
   changement d'etat et mise a jour de l'historique.
   ========================================================= */

void gestion_de_maintenance(void) {
  machine *m;
  int k;

  while (g_file.taille > 0) {
    m = defiler(&g_file);

    printf("\n--- Intervention sur %s (ID %ld, priorite %d - %s, probleme : "
           "%s) ---\n",
           m->nom, m->ID, m->rapport.probleme.degree,
           libelle_degre(m->rapport.probleme.degree), m->rapport.probleme.type);

    affectation_technicien(g_tech, NB_TECH, m);

    if (g_tech_affecte < 0) {
      /* Aucun technicien libre : on remet la machine en attente */
      enfiler(&g_file, m);
      printf("   Intervention reportee.\n");
      break;
    }

    changer_etat(m, "En maintenance");

    /* Consommation de la piece necessaire */

    k = chercher_piece(g_stock, NB_PIECES, m->rapport.probleme.type);

    if (k >= 0 && g_stock[k].quantite == 0) {
      printf("   Piece %s en rupture :\n", g_stock[k].nom);
      gestion_des_recharges(g_stock, NB_PIECES);
    }

    if (k >= 0 && g_stock[k].quantite > 0) {
      g_stock[k].quantite--;
      printf("   Piece utilisee : %s (reste %d)\n", g_stock[k].nom,
             g_stock[k].quantite);
    }

    remplissage_historique(m);

    changer_etat(m, "En marche");

    m->rapport.probleme.degree = 0;
    strcpy(m->rapport.probleme.type, "Aucun");

    /* Liberation du technicien */

    g_tech[g_tech_affecte].disponible = 1;
    g_tech[g_tech_affecte].nb_interventions++;
    g_nb_reparations++;

    jour_suivant(&g_date_courante);
  }
}

/* =========================================================
   STATISTIQUES
   ========================================================= */

void afficher_statistiques(const machine tab[], int n) {
  int i;
  int marche = 0;
  int panne = 0;
  int maintenance = 0;
  int evenements = 0;
  pile p;

  for (i = 0; i < n; i++) {
    if (strcmp(tab[i].etat, "En marche") == 0)
      marche++;
    else if (strcmp(tab[i].etat, "En panne") == 0)
      panne++;
    else if (strcmp(tab[i].etat, "En maintenance") == 0)
      maintenance++;

    for (p = tab[i].rapport.dates; p != NULL; p = p->suiv) {
      evenements++;
    }
  }

  printf("Machines en marche       : %d\n", marche);
  printf("Machines en panne        : %d\n", panne);
  printf("Machines en maintenance  : %d\n", maintenance);

  printf("Taux de disponibilite    : %.1f %%\n",
         n > 0 ? 100.0 * marche / n : 0.0);

  printf("Interventions realisees  : %d\n", g_nb_reparations);
  printf("Evenements d'historique  : %d\n", evenements);

  printf("\nActivite des techniciens :\n");

  for (i = 0; i < NB_TECH; i++) {
    printf("  %-8s (%-12s) : %d intervention(s)\n", g_tech[i].nom,
           g_tech[i].specialite, g_tech[i].nb_interventions);
  }

  printf("\nEtat du stock :\n");

  for (i = 0; i < NB_PIECES; i++) {
    printf("  %-9s : %d (seuil %d)\n", g_stock[i].nom, g_stock[i].quantite,
           g_stock[i].seuil);
  }
}

/* =========================================================
   MAIN
   ========================================================= */

int main(void) {
  machine *T;
  machine **M;

  int N = 0;
  int lignes;
  int colonnes;

  char categories[256][256];

  int i;

  /* Donnees initiales : techniciens et stock */

  technicien tech_init[NB_TECH] = {{1, "Ali", "Mecanique", 1, 0},
                                   {2, "Sara", "Electronique", 1, 0},
                                   {3, "Karim", "Hydraulique", 1, 0}};

  piece stock_init[NB_PIECES] = {{1, "Moteur", 1, 2},   {2, "Capteur", 3, 2},
                                 {3, "Courroie", 2, 2}, {4, "Circuit", 1, 2},
                                 {5, "Pompe", 0, 2},    {6, "Filtre", 2, 2}};

  memcpy(g_tech, tech_init, sizeof(tech_init));
  memcpy(g_stock, stock_init, sizeof(stock_init));

  file_vide(&g_file);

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

  liberer_matrice(M, lignes, colonnes);

  /* =========================
     MODULES DE MAINTENANCE
     ========================= */

  titre("1. GESTION DES EQUIPEMENTS");
  remplissage_des_machines(T, N);

  titre("2. DEMANDES D'INTERVENTION");
  gestion_de_demande();

  titre("3. TRI PAR PRIORITE");
  tri_priorite(T, N);

  titre("4. FILE DES INTERVENTIONS");
  transferer_dans_une_file(T, N, &g_file);

  titre("5. GESTION DES RECHARGES (STOCK)");
  gestion_des_recharges(g_stock, NB_PIECES);

  titre("6. OPERATIONS DE MAINTENANCE");
  gestion_de_maintenance();

  titre("7. HISTORIQUE DES INTERVENTIONS");

  g_sortie = fopen("historique.txt", "w");

  if (g_sortie == NULL) {
    printf("Erreur : impossible de creer historique.txt\n");
  } else {
    fprintf(g_sortie, "HISTORIQUE DES INTERVENTIONS\n");
    fprintf(g_sortie, "(date la plus recente en premier)\n\n");

    for (i = 0; i < N; i++) {
      afficher_historique(&T[i]);
    }

    fclose(g_sortie);
    g_sortie = NULL;

    printf("Historique de %d machines enregistre dans historique.txt\n", N);
  }

  titre("8. STATISTIQUES");
  afficher_statistiques(T, N);

  /* =========================
     LIBERATION
     ========================= */

  liberer_file(&g_file);

  for (i = 0; i < N; i++) {
    liberer_pile(&T[i].rapport.dates);
  }

  free(T);

  printf("\nFin du programme.\n");

  return 0;
}
