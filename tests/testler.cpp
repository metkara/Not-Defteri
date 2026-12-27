#include "degerlendirme.hpp"
#include "ders_kaydi.hpp"
#include "ders_tanimi.hpp"
#include "karne.hpp"
#include "ogrenci.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <sstream>

static bool yakinMi(double a, double b) {
    return std::abs(a - b) < 0.001;
}

void testOgrenciDogrulama() {
    okul::Ogrenci gecerli("202612345", "Ahmet", "Kara");
    assert(gecerli.gecerliMi());
    assert(gecerli.no() == "202612345");
    assert(gecerli.ad() == "Ahmet");
    assert(gecerli.soyad() == "Kara");

    assert(!okul::Ogrenci("12", "", "Kara").gecerliMi());
    assert(!okul::Ogrenci("20261234", "Ahmet", "Kara").gecerliMi());
    assert(!okul::Ogrenci("2026123456", "Ahmet", "Kara").gecerliMi());
    assert(!okul::Ogrenci("20261234a", "Ahmet", "Kara").gecerliMi());
    assert(!okul::Ogrenci("202612345", "   ", "Kara").gecerliMi());
    assert(!okul::Ogrenci("202612345", "Ahmet", "").gecerliMi());
}

void testOgrenciOperatorler() {
    okul::Ogrenci a("202612345", "Ahmet", "Kara");
    okul::Ogrenci b("202612345", "Farkli", "Isim");
    okul::Ogrenci c("202612346", "Mehmet", "Demir");

    assert(a == b);
    assert(a != c);
    assert(a < c);
    assert(c > a);

    std::ostringstream out;
    out << a;
    assert(out.str() == "Ahmet Kara (202612345)");
}

void testDersTanimiVePaylasim() {
    auto ders = std::make_shared<const okul::DersTanimi>(
        okul::DersTanimi{"BILB2001", "Yazilim Gelistirme I", 5}
    );
    assert(ders->gecerliMi());
    assert(ders.use_count() == 1);

    auto paylasilan = ders;
    assert(ders.use_count() == 2);
    assert(ders.get() == paylasilan.get());

    std::ostringstream out;
    out << *ders;
    assert(out.str() == "BILB2001 Yazilim Gelistirme I (5 kredi)");

    okul::DersTanimi gecersiz{"", "Bos Kodlu Ders", 3};
    assert(!gecersiz.gecerliMi());
    okul::DersTanimi sifirKredi{"MAT101", "Matematik", 0};
    assert(!sifirKredi.gecerliMi());
}

void testDegerlendirmeler() {
    okul::Sinav sinav("Ara Sinav", 40.0, 78.0);
    assert(yakinMi(sinav.puan(), 78.0));
    assert(sinav.tur() == "Sinav");

    okul::Odev odev1("Lab Odevleri", 20.0, 90.0, 1);
    assert(yakinMi(odev1.puan(), 80.0));
    assert(odev1.tur() == "Odev");

    // Cok fazla gecikmede puan 0'in altina dusmemeli
    okul::Odev odev2("Gec Odev", 20.0, 30.0, 5);
    assert(yakinMi(odev2.puan(), 0.0));

    // Proje: rapor %40 + sunum %60 -> 85*0.4 + 90*0.6 = 34 + 54 = 88
    okul::Proje proje("Donem Projesi", 40.0, 85.0, 90.0);
    assert(yakinMi(proje.puan(), 88.0));
    assert(proje.tur() == "Proje");
}

void testDersKaydiVeOrtalama() {
    auto yg = std::make_shared<const okul::DersTanimi>(
        okul::DersTanimi{"BILB2001", "Yazilim Gelistirme I", 5}
    );
    okul::DersKaydi kayit(yg);
    assert(!kayit.agirlikTamMi());

    kayit += std::make_unique<okul::Sinav>("Ara Sinav", 40.0, 78.0);
    kayit += std::make_unique<okul::Odev>("Lab Odevleri", 20.0, 90.0, 1);
    kayit += std::make_unique<okul::Proje>("Donem Projesi", 40.0, 85.0, 90.0);

    // 78*0.4 + 80*0.2 + 88*0.4 = 31.2 + 16.0 + 35.2 = 82.4
    assert(kayit.agirlikTamMi());
    assert(yakinMi(kayit.ortalama(), 82.4));
    assert(yg.use_count() == 2);
}

void testHarfNotuVeKarne() {
    assert(okul::harfNotu(90.0) == "AA");
    assert(okul::harfNotu(89.9999999) == "AA"); // yuvarlama sinir testi
    assert(okul::harfNotu(82.4) == "BB");
    assert(okul::harfNotu(50.0) == "FD");
    assert(okul::harfNotu(49.9) == "FF");

    okul::Karne karne("202612345"); // Ahmet Kara
    assert(yakinMi(karne.gano(), 0.0)); // bos karne sinir durumu

    auto yg = std::make_shared<const okul::DersTanimi>(
        okul::DersTanimi{"BILB2001", "Yazilim Gelistirme I", 5}
    );
    auto mat = std::make_shared<const okul::DersTanimi>(
        okul::DersTanimi{"MAT101", "Matematik I", 3}
    );

    okul::DersKaydi& k1 = karne.dersEkle(yg);
    k1 += std::make_unique<okul::Sinav>("Ara Sinav", 40.0, 78.0);
    k1 += std::make_unique<okul::Odev>("Lab Odevleri", 20.0, 90.0, 1);
    k1 += std::make_unique<okul::Proje>("Donem Projesi", 40.0, 85.0, 90.0);

    // Tek ders: BB (3.0)
    assert(yakinMi(karne.gano(), 3.0));

    okul::DersKaydi& k2 = karne.dersEkle(mat);
    k2 += std::make_unique<okul::Sinav>("Final", 100.0, 95.0); // AA (4.0)

    // (5*3.0 + 3*4.0) / (5 + 3) = 27 / 8 = 3.375
    assert(yakinMi(karne.gano(), 3.375));
}

int main() {
    testOgrenciDogrulama();
    testOgrenciOperatorler();
    testDersTanimiVePaylasim();
    testDegerlendirmeler();
    testDersKaydiVeOrtalama();
    testHarfNotuVeKarne();
    std::cout << "Tum 2. Aksam testleri gecti!\n";
    return 0;
}
