#ifndef MULTIMEDIA_H
#define MULTIMEDIA_H

#include <string>
#include <iostream>
#include <memory>

/**
 * @brief Classe de base représentant un objet multimédia.
 *
 * Cette classe abstraite définit les attributs et comportements communs
 * à tous les objets multimédia (photo, vidéo, film, etc.).
 *
 * Elle contient le nom de l'objet et le nom du fichier associé.
 * Les classes dérivées doivent implémenter la méthode play().
 */

class Multimedia {

protected:
    std::string name;
    std::string filename;

public:
    // Constructeurs
    Multimedia();
    Multimedia(const std::string& name, const std::string& filename);

    // Destructeur VIRTUEL (important pour le polymorphisme)
    virtual ~Multimedia();

    // Getters / setters
    std::string getName() const;
    std::string getFilename() const;
    void setName(const std::string& name);
    void setFilename(const std::string& filename);

    // Affichage
    virtual void print(std::ostream& os) const;

    // Méthode abstraite → rend la classe abstraite
    virtual void play() const = 0;

    // Sérialisation (chaque sous-classe doit écrire ses données)
    virtual void write(std::ostream& os) const = 0;

    // Désérialisation (factory)
    static std::shared_ptr<Multimedia> read(std::istream& is);
};

#endif // MULTIMEDIA_H
