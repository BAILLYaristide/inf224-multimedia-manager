#ifndef GROUP_H
#define GROUP_H

#include <list>
#include <string>
#include <iostream>
#include <memory>

#include "Multimedia.h"

using MultimediaPtr = std::shared_ptr<Multimedia>;

/**
 * @brief Classe représentant un groupe d'objets multimédia.
 *
 * Un Group contient une liste d'objets multimédia
 * (via des smart pointers) permettant de regrouper
 * plusieurs photos, vidéos ou films.
 *
 * Un même objet peut appartenir à plusieurs groupes.
 * La mémoire est gérée automatiquement grâce aux shared_ptr.
 */


class Group : public std::list<MultimediaPtr> {
private:
    std::string name_;

public:
    Group(const std::string& name);

    const std::string& getName() const;

    void print(std::ostream& os) const;

    void removeByName(const std::string& name);
};

#endif // GROUP_H
