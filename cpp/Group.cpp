#include "Group.h"

// Constructeur
Group::Group(const std::string& name) : name_(name) {}

// Accesseur
const std::string& Group::getName() const {
    return name_;
}

// Affichage

void Group::print(std::ostream& os) const {
    os << "Group: " << name_ << " (" << this->size() << " elements)" << std::endl;

    int i = 0;
    for (const MultimediaPtr& obj : *this) {
        os << "  [" << i << "] ";
        if (obj) {
            os << std::endl;
            obj->print(os);   
        } else {
            os << "[null]" << std::endl;
        }
        ++i;
    }

}
void Group::removeByName(const std::string& name) {

    this->remove_if([&](const MultimediaPtr& p) {

        return p && p->getName() == name;
        
    }); 

}
