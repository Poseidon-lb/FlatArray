#include <array>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

template<int v = 0, typename ...Args>
bool is_non_negative_integer(const Args&...args) {
    return (... && (args >= v));
}

template<typename T, size_t D>
class Flat {
public:
    template<typename...E, 
        typename = std::enable_if_t<sizeof...(E) == D>,
        typename = std::enable_if_t<(std::is_integral_v<E> && ...)>>
    Flat(const E&...extent) {
        if (!is_non_negative_integer<1>(extent...)) {
            throw std::invalid_argument("Extents must be positive");
        }
        extent_ = {
            static_cast<size_t>(extent)...
        };
        size_t num = 1;
        size_[D] = num;
        for (int i = D - 1; i >= 0; i --) {
            if (num > std::numeric_limits<size_t>::max() / extent_[i]) {
                throw std::overflow_error("Array size overflow");
            }
            num *= extent_[i];
            size_[i] = num;
        }
        data_.assign(size_.front(), T{});
    }

    template<typename...E, 
        typename = std::enable_if_t<sizeof...(E) == D>,
        typename = std::enable_if_t<(std::is_integral_v<E> && ...)>>
    T &operator()(const E& ...extent) {
        return data_[index(extent...)];
    }

    template<typename...E,
        typename = std::enable_if_t<sizeof...(E) == D>,
        typename = std::enable_if_t<(std::is_integral_v<E> && ...)>>
    T &at(const E& ...extent) {
        if (!is_non_negative_integer<0>(extent...) || !less_than(extent...)) {
            throw std::out_of_range("Index out of range");
        }
        return data_[index(extent...)];
    }

    T *data() {
        return data_.data();
    }

    size_t size() const {
        return size_.front();
    }

    size_t extent(size_t i) const {
        return extent_[i];
    }  
private:
    template<typename...E>
    size_t index(const E &...extent) {
        return [&]<size_t...Index>(std::index_sequence<Index...>) {
            return (... + (extent * size_[Index + 1]));
        }(std::make_index_sequence<D>());
    }
    template<typename...E>
    bool less_than(const E &...extent) {
        return [&]<size_t...Index>(std::index_sequence<Index...>) {
            return ((extent < extent_[Index]) && ...);
        }(std::make_index_sequence<D>());
    }
private:
    std::array<size_t, D + 1> size_; //hh 每个维度的大小，包含第0维
    std::array<size_t, D> extent_;
    std::vector<T> data_;
};