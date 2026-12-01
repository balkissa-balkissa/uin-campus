#pragma once

#include <string>

namespace uin {

/// Note : valeur dans [0 ; 20], immuable une fois creee.
/// C'est un objet-valeur : deux notes egales sont interchangeables.
class Note {
 public:
  /// @throws std::invalid_argument si la valeur n'est pas dans [0 ; 20]
  explicit Note(double valeur);

  [[nodiscard]] double valeur() const { return valeur_; }
  [[nodiscard]] bool estValidante() const { return valeur_ >= 10.0; }
  [[nodiscard]] std::string mention() const;

 private:
  double valeur_;
};

}  // namespace uin
