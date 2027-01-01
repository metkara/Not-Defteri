# NotDefteri — Öğrenci Not Yönetim Sistemi

Karadeniz Teknik Üniversitesi (KTÜ) Bilgisayar Bilimleri Bölümü — **Yazılım Geliştirme I (BILB2001)** 2026–2027 Güz Yarıyılı Dönem Projesi (**Proje 1 · C++20**).

Dersleri, öğrencileri ve farklı değerlendirme türlerini (`Sinav`, `Odev`, `Proje`) bellekte tutan; her değerlendirmeyi kendi kuralıyla puanlayıp ağırlıklı ders ortalaması, harf notu, 4'lük sistemde GANO ve ders raporu hesaplayan konsol uygulamasıdır.

## Ekip
- **Ahmet Kara**

## Demo Videosu
- Demo videosu bağlantısı: https://www.youtube.com/watch?v=_J_AIQlgAwc

## Özellikler
### Zorunlu Gereksinimler (Z1–Z8)
- **Öğrenci Doğrulama (`okul::Ogrenci`):** 9 haneli rakam numara ve boş olmayan ad/soyad kontrolü (`gecerliMi()`), numaraya göre `==` / C++20 `<=>` ve `operator<<`.
- **Paylaşılan Ders Tanımı (`okul::DersTanimi`):** Dersler kayıtlı tüm öğrenciler arasında `std::shared_ptr<const DersTanimi>` ile kopyalanmadan paylaşılır.
- **Çokbiçimli Değerlendirme Hiyerarşisi (`okul::Degerlendirme`):** `Sinav` (ham puan), `Odev` (gecikme günü başına `-10` puan, alt sınır `0`), `Proje` (`%40` rapor + `%60` sunum).
- **Ders Kaydı ve Karne (`okul::DersKaydi`, `okul::Karne`):** `std::vector<std::unique_ptr<Degerlendirme>>` sahipliği, `operator+=`, ağırlık toplamı `%100` değilse uyarı, yuvarlama korumalı harf notu ve kredi ağırlıklı 4'lük GANO.
- **Kendi Şablon Kabımız (`okul::Liste<T>`):** `std::unique_ptr<Dugum<T>>` ile tek bağlı liste, $O(1)$ `ekleSona()`, normal ve `const` yineleyiciler ile aralık-tabanlı `for` desteği.
- **Hataya Dayanıklı Konsol Menüsü:** Öğrenci/ders ekleme, derse kaydetme, not girme, karne, ders raporu (ortalama, en yüksek, en düşük), öğrenci listeleme ve hazır örnek veri yükleme.

### Tamamlanan Ek Puan Maddeleri
- **E4 (+3) — Özel Hata Sınıfları (`include/hatalar.hpp`):** `NotDefteriHatasi` tabanından türeyen `GecersizNot`, `OgrenciBulunamadi` ve `AgirlikHatasi`; menü `try-catch` ile güvenli şekilde yakalar.
- **E6 (+3) — Dosyaya Kaydetme ve Yükleme:** Tüm öğrenciler, dersler, kayıtlar ve tür etiketli (`SINAV`, `ODEV`, `PROJE`) değerlendirmeler düz metin dosyasına yazılıp geri okunabilir.

## Hazır Örnek Veri
Menüden **7) Örnek veri yükle** seçildiğinde `NotDefteri::ornekVeriEkle()` kodda tanımlı şu başlangıç verisini yükler:
- **Dersler:** `BILB2001` (Yazılım Geliştirme I, 5 kredi) ve `MAT101` (Matematik I, 4 kredi)
- **Öğrenciler:** `202612345` Ahmet Kara (`BILB2001` ortalama `82.4`, harf `BB`, GANO `3.00`), `202612346` Mehmet Demir (`BILB2001` `92.2` / `MAT101` `76.0`), `202612347` Zeynep Kaya (`BILB2001` `64.4`).

## Derleme, Çalıştırma ve Test

> Gereksinimler: C++20 destekli derleyici (`g++ 11+`, `clang++ 14+` veya MSVC 2022) ve `CMake 3.20+`.

### Windows (PowerShell + MSYS2 UCRT64)
```powershell
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
.\build\uygulama.exe
```

İkinci derleyici (`clang++`) ile derleme:
```powershell
cmake -S . -B build-clang -G Ninja -DCMAKE_CXX_COMPILER=clang++
cmake --build build-clang
ctest --test-dir build-clang --output-on-failure
```

### Linux / macOS
```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/uygulama
```

AddressSanitizer / UndefinedBehaviorSanitizer ile test (Linux / macOS / WSL):
```bash
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
cmake --build build-asan
./build-asan/testler
```

## Proje Düzeni
```text
Not-Defteri/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── include/      # .hpp başlık dosyaları (Liste<T> şablonu ve hata sınıfları dahil)
├── src/          # .cpp kaynak dosyaları ve main.cpp
├── tests/        # ctest ile çalışan birim ve sınır testleri (testler.cpp)
└── docs/         # rapor.pdf ve sinif-diyagrami.png
```
