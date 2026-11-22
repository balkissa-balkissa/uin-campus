#include <cassert>
#include <cstddef>
#include <print>
#include <vector>

struct TableauDynamique {
    double* donnees{nullptr};
    std::size_t taille{0};
    std::size_t capacite{0};
};

void ajouter(TableauDynamique& t, double valeur)
{
    if (t.taille == t.capacite) {
        const std::size_t nouvelleCapacite = t.capacite == 0 ? 4 : t.capacite * 2;
        double* nouveau = new double[nouvelleCapacite];
        for (std::size_t i{0}; i < t.taille; ++i) {
            nouveau[i] = t.donnees[i];
        }
        delete[] t.donnees;
        t.donnees = nouveau;
        t.capacite = nouvelleCapacite;
    }
    t.donnees[t.taille] = valeur;
    ++t.taille;
}

void liberer(TableauDynamique& t)
{
    delete[] t.donnees;
    t.donnees = nullptr;
    t.taille = 0;
    t.capacite = 0;
}

double& element(TableauDynamique& t, std::size_t i)
{
    assert(i < t.taille && "element() : indice hors bornes");
    return t.donnees[i];
}

int main()
{
    // Partie A - Tableau à la main
    TableauDynamique notes;
    for (int i{0}; i < 10; ++i) {
        ajouter(notes, 10.0 + i);
        std::println("ajout {} : taille = {}, capacite = {}", 10.0 + i, notes.taille, notes.capacite);
    }
    std::println("premier = {}, dernier = {}", element(notes, 0), element(notes, 9));

    // Partie B - Piege de la copie (a tester en decommentant) :
    // TableauDynamique copie = notes; // copie membre par membre : meme adresse !
    // liberer(copie); // double-free quand on libere notes apres
    liberer(notes);

    // Partie C - Avec std::vector : copie profonde, liberation automatique
    std::vector<double> notesVector;
    for (int i{0}; i < 10; ++i) {
        notesVector.push_back(10.0 + i);
    }
    std::vector<double> copieVector = notesVector; // vraie copie
    copieVector[0] = 0.0;
    std::println("vector : taille = {}, capacite = {}", notesVector.size(), notesVector.capacity());
    std::println("vector original[0] = {} (pas touche par la copie)", notesVector[0]);
    std::println("vector copie[0] = {}", copieVector[0]);

    return 0;
}
