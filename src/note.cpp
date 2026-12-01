#include "uincampus/note.hpp"

#include "uincampus/regles.hpp"

#include <stdexcept>

namespace uin {

Note::Note(double valeur) : valeur_(valeur) {
  if (valeur < 0.0 || valeur > 20.0) {
    throw std::invalid_argument("Note : la valeur doit etre dans [0 ; 20]");
  }
}

std::string Note::mention() const {
  return std::string{libelle(mentionPour(valeur_))};
}

}  // namespace uin
