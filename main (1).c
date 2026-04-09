#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define TAILLE 8

#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_RESET   "\x1b[0m"

typedef struct {
    int l1, c1, l2, c2;
    char piecePromotion;
} Deplacement;

bool peutRoquerRoiBleu = true;
bool peutRoquerTourBleueG = true;
bool peutRoquerTourBleueD = true;
bool peutRoquerRoiVert = true;
bool peutRoquerTourVerteG = true;
bool peutRoquerTourVerteD = true;

int enPassantPossibleCol = -1;
int enPassantLigneCible = -1;
int enPassantTourNumero = -1;

void viderBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void afficherReglesEchecs() {
    printf("Les regles des echecs sont :\n");
    printf("1. L'objectif du jeu :\n");
    printf(" - L'objectif est de mettre le roi adverse en echec et mat.\n");
    printf("2. Les pieces du jeu :\n");
    printf(" - Chaque joueur dispose de 16 pieces : 1 roi, 1 reine, 2 fous, 2 cavaliers, 2 tours et 8 pions.\n");
    printf(" - L'" ANSI_COLOR_GREEN "Equipe Verte" ANSI_COLOR_RESET " (majuscules) commence sur les lignes 1 et 2.\n");
    printf(" - L'" ANSI_COLOR_BLUE "Equipe Bleue" ANSI_COLOR_RESET " (minuscules) commence sur les lignes 7 et 8.\n");
    printf("3. Mouvements des pieces :\n");
    printf(" - Roi: une case dans toutes les directions.\n");
    printf(" - Reine: n'importe quel nombre de cases dans toutes les directions.\n");
    printf(" - Tour: n'importe quel nombre de cases sur les lignes ou colonnes.\n");
    printf(" - Fou: n'importe quel nombre de cases en diagonale.\n");
    printf(" - Cavalier: en forme de L.\n");
    printf(" - Pion: une case en avant (deux au premier coup), capture en diagonale avant.\n");
    printf("4. Coups Speciaux :\n");
    printf(" - Roque: Mouvement combinant le roi et une tour n'ayant pas bouge.\n");
    printf(" - Prise en Passant: Capture speciale d'un pion venant d'avancer de deux cases.\n");
    printf(" - Promotion: Un pion atteignant la derniere rangee est promu.\n");
    printf("5. Fin de partie :\n");
    printf(" - Echec et Mat: Le roi est attaque et aucun coup legal ne permet de parer l'echec.\n");
    printf(" - Pat (Nulle): Aucun coup legal possible, mais le roi n'est pas en echec.\n");
    printf(" - Autres Nulles: Accord mutuel, triple repetition de la position, regle des 50 coups sans capture ni mouvement de pion, materiel insuffisant pour mater (non implementees en detail).\n");
}

void initialiserEchiquierEtRegles(char echiquier[TAILLE][TAILLE]) {
    char echiquierInit[TAILLE][TAILLE] = {
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'}
    };
    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            echiquier[i][j] = echiquierInit[i][j];
        }
    }
    peutRoquerRoiBleu = true;
    peutRoquerTourBleueG = true;
    peutRoquerTourBleueD = true;
    peutRoquerRoiVert = true;
    peutRoquerTourVerteG = true;
    peutRoquerTourVerteD = true;
    enPassantPossibleCol = -1;
    enPassantLigneCible = -1;
    enPassantTourNumero = -1;
}

