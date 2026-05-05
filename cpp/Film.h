#ifndef FILM_H
#define FILM_H

#include "Video.h"
#include <string>
#include <iostream>

/**
 * @brief Classe représentant un film.
 *
 * Un Film est une spécialisation de la classe Video.
 * Il possède en plus un tableau dynamique représentant
 * les durées de ses chapitres.
 *
 * Cette classe illustre la gestion de mémoire dynamique
 * (Rule of Three) et la copie profonde (deep copy).
 */

class Film : public Video {
private:
    int* chapters = nullptr;  // tableau dynamique des durées
    int  nbChapters = 0;      // nombre de chapitres

    // petite fonction utilitaire pour factoriser la copie
    void copyChaptersFrom(const Film& other);

public:
    // Constructeur par défaut
    Film() = default;

    // Constructeur complet
    Film(const std::string& name,
     const std::string& filename,
     int duration);

    // Rule of 3 :
    // 1) destructeur
    ~Film() override;

    // 2) constructeur de copie
    Film(const Film& other);

    // 3) opérateur d’affectation
    Film& operator=(const Film& other);

    // Setter pour changer les chapitres
    void setChapters(const int* chapters, int nbChapters);

    // Getters
    const int* getChapters() const { return chapters; }
    int getNbChapters() const { return nbChapters; }

    // Affichage
    void print(std::ostream& os) const override;

    // Sérialisation
    void write(std::ostream& os) const override;
};

#endif // FILM_H
