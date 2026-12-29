#pragma once

#include <string>

namespace okul {

class Degerlendirme {
public:
    Degerlendirme(std::string ad, double agirlik);
    virtual ~Degerlendirme() = default;

    virtual double puan() const = 0;
    virtual std::string tur() const = 0;
    virtual std::string detay() const { return ""; }
    virtual std::string dosyaSatiri() const = 0;

    const std::string& ad() const { return ad_; }
    double agirlik() const { return agirlik_; }

private:
    std::string ad_;
    double agirlik_;
};

class Sinav : public Degerlendirme {
public:
    Sinav(std::string ad, double agirlik, double hamPuan);

    double puan() const override;
    std::string tur() const override;
    std::string dosyaSatiri() const override;

private:
    double hamPuan_;
};

class Odev : public Degerlendirme {
public:
    Odev(std::string ad, double agirlik, double hamPuan, int gecikmeGun = 0);

    double puan() const override;
    std::string tur() const override;
    std::string detay() const override;
    std::string dosyaSatiri() const override;

    double hamPuan() const { return hamPuan_; }
    int gecikmeGun() const { return gecikmeGun_; }

private:
    double hamPuan_;
    int gecikmeGun_;
};

class Proje : public Degerlendirme {
public:
    Proje(std::string ad, double agirlik, double raporPuani, double sunumPuani);

    double puan() const override;
    std::string tur() const override;
    std::string detay() const override;
    std::string dosyaSatiri() const override;

    double raporPuani() const { return raporPuani_; }
    double sunumPuani() const { return sunumPuani_; }

private:
    double raporPuani_;
    double sunumPuani_;
};

} // namespace okul
