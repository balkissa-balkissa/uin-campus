#include "uincampus/etudiant.hpp"
#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/saisie.hpp"
#include "uincampus/ue.hpp"
#include "uincampus/version.hpp"

#include <cstdlib>
#include <exception>
#include <format>
#include <iostream>
#include <string>
#include <string_view>

void afficherReleve(const uin::Etudiant& etudiant) {
  std::cout << "Releve : " << etudiant.nomComplet() << " (" << etudiant.matricule() << ")\n";
  std::cout << "UE | Note | Credits | Coefficient\n";
  for (const auto& resultat : etudiant.resultats()) {
    std::cout << std::format("{} | {:.2f} | {} | {:.2f}\n", resultat.ue.code(),
                             resultat.note.valeur(), resultat.ue.credits(),
                             resultat.ue.coefficient());
  }
  std::cout << std::format("Moyenne : {:.2f} ({})\n", etudiant.moyenne(), etudiant.mention());
  std::cout << std::format("Credits obtenus : {} / {}\n", etudiant.creditsObtenus(),
                           etudiant.creditsInscrits());
}

uin::UE saisirUE(int numero) {
  std::cout << "UE " << numero << '\n';
  std::string code = uin::lireTexteNonVide(" Code (ex. INF101) : ");
  std::string intitule = uin::lireTexteNonVide(" Intitule : ");
  int credits = uin::lireEntier(" Credits : ", 1, 30);
  double coefficient = uin::lireCoefficient(" Coefficient : ");
  return uin::UE{code, intitule, credits, coefficient};
}

int main(int argc, char* argv[]) {
  try {
    if (argc > 1) {
      std::string_view arg{argv[1]};
      if (arg == "--version") {
        std::cout << "uin-campus " << uin::version() << '\n';
        return EXIT_SUCCESS;
      }
      if (arg == "--aide" || arg == "--help") {
        std::cout << "Usage : uin-campus [--version | --aide]\nSaisissez votre matricule, nom, prenom, puis vos UE.\n";
        return EXIT_SUCCESS;
      }
      std::cout << "Option inconnue : " << arg << '\n';
      return EXIT_FAILURE;
    }
    std::string matricule = uin::lireTexteNonVide("Matricule : ");
    std::string nom = uin::lireTexteNonVide("Nom : ");
    std::string prenom = uin::lireTexteNonVide("Prenom : ");
    uin::Etudiant etudiant{matricule, nom, prenom};
    int nbUE = uin::lireEntier("Nombre d'UE (1-30) : ", 1, 30);
    for (int i = 1; i <= nbUE; ++i) {
      uin::UE ue = saisirUE(i);
      double valeur = uin::lireNote(" Note : ");
      etudiant.enregistrerResultat(ue, uin::Note{valeur});
    }
    afficherReleve(etudiant);
  } catch (const std::exception& e) {
    std::cout << "Erreur : " << e.what() << '\n';
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
