#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/saisie.hpp"

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

void afficherLigne(const std::string& etiquette, double valeur)
{
    std::cout << std::left << std::setw(25) << etiquette << " : " << std::fixed
              << std::setprecision(2) << valeur << '\n';
}

void afficherLigne(const std::string& etiquette, int valeur)
{
    std::cout << std::left << std::setw(25) << etiquette << " : " << valeur << '\n';
}

void afficherLigne(const std::string& etiquette, const std::string& valeur)
{
    std::cout << std::left << std::setw(25) << etiquette << " : " << valeur << '\n';
}

} // namespace

int main(int argc, char* argv[])
{
    if (argc > 1 && std::string(argv[1]) == "--version") {
        std::cout << "uin-campus 0.4.0\n";
        return EXIT_SUCCESS;
    }

    std::cout << "=== Relevé d'un étudiant ===\n";
    const std::string nom = uin::lireTexte("Nom de l'étudiant : ");
    const int nombreUe =
        uin::lireEntier("Nombre d'UE (1 à 30) : ", uin::nombreUeMin, uin::nombreUeMax);

    std::vector<double> notes;
    std::vector<double> coefficients;
    notes.reserve(static_cast<std::size_t>(nombreUe));
    coefficients.reserve(static_cast<std::size_t>(nombreUe));

    for (int i = 0; i < nombreUe; ++i) {
        std::cout << "\n--- UE " << (i + 1) << " ---\n";
        const double note = uin::lireNote("Note : ");
        const double coefficient = uin::lireCoefficient("Coefficient (1 à 10) : ");
        notes.push_back(note);
        coefficients.push_back(coefficient);
    }

    const auto [mini, maxi, moySimple, ecart] = uin::calculerStatistiques(notes);
    const double moyPonderee = uin::moyenne(notes, coefficients);
    const int validees = uin::compterValidees(notes);
    const uin::Mention mention = uin::mentionPour(moyPonderee);

    std::cout << "\n=== Résultat pour " << nom << " ===\n";
    afficherLigne("Nombre d'UE", nombreUe);
    afficherLigne("Moyenne pondérée", uin::arrondir(moyPonderee, 2));
    afficherLigne("Moyenne simple", uin::arrondir(moySimple, 2));
    afficherLigne("Note min", uin::arrondir(mini, 2));
    afficherLigne("Note max", uin::arrondir(maxi, 2));
    afficherLigne("Écart-type", uin::arrondir(ecart, 2));
    afficherLigne("UE validées", validees);
    afficherLigne("Mention", std::string(uin::libelle(mention)));

    return EXIT_SUCCESS;
}
