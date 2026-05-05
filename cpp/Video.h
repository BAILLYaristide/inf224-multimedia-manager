#ifndef VIDEO_H
#define VIDEO_H

#include "Multimedia.h"
#include <iostream>
#include <string>

/**
 * @brief Classe représentant une vidéo.
 *
 * Une Video est un objet multimédia possédant
 * une durée exprimée en secondes.
 *
 * Elle hérite de la classe Multimedia et redéfinit
 * les méthodes d'affichage, de lecture (play)
 * et de sérialisation.
 */

class Video : public Multimedia {

private:
    int duration = 0;   // en secondes

public:
    Video() = default;

    Video(const std::string& name,
          const std::string& filename,
          int duration)
        : Multimedia(name, filename), duration(duration) {}

    int getDuration() const { return duration; }
    void setDuration(int d) { duration = d; }

    void print(std::ostream& os) const override {
        os << "Video:\n";
        Multimedia::print(os);
        os << "  duration : " << duration << " sec\n";
    }

    void play() const override {
        std::string cmd = "mpv \"" + filename + "\" &";
        system(cmd.c_str());
    }

    // Sérialisation
    void write(std::ostream& os) const override {
        os << "Video\n";
        os << name << "\n";
        os << filename << "\n";
        os << duration << "\n";
    }
};

#endif
