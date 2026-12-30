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
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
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

    // 7 farkli gecersiz senaryo
    assert(!okul::Ogrenci("12", "", "Kara").gecerliMi());
    assert(!okul::Ogrenci("20261234", "Ahmet", "Kara").gecerliMi());   // 8 hane
    assert(!okul::Ogrenci("2026123456", "Ahmet", "Kara").gecerliMi()); // 10 hane
    assert(!okul::Ogrenci("20261234a", "Ahmet", "Kara").gecerliMi());  // harf
    assert(!okul::Ogrenci("2026 2345", "Ahmet", "Kara").gecerliMi());  // bosluk
    assert(!okul::Ogrenci("202612345", "   ", "Kara").gecerliMi());    // bos ad
    assert(!okul::Ogrenci("202612345", "Ahmet", "").gecerliMi());      // bos soyad
}

void testOgrenciOperatorler() {
    okul::Ogrenci a("202612345", "Ahmet", "Kara");
    okul::Ogrenci b("202612345", "Farkli", "Isim");
    okul::Ogrenci c("202612346", "Mehmet", "Demir");
    okul::Ogrenci d("202612340", "Can", "Yilmaz");

    assert(a == b);
    assert(!(a != b));
    assert(a != c);
    assert(d < a);
    assert(a < c);
    assert(c > a);
    assert(a <= b);
    assert(a >= b);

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

    assert(!(okul::DersTanimi{"", "Bos Kodlu Ders", 3}).gecerliMi());
    assert(!(okul::DersTanimi{"MAT101", "   ", 3}).gecerliMi());
    assert(!(okul::DersTanimi{"MAT101", "Matematik", 0}).gecerliMi());
    assert(!(okul::DersTanimi{"MAT101", "Matematik", -2}).gecerliMi());
}

void testDegerlendirmeler() {
    okul::Sinav s1("Ara Sinav", 40.0, 78.0);
    assert(yakinMi(s1.puan(), 78.0));
    assert(s1.tur() == "Sinav");

    // Sinir disi sinav puanlari 0-100 araligina sinirlanmali
    assert(yakinMi(okul::Sinav("Yuksek", 50.0, 120.0).puan(), 100.0));
    assert(yakinMi(okul::Sinav("Negatif", 50.0, -15.0).puan(), 0.0));

    // Odev: 0 gun, 1 gun, negatif gun, asiri gecikme
    assert(yakinMi(okul::Odev("Odev 0", 20.0, 90.0, 0).puan(), 90.0));
    assert(yakinMi(okul::Odev("Odev 1", 20.0, 90.0, 1).puan(), 80.0));
    assert(yakinMi(okul::Odev("Odev Neg", 20.0, 90.0, -3).puan(), 90.0));
    assert(yakinMi(okul::Odev("Odev Gec", 20.0, 30.0, 5).puan(), 0.0));

    // Proje: rapor %40 + sunum %60
    okul::Proje p1("Donem Projesi", 40.0, 85.0, 90.0);
    assert(yakinMi(p1.puan(), 88.0));
    assert(p1.tur() == "Proje");

    okul::Proje p2("Tam Puan", 50.0, 100.0, 100.0);
    assert(yakinMi(p2.puan(), 100.0));
    okul::Proje p3("Sifir", 50.0, 0.0, 0.0);
    assert(yakinMi(p3.puan(), 0.0));
}

void testDersKaydiVeOrtalama() {
    auto yg = std::make_shared<const okul::DersTanimi>(
        okul::DersTanimi{"BILB2001", "Yazilim Gelistirme I", 5}
    );
    okul::DersKaydi kayit(yg);
    assert(yakinMi(kayit.ortalama(), 0.0));
    assert(yakinMi(kayit.toplamAgirlik(), 0.0));
    assert(!kayit.agirlikTamMi());

    // nullptr ekleme guvenle yok sayilmali
    kayit += nullptr;
    assert(kayit.bilesenler().empty());

    kayit += std::make_unique<okul::Sinav>("Ara Sinav", 40.0, 78.0);
    assert(!kayit.agirlikTamMi());
    assert(yakinMi(kayit.toplamAgirlik(), 40.0));

    kayit += std::make_unique<okul::Odev>("Lab Odevleri", 20.0, 90.0, 1);
    kayit += std::make_unique<okul::Proje>("Donem Projesi", 40.0, 85.0, 90.0);

    assert(kayit.agirlikTamMi());
    assert(yakinMi(kayit.toplamAgirlik(), 100.0));
    assert(yakinMi(kayit.ortalama(), 82.4));
    assert(yg.use_count() == 2);
}

