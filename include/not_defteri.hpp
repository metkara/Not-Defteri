#pragma once

#include "degerlendirme.hpp"
#include "ders_kaydi.hpp"
#include "ders_tanimi.hpp"
#include "hatalar.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "ogrenci.hpp"

#include <memory>
#include <string>
#include <vector>

namespace okul {

struct DersRaporu {
    bool gecerli = false;
    std::string dersKodu;
    std::string dersAdi;
    int ogrenciSayisi = 0;
    double ortalama = 0.0;
    double enYuksek = 0.0;
    double enDusuk = 0.0;
};

class NotDefteri {
public:
    bool ogrenciEkle(const Ogrenci& ogrenci);
    const Ogrenci* ogrenciBul(const std::string& no) const;

    std::shared_ptr<const DersTanimi> dersEkle(
        const std::string& kod,
        const std::string& ad,
        int kredi
    );
    std::shared_ptr<const DersTanimi> dersBul(const std::string& kod) const;

    DersKaydi* derseKaydet(const std::string& ogrenciNo, const std::string& dersKodu);
    bool notEkle(
        const std::string& ogrenciNo,
        const std::string& dersKodu,
        std::unique_ptr<Degerlendirme> degerlendirme
    );
    void notEkleKontrollu(
        const std::string& ogrenciNo,
        const std::string& dersKodu,
        std::unique_ptr<Degerlendirme> degerlendirme
    );

    const Karne* karneBul(const std::string& ogrenciNo) const;
    Karne* karneBul(const std::string& ogrenciNo);
    const Karne& karneGetir(const std::string& ogrenciNo) const;

    DersRaporu dersRaporu(const std::string& dersKodu) const;

    bool kaydet(const std::string& dosyaYolu) const;
    bool yukle(const std::string& dosyaYolu);
    void temizle();

    void ornekVeriEkle();

    const Liste<Ogrenci>& ogrenciler() const { return ogrenciler_; }
    const std::vector<std::shared_ptr<const DersTanimi>>& dersler() const {
        return dersler_;
    }

private:
    Liste<Ogrenci> ogrenciler_;
    std::vector<std::shared_ptr<const DersTanimi>> dersler_;
    std::vector<Karne> karneler_;
    bool ornekYuklendi_ = false;
};

} // namespace okul
