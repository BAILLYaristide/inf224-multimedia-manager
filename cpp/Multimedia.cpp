#include "Multimedia.h"
#include "Photo.h"
#include "Video.h"
#include "Film.h"

#include <memory>
#include <sstream>

// Constructeur par défaut
Multimedia::Multimedia() : name(""), filename("") {}

// Constructeur avec paramètres
Multimedia::Multimedia(const std::string& name,
                       const std::string& filename)
    : name(name), filename(filename) {}

// Destructeur
Multimedia::~Multimedia() {
    std::cout << "Destroy Multimedia: " << name << std::endl;
}

// Getters
std::string Multimedia::getName() const { return name; }
std::string Multimedia::getFilename() const { return filename; }

// Setters
void Multimedia::setName(const std::string& name) {
    this->name = name;
}

void Multimedia::setFilename(const std::string& filename) {
    this->filename = filename;
}

// Affichage
void Multimedia::print(std::ostream& os) const {
    os << "Multimedia object:\n";
    os << "  name     : " << name << "\n";
    os << "  filename : " << filename << "\n";
}

// Factory de désérialisation
std::shared_ptr<Multimedia> Multimedia::read(std::istream& is) {

    std::string type;
    if (!std::getline(is, type))
        return nullptr;

    if (type == "Photo") {

        std::string name, filename;
        double lat, lon;

        std::getline(is, name);
        std::getline(is, filename);
        is >> lat >> lon;
        is.ignore();

        return std::make_shared<Photo>(name, filename, lat, lon);
    }

    else if (type == "Video") {

        std::string name, filename;
        int duration;

        std::getline(is, name);
        std::getline(is, filename);
        is >> duration;
        is.ignore();

        return std::make_shared<Video>(name, filename, duration);
    }

    else if (type == "Film") {

    std::string name, filename;
    int duration;

    std::getline(is, name);
    std::getline(is, filename);
    is >> duration;
    is.ignore();

    int nbChapters;
    is >> nbChapters;
    is.ignore();

    int* chapters = nullptr;

    if (nbChapters > 0) {
        chapters = new int[nbChapters];
        for (int i = 0; i < nbChapters; ++i) {
            is >> chapters[i];
        }
        is.ignore();
    }

    auto film = std::make_shared<Film>(name, filename, duration);
    film->setChapters(chapters, nbChapters);

    delete[] chapters;

    return film;
}


    return nullptr;
}
