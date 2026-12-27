# NotDefteri — Öğrenci Not Yönetim Sistemi

KTÜ Bilgisayar Bilimleri — Yazılım Geliştirme I (BILB2001) 2026–2027 Güz Dönem Projesi (C++20).

## Ekip
- **Ahmet Kara**

## Derleme ve Test

### Windows (PowerShell / MSYS2 UCRT64)
```powershell
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
.\build\uygulama.exe
```

### Linux / macOS
```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/uygulama
```
