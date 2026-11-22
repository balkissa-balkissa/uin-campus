#pragma once

#include <array>
#include <string_view>

namespace uin {

// Bornes pour les notes.
inline constexpr double noteMin = 0.0;
inline constexpr double noteMax = 20.0;

// Seuil de validation d'une UE.
inline constexpr double seuilValidation = 10.0;

// Bornes pour les coefficients (pour saisie.cpp).
inline constexpr double coefficientMin = 1.0;
inline constexpr double coefficientMax = 10.0;

// Bornes pour le nombre d'UE (pour saisie.cpp).
inline constexpr int nombreUeMin = 1;
inline constexpr int nombreUeMax = 30;

enum class Mention {
    Ajourne,
    Passable,
    AssezBien,
    Bien,
    TresBien,
};

// Seuils d'accès aux mentions Passable, Assez bien, Bien et Très bien.
inline constexpr std::array seuilsMentions{10.0, 12.0, 14.0, 16.0};

static_assert(seuilsMentions.size() == 4, "Un seuil par mention au-dessus d'Ajourné");
static_assert(seuilsMentions[0] == seuilValidation,
              "La mention Passable commence au seuil de validation");

constexpr bool estNoteValide(double note)
{
    return note >= noteMin && note <= noteMax;
}

// Mention en fonction de la moyenne.
[[nodiscard]] Mention mentionPour(double moyenne);

// Libellé français d'une mention.
[[nodiscard]] std::string_view libelle(Mention mention);

} // namespace uin
