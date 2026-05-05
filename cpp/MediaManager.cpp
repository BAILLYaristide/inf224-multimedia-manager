#include "MediaManager.h"

#include <iostream>
#include <fstream>
#include <stdexcept>


// Création Photo

MultimediaPtr MediaManager::createPhoto(const std::string& name,
                                        const std::string& filename,
                                        double latitude,
                                        double longitude)
{
    if (multimediaTable.find(name) != multimediaTable.end()) {
        throw std::runtime_error("Multimedia with this name already exists.");
    }

    auto photo = std::make_shared<Photo>(name, filename, latitude, longitude);
    multimediaTable[name] = photo;
    return photo;
}


// Création Video

MultimediaPtr MediaManager::createVideo(const std::string& name,
                                        const std::string& filename,
                                        int duration)
{
    if (multimediaTable.find(name) != multimediaTable.end()) {
        throw std::runtime_error("Multimedia with this name already exists.");
    }

    auto video = std::make_shared<Video>(name, filename, duration);
    multimediaTable[name] = video;
    return video;
}


// Création Film

MultimediaPtr MediaManager::createFilm(const std::string& name,
                                       const std::string& filename,
                                       int duration)
{
    if (multimediaTable.find(name) != multimediaTable.end()) {
        throw std::runtime_error("Multimedia with this name already exists.");
    }

    auto film = std::make_shared<Film>(name, filename, duration);
    multimediaTable[name] = film;
    return film;
}


// Création Groupe

GroupPtr MediaManager::createGroup(const std::string& name)
{
    if (groupTable.find(name) != groupTable.end()) {
        throw std::runtime_error("Group with this name already exists.");
    }

    auto group = std::make_shared<Group>(name);
    groupTable[name] = group;
    return group;
}


// Accesseurs utiles (serveur)

MultimediaPtr MediaManager::getMultimedia(const std::string& name) const
{
    auto it = multimediaTable.find(name);
    if (it != multimediaTable.end())
        return it->second;

    return nullptr;
}

GroupPtr MediaManager::getGroup(const std::string& name) const
{
    auto it = groupTable.find(name);
    if (it != groupTable.end())
        return it->second;

    return nullptr;
}


// Affichage

void MediaManager::printMultimedia(const std::string& name) const
{
    auto obj = getMultimedia(name);

    if (obj)
        obj->print(std::cout);
    else
        std::cout << "Multimedia not found.\n";
}

void MediaManager::printGroup(const std::string& name) const
{
    auto grp = getGroup(name);

    if (grp)
        grp->print(std::cout);
    else
        std::cout << "Group not found.\n";
}


// Lecture / Play

void MediaManager::playMultimedia(const std::string& name) const
{
    auto obj = getMultimedia(name);

    if (obj)
        obj->play();
    else
        std::cout << "Multimedia not found.\n";
}


// Sérialisation

void MediaManager::save(const std::string& filename) const
{
    std::ofstream file(filename);

    if (!file) {
        throw std::runtime_error("Cannot open file for writing.");
    }

    for (const auto& pair : multimediaTable) {
        pair.second->write(file);
    }

    file.close();
}


void MediaManager::load(const std::string& filename)
{
    std::ifstream file(filename);

    if (!file) {
        throw std::runtime_error("Cannot open file for reading.");
    }

    multimediaTable.clear();
    groupTable.clear();   // ← AJOUT IMPORTANT

    while (true) {
        auto obj = Multimedia::read(file);

        if (!obj)
            break;

        multimediaTable[obj->getName()] = obj;
    }

    file.close();
}

