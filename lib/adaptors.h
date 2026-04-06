#pragma once
#include <vector>

namespace Adaptors{
    template<typename Cont>
    concept Container = requires(Cont c) {
        typename Cont::value_type;
    };
    template <typename T>
    concept lambda = requires { &T::operator(); };

    template<typename T>
    concept Function = std::is_function_v<std::remove_pointer_t<std::remove_reference_t<T>>> || lambda<T>;


    template<typename T>
    concept Integral = std::is_integral<T>::value;

    template<typename Cont>
    concept AssociativeContainer = requires(Cont c) {
        typename Cont::key_type;
        typename Cont::mapped_type;
    };

    template <Container Type, Function Func>
    auto transform(Type range, Func f) {
        Type data;
        auto beg = range.begin();
        auto end = range.end();
        while(beg != end) {
            data.push_back(f(*beg));
            beg++;
        }
        return data;
    }

    template <Container Type, Function Func>
    auto filter(Type range, Func f) {
        Type data;
        auto beg = range.begin();
        auto end = range.end();
        while(beg != end) {
            if(f(*beg)) {
                data.push_back(*beg);
            }
            beg++;
        }
        return data;
    }
    template <Container Type, Integral TypeCount>
    auto take(Type range, TypeCount n) {
        Type data;
        auto beg = range.begin();
        auto end = range.end();
        TypeCount count = 0;
        while(beg != end && count < n) {
            data.push_back(*beg);
            beg++;
            ++count;
        }
        return data;
    }
    template <Container Type, Integral TypeCount>
    auto drop(Type range, TypeCount n) {
        Type data;
        auto beg = range.begin();
        auto end = range.end();
        TypeCount count = 0;
        while(beg != end) {
            ++count;
            if(count > n) {
                data.push_back(*beg);
            }            
            beg++;
        }
        return data;
    }
    template <Container Type>
    auto reverse(Type range) {
        Type data;
        auto beg = range.rbegin();
        auto end = range.rend();
        while(beg != end) {
            data.push_back(*beg); 
            beg++;
        }
        return data;
    }

    template <AssociativeContainer Type>
    auto keys(Type range) {
        using KeyType = std::remove_reference_t<decltype(range)>::key_type;
        std::vector<KeyType> data;
        for(auto& [key, value] : range) {
            data.push_back(key);
        }
        return data;
    }

    template <AssociativeContainer Type>
    auto values(Type range) {
        using ValueType = std::remove_reference_t<decltype(range)>::mapped_type;
        std::vector<ValueType> data;
        for(auto& [key, value] : range) {
            data.push_back(value);
        }
        return data;
    }
    
    template<Function Func>
    auto filter(Func pred) {
        return [=](auto data) {
            static_assert(Container<decltype(data)>, "Wrong container provided for filter");
            decltype(data) result;
            for (const auto& item : data) {
                if (pred(item)) {
                    result.push_back(item);
                }
            }
            return result;
        };
    }


    template<Function Func>
    auto transform(Func f) {
        return [=](auto data) {
            static_assert(Container<decltype(data)>, "Wrong container provided for transform");
            decltype(data) result;
            for (const auto& item : data) {
                result.push_back(f(item));
            }
            return result;
        };
    }

    template<Integral Type>
    auto take(Type n) {
        return [=](auto data) {
            static_assert(Container<decltype(data)>, "Wrong container provided for take");
            decltype(data) result;
            Type cnt = 0;
            for (const auto& item : data) {
                if (cnt < n) {
                    result.push_back(item);
                }
                ++cnt;
            }
            return result;
        };
    }

    template<Integral Type>
    auto drop(Type n) {
        return [=](auto data) {
            static_assert(Container<decltype(data)>, "Wrong container provided for drop");
            decltype(data) result;
            Type cnt = 0;
            for (const auto& item : data) {
                ++cnt;
                if (cnt > n) {
                    result.push_back(item);
                }
            }
            return result;
        };
    }

    auto reverse() {
        return [=](auto data) {
            static_assert(Container<decltype(data)>, "Wrong container provided for reverse");
            decltype(data) result;
            for (auto it = data.rbegin(); it != data.rend(); ++it) {
                result.push_back(*it);
            }
            return result;
        };
    }

    auto keys() {
        return [=](auto data) {
            static_assert(AssociativeContainer<decltype(data)>, "Wrong container provided for keys");
            using ValueType = std::remove_reference_t<decltype(data)>::key_type;
            std::vector<ValueType> result;
            for (auto& [key, value] : data) {
                result.push_back(key);
            }
            return result;
        };
    }

    auto values() {
        return [=](auto data) {
            static_assert(AssociativeContainer<decltype(data)>, "Wrong container provided for values");
            using ValueType = std::remove_reference_t<decltype(data)>::mapped_type;
            std::vector<ValueType> result;
            for (auto& [key, value] : data) {
                result.push_back(value);
            }
            return result;
        };
    }

    template<typename T, typename Func>
    auto operator|(const T& data, Func func) {
        return func(data);
    }
    
    #define keys keys()
    #define values values()
    #define reversed reverse()

}