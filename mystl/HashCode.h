//
// 通用散列码函数：把各种类型的关键码映射为int范围内的非负整数。
//

#ifndef UNTITLED1_HASHCODE_H
#define UNTITLED1_HASHCODE_H

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <type_traits>

namespace hashtable_detail {

inline uint64_t mix ( uint64_t x ) { //64位混合器（SplitMix64），改善低位分布
    x += 0x9e3779b97f4a7c15ULL;
    x = ( x ^ ( x >> 30 ) ) * 0xbf58476d1ce4e5b9ULL;
    x = ( x ^ ( x >> 27 ) ) * 0x94d049bb133111ebULL;
    return x ^ ( x >> 31 );
}

inline unsigned int stringHash ( char const* s, std::size_t n ) { //教材中的字符串散列
    unsigned int h = 0;
    for ( std::size_t i = 0; i < n; ++i ) {
        h = ( h << 5 ) | ( h >> 27 ); //循环左移5位
        h += static_cast<unsigned char> ( s[i] );
    }
    return h;
}

} //namespace hashtable_detail

template <typename K>
int hashCode ( K const& k ) {
    using D = std::remove_cv_t<std::remove_reference_t<K>>;
    if constexpr ( std::is_same_v<D, std::string> ) {
        return static_cast<int> ( hashtable_detail::stringHash ( k.data(), k.size() ) & 0x7fffffffu );
    } else if constexpr ( std::is_same_v<D, std::string_view> ) {
        return static_cast<int> ( hashtable_detail::stringHash ( k.data(), k.size() ) & 0x7fffffffu );
    } else if constexpr ( std::is_array_v<D> &&
                          std::is_same_v<std::remove_cv_t<std::remove_extent_t<D>>, char> ) {
        std::size_t len = 0;
        while ( k[len] ) ++len;
        return static_cast<int> ( hashtable_detail::stringHash ( k, len ) & 0x7fffffffu );
    } else if constexpr ( std::is_integral_v<D> && !std::is_same_v<D, bool> ) {
        using U = std::make_unsigned_t<D>;
        return static_cast<int> ( hashtable_detail::mix ( static_cast<uint64_t> ( static_cast<U> ( k ) ) ) & 0x7fffffffULL );
    } else if constexpr ( std::is_same_v<D, bool> ) {
        return k ? 1 : 0;
    } else if constexpr ( std::is_enum_v<D> ) {
        using U = std::underlying_type_t<D>;
        return static_cast<int> (
            hashtable_detail::mix ( static_cast<uint64_t> ( static_cast<U> ( k ) ) ) & 0x7fffffffULL );
    } else if constexpr ( std::is_pointer_v<D> &&
                          std::is_same_v<std::remove_cv_t<std::remove_pointer_t<D>>, char> ) {
        //C风格字符串按内容散列（Hashtable中相应用keyEqual按内容判等）
        if ( !k ) return 0;
        std::size_t len = 0;
        while ( k[len] ) ++len;
        return static_cast<int> ( hashtable_detail::stringHash ( k, len ) & 0x7fffffffu );
    } else {
        std::size_t h = std::hash<D>{}( k );
        return static_cast<int> ( hashtable_detail::mix ( static_cast<uint64_t> ( h ) ) & 0x7fffffffULL );
    }
}

#endif //UNTITLED1_HASHCODE_H
