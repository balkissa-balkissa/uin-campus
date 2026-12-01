#pragma once

#include "uincampus/note.hpp"
#include "uincampus/ue.hpp"

#include <string>
#include <vector>

namespace uin {

struct ResultatUE {
  UE ue;
  Note note;
};

/// Etudiant : matricule, nom, prenom non vides ; au plus un resultat par UE.
/// Un etudiant qui a des resultats a une moyenne definie.
class Etudiant {
 public:
  /// @throws std::invalid_argument si matricule, nom ou prenom vide
  Etudiant(std::string matricule, std::string nom, std::string prenom);

  [[nodiscard]] const std::string& matricule() const { return matricule_; }
  [[nodiscard]] const std::string& nom() const { return nom_; }
  [[nodiscard]] const std::string& prenom() const { return prenom_; }
  [[nodiscard]] std::string nomComplet() const;

  /// Remplace le resultat si l'UE existe deja (meme code), sinon l'ajoute.
  void enregistrerResultat(UE ue, Note note);

  [[nodiscard]] const std::vector<ResultatUE>& resultats() const { return resultats_; }
  [[nodiscard]] bool aDesResultats() const { return !resultats_.empty(); }

  /// @pre aDesResultats()
  [[nodiscard]] double moyenne() const;
  [[nodiscard]] int creditsObtenus() const;
  [[nodiscard]] int creditsInscrits() const;
  /// @pre aDesResultats()
  [[nodiscard]] std::string mention() const;

 private:
  std::string matricule_;
  std::string nom_;
  std::string prenom_;
  std::vector<ResultatUE> resultats_;
};

}  // namespace uin
