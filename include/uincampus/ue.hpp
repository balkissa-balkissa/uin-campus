#pragma once

#include <string>

namespace uin {

/// UE : code et intitule non vides, credits > 0, coefficient > 0.
/// C'est un objet-valeur, comme Note.
class UE {
 public:
  /// @throws std::invalid_argument si code ou intitule vide, credits <= 0 ou coefficient <= 0
  UE(std::string code, std::string intitule, int credits, double coefficient);

  [[nodiscard]] const std::string& code() const { return code_; }
  [[nodiscard]] const std::string& intitule() const { return intitule_; }
  [[nodiscard]] int credits() const { return credits_; }
  [[nodiscard]] double coefficient() const { return coefficient_; }

 private:
  std::string code_;
  std::string intitule_;
  int credits_;
  double coefficient_;
};

}  // namespace uin