void afficherEchiquierAvecBordures(char echiquier[TAILLE][TAILLE], char joueurVert[], char joueurBleu[]) {
    system("cls || clear");
    printf(ANSI_COLOR_GREEN "Equipe Verte: %s (MAJUSCULES)" ANSI_COLOR_RESET "\n", joueurVert);
    for (int i = 0; i < TAILLE; i++) {
        for (int k = 0; k < TAILLE; k++) {
            printf("+---");
        }
        printf("+\n");
        for (int j = 0; j < TAILLE; j++) {
            char currentPiece = echiquier[i][j];
            printf("| ");
            if (currentPiece == 'p') {
                printf(ANSI_COLOR_BLUE "%c" ANSI_COLOR_RESET, currentPiece);
            } else if (currentPiece == 'P') {
                printf(ANSI_COLOR_GREEN "%c" ANSI_COLOR_RESET, currentPiece);
            } else if (islower(currentPiece) && currentPiece != ' ') {
                 printf(ANSI_COLOR_BLUE "%c" ANSI_COLOR_RESET, currentPiece);
            } else if (isupper(currentPiece) && currentPiece != ' ') {
                 printf(ANSI_COLOR_GREEN "%c" ANSI_COLOR_RESET, currentPiece);
            } else {
                printf("%c", currentPiece);
            }
            printf(" ");
        }
        printf("| %d\n", i + 1);
    }
    for (int k = 0; k < TAILLE; k++) {
        printf("+---");
    }
    printf("+\n");
    printf("  A   B   C   D   E   F   G   H\n");
    printf(ANSI_COLOR_BLUE "Equipe Bleue: %s (minuscules)" ANSI_COLOR_RESET "\n", joueurBleu);
}

int estPieceAdverse(char pieceCourante, char pieceCible) {
    if (pieceCible == ' ') return 0;
    if (islower(pieceCourante) && isupper(pieceCible)) return 1;
    if (isupper(pieceCourante) && islower(pieceCible)) return 1;
    return 0;
}

int estPieceAmie(char pieceCourante, char pieceCible) {
    if (pieceCible == ' ') return 0;
    if (islower(pieceCourante) && islower(pieceCible)) return 1;
    if (isupper(pieceCourante) && isupper(pieceCible)) return 1;
    return 0;
}

int estCaseValide(int x, int y) {
    return x >= 0 && x < TAILLE && y >= 0 && y < TAILLE;
}

int estRoiEnEchec(char echiquier[TAILLE][TAILLE], int couleurRoi) {
    int roiX = -1, roiY = -1;
    char roiCherche = (couleurRoi == 0) ? 'k' : 'K';
    char PAdv = (couleurRoi == 0) ? 'P' : 'p';
    char RAdv = (couleurRoi == 0) ? 'R' : 'r';
    char NAdv = (couleurRoi == 0) ? 'N' : 'n';
    char BAdv = (couleurRoi == 0) ? 'B' : 'b';
    char QAdv = (couleurRoi == 0) ? 'Q' : 'q';
    char KAdv = (couleurRoi == 0) ? 'K' : 'k';

    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            if (echiquier[i][j] == roiCherche) {
                roiX = i; roiY = j; break;
            }
        }
        if (roiX != -1) break;
    }
    if (roiX == -1) return 1; 

    int dirLigneColonne[4][2] = {{0,1}, {0,-1}, {1,0}, {-1,0}};
    int dirDiagonale[4][2] = {{1,1}, {1,-1}, {-1,1}, {-1,-1}};
    int cavalierMoves[8][2] = {{2,1}, {1,2}, {-1,2}, {-2,1}, {-2,-1}, {-1,-2}, {1,-2}, {2,-1}};
    int roiMoves[8][2] = {{-1,-1},{-1,0},{-1,1},{0,-1},{0,1},{1,-1},{1,0},{1,1}};

    for (int d = 0; d < 4; d++) {
        int dx = dirLigneColonne[d][0], dy = dirLigneColonne[d][1];
        int x = roiX + dx, y = roiY + dy;
        while (estCaseValide(x, y)) {
            char piece = echiquier[x][y];
            if (piece != ' ') { if (piece == RAdv || piece == QAdv) return 1; else break; }
            x += dx; y += dy;
        }
    }
    for (int d = 0; d < 4; d++) {
        int dx = dirDiagonale[d][0], dy = dirDiagonale[d][1];
        int x = roiX + dx, y = roiY + dy;
        while (estCaseValide(x, y)) {
            char piece = echiquier[x][y];
            if (piece != ' ') { if (piece == BAdv || piece == QAdv) return 1; else break; }
            x += dx; y += dy;
        }
    }
    for (int i = 0; i < 8; i++) {
        int x = roiX + cavalierMoves[i][0]; int y = roiY + cavalierMoves[i][1];
        if (estCaseValide(x, y) && echiquier[x][y] == NAdv) return 1;
    }
    
    int pionAttaqueDir = (couleurRoi == 0) ? -1 : 1; 
    if (estCaseValide(roiX + pionAttaqueDir, roiY -1) && echiquier[roiX + pionAttaqueDir][roiY-1] == PAdv) return 1;
    if (estCaseValide(roiX + pionAttaqueDir, roiY +1) && echiquier[roiX + pionAttaqueDir][roiY+1] == PAdv) return 1;
    
    for (int i = 0; i < 8; i++) {
        int x = roiX + roiMoves[i][0]; int y = roiY + roiMoves[i][1];
        if (estCaseValide(x, y) && echiquier[x][y] == KAdv) return 1;
    }
    return 0;
}

