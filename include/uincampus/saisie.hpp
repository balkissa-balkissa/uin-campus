#pragma once

#include <string>

namespace uin {

// Résultat d'une lecture d'entier qui peut échouer.
struct EntierLu {
    int valeur{};
    bool valide{false};
};

// Résultat d'une lecture de réel qui peut échouer.
struct ReelLu {
    double valeur{};
    bool valide{false};
};

// Lit une ligne non vide.
std::string lireTexte(const std::string& invite);

// Lit une ligne non vide : redemande tant que la ligne est vide ou ne contient que des espaces.
// @returns {} si la saisie est interrompue (EOF)
std::string lireTexteNonVide(const std::string& invite);

// Lit un entier entre minimum et maximum inclus.
// Redemande tant que la saisie est invalide.
int lireEntier(const std::string& invite, int minimum, int maximum);

// Lit un réel entre minimum et maximum inclus.
// Accepte la virgule comme séparateur décimal.
// Redemande tant que la saisie est invalide.
double lireReel(const std::string& invite, double minimum, double maximum);

// Lit une note entre 0 et 20.
double lireNote(const std::string& invite);

// Lit un coefficient entre 1 et 10.
double lireCoefficient(const std::string& invite);

} // namespace uin
