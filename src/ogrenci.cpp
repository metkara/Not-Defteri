#include "ogrenci.hpp"

#include <algorithm>
#include <cctype>
#include <ostream>
#include <utility>

namespace okul {

namespace {

bool numaraGecerliMi(const std::string& no) {
    if (no.size() != 9) {
        return false;
    }
    return std::all_of(no.begin(), no.end(), [](unsigned char c) {
        return std::isdigit(c) != 0;
    });
}

bool metinDoluMu(const std::string& metin) {
    return std::any_of(metin.begin(), metin.end(), [](unsigned char c) {
        return std::isspace(c) == 0;
    });
}

} // namespace

Ogrenci::Ogrenci(std::string no, std::string ad, std::string soyad) {
    if (numaraGecerliMi(no) && metinDoluMu(ad) && metinDoluMu(soyad)) {
        no_ = std::move(no);
        ad_ = std::move(ad);
        soyad_ = std::move(soyad);
        gecerli_ = true;
    }
}

std::ostream& operator<<(std::ostream& os, const Ogrenci& o) {
    return os << o.ad_ << ' ' << o.soyad_ << " (" << o.no_ << ')';
}

} // namespace okul
