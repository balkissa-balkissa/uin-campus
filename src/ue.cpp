#include "uincampus/ue.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

UE::UE(std::string code, std::string intitule, int credits, double coefficient)
    : code_(std::move(code)),
      intitule_(std::move(intitule)),
      credits_(credits),
      coefficient_(coefficient) {
  if (code_.empty() || intitule_.empty()) {
    throw std::invalid_argument("UE : le code et l'intitule ne doivent pas etre vides");
  }
  if (credits <= 0) {
    throw std::invalid_argument("UE : les credits doivent etre > 0");
  }
  if (coefficient <= 0.0) {
    throw std::invalid_argument("UE : le coefficient doit etre > 0");
  }
}

}  // namespace uin