void testTumHarfNotuEsikleri() {
    assert(okul::harfNotu(100.0) == "AA");
    assert(okul::harfNotu(90.0) == "AA");
    assert(okul::harfNotu(89.9999999) == "AA"); // yuvarlama siniri
    assert(okul::harfNotu(89.99) == "BA");
    assert(okul::harfNotu(85.0) == "BA");
    assert(okul::harfNotu(82.4) == "BB");
    assert(okul::harfNotu(80.0) == "BB");
    assert(okul::harfNotu(75.0) == "CB");
    assert(okul::harfNotu(70.0) == "CC");
    assert(okul::harfNotu(65.0) == "DC");
    assert(okul::harfNotu(60.0) == "DD");
    assert(okul::harfNotu(50.0) == "FD");
    assert(okul::harfNotu(49.99) == "FF");
    assert(okul::harfNotu(0.0) == "FF");

    assert(yakinMi(okul::harfKatsayisi("AA"), 4.0));
    assert(yakinMi(okul::harfKatsayisi("BA"), 3.5));
    assert(yakinMi(okul::harfKatsayisi("BB"), 3.0));
    assert(yakinMi(okul::harfKatsayisi("CB"), 2.5));
    assert(yakinMi(okul::harfKatsayisi("CC"), 2.0));
    assert(yakinMi(okul::harfKatsayisi("DC"), 1.5));
    assert(yakinMi(okul::harfKatsayisi("DD"), 1.0));
    assert(yakinMi(okul::harfKatsayisi("FD"), 0.5));
    assert(yakinMi(okul::harfKatsayisi("FF"), 0.0));
}

void testKarneVeGano() {
    okul::Karne karne("202612345");
    assert(yakinMi(karne.gano(), 0.0));

    auto yg = std::make_shared<const okul::DersTanimi>(
        okul::DersTanimi{"BILB2001", "Yazilim Gelistirme I", 5}
    );
    auto mat = std::make_shared<const okul::DersTanimi>(
        okul::DersTanimi{"MAT101", "Matematik I", 3}
    );
    auto fiz = std::make_shared<const okul::DersTanimi>(
        okul::DersTanimi{"FIZ101", "Fizik I", 2}
    );

    okul::DersKaydi& k1 = karne.dersEkle(yg);
    // Ayni dersi ikinci kez eklemek ayni kaydi dondurmeli
    okul::DersKaydi& k1Tekrar = karne.dersEkle(yg);
    assert(&k1 == &k1Tekrar);
    assert(karne.kayitlar().size() == 1);

    k1 += std::make_unique<okul::Sinav>("Ara Sinav", 40.0, 78.0);
    k1 += std::make_unique<okul::Odev>("Lab Odevleri", 20.0, 90.0, 1);
    k1 += std::make_unique<okul::Proje>("Donem Projesi", 40.0, 85.0, 90.0);
    assert(yakinMi(karne.gano(), 3.0)); // 5 kredi BB

    okul::DersKaydi& k2 = karne.dersEkle(mat);
    k2 += std::make_unique<okul::Sinav>("Final", 100.0, 95.0); // 3 kredi AA (4.0)
    assert(yakinMi(karne.gano(), 3.375)); // (15 + 12) / 8

    okul::DersKaydi& k3 = karne.dersEkle(fiz);
    k3 += std::make_unique<okul::Sinav>("Final", 100.0, 40.0); // 2 kredi FF (0.0)
    assert(yakinMi(karne.gano(), 2.7)); // (15 + 12 + 0) / 10
}

