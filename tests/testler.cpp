#include "ders_tanimi.hpp"
#include "ogrenci.hpp"

#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>

void testOgrenciDogrulama() {
    okul::Ogrenci gecerli("202612345", "Ayse", "Yilmaz");
    assert(gecerli.gecerliMi());
    assert(gecerli.no() == "202612345");
    assert(gecerli.ad() == "Ayse");
    assert(gecerli.soyad() == "Yilmaz");

    // Gecersiz durumlar (sinir durumlari)
    assert(!okul::Ogrenci("12", "", "Yilmaz").gecerliMi());
    assert(!okul::Ogrenci("20261234", "Ayse", "Yilmaz").gecerliMi());   // 8 hane
    assert(!okul::Ogrenci("2026123456", "Ayse", "Yilmaz").gecerliMi()); // 10 hane
    assert(!okul::Ogrenci("20261234a", "Ayse", "Yilmaz").gecerliMi());  // harf iceriyor
    assert(!okul::Ogrenci("202612345", "   ", "Yilmaz").gecerliMi());   // bosluk ad
    assert(!okul::Ogrenci("202612345", "Ayse", "").gecerliMi());        // bos soyad
}

void testOgrenciOperatorler() {
    okul::Ogrenci a("202612345", "Ayse", "Yilmaz");
    okul::Ogrenci b("202612345", "Farkli", "Isim");
    okul::Ogrenci c("202612346", "Ali", "Demir");

    // Esitlik ve siralama yalniz numaraya gore
    assert(a == b);
    assert(a != c);
    assert(a < c);
    assert(c > a);

    std::ostringstream out;
    out << a;
    assert(out.str() == "Ayse Yilmaz (202612345)");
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

int main() {
    testOgrenciDogrulama();
    testOgrenciOperatorler();
    testDersTanimiVePaylasim();
    std::cout << "Tum 1. Aksam testleri gecti!\n";
    return 0;
}
