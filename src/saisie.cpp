#include "uincampus/saisie.hpp"

#include "uincampus/regles.hpp"

#include <algorithm>
#include <charconv>
#include <iostream>

namespace uin {
namespace {

EntierLu lireEntierBrut(const std::string& texte)
{
    EntierLu resultat;
    const auto [ptr, ec] =
        std::from_chars(texte.data(), texte.data() + texte.size(), resultat.valeur);
    resultat.valide = (ec == std::errc{} && ptr == texte.data() + texte.size());
    return resultat;
}

ReelLu lireReelBrut(const std::string& texte)
{
    std::string copie = texte;
    std::replace(copie.begin(), copie.end(), ',', '.');

    ReelLu resultat;
    const auto [ptr, ec] =
        std::from_chars(copie.data(), copie.data() + copie.size(), resultat.valeur);
    resultat.valide = (ec == std::errc{} && ptr == copie.data() + copie.size());
    return resultat;
}

} // namespace

std::string lireTexte(const std::string& invite)
{
    while (true) {
        std::cout << invite;
        std::string ligne;
        std::getline(std::cin, ligne);
        if (!ligne.empty() &&
            ligne.find_first_not_of(" \t\r\n") != std::string::npos) {
            return ligne;
        }
        std::cout << "Saisie vide, recommence.\n";
    }
}

int lireEntier(const std::string& invite, int minimum, int maximum)
{
    while (true) {
        const std::string texte = lireTexte(invite);
        const EntierLu lu = lireEntierBrut(texte);
        if (!lu.valide) {
            std::cout << "Entier invalide, recommence.\n";
            continue;
        }
        if (lu.valeur < minimum || lu.valeur > maximum) {
            std::cout << "Hors intervalle [" << minimum << ", " << maximum
                      << "], recommence.\n";
            continue;
        }
        return lu.valeur;
    }
}

double lireReel(const std::string& invite, double minimum, double maximum)
{
    while (true) {
        const std::string texte = lireTexte(invite);
        const ReelLu lu = lireReelBrut(texte);
        if (!lu.valide) {
            std::cout << "Nombre invalide, recommence.\n";
            continue;
        }
        if (lu.valeur < minimum || lu.valeur > maximum) {
            std::cout << "Hors intervalle [" << minimum << ", " << maximum
                      << "], recommence.\n";
            continue;
        }
        return lu.valeur;
    }
}

double lireNote(const std::string& invite)
{
    return lireReel(invite, noteMin, noteMax);
}

double lireCoefficient(const std::string& invite)
{
    return lireReel(invite, coefficientMin, coefficientMax);
}

} // namespace uin

std::string uin::lireTexteNonVide(const std::string& invite) {
  while (true) {
    std::string ligne = uin::lireTexte(invite);
    if (std::cin.eof()) {
      return {};
    }
    if (ligne.find_first_not_of(" \t") != std::string::npos) {
      return ligne;
    }
    std::cout << " Ce champ est obligatoire.\n";
  }
}
