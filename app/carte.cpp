#include "uincampus/carte_campus.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    uin::CarteCampus carte("C-000123", "UIN-2026-001");

    carte.recharger(5000);
    std::cout << "Solde : " << carte.solde() << " F\n";

    if (carte.payer(1500, "Cafeteria")) {
      std::cout << "Paiement de 1 500 F : Cafeteria\n";
    }

    if (!carte.payer(4000, "Reprographie")) {
      std::cout << "Paiement de 4 000 F refuse : solde insuffisant (" << carte.solde()
                << " F)\n";
    }

    std::cout << "Historique :\n";
    for (const auto& op : carte.historique()) {
      if (op.type == uin::TypeOperation::Recharge) {
        std::cout << "- Recharge : +" << op.montant << " F (solde : " << op.soldeApres
                  << " F)\n";
      } else {
        std::cout << "- Paiement : -" << op.montant << " F " << op.libelle
                  << " (solde : " << op.soldeApres << " F)\n";
      }
    }

    carte.bloquer();
    carte.recharger(1000);
  } catch (const std::exception& e) {
    std::cout << "Erreur : " << e.what() << '\n';
    return 1;
  }
  return 0;
}
