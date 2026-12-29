#include "degerlendirme.hpp"

#include <sstream>
#include <utility>

namespace okul {

static double puaniSinirla(double p) {
    if (p < 0.0) {
        return 0.0;
    }
    if (p > 100.0) {
        return 100.0;
    }
    return p;
}

Degerlendirme::Degerlendirme(std::string ad, double agirlik)
    : ad_(std::move(ad)), agirlik_(agirlik) {}

Sinav::Sinav(std::string ad, double agirlik, double hamPuan)
    : Degerlendirme(std::move(ad), agirlik), hamPuan_(hamPuan) {}

double Sinav::puan() const {
    return puaniSinirla(hamPuan_);
}

std::string Sinav::tur() const {
    return "Sinav";
}

std::string Sinav::dosyaSatiri() const {
    std::ostringstream out;
    out << "SINAV;" << ad() << ';' << agirlik() << ';' << hamPuan_;
    return out.str();
}

Odev::Odev(std::string ad, double agirlik, double hamPuan, int gecikmeGun)
    : Degerlendirme(std::move(ad), agirlik),
      hamPuan_(hamPuan),
      gecikmeGun_(gecikmeGun < 0 ? 0 : gecikmeGun) {}

double Odev::puan() const {
    double ceza = 10.0 * gecikmeGun_;
    return puaniSinirla(hamPuan_ - ceza);
}

std::string Odev::tur() const {
    return "Odev";
}

std::string Odev::detay() const {
    if (gecikmeGun_ == 0) {
        return "";
    }
    std::ostringstream out;
    out << "(ham " << hamPuan_ << ", " << gecikmeGun_ << " gun gecikme)";
    return out.str();
}

std::string Odev::dosyaSatiri() const {
    std::ostringstream out;
    out << "ODEV;" << ad() << ';' << agirlik() << ';' << hamPuan_ << ';' << gecikmeGun_;
    return out.str();
}

Proje::Proje(std::string ad, double agirlik, double raporPuani, double sunumPuani)
    : Degerlendirme(std::move(ad), agirlik),
      raporPuani_(raporPuani),
      sunumPuani_(sunumPuani) {}

double Proje::puan() const {
    double hesaplanan = raporPuani_ * 0.40 + sunumPuani_ * 0.60;
    return puaniSinirla(hesaplanan);
}

std::string Proje::tur() const {
    return "Proje";
}

std::string Proje::detay() const {
    std::ostringstream out;
    out << "(rapor " << raporPuani_ << ", sunum " << sunumPuani_ << ")";
    return out.str();
}

std::string Proje::dosyaSatiri() const {
    std::ostringstream out;
    out << "PROJE;" << ad() << ';' << agirlik() << ';' << raporPuani_ << ';' << sunumPuani_;
    return out.str();
}

} // namespace okul