void testListeSablonu() {
    okul::Liste<okul::Ogrenci> bosListe;
    assert(bosListe.bosMu());
    assert(bosListe.boyut() == 0);
    assert(constListeSay(bosListe) == 0);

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
    assert(constListeSay(liste) == 3);

    // temizle() ve tekrar ekleme testi
    liste.temizle();
    assert(liste.bosMu());
    assert(liste.boyut() == 0);
    liste.ekleSona(okul::Ogrenci("202699999", "Yeni", "Ogrenci"));
    assert(liste.boyut() == 1);

    // 25 elemanli int listesi (farkli turle sablon testi)
    okul::Liste<int> sayilar;
    for (int i = 1; i <= 25; ++i) {
        sayilar.ekleSona(i);
    }
    assert(sayilar.boyut() == 25);
    int toplam = 0;
    for (int s : sayilar) {
        toplam += s;
    }
    assert(toplam == 325);
}

void testNotDefteriVeOrnekVeri() {
    okul::NotDefteri defter;
    defter.ornekVeriEkle();
    defter.ornekVeriEkle(); // ikinci cagri tekrar veri eklememeli

    assert(defter.ogrenciler().boyut() == 3);
    assert(defter.dersler().size() == 2);

    assert(!defter.ogrenciEkle(okul::Ogrenci("123", "Bozuk", "Kayit")));
    assert(!defter.ogrenciEkle(okul::Ogrenci("202612345", "Ahmet", "Kara")));

    auto yg = defter.dersBul("BILB2001");
    assert(yg != nullptr);
    assert(yg.use_count() == 5); // defter + 3 karne + bu yerel degisken

    const okul::Karne* ahmetKarne = defter.karneBul("202612345");
    assert(ahmetKarne != nullptr);
    assert(yakinMi(ahmetKarne->gano(), 3.0));

    const okul::DersKaydi* ahmetYg = ahmetKarne->dersBul("BILB2001");
    assert(ahmetYg != nullptr);
    assert(yakinMi(ahmetYg->ortalama(), 82.4));
    assert(okul::harfNotu(ahmetYg->ortalama()) == "BB");

    okul::DersRaporu rapor = defter.dersRaporu("BILB2001");
    assert(rapor.gecerli);
    assert(rapor.ogrenciSayisi == 3);
    assert(yakinMi(rapor.enYuksek, 92.2));
    assert(yakinMi(rapor.enDusuk, 64.4));
    assert(yakinMi(rapor.ortalama, 239.0 / 3.0));

    // Ogrencisi olmayan ders raporu
    defter.dersEkle("FIZ101", "Fizik I", 4);
    okul::DersRaporu bosDersRaporu = defter.dersRaporu("FIZ101");
    assert(bosDersRaporu.gecerli);
    assert(bosDersRaporu.ogrenciSayisi == 0);
    assert(yakinMi(bosDersRaporu.ortalama, 0.0));

    // Olmayan ders raporu
    okul::DersRaporu yok = defter.dersRaporu("YOK999");
    assert(!yok.gecerli);
}

