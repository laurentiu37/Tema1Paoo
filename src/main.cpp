#include <iostream>
#include <vector>
#include "Photo.hpp"

// Functie care returneaza o fotografie mare prin valoare (activeaza optimizarea prin mutare)
Photo loadLargePhoto(const std::string& name) {
    Photo p(200, 120, name, 10);
    // Deseneaza o linie diagonala
    for (int i = 0; i < std::min(p.width(), p.height()); ++i) {
        p.setPixel(i, i, 255);
    }
    return p; // va folosi semantica de mutare (NRVO sau mutare)
}

int main() {
    std::cout << "== GalleryApp proof-of-life ==\n";

    // Fotografia originala
    Photo original(50, 30, "Avatar", 20);
    original.setPixel(4, 2, 255);
    original.printPreview(6);

    // Exemplu de copiere: cream o copie profunda si modificam doar copia
    Photo copy = original; // copy-ctor (deep)
    copy.setPixel(4, 2, 0); // modifica doar copia
    std::cout << "\nAfter modifying the COPY, previews differ (deep copy works):\n";
    std::cout << "Original:\n"; original.printPreview(6);
    std::cout << "Copy:\n";     copy.printPreview(6);

    // Exemplu de mutare: incarcam o fotografie mare si o mutam in galerie pentru a evita copierea profunda
    std::vector<Photo> gallery;
    gallery.reserve(3);
    gallery.push_back(loadLargePhoto("Panorama")); // se va face mutare
    gallery.emplace_back(80, 40, "Logo", 0);       // se construieste direct in vector

    // Demonstram ca putem folosi si atribuirea prin mutare:
    Photo temp(30, 20, "Temp", 0);
    temp = loadLargePhoto("BigTitle"); // move-assign

    std::cout << "\nEverything will be cleaned automatically. Bye!\n";
    return 0;
}
