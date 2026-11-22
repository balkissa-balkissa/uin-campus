#pragma once

#include <string_view>

namespace uin {

// Bornes pour les notes.
inline constexpr double noteMin = 0.0;
inline constexpr double noteMax = 20.0;

// Seuil de validation d'une UE.
inline constexpr double seuilValidation = 10.0;

// Bornes pour les coefficients.
inline constexpr double coefficientMin = 1.0;
inline constexpr double coefficientMax = 10.0;

// Bornes pour le nombre d'UE.
inline constexpr int nombreUeMin = 1;
inline constexpr int nombreUeMax = 30;

enum class Mention {
    Ajourne,
    Passable,
    AssezBien,
    Bien,
    TresBien,
};

// Mention en fonction de la moyenne.
[[nodiscard]] Mention mentionPour(double moyenne);

// Libellé français d'une mention.
[[nodiscard]] std::string_view libelle(Mention mention);

} // namespace uin