bool coupMetRoiEnEchecPropre(char echiquierOriginal[TAILLE][TAILLE], int ligneDepart, int colDepart, int ligneArrivee, int colArrivee, int couleurJoueur) {
    char tempEchiquier[TAILLE][TAILLE];
    memcpy(tempEchiquier, echiquierOriginal, TAILLE*TAILLE*sizeof(char));

    char pieceDeplacee = tempEchiquier[ligneDepart][colDepart];
    
    tempEchiquier[ligneArrivee][colArrivee] = pieceDeplacee;
    tempEchiquier[ligneDepart][colDepart] = ' ';

    bool metEnEchec = estRoiEnEchec(tempEchiquier, couleurJoueur);
    return metEnEchec;
}

static void ajouterDeplacementSiLegal_C(
    char echiquier[TAILLE][TAILLE], Deplacement deplacements[], int* nbDeplacements,
    int l1_orig, int c1_orig, int l2_dest, int c2_dest, char promo_char, int couleurJoueur_orig
) {
    if (!coupMetRoiEnEchecPropre(echiquier, l1_orig, c1_orig, l2_dest, c2_dest, couleurJoueur_orig)) {
        deplacements[*nbDeplacements].l1 = l1_orig;
        deplacements[*nbDeplacements].c1 = c1_orig;
        deplacements[*nbDeplacements].l2 = l2_dest;
        deplacements[*nbDeplacements].c2 = c2_dest;
        deplacements[*nbDeplacements].piecePromotion = promo_char;
        (*nbDeplacements)++;
    }
}

static void ajouterDeplacementsLineaires_C(
    char echiquier[TAILLE][TAILLE], Deplacement deplacements[], int* nbDeplacements,
    int l_orig, int c_orig, char piece_orig, int couleurJoueur_orig,
    const int dirs[][2], int countDirs, bool uneSeuleCase
) {
    for (int d = 0; d < countDirs; ++d) {
        for (int k = 1; k < TAILLE; ++k) {
            int l2 = l_orig + k * dirs[d][0];
            int c2 = c_orig + k * dirs[d][1];
            if (!estCaseValide(l2, c2)) break;
            if (echiquier[l2][c2] == ' ') {
                ajouterDeplacementSiLegal_C(echiquier, deplacements, nbDeplacements, l_orig, c_orig, l2, c2, ' ', couleurJoueur_orig);
            } else {
                if (estPieceAdverse(piece_orig, echiquier[l2][c2])) {
                    ajouterDeplacementSiLegal_C(echiquier, deplacements, nbDeplacements, l_orig, c_orig, l2, c2, ' ', couleurJoueur_orig);
                }
                break;
            }
            if (uneSeuleCase) break;
        }
    }
}


