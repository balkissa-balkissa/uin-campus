#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/saisie.hpp"

#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

namespace carnet {

void afficherMenu()
{
    std::cout << "\n=== Carnet de notes ===\n";
    std::cout << "1. Ajouter une note\n";
    std::cout << "2. Afficher les notes\n";
    std::cout << "3. Modifier une note\n";
    std::cout << "4. Supprimer une note\n";
    std::cout << "5. Trier les notes\n";
    std::cout << "6. Statistiques\n";
    std::cout << "7. Appliquer un bonus\n";
    std::cout << "0. Quitter\n";
}

void ajouterNote(std::vector<double>& notes)
{
    const double note = uin::lireNote("Note à ajouter (0 à 20) : ");
    notes.push_back(note);
    std::cout << "Note ajoutée.\n";
}

void afficherNotes(const std::vector<double>& notes)
{
    if (notes.empty()) {
        std::cout << "Aucune note.\n";
        return;
    }
    std::cout << "--- Notes (" << notes.size() << ") ---\n";
    for (std::size_t i = 0; i < notes.size(); ++i) {
        std::cout << (i + 1) << ". " << std::fixed << std::setprecision(2)
                  << notes[i] << '\n';
    }
}

void modifierNote(std::vector<double>& notes)
{
    if (notes.empty()) {
        std::cout << "Aucune note à modifier.\n";
        return;
    }
    afficherNotes(notes);
    const int numero =
        uin::lireEntier("Numéro à modifier : ", 1, static_cast<int>(notes.size()));
    const double nouvelle = uin::lireNote("Nouvelle note : ");
    notes[static_cast<std::size_t>(numero - 1)] = nouvelle;
    std::cout << "Note modifiée.\n";
}

void supprimerNote(std::vector<double>& notes)
{
    if (notes.empty()) {
        std::cout << "Aucune note à supprimer.\n";
        return;
    }
    afficherNotes(notes);
    const int numero =
        uin::lireEntier("Numéro à supprimer : ", 1, static_cast<int>(notes.size()));
    notes.erase(notes.begin() + (numero - 1));
    std::cout << "Note supprimée.\n";
}

void trierNotes(std::vector<double>& notes)
{
    if (notes.empty()) {
        std::cout << "Aucune note à trier.\n";
        return;
    }
    std::cout << "1. Croissant\n2. Décroissant\n";
    const int choix = uin::lireEntier("Choix : ", 1, 2);
    if (choix == 1) {
        std::ranges::sort(notes, [](double a, double b) { return a < b; });
    } else {
        std::ranges::sort(notes, [](double a, double b) { return a > b; });
    }
    std::cout << "Notes triées.\n";
    afficherNotes(notes);
}

void afficherStatistiques(const std::vector<double>& notes)
{
    if (notes.empty()) {
        std::cout << "Aucune note.\n";
        return;
    }
    const auto [mini, maxi, moy, ecart] = uin::calculerStatistiques(notes);
    const int validees = uin::compterValidees(notes);
    const uin::Mention mention = uin::mentionPour(moy);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Min : " << mini << '\n';
    std::cout << "Max : " << maxi << '\n';
    std::cout << "Moyenne : " << moy << '\n';
    std::cout << "Écart-type : " << ecart << '\n';
    std::cout << "Admis : " << validees << " / " << notes.size() << '\n';
    std::cout << "Mention : " << uin::libelle(mention) << '\n';
}

// Fonction pure : aucun cout / cin ici, juste le calcul.
[[nodiscard]] std::vector<double> bonusApplique(const std::vector<double>& notes,
                                                double bonus)
{
    std::vector<double> resultat = notes;
    std::ranges::transform(resultat, resultat.begin(),
                           [bonus](double n) {
                               return std::min(uin::noteMax,
                                               std::max(uin::noteMin, n + bonus));
                           });
    return resultat;
}

void appliquerBonus(std::vector<double>& notes)
{
    if (notes.empty()) {
        std::cout << "Aucune note.\n";
        return;
    }
    const double bonus = uin::lireReel("Bonus à ajouter (-5 à 5) : ", -5.0, 5.0);
    notes = bonusApplique(notes, bonus);
    std::cout << "Bonus appliqué.\n";
    afficherNotes(notes);
}

} // namespace carnet

int main()
{
    std::vector<double> notes;

    while (true) {
        carnet::afficherMenu();
        const int choix = uin::lireEntier("Choix (0 à 7) : ", 0, 7);
        if (choix == 0) {
            std::cout << "Au revoir !\n";
            break;
        }
        switch (choix) {
            case 1: carnet::ajouterNote(notes); break;
            case 2: carnet::afficherNotes(notes); break;
            case 3: carnet::modifierNote(notes); break;
            case 4: carnet::supprimerNote(notes); break;
            case 5: carnet::trierNotes(notes); break;
            case 6: carnet::afficherStatistiques(notes); break;
            case 7: carnet::appliquerBonus(notes); break;
            default: break;
        }
    }
    return EXIT_SUCCESS;
}
