#include "karne.hpp"

#include <cmath>
#include <utility>

namespace okul {

std::string harfNotu(double ortalama) {
    double yuvarlanmis = std::round(ortalama * 100.0) / 100.0;

    struct Esik {
        double alt;
        const char* harf;
    };

    static const Esik tablo[] = {
        {90.0, "AA"},
        {85.0, "BA"},
        {80.0, "BB"},
        {75.0, "CB"},
        {70.0, "CC"},
        {65.0, "DC"},
        {60.0, "DD"},
        {50.0, "FD"}
    };

    for (const auto& e : tablo) {
        if (yuvarlanmis >= e.alt) {
            return e.harf;
        }
    }
    return "FF";
}

double harfKatsayisi(const std::string& harf) {
    if (harf == "AA") return 4.0;
    if (harf == "BA") return 3.5;
    if (harf == "BB") return 3.0;
    if (harf == "CB") return 2.5;
    if (harf == "CC") return 2.0;
    if (harf == "DC") return 1.5;
    if (harf == "DD") return 1.0;
    if (harf == "FD") return 0.5;
    return 0.0;
}

Karne::Karne(std::string ogrenciNo) : ogrenciNo_(std::move(ogrenciNo)) {}

DersKaydi& Karne::dersEkle(std::shared_ptr<const DersTanimi> ders) {
    if (ders != nullptr) {
        DersKaydi* mevcut = dersBul(ders->kod);
        if (mevcut != nullptr) {
            return *mevcut;
        }
    }
    kayitlar_.emplace_back(std::move(ders));
    return kayitlar_.back();
}

DersKaydi* Karne::dersBul(const std::string& dersKodu) {
    for (auto& kayit : kayitlar_) {
        if (kayit.ders() != nullptr && kayit.ders()->kod == dersKodu) {
            return &kayit;
        }
    }
    return nullptr;
}

const DersKaydi* Karne::dersBul(const std::string& dersKodu) const {
    for (const auto& kayit : kayitlar_) {
        if (kayit.ders() != nullptr && kayit.ders()->kod == dersKodu) {
            return &kayit;
        }
    }
    return nullptr;
}

double Karne::gano() const {
    double agirlikliToplam = 0.0;
    int toplamKredi = 0;

    for (const auto& kayit : kayitlar_) {
        if (kayit.ders() == nullptr) {
            continue;
        }
        int kredi = kayit.ders()->kredi;
        std::string harf = harfNotu(kayit.ortalama());
        agirlikliToplam += harfKatsayisi(harf) * kredi;
        toplamKredi += kredi;
    }

    if (toplamKredi == 0) {
        return 0.0;
    }
    return agirlikliToplam / toplamKredi;
}

} // namespace okul
