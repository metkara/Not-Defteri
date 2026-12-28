#include "not_defteri.hpp"

#include <utility>

namespace okul {

bool NotDefteri::ogrenciEkle(const Ogrenci& ogrenci) {
    if (!ogrenci.gecerliMi()) {
        return false;
    }
    if (ogrenciBul(ogrenci.no()) != nullptr) {
        return false;
    }
    ogrenciler_.ekleSona(ogrenci);
    karneler_.emplace_back(ogrenci.no());
    return true;
}

const Ogrenci* NotDefteri::ogrenciBul(const std::string& no) const {
    for (const auto& o : ogrenciler_) {
        if (o.no() == no) {
            return &o;
        }
    }
    return nullptr;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersEkle(
    const std::string& kod,
    const std::string& ad,
    int kredi
) {
    DersTanimi gecici{kod, ad, kredi};
    if (!gecici.gecerliMi()) {
        return nullptr;
    }

    auto mevcut = dersBul(kod);
    if (mevcut != nullptr) {
        return mevcut;
    }

    auto yeniDers = std::make_shared<const DersTanimi>(std::move(gecici));
    dersler_.push_back(yeniDers);
    return yeniDers;
}

std::shared_ptr<const DersTanimi> NotDefteri::dersBul(const std::string& kod) const {
    for (const auto& d : dersler_) {
        if (d->kod == kod) {
            return d;
        }
    }
    return nullptr;
}

DersKaydi* NotDefteri::derseKaydet(
    const std::string& ogrenciNo,
    const std::string& dersKodu
) {
    Karne* karne = karneBul(ogrenciNo);
    auto ders = dersBul(dersKodu);
    if (karne == nullptr || ders == nullptr) {
        return nullptr;
    }
    return &karne->dersEkle(ders);
}

bool NotDefteri::notEkle(
    const std::string& ogrenciNo,
    const std::string& dersKodu,
    std::unique_ptr<Degerlendirme> degerlendirme
) {
    if (degerlendirme == nullptr) {
        return false;
    }
    Karne* karne = karneBul(ogrenciNo);
    if (karne == nullptr) {
        return false;
    }
    DersKaydi* kayit = karne->dersBul(dersKodu);
    if (kayit == nullptr) {
        return false;
    }
    *kayit += std::move(degerlendirme);
    return true;
}

const Karne* NotDefteri::karneBul(const std::string& ogrenciNo) const {
    for (const auto& k : karneler_) {
        if (k.ogrenciNo() == ogrenciNo) {
            return &k;
        }
    }
    return nullptr;
}

Karne* NotDefteri::karneBul(const std::string& ogrenciNo) {
    for (auto& k : karneler_) {
        if (k.ogrenciNo() == ogrenciNo) {
            return &k;
        }
    }
    return nullptr;
}

DersRaporu NotDefteri::dersRaporu(const std::string& dersKodu) const {
    DersRaporu rapor;
    auto ders = dersBul(dersKodu);
    if (ders == nullptr) {
        return rapor;
    }

    rapor.gecerli = true;
    rapor.dersKodu = ders->kod;
    rapor.dersAdi = ders->ad;

    double toplam = 0.0;
    bool ilkKayit = true;

    for (const auto& karne : karneler_) {
        const DersKaydi* kayit = karne.dersBul(dersKodu);
        if (kayit == nullptr) {
            continue;
        }
        double ort = kayit->ortalama();
        if (ilkKayit) {
            rapor.enYuksek = ort;
            rapor.enDusuk = ort;
            ilkKayit = false;
        } else {
            if (ort > rapor.enYuksek) {
                rapor.enYuksek = ort;
            }
            if (ort < rapor.enDusuk) {
                rapor.enDusuk = ort;
            }
        }
        toplam += ort;
        rapor.ogrenciSayisi++;
    }

    if (rapor.ogrenciSayisi > 0) {
        rapor.ortalama = toplam / rapor.ogrenciSayisi;
    }

    return rapor;
}

void NotDefteri::ornekVeriEkle() {
    if (ornekYuklendi_) {
        return;
    }
    ornekYuklendi_ = true;

    dersEkle("BILB2001", "Yazilim Gelistirme I", 5);
    dersEkle("MAT101", "Matematik I", 4);

    ogrenciEkle(Ogrenci("202612345", "Ahmet", "Kara"));
    ogrenciEkle(Ogrenci("202612346", "Mehmet", "Demir"));
    ogrenciEkle(Ogrenci("202612347", "Zeynep", "Kaya"));

    // Ahmet Kara - BILB2001 (Ortalama: 82.4, Harf: BB, GANO: 3.00)
    if (DersKaydi* k = derseKaydet("202612345", "BILB2001")) {
        *k += std::make_unique<Sinav>("Ara Sinav", 40.0, 78.0);
        *k += std::make_unique<Odev>("Lab Odevleri", 20.0, 90.0, 1);
        *k += std::make_unique<Proje>("Donem Projesi", 40.0, 85.0, 90.0);
    }

    // Mehmet Demir - BILB2001 (Ortalama: 92.2, Harf: AA) ve MAT101 (Ortalama: 76.0, Harf: CB)
    if (DersKaydi* k = derseKaydet("202612346", "BILB2001")) {
        *k += std::make_unique<Sinav>("Ara Sinav", 40.0, 90.0);
        *k += std::make_unique<Odev>("Lab Odevleri", 20.0, 95.0, 0);
        *k += std::make_unique<Proje>("Donem Projesi", 40.0, 90.0, 95.0);
    }
    if (DersKaydi* k = derseKaydet("202612346", "MAT101")) {
        *k += std::make_unique<Sinav>("Vize", 40.0, 70.0);
        *k += std::make_unique<Sinav>("Final", 60.0, 80.0);
    }

    // Zeynep Kaya - BILB2001 (Ortalama: 64.4, Harf: DD)
    if (DersKaydi* k = derseKaydet("202612347", "BILB2001")) {
        *k += std::make_unique<Sinav>("Ara Sinav", 40.0, 60.0);
        *k += std::make_unique<Odev>("Lab Odevleri", 20.0, 80.0, 2);
        *k += std::make_unique<Proje>("Donem Projesi", 40.0, 65.0, 75.0);
    }
}

} // namespace okul
