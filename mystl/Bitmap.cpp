//
// Bitmap 类的成员函数实现。
// 由 Bitmap.h 在末尾包含；也可单独作为编译单元参与构建。
//

#ifndef UNTITLED1_BITMAP_CPP
#define UNTITLED1_BITMAP_CPP

#include "Bitmap.h"
#include <algorithm>
#include <utility>

inline Bitmap::Bitmap ( int n )
    : _M ( nullptr ), _capacity ( 0 ), _bytes ( 0 ), _size ( 0 ) {
    _capacity = std::max ( n, 8 );
    _bytes = ( _capacity + 7 ) / 8;
    _M = new unsigned char[_bytes](); //全部清零
}

inline Bitmap::Bitmap ( Bitmap const& other )
    : _M ( new unsigned char[other._bytes]() ), _capacity ( other._capacity ),
      _bytes ( other._bytes ), _size ( other._size ) {
    for ( int i = 0; i < _bytes; ++i ) _M[i] = other._M[i];
}

inline Bitmap::Bitmap ( Bitmap&& other ) noexcept
    : _M ( other._M ), _capacity ( other._capacity ), _bytes ( other._bytes ), _size ( other._size ) {
    other._M = nullptr;
    other._capacity = other._bytes = other._size = 0;
}

inline Bitmap& Bitmap::operator= ( Bitmap const& other ) {
    if ( this != &other ) {
        Bitmap tmp ( other );
        swap ( tmp );
    }
    return *this;
}

inline Bitmap& Bitmap::operator= ( Bitmap&& other ) noexcept {
    if ( this != &other ) {
        Bitmap tmp ( std::move ( other ) );
        swap ( tmp );
    }
    return *this;
}

inline void Bitmap::swap ( Bitmap& other ) noexcept {
    std::swap ( _M, other._M );
    std::swap ( _capacity, other._capacity );
    std::swap ( _bytes, other._bytes );
    std::swap ( _size, other._size );
}

inline Bitmap::~Bitmap() {
    delete[] _M;
    _M = nullptr;
    _capacity = _bytes = _size = 0;
}

inline void Bitmap::expand ( int k ) {
    if ( k < _capacity ) return;
    int newCapacity = std::max ( _capacity * 2, k + 1 );
    int newBytes = ( newCapacity + 7 ) / 8;
    unsigned char* newM = new unsigned char[newBytes](); //新空间清零
    for ( int i = 0; i < _bytes; ++i ) newM[i] = _M[i];
    delete[] _M;
    _M = newM;
    _capacity = newCapacity;
    _bytes = newBytes;
}

inline bool Bitmap::test ( int k ) {
    if ( k < 0 ) return false;
    expand ( k );
    return ( _M[k >> 3] & ( 0x80u >> ( k & 7 ) ) ) != 0;
}

inline void Bitmap::set ( int k ) {
    if ( k < 0 ) return;
    expand ( k );
    unsigned char mask = static_cast<unsigned char> ( 0x80u >> ( k & 7 ) );
    if ( !( _M[k >> 3] & mask ) ) {
        _M[k >> 3] |= mask;
        ++_size;
    }
}

inline void Bitmap::clear ( int k ) {
    if ( k < 0 || k >= _capacity ) return;
    unsigned char mask = static_cast<unsigned char> ( 0x80u >> ( k & 7 ) );
    if ( _M[k >> 3] & mask ) {
        _M[k >> 3] &= static_cast<unsigned char> ( ~mask );
        --_size;
    }
}

#endif //UNTITLED1_BITMAP_CPP
