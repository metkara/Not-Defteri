#pragma once

#include <stdexcept>
#include <string>

namespace okul {

class NotDefteriHatasi : public std::runtime_error {
public:
    explicit NotDefteriHatasi(const std::string& mesaj)
        : std::runtime_error(mesaj) {}
};

class GecersizNot : public NotDefteriHatasi {
public:
    explicit GecersizNot(const std::string& mesaj)
        : NotDefteriHatasi(mesaj) {}
};

class OgrenciBulunamadi : public NotDefteriHatasi {
public:
    explicit OgrenciBulunamadi(const std::string& no)
        : NotDefteriHatasi("Ogrenci bulunamadi: " + no) {}
};

class AgirlikHatasi : public NotDefteriHatasi {
public:
    explicit AgirlikHatasi(const std::string& mesaj)
        : NotDefteriHatasi(mesaj) {}
};

} // namespace okul
