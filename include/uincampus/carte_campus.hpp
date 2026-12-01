#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

enum class TypeOperation { Recharge, Paiement };

struct Operation {
  TypeOperation type;
  std::int64_t montant;
  std::string libelle;
  std::int64_t soldeApres;
};

/// Carte de campus : numero et matricule non vides ; solde jamais negatif.
/// Le solde est egal a la somme des recharges moins la somme des paiements.
class CarteCampus {
 public:
  /// @throws std::invalid_argument si le numero ou le matricule est vide
  CarteCampus(std::string numero, std::string matricule);

  [[nodiscard]] const std::string& numero() const { return numero_; }
  [[nodiscard]] const std::string& matricule() const { return matricule_; }
  [[nodiscard]] std::int64_t solde() const { return solde_; }
  [[nodiscard]] bool estBloquee() const { return bloquee_; }
  [[nodiscard]] const std::vector<Operation>& historique() const { return historique_; }

  /// @throws std::invalid_argument si le montant est <= 0
  /// @throws std::logic_error si la carte est bloquee
  void recharger(std::int64_t montant);

  /// @throws std::invalid_argument si le montant est <= 0
  /// @throws std::logic_error si la carte est bloquee
  [[nodiscard]] bool payer(std::int64_t montant, std::string_view libelle);

  void bloquer() { bloquee_ = true; }
  void debloquer() { bloquee_ = false; }

 private:
  /// @throws std::logic_error si la carte est bloquee
  /// @throws std::invalid_argument si le montant est <= 0
  void verifierOperationPossible(std::int64_t montant) const;

  std::string numero_;
  std::string matricule_;
  std::int64_t solde_{0};
  std::vector<Operation> historique_;
  bool bloquee_{false};
};

}  // namespace uin
