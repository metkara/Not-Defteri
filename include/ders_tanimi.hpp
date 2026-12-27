#pragma once

#include <algorithm>
#include <cctype>
#include <ostream>
#include <string>

namespace okul {

struct DersTanimi {
    std::string kod;
    std::string ad;
    int kredi = 0;

    bool gecerliMi() const {
        auto doluMu = [](const std::string& s) {
            return std::any_of(s.begin(), s.end(), [](unsigned char c) {
                return std::isspace(c) == 0;
            });
        };
        return doluMu(kod) && doluMu(ad) && kredi > 0;
    }
};

inline std::ostream& operator<<(std::ostream& os, const DersTanimi& d) {
    return os << d.kod << ' ' << d.ad << " (" << d.kredi << " kredi)";
}

} // namespace okul
