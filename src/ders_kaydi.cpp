#include "ders_kaydi.hpp"

#include <cmath>
#include <utility>

namespace okul {

DersKaydi::DersKaydi(std::shared_ptr<const DersTanimi> ders)
    : ders_(std::move(ders)) {}

DersKaydi& DersKaydi::operator+=(std::unique_ptr<Degerlendirme> d) {
    if (d != nullptr) {
        bilesenler_.push_back(std::move(d));
    }
    return *this;
}

double DersKaydi::ortalama() const {
    double toplam = 0.0;
    for (const auto& d : bilesenler_) {
        toplam += d->puan() * d->agirlik() / 100.0;
    }
    return toplam;
}

double DersKaydi::toplamAgirlik() const {
    double toplam = 0.0;
    for (const auto& d : bilesenler_) {
        toplam += d->agirlik();
    }
    return toplam;
}

bool DersKaydi::agirlikTamMi() const {
    return std::abs(toplamAgirlik() - 100.0) < 0.001;
}

} // namespace okul
