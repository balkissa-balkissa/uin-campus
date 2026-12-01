#include "uincampus/etudiant.hpp"

#include "uincampus/regles.hpp"

#include <cassert>
#include <format>
#include <stdexcept>
#include <utility>

namespace uin {

Etudiant::Etudiant(std::string matricule, std::string nom, std::string prenom)
    : matricule_(std::move(matricule)),
      nom_(std::move(nom)),
      prenom_(std::move(prenom)) {
  if (matricule_.empty() || nom_.empty() || prenom_.empty()) {
    throw std::invalid_argument(
        "Etudiant : matricule, nom et prenom ne doivent pas etre vides");
  }
}

std::string Etudiant::nomComplet() const {
  return std::format("{} {}", prenom_, nom_);
}

void Etudiant::enregistrerResultat(UE ue, Note note) {
  for (auto& resultat : resultats_) {
    if (resultat.ue.code() == ue.code()) {
      resultat.ue = ue;
      resultat.note = note;
      return;
    }
  }
  resultats_.push_back(ResultatUE{ue, note});
}

double Etudiant::moyenne() const {
  assert(aDesResultats());
  double sommePonderee = 0.0;
  double sommeCoefficients = 0.0;
  for (const auto& resultat : resultats_) {
    sommePonderee += resultat.note.valeur() * resultat.ue.coefficient();
    sommeCoefficients += resultat.ue.coefficient();
  }
  return sommePonderee / sommeCoefficients;
}

int Etudiant::creditsObtenus() const {
  int total = 0;
  for (const auto& resultat : resultats_) {
    if (resultat.note.estValidante()) {
      total += resultat.ue.credits();
    }
  }
  return total;
}

int Etudiant::creditsInscrits() const {
  int total = 0;
  for (const auto& resultat : resultats_) {
    total += resultat.ue.credits();
  }
  return total;
}

std::string Etudiant::mention() const {
  assert(aDesResultats());
  return std::string{libelle(mentionPour(moyenne()))};
}

}  // namespace uin
