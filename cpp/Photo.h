#ifndef PHOTO_H
#define PHOTO_H

#include "Multimedia.h"
#include <string>
#include <iostream>

/**
 * @brief Classe représentant une photo.
 *
 * Une Photo est un objet multimédia caractérisé par
 * une latitude et une longitude.
 *
 * Elle hérite de la classe Multimedia et redéfinit
 * les méthodes d'affichage, de lecture (play)
 * et de sérialisation.
 */

class Photo : public Multimedia {

private:
    double latitude = 0.0;
    double longitude = 0.0;

public:
    // Constructeur sans paramètres
    Photo() = default;

    // Constructeur complet
    Photo(const std::string& name,
          const std::string& filename,
          double latitude,
          double longitude)
        : Multimedia(name, filename),
          latitude(latitude),
          longitude(longitude) {}

    ~Photo() override = default;

    // Getters
    double getLatitude() const { return latitude; }
    double getLongitude() const { return longitude; }

    // Setters
    void setLatitude(double lat) { latitude = lat; }
    void setLongitude(double lon) { longitude = lon; }

    // Affichage
    void print(std::ostream& os) const override {
        os << "Photo:\n";
        Multimedia::print(os);
        os << "  latitude  : " << latitude << "\n";
        os << "  longitude : " << longitude << "\n";
    }

    // Lecture / affichage de la photo
    void play() const override {
        std::string cmd = "open \"" + filename + "\" &";
        system(cmd.c_str());
    }

    // Sérialisation
    void write(std::ostream& os) const override {
        os << "Photo\n";
        os << name << "\n";
        os << filename << "\n";
        os << latitude << " " << longitude << "\n";
    }
};

#endif
