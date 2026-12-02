#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// Fonction pour afficher la grille de morpion
void afficherGrille(const vector<char>& grille) {
    cout << endl;
    cout << " " << grille[0] << " | " << grille[1] << " | " << grille[2] << endl;
    cout << "---+---+---" << endl;
    cout << " " << grille[3] << " | " << grille[4] << " | " << grille[5] << endl;
    cout << "---+---+---" << endl;
    cout << " " << grille[6] << " | " << grille[7] << " | " << grille[8] << endl;
    cout << endl;
}

// Fonction pour verifier si un joueur a gagne
bool aGagne(const vector<char>& grille, char symbole) {
    // Verification des 3 lignes
    if (grille[0] == symbole && grille[1] == symbole && grille[2] == symbole) return true;
    if (grille[3] == symbole && grille[4] == symbole && grille[5] == symbole) return true;
    if (grille[6] == symbole && grille[7] == symbole && grille[8] == symbole) return true;

    // Verification des 3 colonnes
    if (grille[0] == symbole && grille[3] == symbole && grille[6] == symbole) return true;
    if (grille[1] == symbole && grille[4] == symbole && grille[7] == symbole) return true;
    if (grille[2] == symbole && grille[5] == symbole && grille[8] == symbole) return true;

    // Verification des 2 diagonales
    if (grille[0] == symbole && grille[4] == symbole && grille[8] == symbole) return true;
    if (grille[2] == symbole && grille[4] == symbole && grille[6] == symbole) return true;

    return false;
}

int main() {
    srand(time(0));

    // Declaration et initialisation du vecteur de 9 cases
    vector<char> grille = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    int mode;
    int choix;
    int tours = 0;
    char joueur = 'X';
    bool fin = false;

    cout << " JEU DU MORPION (TIC-TAC-TOE)" << endl;
    cout<< "Choisissez : "<<endl;
    cout << "1. Jouer a 2 joueurs" << endl;
    cout << "2. Jouer contre l'ordinateur" << endl;
    cout << "Votre choix : ";
    cin >> mode;

    while (fin == false) {
        afficherGrille(grille);

        // Tour de l'ordinateur (mode 2 et joueur 'O')
        if (mode == 2 && joueur == 'O') {
            choix = (rand() % 9) + 1;
            while (grille[choix - 1] == 'X' || grille[choix - 1] == 'O') {
                choix = (rand() % 9) + 1;
            }
            cout << "L'ordinateur joue en case " << choix << endl;
        }
        // Tour d'un joueur humain
        else {
            cout << "Joueur " << joueur << ", choisissez une case (1 a 9) : ";
            cin >> choix;

            while (choix < 1 || choix > 9 || grille[choix - 1] == 'X' || grille[choix - 1] == 'O') {
                cout << "Case invalide ou deja prise ! Reessayez : ";
                cin >> choix;
            }
        }

        // Mise a jour de la case dans le vecteur
        grille[choix - 1] = joueur;
        tours++;

        // Verification de victoire
        if (aGagne(grille, joueur) == true) {
            afficherGrille(grille);
            if (mode == 2 && joueur == 'O') {
                cout << "L'ordinateur a gagne !" << endl;
            } else {
                cout << "Bravo ! Le joueur " << joueur << " a gagne !" << endl;
            }
            fin = true;
        }
        // Verification d'egalite
        else if (tours == 9) {
            afficherGrille(grille);
            cout << "Match nul !" << endl;
            fin = true;
        }
        // Changement de joueur
        else {
            if (joueur == 'X') {
                joueur = 'O';
            } else {
                joueur = 'X';
            }
        }
    }

    return 0;
}
