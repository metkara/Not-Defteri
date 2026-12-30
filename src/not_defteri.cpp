#include "not_defteri.hpp"

#include <fstream>
#include <sstream>
#include <utility>

namespace okul {

static std::vector<std::string> satiriParcala(const std::string& satir) {
    std::vector<std::string> parcalar;
    std::stringstream ss(satir);
    std::string parca;
    while (std::getline(ss, parca, ';')) {
        parcalar.push_back(parca);
    }
    return parcalar;
}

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

void NotDefteri::notEkleKontrollu(
    const std::string& ogrenciNo,
    const std::string& dersKodu,
    std::unique_ptr<Degerlendirme> degerlendirme
) {
    if (degerlendirme == nullptr) {
        throw GecersizNot("Degerlendirme bos olamaz.");
    }
    if (degerlendirme->agirlik() <= 0.0 || degerlendirme->agirlik() > 100.0) {
        throw AgirlikHatasi("Agirlik 0 ile 100 arasinda olmalidir.");
    }

    Karne* karne = karneBul(ogrenciNo);
    if (karne == nullptr) {
        throw OgrenciBulunamadi(ogrenciNo);
    }

    DersKaydi* kayit = karne->dersBul(dersKodu);
    if (kayit == nullptr) {
        throw NotDefteriHatasi("Ogrenci bu derse kayitli degil: " + dersKodu);
    }

    if (kayit->toplamAgirlik() + degerlendirme->agirlik() > 100.001) {
        throw AgirlikHatasi("Toplam ders agirligi 100'u gecemez.");
    }

    *kayit += std::move(degerlendirme);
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

const Karne& NotDefteri::karneGetir(const std::string& ogrenciNo) const {
    const Karne* karne = karneBul(ogrenciNo);
    if (karne == nullptr) {
        throw OgrenciBulunamadi(ogrenciNo);
    }
    return *karne;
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

void NotDefteri::temizle() {
    ogrenciler_.temizle();
    dersler_.clear();
    karneler_.clear();
    ornekYuklendi_ = false;
}

bool NotDefteri::kaydet(const std::string& dosyaYolu) const {
    std::ofstream dosya(dosyaYolu);
    if (!dosya.is_open()) {
        return false;
    }

    for (const auto& o : ogrenciler_) {
        dosya << "OGRENCI;" << o.no() << ';' << o.ad() << ';' << o.soyad() << '\n';
    }

    for (const auto& d : dersler_) {
        dosya << "DERS;" << d->kod << ';' << d->ad << ';' << d->kredi << '\n';
    }

    for (const auto& karne : karneler_) {
        for (const auto& kayit : karne.kayitlar()) {
            if (kayit.ders() == nullptr) {
                continue;
            }
            dosya << "KAYIT;" << karne.ogrenciNo() << ';' << kayit.ders()->kod << '\n';
            for (const auto& deg : kayit.bilesenler()) {
                dosya << deg->dosyaSatiri() << ';'
                      << karne.ogrenciNo() << ';'
                      << kayit.ders()->kod << '\n';
            }
        }
    }

    return dosya.good();
}

bool NotDefteri::yukle(const std::string& dosyaYolu) {
    std::ifstream dosya(dosyaYolu);
    if (!dosya.is_open()) {
        return false;
    }

    temizle();
    std::string satir;
    while (std::getline(dosya, satir)) {
        if (!satir.empty() && satir.back() == '\r') {
            satir.pop_back();
        }
        if (satir.empty()) {
            continue;
        }
        std::vector<std::string> p = satiriParcala(satir);
        if (p.empty()) {
            continue;
        }

        const std::string& etiket = p[0];
        try {
            if (etiket == "OGRENCI" && p.size() == 4) {
                ogrenciEkle(Ogrenci(p[1], p[2], p[3]));
            } else if (etiket == "DERS" && p.size() == 4) {
                dersEkle(p[1], p[2], std::stoi(p[3]));
            } else if (etiket == "KAYIT" && p.size() == 3) {
                derseKaydet(p[1], p[2]);
            } else if (etiket == "SINAV" && p.size() == 6) {
                notEkle(
                    p[4], p[5],
                    std::make_unique<Sinav>(p[1], std::stod(p[2]), std::stod(p[3]))
                );
            } else if (etiket == "ODEV" && p.size() == 7) {
                notEkle(
                    p[5], p[6],
                    std::make_unique<Odev>(
                        p[1], std::stod(p[2]), std::stod(p[3]), std::stoi(p[4])
                    )
                );
            } else if (etiket == "PROJE" && p.size() == 7) {
                notEkle(
                    p[5], p[6],
                    std::make_unique<Proje>(
                        p[1], std::stod(p[2]), std::stod(p[3]), std::stod(p[4])
                    )
                );
            }
        } catch (const std::exception&) {
            // Bozuk satir programi cokertmez, atlanir
        }
    }

    return true;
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
