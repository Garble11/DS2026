//
// Vector 模板类的成员函数实现。
// 由 Vector.h 在末尾包含；也可单独作为编译单元参与构建。
//

#ifndef UNTITLED1_VECTOR_CPP
#define UNTITLED1_VECTOR_CPP

#include "Vector.h"
#include <algorithm>
#include <utility>

/* ---------------- 内部辅助接口 ---------------- */

template <typename T>
void Vector<T>::copyFrom ( T const *A, Rank lo, Rank hi ) {
    if ( hi < lo ) hi = lo;
    _size = hi - lo;
    _capacity = std::max ( DEFAULT_CAPACITY, 2 * _size );
    _elem = new T[_capacity];
    for ( Rank i = 0; i < _size; ++i ) _elem[i] = A[lo + i];
}

template <typename T>
void Vector<T>::expand() {
    if ( _size < _capacity ) return; //空间尚够用
    int newCapacity = std::max ( DEFAULT_CAPACITY, 2 * _capacity );
    T* oldElem = _elem;
    _elem = new T[newCapacity];
    try {
        for ( Rank i = 0; i < _size; ++i ) _elem[i] = oldElem[i];
    } catch ( ... ) {
        delete[] _elem;
        _elem = oldElem;
        throw;
    }
    delete[] oldElem;
    _capacity = newCapacity;
}

template <typename T>
void Vector<T>::shrink() {
    if ( _capacity <= DEFAULT_CAPACITY ) return; //容量已足够小
    if ( _size * 4 > _capacity ) return; //装填因子仍大于 25%
    int newCapacity = std::max ( DEFAULT_CAPACITY, _capacity / 2 );
    if ( newCapacity >= _capacity ) return;
    T* oldElem = _elem;
    _elem = new T[newCapacity];
    try {
        for ( Rank i = 0; i < _size; ++i ) _elem[i] = oldElem[i];
    } catch ( ... ) {
        delete[] _elem;
        _elem = oldElem;
        throw;
    }
    delete[] oldElem;
    _capacity = newCapacity;
}

/* ---------------- 构造、析构与赋值 ---------------- */

template <typename T>
Vector<T>::Vector ( int c, int s, T v ) {
    _size = std::max ( 0, s );
    _capacity = std::max ( DEFAULT_CAPACITY, std::max ( c, _size ) );
    _elem = new T[_capacity];
    for ( Rank i = 0; i < _size; ++i ) _elem[i] = v;
}

template <typename T>
Vector<T>::Vector ( T const *A, Rank n ) { copyFrom ( A, 0, n ); }

template <typename T>
Vector<T>::Vector ( T const *A, Rank lo, Rank hi ) { copyFrom ( A, lo, hi ); }

template <typename T>
Vector<T>::Vector ( Vector<T> const &V ) { copyFrom ( V._elem, 0, V._size ); }

template <typename T>
Vector<T>::Vector ( Vector<T> const &V, Rank lo, Rank hi ) { copyFrom ( V._elem, lo, hi ); }

template <typename T>
Vector<T>::~Vector() { delete[] _elem; }

template <typename T>
Vector<T>& Vector<T>::operator= ( Vector<T> const &V ) {
    if ( this == &V ) return *this;
    int newSize = V._size;
    int newCapacity = std::max ( DEFAULT_CAPACITY, 2 * newSize );
    T* newElem = new T[newCapacity];
    try {
        for ( Rank i = 0; i < newSize; ++i ) newElem[i] = V._elem[i];
    } catch ( ... ) {
        delete[] newElem;
        throw;
    }
    delete[] _elem;
    _elem = newElem;
    _size = newSize;
    _capacity = newCapacity;
    return *this;
}

template <typename T>
void Vector<T>::swap ( Vector<T> &V ) noexcept {
    std::swap ( _size, V._size );
    std::swap ( _capacity, V._capacity );
    std::swap ( _elem, V._elem );
}

/* ---------------- 只读访问接口 ---------------- */

template <typename T>
T& Vector<T>::operator[] ( Rank r ) const { return _elem[r]; }

template <typename T>
int Vector<T>::disordered() const {
    int n = 0;
    for ( Rank i = 1; i < _size; ++i )
        if ( _elem[i] < _elem[i - 1] ) ++n;
    return n;
}

template <typename T>
Rank Vector<T>::find ( T const &e, Rank lo, Rank hi ) const {
    if ( lo < 0 ) lo = 0;
    if ( hi > _size ) hi = _size;
    for ( Rank i = lo; i < hi; ++i )
        if ( _elem[i] == e ) return i;
    return lo - 1; //失败时返回查找区间左侧的前驱
}

template <typename T>
Rank Vector<T>::search ( T const &e, Rank lo, Rank hi ) const {
    while ( lo < hi ) {
        Rank mid = lo + ( hi - lo ) / 2;
        if ( e < _elem[mid] ) hi = mid;
        else if ( _elem[mid] < e ) lo = mid + 1;
        else return mid;
    }
    return -1;
}

/* ---------------- 可写访问接口 ---------------- */

template <typename T>
Rank Vector<T>::insert ( Rank r, T const &e ) {
    expand(); //若已满则先扩容
    for ( Rank i = _size; i > r; --i ) _elem[i] = _elem[i - 1];
    _elem[r] = e;
    ++_size;
    return r;
}