void appliquerDeplacement(char echiquier[TAILLE][TAILLE], Deplacement dep, int tourActuel) {
    char piece = echiquier[dep.l1][dep.c1];
    char pieceOriginaleSurDestination = echiquier[dep.l2][dep.c2];
    int couleurJoueurActuel = tourActuel % 2;

    char piecePromue = dep.piecePromotion;
    if (dep.piecePromotion != ' '){
         if(couleurJoueurActuel == 0) piecePromue = tolower(dep.piecePromotion);
         else piecePromue = toupper(dep.piecePromotion);
    }


    echiquier[dep.l2][dep.c2] = (piecePromue != ' ') ? piecePromue : piece;
    echiquier[dep.l1][dep.c1] = ' ';

    if (tolower(piece) == 'p' && dep.c1 != dep.c2 && pieceOriginaleSurDestination == ' ') { 
        if (couleurJoueurActuel == 0 && dep.l2 == enPassantLigneCible && dep.c2 == enPassantPossibleCol ) { 
             echiquier[dep.l2 + 1][dep.c2] = ' '; 
        } else if (couleurJoueurActuel == 1 && dep.l2 == enPassantLigneCible && dep.c2 == enPassantPossibleCol ) {
             echiquier[dep.l2 - 1][dep.c2] = ' '; 
        }
    }
    
    enPassantPossibleCol = -1; 
    enPassantLigneCible = -1;
    enPassantTourNumero = -1;

    if (piece == 'p' && dep.l1 == 6 && dep.l2 == 4) {
        enPassantPossibleCol = dep.c1;
        enPassantLigneCible = 5; 
        enPassantTourNumero = tourActuel + 1; 
    } else if (piece == 'P' && dep.l1 == 1 && dep.l2 == 3) {
        enPassantPossibleCol = dep.c1;
        enPassantLigneCible = 2; 
        enPassantTourNumero = tourActuel + 1;
    }


    if (piece == 'k') { peutRoquerRoiBleu = false; }
    else if (piece == 'K') { peutRoquerRoiVert = false; }
    else if (piece == 'r') {
        if (dep.l1 == 7 && dep.c1 == 0) peutRoquerTourBleueG = false;
        if (dep.l1 == 7 && dep.c1 == 7) peutRoquerTourBleueD = false;
    } else if (piece == 'R') {
        if (dep.l1 == 0 && dep.c1 == 0) peutRoquerTourVerteG = false;
        if (dep.l1 == 0 && dep.c1 == 7) peutRoquerTourVerteD = false;
    }

    if (tolower(piece) == 'k' && abs(dep.c1 - dep.c2) == 2) { 
        if (dep.c2 == 2) { 
            echiquier[dep.l1][3] = echiquier[dep.l1][0];
            echiquier[dep.l1][0] = ' ';
        } else if (dep.c2 == 6) { 
            echiquier[dep.l1][5] = echiquier[dep.l1][7];
            echiquier[dep.l1][7] = ' ';
        }
    }
}


