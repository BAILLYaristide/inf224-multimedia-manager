#include "Film.h"

// Méthode utilitaire privée

void Film::copyChaptersFrom(const Film& other) {
    nbChapters = other.nbChapters;

    if (nbChapters > 0 && other.chapters != nullptr) {
        chapters = new int[nbChapters];
        for (int i = 0; i < nbChapters; ++i) {
            chapters[i] = other.chapters[i];
        }
    } else {
        chapters = nullptr;
        nbChapters = 0;
    }
}

// Constructeurs

Film::Film(const std::string& name,
           const std::string& filename,
           int duration)
    : Video(name, filename, duration),
      chapters(nullptr),
      nbChapters(0)
{
}


// Constructeur de copie (deep copy)
Film::Film(const Film& other)
    : Video(other)   // copie la partie Video (nom, filename, duration)
{
    copyChaptersFrom(other);
}

// Destructeur

Film::~Film() {
    delete[] chapters;
    chapters = nullptr;
    nbChapters = 0;
}

// Opérateur d’affectation

Film& Film::operator=(const Film& other) {
    if (this != &other) {            // protection auto-affectation
        // Copier d'abord la partie Video
        Video::operator=(other);

        // Libérer les anciens chapitres
        delete[] chapters;
        chapters = nullptr;
        nbChapters = 0;

        // Copier les chapitres de other
        copyChaptersFrom(other);
    }
    return *this;
}

// Setter chapitres

void Film::setChapters(const int* chapters, int nbChapters) {
    // Nettoyer l'ancien tableau
    delete[] this->chapters;
    this->chapters = nullptr;
    this->nbChapters = 0;

    if (nbChapters > 0 && chapters != nullptr) {
        this->nbChapters = nbChapters;
        this->chapters = new int[nbChapters];
        for (int i = 0; i < nbChapters; ++i) {
            this->chapters[i] = chapters[i];
        }
    }
}

// Affichage

void Film::print(std::ostream& os) const {
    // Affiche d’abord la partie Video
    Video::print(os);

    // Puis les chapitres
    os << "  chapters: [ ";
    for (int i = 0; i < nbChapters; ++i) {
        os << chapters[i] << " ";
    }
    os << "]" << std::endl;
}

// Sérialisation

void Film::write(std::ostream& os) const {

    os << "Film\n";
    os << name << "\n";
    os << filename << "\n";
    os << getDuration() << "\n";

    os << nbChapters << "\n";

    for (int i = 0; i < nbChapters; ++i) {
        os << chapters[i] << " ";
    }
    os << "\n";
}