void testHataSiniflari() {
    okul::NotDefteri defter;
    defter.ornekVeriEkle();

    // 1) Olmayan ogrenci -> OgrenciBulunamadi
    bool yakalandi = false;
    try {
        (void)defter.karneGetir("999999999");
    } catch (const okul::OgrenciBulunamadi&) {
        yakalandi = true;
    }
    assert(yakalandi);

    // 2) Toplam agirlik 100'u gecerse -> AgirlikHatasi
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

    // 3) Sifir veya negatif agirlik -> AgirlikHatasi
    yakalandi = false;
    try {
        defter.notEkleKontrollu(
            "202612345", "BILB2001",
            std::make_unique<okul::Sinav>("Sifir Agirlik", 0.0, 90.0)
        );
    } catch (const okul::AgirlikHatasi&) {
        yakalandi = true;
    }
    assert(yakalandi);

    // 4) Bos degerlendirme -> GecersizNot (taban NotDefteriHatasi ile)
    yakalandi = false;
    try {
        defter.notEkleKontrollu("202612345", "BILB2001", nullptr);
    } catch (const okul::GecersizNot&) {
        yakalandi = true;
    }
    assert(yakalandi);

    // 5) Ogrencinin kayitli olmadigi derse not -> NotDefteriHatasi
    yakalandi = false;
    try {
        defter.notEkleKontrollu(
            "202612345", "MAT101",
            std::make_unique<okul::Sinav>("Vize", 40.0, 80.0)
        );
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

    // Bos NotDefteri kaydet/yukle
    const std::string bosDosya = "gecici_bos_kayit.txt";
    okul::NotDefteri bos;
    assert(bos.kaydet(bosDosya));
    assert(yuklenen.yukle(bosDosya));
    assert(yuklenen.ogrenciler().bosMu());
    assert(yuklenen.dersler().empty());

    // CRLF (\r\n) ve bozuk satir iceren dosya dayanikliligi
    const std::string crlfDosya = "gecici_crlf_kayit.txt";
    {
        std::ofstream f(crlfDosya, std::ios::binary);
        f << "OGRENCI;202612345;Ahmet;Kara\r\n"
          << "DERS;BILB2001;Yazilim Gelistirme I;5\r\n"
          << "KAYIT;202612345;BILB2001\r\n"
          << "SINAV;Vize;100;85;202612345;BILB2001\r\n"
          << "BOZUK;SATIR;SAYI_DEGIL;abc\r\n";
    }
    assert(yuklenen.yukle(crlfDosya));
    assert(yuklenen.ogrenciler().boyut() == 1);
    const okul::DersKaydi* crlfKayit = yuklenen.karneGetir("202612345").dersBul("BILB2001");
    assert(crlfKayit != nullptr);
    assert(yakinMi(crlfKayit->ortalama(), 85.0));

    // Olmayan dosya acilamaz
    assert(!yuklenen.yukle("olmayan_dosya_xyz.txt"));

    std::remove(dosyaAdi.c_str());
    std::remove(bosDosya.c_str());
    std::remove(crlfDosya.c_str());
}

void testCokluOgrenciSenaryosu() {
    okul::NotDefteri defter;
    defter.dersEkle("BM101", "Programlama I", 6);
    defter.dersEkle("BM102", "Veri Yapilari", 5);

    for (int i = 0; i < 10; ++i) {
        std::string no = "20261000" + std::to_string(i);
        assert(defter.ogrenciEkle(okul::Ogrenci(no, "Ogrenci" + std::to_string(i), "Soyad")));
        okul::DersKaydi* k = defter.derseKaydet(no, "BM101");
        assert(k != nullptr);
        double puan = 50.0 + i * 5.0; // 50, 55, ..., 95
        defter.notEkleKontrollu(no, "BM101", std::make_unique<okul::Sinav>("Final", 100.0, puan));
    }

    assert(defter.ogrenciler().boyut() == 10);
    okul::DersRaporu r = defter.dersRaporu("BM101");
    assert(r.gecerli);
    assert(r.ogrenciSayisi == 10);
    assert(yakinMi(r.enDusuk, 50.0));
    assert(yakinMi(r.enYuksek, 95.0));
    assert(yakinMi(r.ortalama, 72.5));
}

int main() {
    testOgrenciDogrulama();
    testOgrenciOperatorler();
    testDersTanimiVePaylasim();
    testDegerlendirmeler();
    testDersKaydiVeOrtalama();
    testTumHarfNotuEsikleri();
    testKarneVeGano();
    testListeSablonu();
    testNotDefteriVeOrnekVeri();
    testHataSiniflari();
    testDosyaKaydetYukle();
    testCokluOgrenciSenaryosu();
    std::cout << "Tum 12 kapsamli test grubu basariyla gecti!\n";
    return 0;
}
