#include <iostream>
#include <memory>

#include "Group.h"
#include "Photo.h"
#include "Video.h"
#include "MediaManager.h"

#define LOCAL_TEST   // commente cette ligne pour utiliser server.cpp

int main() {

#ifdef LOCAL_TEST

    MediaManager manager;

    auto p1 = manager.createPhoto("photo1", "photo.jpg", 48.8, 2.3);
    auto v1 = manager.createVideo("video1", "video.mp4", 120);

    auto group = manager.createGroup("vacances");
    group->push_back(p1);
    group->push_back(v1);

    std::cout << "\n--- Test local ---\n";
    manager.printGroup("vacances");
    manager.playMultimedia("video1");

    manager.save("data.txt");
    // On libère les anciennes références locales
    p1.reset();
    v1.reset();
    manager.load("data.txt");


    std::cout << "\n--- Après reload ---\n";
    manager.printGroup("vacances");

#else

    std::cout << "Use server.cpp for network version.\n";

#endif

    return 0;
}