template <typename T>
T Vector<T>::remove ( Rank r ) {
    T e = _elem[r];
    remove ( r, r + 1 );
    return e;
}

template <typename T>
int Vector<T>::remove ( Rank lo, Rank hi ) {
    if ( lo < 0 ) lo = 0;
    if ( hi > _size ) hi = _size;
    if ( hi <= lo ) return 0;
    int n = hi - lo;
    for ( Rank i = hi; i < _size; ++i ) _elem[i - n] = _elem[i];
    _size -= n;
    shrink();
    return n;
}

template <typename T>
void Vector<T>::unsort ( Rank lo, Rank hi ) {
    for ( Rank i = hi - lo; i > 0; --i )
        std::swap ( _elem[lo + i - 1], _elem[lo + std::rand() % i] );
}

template <typename T>
int Vector<T>::deduplicate() {
    int oldSize = _size;
    Rank i = 1;
    while ( i < _size ) {
        if ( find ( _elem[i], 0, i ) < 0 ) ++i;
        else remove ( i );
    }
    return oldSize - _size;
}

template <typename T>
int Vector<T>::uniquify() {
    if ( _size < 2 ) return 0;
    int oldSize = _size;
    Rank i = 0, j = 0;
    while ( ++j < _size )
        if ( _elem[i] != _elem[j] ) _elem[++i] = _elem[j];
    _size = ++i;
    shrink();
    return oldSize - _size;
}

/* ---------------- 排序 ---------------- */

template <typename T>
bool Vector<T>::bubble ( Rank lo, Rank hi ) {
    bool sorted = true;
    while ( ++lo < hi )
        if ( _elem[lo] < _elem[lo - 1] ) { //自左向右，逆序则交换，最大值逐步右移
            std::swap ( _elem[lo - 1], _elem[lo] );
            sorted = false;
        }
    return sorted;
}

template <typename T>
void Vector<T>::bubbleSort ( Rank lo, Rank hi ) {
    while ( !bubble ( lo, hi-- ) );
}

template <typename T>
Rank Vector<T>::max ( Rank lo, Rank hi ) {
    Rank m = lo;
    for ( Rank i = lo + 1; i < hi; ++i )
        if ( _elem[m] < _elem[i] ) m = i;
    return m;
}

template <typename T>
void Vector<T>::selectionSort ( Rank lo, Rank hi ) {
    while ( lo < hi ) {
        Rank m = max ( lo, hi );
        std::swap ( _elem[m], _elem[--hi] );
    }
}

template <typename T>
void Vector<T>::merge ( Rank lo, Rank mi, Rank hi ) {
    T* A = _elem + lo;
    Rank lb = mi - lo;
    if ( lb <= 0 ) return;
    T* B = new T[lb];
    for ( Rank i = 0; i < lb; ++i ) B[i] = A[i];
    Rank lc = hi - mi;
    T* C = _elem + mi;
    for ( Rank i = 0, j = 0, k = 0; ( j < lb ) || ( k < lc ); ) {
        if ( ( j < lb ) && ( !( k < lc ) || !( C[k] < B[j] ) ) ) A[i++] = B[j++];
        if ( ( k < lc ) && ( !( j < lb ) || ( C[k] < B[j] ) ) ) A[i++] = C[k++];
    }
    delete[] B;
}

template <typename T>
void Vector<T>::mergeSort ( Rank lo, Rank hi ) {
    if ( hi - lo < 2 ) return;
    Rank mi = lo + ( hi - lo ) / 2;
    mergeSort ( lo, mi );
    mergeSort ( mi, hi );
    merge ( lo, mi, hi );
}

template <typename T>
Rank Vector<T>::partition ( Rank lo, Rank hi ) {
    std::swap ( _elem[lo], _elem[lo + std::rand() % ( hi - lo )] );
    T pivot = _elem[lo];
    Rank mi = lo;
    for ( Rank k = lo + 1; k < hi; ++k )
        if ( _elem[k] < pivot ) std::swap ( _elem[++mi], _elem[k] );
    std::swap ( _elem[lo], _elem[mi] );
    return mi;
}

template <typename T>
void Vector<T>::quickSort ( Rank lo, Rank hi ) {
    if ( hi - lo < 2 ) return;
    Rank mi = partition ( lo, hi );
    quickSort ( lo, mi );
    quickSort ( mi + 1, hi );
}

template <typename T>
void Vector<T>::heapSort ( Rank lo, Rank hi ) {
    std::make_heap ( _elem + lo, _elem + hi );
    std::sort_heap ( _elem + lo, _elem + hi );
}

template <typename T>
void Vector<T>::sort ( Rank lo, Rank hi ) {
    if ( hi - lo < 2 ) return;
    mergeSort ( lo, hi ); //归并排序稳定且最坏情况也是 O(n log n)
}

/* ---------------- 遍历 ---------------- */

template <typename T>
void Vector<T>::traverse ( void ( *visit ) ( T& ) ) {
    for ( Rank i = 0; i < _size; ++i ) visit ( _elem[i] );
}

template <typename T>
template <typename VST>
void Vector<T>::traverse ( VST &visit ) {
    for ( Rank i = 0; i < _size; ++i ) visit ( _elem[i] );
}

#endif //UNTITLED1_VECTOR_CPP
