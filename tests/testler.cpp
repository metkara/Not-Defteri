#include "degerlendirme.hpp"
#include "ders_kaydi.hpp"
#include "ders_tanimi.hpp"
#include "hatalar.hpp"
#include "karne.hpp"
#include "liste.hpp"
#include "not_defteri.hpp"
#include "ogrenci.hpp"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <memory>
#include <sstream>
#include <vector>

static bool yakinMi(double a, double b) {
    return std::abs(a - b) < 0.001;
}

static int constListeSay(const okul::Liste<okul::Ogrenci>& liste) {
    int sayac = 0;
    for (const auto& o : liste) {
        if (o.gecerliMi()) {
            sayac++;
        }
    }
    return sayac;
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

    okul::Odev odev2("Gec Odev", 20.0, 30.0, 5);
    assert(yakinMi(odev2.puan(), 0.0));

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

    assert(kayit.agirlikTamMi());
    assert(yakinMi(kayit.ortalama(), 82.4));
    assert(yg.use_count() == 2);
}

void testHarfNotuVeKarne() {
    assert(okul::harfNotu(90.0) == "AA");
    assert(okul::harfNotu(89.9999999) == "AA");
    assert(okul::harfNotu(82.4) == "BB");
    assert(okul::harfNotu(50.0) == "FD");
    assert(okul::harfNotu(49.9) == "FF");

    okul::Karne karne("202612345");
    assert(yakinMi(karne.gano(), 0.0));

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

    assert(yakinMi(karne.gano(), 3.0));

    okul::DersKaydi& k2 = karne.dersEkle(mat);
    k2 += std::make_unique<okul::Sinav>("Final", 100.0, 95.0);

    assert(yakinMi(karne.gano(), 3.375));
}

void testListeSablonu() {
    // Bos liste sinir durumu
    okul::Liste<okul::Ogrenci> bosListe;
    assert(bosListe.bosMu());
    assert(bosListe.boyut() == 0);
    assert(constListeSay(bosListe) == 0);

    // Tek eleman ve coklu eleman ekleme sirasi
    okul::Liste<okul::Ogrenci> liste;
    liste.ekleSona(okul::Ogrenci("202612345", "Ahmet", "Kara"));
    assert(!liste.bosMu());
    assert(liste.boyut() == 1);

    liste.ekleSona(okul::Ogrenci("202612346", "Mehmet", "Demir"));
    liste.ekleSona(okul::Ogrenci("202612347", "Zeynep", "Kaya"));
    assert(liste.boyut() == 3);

    std::vector<std::string> numaralar;
    for (const auto& o : liste) {
        numaralar.push_back(o.no());
    }
    assert(numaralar.size() == 3);
    assert(numaralar[0] == "202612345");
    assert(numaralar[1] == "202612346");
    assert(numaralar[2] == "202612347");

    // const Liste<Ogrenci>& uzerinden aralik-tabanli for
    assert(constListeSay(liste) == 3);
}