void genererDeplacementsPiece(char echiquier[TAILLE][TAILLE], int l, int c, int couleurJoueur, Deplacement deplacements[], int* nbDeplacements) {
    char piece = echiquier[l][c];
    char promotionsPossiblesNonMaj[] = {'q', 'r', 'b', 'n'}; 
    char promotionsPossiblesMaj[] = {'Q', 'R', 'B', 'N'};

    int directionsLigneColonne[4][2] = {{0,1}, {0,-1}, {1,0}, {-1,0}};
    int directionsDiagonale[4][2] = {{1,1}, {1,-1}, {-1,1}, {-1,-1}};
    int dxCavalier[] = {-2, -2, -1, -1, 1, 1, 2, 2};
    int dyCavalier[] = {-1, 1, -2, 2, -2, 2, -1, 1};
    int dxRoi[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dyRoi[] = {-1, 0, 1, -1, 1, -1, 0, 1};
    int i;

    switch(tolower(piece)) {
        case 'p':
            {
                int dir = (couleurJoueur == 0) ? -1 : 1;
                int ligneDepart = (couleurJoueur == 0) ? 6 : 1;
                int lignePromotion = (couleurJoueur == 0) ? 0 : 7;

                if(estCaseValide(l+dir, c) && echiquier[l+dir][c] == ' ') {
                    if(l+dir == lignePromotion) {
                        for(i=0; i<4; ++i) ajouterDeplacementSiLegal_C(echiquier, deplacements, nbDeplacements, l, c, l+dir, c, (couleurJoueur==0)?promotionsPossiblesNonMaj[i]:promotionsPossiblesMaj[i], couleurJoueur);
                    } else {
                        ajouterDeplacementSiLegal_C(echiquier, deplacements, nbDeplacements, l, c, l+dir, c, ' ', couleurJoueur);
                    }
                    if(l == ligneDepart && estCaseValide(l+2*dir, c) && echiquier[l+2*dir][c] == ' ') {
                         ajouterDeplacementSiLegal_C(echiquier, deplacements, nbDeplacements, l, c, l+2*dir, c, ' ', couleurJoueur);
                    }
                }
                int capturesColPossibles[] = {c-1, c+1};
                for(i = 0; i < 2; ++i) {
                    int cc = capturesColPossibles[i];
                    if(estCaseValide(l+dir, cc)) {
                        if(estPieceAdverse(piece, echiquier[l+dir][cc])) {
                             if(l+dir == lignePromotion) {
                                for(int k=0; k<4; ++k) ajouterDeplacementSiLegal_C(echiquier, deplacements, nbDeplacements, l, c, l+dir, cc, (couleurJoueur==0)?promotionsPossiblesNonMaj[k]:promotionsPossiblesMaj[k], couleurJoueur);
                            } else {
                                ajouterDeplacementSiLegal_C(echiquier, deplacements, nbDeplacements, l, c, l+dir, cc, ' ', couleurJoueur);
                            }
                        } else if (cc == enPassantPossibleCol && l+dir == enPassantLigneCible && enPassantTourNumero != -1 && (enPassantTourNumero % 2 != couleurJoueur)) {
                             ajouterDeplacementSiLegal_C(echiquier, deplacements, nbDeplacements, l, c, l+dir, cc, ' ', couleurJoueur);
                        }
                    }
                }
            }
            break;
        case 'r': ajouterDeplacementsLineaires_C(echiquier, deplacements, nbDeplacements, l, c, piece, couleurJoueur, directionsLigneColonne, 4, false); break;
        case 'b': ajouterDeplacementsLineaires_C(echiquier, deplacements, nbDeplacements, l, c, piece, couleurJoueur, directionsDiagonale, 4, false); break;
        case 'q': 
            ajouterDeplacementsLineaires_C(echiquier, deplacements, nbDeplacements, l, c, piece, couleurJoueur, directionsLigneColonne, 4, false);
            ajouterDeplacementsLineaires_C(echiquier, deplacements, nbDeplacements, l, c, piece, couleurJoueur, directionsDiagonale, 4, false);
            break;
        case 'n':
            for(i=0; i<8; ++i) {
                int l2 = l + dxCavalier[i];
                int c2 = c + dyCavalier[i];
                if(estCaseValide(l2,c2) && !estPieceAmie(piece, echiquier[l2][c2])) {
                    ajouterDeplacementSiLegal_C(echiquier, deplacements, nbDeplacements, l, c, l2, c2, ' ', couleurJoueur);
                }
            }
            break;
        case 'k':
            for(i=0; i<8; ++i) {
                int l2 = l + dxRoi[i];
                int c2 = c + dyRoi[i];
                if(estCaseValide(l2,c2) && !estPieceAmie(piece, echiquier[l2][c2])) {
                   ajouterDeplacementSiLegal_C(echiquier, deplacements, nbDeplacements, l, c, l2, c2, ' ', couleurJoueur);
                }
            }
            if (!estRoiEnEchec(echiquier, couleurJoueur)) {
                if (couleurJoueur == 0 && peutRoquerRoiBleu) {
                     if (peutRoquerTourBleueG && echiquier[7][1]==' ' && echiquier[7][2]==' ' && echiquier[7][3]==' ' &&
                         !coupMetRoiEnEchecPropre(echiquier, 7,4,7,3, 0) && !coupMetRoiEnEchecPropre(echiquier, 7,4,7,2, 0) ) {
                         ajouterDeplacementSiLegal_C(echiquier, deplacements, nbDeplacements, 7, 4, 7, 2, ' ', 0);
                     }
                     if (peutRoquerTourBleueD && echiquier[7][5]==' ' && echiquier[7][6]==' ' &&
                         !coupMetRoiEnEchecPropre(echiquier, 7,4,7,5, 0) && !coupMetRoiEnEchecPropre(echiquier, 7,4,7,6, 0) ) {
                         ajouterDeplacementSiLegal_C(echiquier, deplacements, nbDeplacements, 7, 4, 7, 6, ' ', 0);
                     }
                } else if (couleurJoueur == 1 && peutRoquerRoiVert) {
                      if (peutRoquerTourVerteG && echiquier[0][1]==' ' && echiquier[0][2]==' ' && echiquier[0][3]==' ' &&
                         !coupMetRoiEnEchecPropre(echiquier, 0,4,0,3, 1) && !coupMetRoiEnEchecPropre(echiquier, 0,4,0,2, 1) ) {
                         ajouterDeplacementSiLegal_C(echiquier, deplacements, nbDeplacements, 0, 4, 0, 2, ' ', 1);
                     }
                     if (peutRoquerTourVerteD && echiquier[0][5]==' ' && echiquier[0][6]==' ' &&
                         !coupMetRoiEnEchecPropre(echiquier, 0,4,0,5, 1) && !coupMetRoiEnEchecPropre(echiquier, 0,4,0,6, 1) ) {
                         ajouterDeplacementSiLegal_C(echiquier, deplacements, nbDeplacements, 0, 4, 0, 6, ' ', 1);
                     }
                }
            }
            break;
    }
}

bool genererTousDeplacementsLegauxPourCouleur(char echiquier[TAILLE][TAILLE], int couleurJoueur, Deplacement deplacements[], int* nbDeplacements) {
    *nbDeplacements = 0;
    for (int i = 0; i < TAILLE; ++i) {
        for (int j = 0; j < TAILLE; ++j) {
            char piece = echiquier[i][j];
            if (piece != ' ' && ((couleurJoueur == 0 && islower(piece)) || (couleurJoueur == 1 && isupper(piece)))) {
                genererDeplacementsPiece(echiquier, i, j, couleurJoueur, deplacements, nbDeplacements);
            }
        }
    }
    return (*nbDeplacements > 0);
}


int choixJoueur(char echiquier[TAILLE][TAILLE], int tour, char joueurVert[], char joueurBleu[]) {
    int ligneDepart, colDepart;
    char colChar;
    Deplacement deplacementsDisponibles[256]; 
    int nbTotalDeplacements;
    int couleurJoueur = tour % 2;

    if (couleurJoueur == 0) { 
        if (estRoiEnEchec(echiquier, 0)) {
            printf(ANSI_COLOR_RED "ATTENTION: Le roi de l'Equipe Bleue (%s) est en echec !" ANSI_COLOR_RESET "\n", joueurBleu);
        }
        printf("Au tour de l'" ANSI_COLOR_BLUE "Equipe Bleue (%s - minuscules)" ANSI_COLOR_RESET ".\n", joueurBleu);
    } else { 
        if (estRoiEnEchec(echiquier, 1)) {
            printf(ANSI_COLOR_RED "ATTENTION: Le roi de l'Equipe Verte (%s) est en echec !" ANSI_COLOR_RESET "\n", joueurVert);
        }
        printf("Au tour de l'" ANSI_COLOR_GREEN "Equipe Verte (%s - MAJUSCULES)" ANSI_COLOR_RESET ".\n", joueurVert);
    }
    
    genererTousDeplacementsLegauxPourCouleur(echiquier, couleurJoueur, deplacementsDisponibles, &nbTotalDeplacements);
    if (nbTotalDeplacements == 0) {
        if (estRoiEnEchec(echiquier, couleurJoueur)) return 1; 
        else return 2; 
    }

    Deplacement choixDeplacementFinal;
    bool deplacementChoisiValide = false;

    while(!deplacementChoisiValide) {
        printf("Selectionnez la piece a deplacer (ex: A7) ou 'abandon': ");
        char input[10];
        if(scanf("%9s", input) != 1) {viderBuffer(); continue;}
        viderBuffer(); 

        if (strcmp(input, "abandon") == 0) return (couleurJoueur == 0) ? 4 : 3;


        if (strlen(input) >= 2 && toupper(input[0]) >= 'A' && toupper(input[0]) <= 'H' && input[1] >= '1' && input[1] <= '8') {
            colChar = toupper(input[0]);
            ligneDepart = input[1] - '1'; 
            colDepart = colChar - 'A';

            if (!estCaseValide(ligneDepart,colDepart) || !((couleurJoueur == 0 && islower(echiquier[ligneDepart][colDepart])) || (couleurJoueur == 1 && isupper(echiquier[ligneDepart][colDepart])))) {
                 printf("Selection invalide ou pas votre piece. Reessayez.\n");
                 continue;
            }

            Deplacement deplacementsPourCettePiece[60]; 
            int nbDeplacementsCettePiece = 0;
            genererDeplacementsPiece(echiquier, ligneDepart, colDepart, couleurJoueur, deplacementsPourCettePiece, &nbDeplacementsCettePiece);

            if (nbDeplacementsCettePiece == 0) {
                printf("Cette piece n'a aucun deplacement legal. Reessayez de selectionner une autre piece.\n");
                continue;
            }

            printf("Deplacements legaux pour %c%c%d:\n", echiquier[ligneDepart][colDepart], colChar, ligneDepart + 1);
            for (int i = 0; i < nbDeplacementsCettePiece; ++i) {
                printf("%d: %c%d -> %c%d", i + 1, 
                       'A' + deplacementsPourCettePiece[i].c1, deplacementsPourCettePiece[i].l1 + 1,
                       'A' + deplacementsPourCettePiece[i].c2, deplacementsPourCettePiece[i].l2 + 1);
                if (deplacementsPourCettePiece[i].piecePromotion != ' ') {
                    printf(" (Promotion en %c)", (couleurJoueur == 0) ? tolower(deplacementsPourCettePiece[i].piecePromotion) : toupper(deplacementsPourCettePiece[i].piecePromotion) );
                }
                if (tolower(echiquier[ligneDepart][colDepart]) == 'k' && abs(deplacementsPourCettePiece[i].c1 - deplacementsPourCettePiece[i].c2) == 2) {
                    printf(" (Roque)");
                }
                printf("\n");
            }
            printf("Choisissez un deplacement (numero) ou 0 pour re-selectionner une piece: ");
            int choixNum;
            if (scanf("%d", &choixNum) != 1) { viderBuffer(); choixNum = -1; }
            viderBuffer();

            if (choixNum > 0 && choixNum <= nbDeplacementsCettePiece) {
                choixDeplacementFinal = deplacementsPourCettePiece[choixNum - 1];
                deplacementChoisiValide = true;
            } else if (choixNum == 0) {
                continue; 
            } else {
                printf("Choix de deplacement invalide.\n");
            }

        } else {
            printf("Format de selection de piece invalide. Reessayez (ex: E2).\n");
        }
    }
    
    appliquerDeplacement(echiquier, choixDeplacementFinal, tour);
    return 0; 
}


void jeu(char echiquier[TAILLE][TAILLE], char joueurVert[], char joueurBleu[]) {
    int tour = 0;
    int resultatPartie = 0;

    printf("Nom pour l'" ANSI_COLOR_GREEN "Equipe Verte (joue avec les MAJUSCULES)" ANSI_COLOR_RESET ": ");
    if(fgets(joueurVert, 50, stdin) == NULL) strcpy(joueurVert,"Joueur Vert");
    joueurVert[strcspn(joueurVert, "\n")] = '\0';
    if (strlen(joueurVert) == 0) strcpy(joueurVert, "Joueur Vert");


    printf("Nom pour l'" ANSI_COLOR_BLUE "Equipe Bleue (joue avec les minuscules)" ANSI_COLOR_RESET ": ");
    if(fgets(joueurBleu, 50, stdin) == NULL) strcpy(joueurBleu,"Joueur Bleu");
    joueurBleu[strcspn(joueurBleu, "\n")] = '\0';
    if (strlen(joueurBleu) == 0) strcpy(joueurBleu, "Joueur Bleu");


    do {
        afficherEchiquierAvecBordures(echiquier, joueurVert, joueurBleu);
        resultatPartie = choixJoueur(echiquier, tour, joueurVert, joueurBleu);
        
        if (resultatPartie != 0) break; 
        
        if (enPassantTourNumero == tour +1) {
        } else if (enPassantTourNumero != -1) {
             enPassantPossibleCol = -1;
             enPassantLigneCible = -1;
             enPassantTourNumero = -1;
        }
        tour++;

    } while (true);

    afficherEchiquierAvecBordures(echiquier, joueurVert, joueurBleu);
    switch (resultatPartie) {
        case 1: 
            printf(ANSI_COLOR_RED "ECHEC ET MAT! " ANSI_COLOR_RESET);
            if (tour % 2 == 1) printf("L'" ANSI_COLOR_BLUE "Equipe Bleue (%s)" ANSI_COLOR_RESET " gagne!\n", joueurBleu); 
            else printf("L'" ANSI_COLOR_GREEN "Equipe Verte (%s)" ANSI_COLOR_RESET " gagne!\n", joueurVert);
            break;
        case 2:
            printf(ANSI_COLOR_RED "PAT! La partie est nulle." ANSI_COLOR_RESET "\n");
            break;
        case 3: 
            printf("L'" ANSI_COLOR_GREEN "Equipe Verte (%s)" ANSI_COLOR_RESET " abandonne. L'" ANSI_COLOR_BLUE "Equipe Bleue (%s)" ANSI_COLOR_RESET " gagne!\n", joueurVert, joueurBleu);
            break;
        case 4: 
             printf("L'" ANSI_COLOR_BLUE "Equipe Bleue (%s)" ANSI_COLOR_RESET " abandonne. L'" ANSI_COLOR_GREEN "Equipe Verte (%s)" ANSI_COLOR_RESET " gagne!\n", joueurBleu, joueurVert);
            break;
    }
}

int main() {
    char joueurVert[50];
    char joueurBleu[50];
    char echiquier[TAILLE][TAILLE];
    int choixMenu;
    bool quitter = false;

    do {
        system("cls || clear");
        printf("\n--- MENU PRINCIPAL ECHECS ---\n");
        printf("1. Lancer une nouvelle partie\n");
        printf("2. Voir les regles des echecs\n");
        printf("3. Quitter\n");
        printf("Votre choix : ");
        if (scanf("%d", &choixMenu) != 1) {
            choixMenu = 0; 
        }
        viderBuffer();

        switch (choixMenu) {
            case 1:
                initialiserEchiquierEtRegles(echiquier);
                jeu(echiquier, joueurVert, joueurBleu);
                printf("\nAppuyez sur Entree pour revenir au menu...");
                getchar();
                break;
            case 2:
                system("cls || clear");
                afficherReglesEchecs();
                printf("\nAppuyez sur Entree pour revenir au menu...");
                getchar();
                break;
            case 3:
                printf("Au revoir !\n");
                quitter = true;
                break;
            default:
                printf("Choix invalide. Veuillez reessayer.\n");
                printf("\nAppuyez sur Entree pour continuer...");
                getchar();
                break;
        }
    } while (!quitter);

    return 0;
}