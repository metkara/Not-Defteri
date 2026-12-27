#pragma once

#include "degerlendirme.hpp"
#include "ders_tanimi.hpp"

#include <memory>
#include <vector>

namespace okul {

class DersKaydi {
public:
    explicit DersKaydi(std::shared_ptr<const DersTanimi> ders);

    DersKaydi& operator+=(std::unique_ptr<Degerlendirme> d);

    double ortalama() const;
    double toplamAgirlik() const;
    bool agirlikTamMi() const;

    const std::shared_ptr<const DersTanimi>& ders() const { return ders_; }
    const std::vector<std::unique_ptr<Degerlendirme>>& bilesenler() const {
        return bilesenler_;
    }

private:
    std::shared_ptr<const DersTanimi> ders_;
    std::vector<std::unique_ptr<Degerlendirme>> bilesenler_;
};

} // namespace okul