void testNotDefteriVeOrnekVeri() {
    okul::NotDefteri defter;
    defter.ornekVeriEkle();
    defter.ornekVeriEkle(); // ikinci cagri tekrar veri eklememeli

    assert(defter.ogrenciler().boyut() == 3);
    assert(defter.dersler().size() == 2);

    // Gecersiz ve ayni numarali ogrenci reddedilmeli
    assert(!defter.ogrenciEkle(okul::Ogrenci("123", "Bozuk", "Kayit")));
    assert(!defter.ogrenciEkle(okul::Ogrenci("202612345", "Ahmet", "Kara")));

    // BILB2001 ders tanimi 3 ogrenci + defter tarafindan shared_ptr ile paylasiliyor
    auto yg = defter.dersBul("BILB2001");
    assert(yg != nullptr);
    assert(yg.use_count() == 5); // defter + 3 karne + bu yerel degisken

    // Ahmet Kara'nin karnesi
    const okul::Karne* ahmetKarne = defter.karneBul("202612345");
    assert(ahmetKarne != nullptr);
    assert(yakinMi(ahmetKarne->gano(), 3.0));

    const okul::DersKaydi* ahmetYg = ahmetKarne->dersBul("BILB2001");
    assert(ahmetYg != nullptr);
    assert(yakinMi(ahmetYg->ortalama(), 82.4));
    assert(okul::harfNotu(ahmetYg->ortalama()) == "BB");

    // Ders raporu: BILB2001 -> (82.4 + 92.2 + 64.4) / 3 = 79.6667
    okul::DersRaporu rapor = defter.dersRaporu("BILB2001");
    assert(rapor.gecerli);
    assert(rapor.ogrenciSayisi == 3);
    assert(yakinMi(rapor.enYuksek, 92.2));
    assert(yakinMi(rapor.enDusuk, 64.4));
    assert(yakinMi(rapor.ortalama, 239.0 / 3.0));

    // Olmayan ders raporu
    okul::DersRaporu yok = defter.dersRaporu("YOK999");
    assert(!yok.gecerli);
}

void testHataSiniflari() {
    okul::NotDefteri defter;
    defter.ornekVeriEkle();

    // Olmayan ogrenci -> OgrenciBulunamadi
    bool yakalandi = false;
    try {
        (void)defter.karneGetir("999999999");
    } catch (const okul::OgrenciBulunamadi&) {
        yakalandi = true;
    }
    assert(yakalandi);

    // Agirlik 100'u gecerse -> AgirlikHatasi
    yakalandi = false;
    try {
        defter.notEkleKontrollu(
            "202612345", "BILB2001",
            std::make_unique<okul::Sinav>("Ek Sinav", 20.0, 90.0)
        );
    } catch (const okul::AgirlikHatasi&) {
        yakalandi = true;
    }
    assert(yakalandi);

    // Bos degerlendirme -> GecersizNot (taban NotDefteriHatasi ile yakalanabilir)
    yakalandi = false;
    try {
        defter.notEkleKontrollu("202612345", "BILB2001", nullptr);
    } catch (const okul::NotDefteriHatasi&) {
        yakalandi = true;
    }
    assert(yakalandi);
}

void testDosyaKaydetYukle() {
    const std::string dosyaAdi = "gecici_test_kayit.txt";

    okul::NotDefteri kaynak;
    kaynak.ornekVeriEkle();
    assert(kaynak.kaydet(dosyaAdi));

    okul::NotDefteri yuklenen;
    assert(yuklenen.yukle(dosyaAdi));
    assert(yuklenen.ogrenciler().boyut() == 3);
    assert(yuklenen.dersler().size() == 2);

    const okul::Karne& ahmetKarne = yuklenen.karneGetir("202612345");
    assert(yakinMi(ahmetKarne.gano(), 3.0));
    const okul::DersKaydi* ahmetYg = ahmetKarne.dersBul("BILB2001");
    assert(ahmetYg != nullptr);
    assert(yakinMi(ahmetYg->ortalama(), 82.4));

    okul::DersRaporu rapor = yuklenen.dersRaporu("BILB2001");
    assert(rapor.gecerli);
    assert(rapor.ogrenciSayisi == 3);
    assert(yakinMi(rapor.enYuksek, 92.2));
    assert(yakinMi(rapor.enDusuk, 64.4));

    // Olmayan dosya acilamaz
    assert(!yuklenen.yukle("olmayan_dosya_xyz.txt"));

    std::remove(dosyaAdi.c_str());
}

int main() {
    testOgrenciDogrulama();
    testOgrenciOperatorler();
    testDersTanimiVePaylasim();
    testDegerlendirmeler();
    testDersKaydiVeOrtalama();
    testHarfNotuVeKarne();
    testListeSablonu();
    testNotDefteriVeOrnekVeri();
    testHataSiniflari();
    testDosyaKaydetYukle();
    std::cout << "Tum 4. Aksam testleri gecti!\n";
    return 0;
}
