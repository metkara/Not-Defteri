#pragma once

#include "ders_kaydi.hpp"

#include <memory>
#include <string>
#include <vector>

namespace okul {

std::string harfNotu(double ortalama);
double harfKatsayisi(const std::string& harf);

class Karne {
public:
    explicit Karne(std::string ogrenciNo);

    const std::string& ogrenciNo() const { return ogrenciNo_; }

    DersKaydi& dersEkle(std::shared_ptr<const DersTanimi> ders);
    DersKaydi* dersBul(const std::string& dersKodu);
    const DersKaydi* dersBul(const std::string& dersKodu) const;

    const std::vector<DersKaydi>& kayitlar() const { return kayitlar_; }
    double gano() const;

private:
    std::string ogrenciNo_;
    std::vector<DersKaydi> kayitlar_;
};

} // namespace okul
