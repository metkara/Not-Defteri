#include "ders_tanimi.hpp"
#include "ogrenci.hpp"

#include <iostream>
#include <memory>

int main() {
    okul::Ogrenci ornekOgrenci("202612345", "Ayse", "Yilmaz");
    auto ornekDers = std::make_shared<const okul::DersTanimi>(
        okul::DersTanimi{"BILB2001", "Yazilim Gelistirme I", 5}
    );

    std::cout << "NotDefteri iskeleti hazir.\n";
    std::cout << "Ornek ogrenci: " << ornekOgrenci << '\n';
    std::cout << "Ornek ders   : " << *ornekDers << '\n';
    return 0;
}
