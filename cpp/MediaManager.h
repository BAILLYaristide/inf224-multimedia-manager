#ifndef MEDIAMANAGER_H
#define MEDIAMANAGER_H

#include <map>
#include <memory>
#include <string>

#include "Multimedia.h"
#include "Photo.h"
#include "Video.h"
#include "Film.h"
#include "Group.h"

using MultimediaPtr = std::shared_ptr<Multimedia>;
using GroupPtr = std::shared_ptr<Group>;

/**
 * @brief Classe responsable de la gestion centralisée
 *        des objets multimédia et des groupes.
 *
 * MediaManager assure la cohérence des données en
 * stockant tous les objets et groupes dans des tables
 * associatives (std::map).
 *
 * Il permet de créer, rechercher, afficher, jouer,
 * sauvegarder et charger les objets multimédia.
 *
 * Cette classe centralise la gestion mémoire
 * et empêche la création incohérente d'objets.
 */


class MediaManager {

private:
    std::map<std::string, MultimediaPtr> multimediaTable;
    std::map<std::string, GroupPtr> groupTable;

public:
    MediaManager() = default;

    MultimediaPtr getMultimedia(const std::string& name) const;
    GroupPtr getGroup(const std::string& name) const;

    // Création des objets
    MultimediaPtr createPhoto(const std::string& name,
                              const std::string& filename,
                              double latitude,
                              double longitude);

    MultimediaPtr createVideo(const std::string& name,
                              const std::string& filename,
                              int duration);

    MultimediaPtr createFilm(const std::string& name,
                             const std::string& filename,
                             int duration);

    GroupPtr createGroup(const std::string& name);

    // Recherche
    void printMultimedia(const std::string& name) const;
    void printGroup(const std::string& name) const;

    void playMultimedia(const std::string& name) const;

    // Sérialisation
    void save(const std::string& filename) const;
    void load(const std::string& filename);

};

#endif
