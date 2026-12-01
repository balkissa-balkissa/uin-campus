#include "uincampus/carte_campus.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

CarteCampus::CarteCampus(std::string numero, std::string matricule)
    : numero_(std::move(numero)), matricule_(std::move(matricule)) {
  if (numero_.empty() || matricule_.empty()) {
    throw std::invalid_argument(
        "CarteCampus : le numero et le matricule ne doivent pas etre vides");
  }
}

void CarteCampus::verifierOperationPossible(std::int64_t montant) const {
  if (bloquee_) {
    throw std::logic_error("CarteCampus : la carte est bloquee");
  }
  if (montant <= 0) {
    throw std::invalid_argument("CarteCampus : le montant doit etre > 0");
  }
}

void CarteCampus::recharger(std::int64_t montant) {
  verifierOperationPossible(montant);
  solde_ += montant;
  historique_.push_back(
      Operation{TypeOperation::Recharge, montant, "Recharge", solde_});
}

bool CarteCampus::payer(std::int64_t montant, std::string_view libelle) {
  verifierOperationPossible(montant);
  if (solde_ < montant) {
    return false;
  }
  solde_ -= montant;
  historique_.push_back(
      Operation{TypeOperation::Paiement, montant, std::string(libelle), solde_});
  return true;
}

}  // namespace uin
