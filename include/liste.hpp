#pragma once

#include <cstddef>
#include <memory>
#include <utility>

namespace okul {

template<typename T>
struct Dugum {
    T deger;
    std::unique_ptr<Dugum<T>> sonraki;
};

template<typename T>
class ListeYineleyici {
public:
    explicit ListeYineleyici(Dugum<T>* dugum) : dugum_(dugum) {}

    T& operator*() const { return dugum_->deger; }

    ListeYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }

    bool operator!=(const ListeYineleyici& diger) const {
        return dugum_ != diger.dugum_;
    }

    bool operator==(const ListeYineleyici& diger) const {
        return dugum_ == diger.dugum_;
    }

private:
    Dugum<T>* dugum_;
};

template<typename T>
class ConstListeYineleyici {
public:
    explicit ConstListeYineleyici(const Dugum<T>* dugum) : dugum_(dugum) {}

    const T& operator*() const { return dugum_->deger; }

    ConstListeYineleyici& operator++() {
        dugum_ = dugum_->sonraki.get();
        return *this;
    }

    bool operator!=(const ConstListeYineleyici& diger) const {
        return dugum_ != diger.dugum_;
    }

    bool operator==(const ConstListeYineleyici& diger) const {
        return dugum_ == diger.dugum_;
    }

private:
    const Dugum<T>* dugum_;
};

template<typename T>
class Liste {
public:
    Liste() = default;
    Liste(const Liste&) = delete;
    Liste& operator=(const Liste&) = delete;

    void ekleSona(T deger) {
        auto yeniDugum = std::make_unique<Dugum<T>>(
            Dugum<T>{std::move(deger), nullptr}
        );
        Dugum<T>* ham = yeniDugum.get();

        if (bas_ == nullptr) {
            bas_ = std::move(yeniDugum);
        } else {
            son_->sonraki = std::move(yeniDugum);
        }

        son_ = ham;
        ++boyut_;
    }

    void temizle() {
        bas_.reset();
        son_ = nullptr;
        boyut_ = 0;
    }

    std::size_t boyut() const { return boyut_; }
    bool bosMu() const { return boyut_ == 0; }

    ListeYineleyici<T> begin() { return ListeYineleyici<T>(bas_.get()); }
    ListeYineleyici<T> end() { return ListeYineleyici<T>(nullptr); }

    ConstListeYineleyici<T> begin() const {
        return ConstListeYineleyici<T>(bas_.get());
    }
    ConstListeYineleyici<T> end() const {
        return ConstListeYineleyici<T>(nullptr);
    }

private:
    std::unique_ptr<Dugum<T>> bas_;
    Dugum<T>* son_ = nullptr;
    std::size_t boyut_ = 0;
};

} // namespace okul
