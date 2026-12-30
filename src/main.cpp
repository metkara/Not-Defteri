#include "degerlendirme.hpp"
#include "hatalar.hpp"
#include "karne.hpp"
#include "not_defteri.hpp"
#include "ogrenci.hpp"

#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <string>

static int tamSayiOku(const std::string& istem) {
    int deger = 0;
    std::cout << istem;
    while (!(std::cin >> deger)) {
        if (std::cin.eof()) {
            return 0;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Lutfen gecerli bir tam sayi girin: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return deger;
}

static double ondalikOku(const std::string& istem) {
    double deger = 0.0;
    std::cout << istem;
    while (!(std::cin >> deger)) {
        if (std::cin.eof()) {
            return 0.0;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Lutfen gecerli bir sayi girin: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return deger;
}

static std::string satirOku(const std::string& istem) {
    std::string satir;
    std::cout << istem;
    std::getline(std::cin, satir);
    if (!satir.empty() && satir.back() == '\r') {
        satir.pop_back();
    }
    return satir;
}

static void menuYazdir() {
    std::cout << "\n====== NotDefteri ======\n"
              << "1) Ogrenci ekle       2) Ders tanimla       3) Derse kaydet\n"
              << "4) Not gir            5) Karne goster       6) Ders raporu\n"
              << "7) Ornek veri yukle   8) Ogrencileri listele\n"
              << "9) Dosyaya kaydet    10) Dosyadan yukle     0) Cikis\n";
}

static void ogrenciEkleMenu(okul::NotDefteri& defter) {
    std::string no = satirOku("Ogrenci no (9 haneli): ");
    std::string ad = satirOku("Ad: ");
    std::string soyad = satirOku("Soyad: ");

    okul::Ogrenci yeni(no, ad, soyad);
    if (!yeni.gecerliMi()) {
        std::cout << "Hata: Numara 9 haneli rakam olmali, ad ve soyad bos olamaz.\n";
        return;
    }
    if (!defter.ogrenciEkle(yeni)) {
        std::cout << "Hata: Bu numarali ogrenci zaten kayitli.\n";
        return;
    }
    std::cout << "Ogrenci eklendi: " << yeni << '\n';
}

static void dersTanimlaMenu(okul::NotDefteri& defter) {
    std::string kod = satirOku("Ders kodu (or. BILB2001): ");
    std::string ad = satirOku("Ders adi: ");
    int kredi = tamSayiOku("Kredi: ");

    auto ders = defter.dersEkle(kod, ad, kredi);
    if (ders == nullptr) {
        std::cout << "Hata: Ders kodu/adi bos olamaz ve kredi pozitif olmalidir.\n";
        return;
    }
    std::cout << "Ders hazir: " << *ders << '\n';
}

static void derseKaydetMenu(okul::NotDefteri& defter) {
    std::string no = satirOku("Ogrenci no: ");
    std::string kod = satirOku("Ders kodu: ");

    if (defter.derseKaydet(no, kod) == nullptr) {
        std::cout << "Hata: Ogrenci veya ders bulunamadi.\n";
        return;
    }
    std::cout << "Ogrenci derse kaydedildi.\n";
}

static void notGirMenu(okul::NotDefteri& defter) {
    std::string no = satirOku("Ogrenci no: ");
    std::string kod = satirOku("Ders kodu: ");
    int tur = tamSayiOku("Tur (1: Sinav, 2: Odev, 3: Proje): ");
    std::string ad = satirOku("Degerlendirme adi: ");
    double agirlik = ondalikOku("Agirlik (%): ");

    std::unique_ptr<okul::Degerlendirme> deg;
    if (tur == 1) {
        double puan = ondalikOku("Sinav puani (0-100): ");
        if (puan < 0.0 || puan > 100.0) {
            throw okul::GecersizNot("Puan 0 ile 100 arasinda olmalidir.");
        }
        deg = std::make_unique<okul::Sinav>(ad, agirlik, puan);
    } else if (tur == 2) {
        double ham = ondalikOku("Ham puan (0-100): ");
        if (ham < 0.0 || ham > 100.0) {
            throw okul::GecersizNot("Puan 0 ile 100 arasinda olmalidir.");
        }
        int gecikme = tamSayiOku("Gecikme gunu (0+): ");
        deg = std::make_unique<okul::Odev>(ad, agirlik, ham, gecikme);
    } else if (tur == 3) {
        double rapor = ondalikOku("Rapor puani (0-100): ");
        double sunum = ondalikOku("Sunum puani (0-100): ");
        if (rapor < 0.0 || rapor > 100.0 || sunum < 0.0 || sunum > 100.0) {
            throw okul::GecersizNot("Rapor ve sunum puanlari 0 ile 100 arasinda olmalidir.");
        }
        deg = std::make_unique<okul::Proje>(ad, agirlik, rapor, sunum);
    } else {
        throw okul::GecersizNot("Gecersiz degerlendirme turu secildi.");
    }

    defter.notEkleKontrollu(no, kod, std::move(deg));
    std::cout << "Not basariyla eklendi.\n";
}

static void karneGosterMenu(const okul::NotDefteri& defter) {
    std::string no = satirOku("Ogrenci no: ");
    const okul::Karne& karne = defter.karneGetir(no);
    const okul::Ogrenci* ogrenci = defter.ogrenciBul(no);

    std::cout << "--- Karne: ";
    if (ogrenci != nullptr) {
        std::cout << *ogrenci;
    } else {
        std::cout << no;
    }
    std::cout << " ---\n";

    if (karne.kayitlar().empty()) {
        std::cout << "Kayitli ders yok.\n";
    }

    for (const auto& kayit : karne.kayitlar()) {
        std::cout << *kayit.ders() << '\n';
        for (const auto& d : kayit.bilesenler()) {
            std::cout << "  " << std::left << std::setw(7) << d->tur()
                      << std::setw(16) << d->ad()
                      << '%' << std::setw(5) << static_cast<int>(d->agirlik())
                      << std::fixed << std::setprecision(1) << d->puan();
            std::string ek = d->detay();
            if (!ek.empty()) {
                std::cout << ' ' << ek;
            }
            std::cout << '\n';
        }
        double ort = kayit.ortalama();
        std::cout << "  Ortalama: " << std::fixed << std::setprecision(1) << ort
                  << "  Harf: " << okul::harfNotu(ort) << '\n';
        if (!kayit.agirlikTamMi()) {
            std::cout << "  [Uyari] Toplam agirlik %"
                      << std::fixed << std::setprecision(1) << kayit.toplamAgirlik()
                      << " (100 degil)\n";
        }
    }

    std::cout << "GANO: " << std::fixed << std::setprecision(2) << karne.gano() << '\n';
}

static void dersRaporuMenu(const okul::NotDefteri& defter) {
    std::string kod = satirOku("Ders kodu: ");
    okul::DersRaporu rapor = defter.dersRaporu(kod);
    if (!rapor.gecerli) {
        std::cout << "Hata: Ders bulunamadi.\n";
        return;
    }
    std::cout << "--- Ders Raporu: " << rapor.dersKodu << ' ' << rapor.dersAdi << " ---\n";
    std::cout << "Kayitli ogrenci: " << rapor.ogrenciSayisi << '\n';
    if (rapor.ogrenciSayisi > 0) {
        std::cout << std::fixed << std::setprecision(1)
                  << "Ortalama  : " << rapor.ortalama << '\n'
                  << "En yuksek : " << rapor.enYuksek << '\n'
                  << "En dusuk  : " << rapor.enDusuk << '\n';
    }
}

static void ogrencileriListeleMenu(const okul::NotDefteri& defter) {
    if (defter.ogrenciler().bosMu()) {
        std::cout << "Kayitli ogrenci yok.\n";
        return;
    }
    std::cout << "--- Ogrenci Listesi (" << defter.ogrenciler().boyut() << ") ---\n";
    for (const auto& o : defter.ogrenciler()) {
        std::cout << " - " << o << '\n';
    }
}

int main() {
    okul::NotDefteri defter;

    while (true) {
        menuYazdir();
        int secim = tamSayiOku("Seciminiz: ");
        if (std::cin.eof() || secim == 0) {
            std::cout << "Programdan cikiliyor.\n";
            break;
        }

        try {
            switch (secim) {
                case 1: ogrenciEkleMenu(defter); break;
                case 2: dersTanimlaMenu(defter); break;
                case 3: derseKaydetMenu(defter); break;
                case 4: notGirMenu(defter); break;
                case 5: karneGosterMenu(defter); break;
                case 6: dersRaporuMenu(defter); break;
                case 7:
                    defter.ornekVeriEkle();
                    std::cout << "Ornek veriler yuklendi.\n";
                    break;
                case 8: ogrencileriListeleMenu(defter); break;
                case 9: {
                    std::string yol = satirOku("Kayit dosya adi (or. notdefteri.txt): ");
                    if (defter.kaydet(yol)) {
                        std::cout << "Veriler dosyaya kaydedildi: " << yol << '\n';
                    } else {
                        std::cout << "Hata: Dosya yazilamadi.\n";
                    }
                    break;
                }
                case 10: {
                    std::string yol = satirOku("Yuklenecek dosya adi: ");
                    if (defter.yukle(yol)) {
                        std::cout << "Veriler dosyadan yuklendi: " << yol << '\n';
                    } else {
                        std::cout << "Hata: Dosya acilamadi.\n";
                    }
                    break;
                }
                default:
                    std::cout << "Gecersiz secim.\n";
                    break;
            }
        } catch (const okul::NotDefteriHatasi& hata) {
            std::cout << "Hata: " << hata.what() << '\n';
        }
    }

    return 0;
}
