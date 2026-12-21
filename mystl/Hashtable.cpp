//
// Hashtable 模板类的成员函数实现。
// 由 Hashtable.h 在末尾包含；也可单独作为编译单元参与构建。
//

#ifndef UNTITLED1_HASHTABLE_CPP
#define UNTITLED1_HASHTABLE_CPP

#include "Hashtable.h"
#include <algorithm>
#include <utility>

namespace {
inline bool hashtableIsPrime ( int n ) {
    if ( n < 2 ) return false;
    if ( n % 2 == 0 ) return n == 2;
    for ( int d = 3; 1LL * d * d <= n; d += 2 )
        if ( n % d == 0 ) return false;
    return true;
}
} //namespace

template <typename K, typename V>
int Hashtable<K, V>::nextPrime ( int n ) {
    if ( n <= 2 ) return 2;
    if ( n % 2 == 0 ) ++n;
    while ( !hashtableIsPrime ( n ) ) n += 2;
    return n;
}

/* ---------------- 构造、析构、拷贝与移动 ---------------- */

template <typename K, typename V>
Hashtable<K, V>::Hashtable ( int c )
    : ht ( nullptr ), M ( 0 ), N ( 0 ), lazyRemoval ( nullptr ) {
    M = nextPrime ( std::max ( c, 5 ) ); //桶数取不小于c（且不小于默认值5）的素数
    ht = new Entry<K, V>*[M](); //值初始化：各桶指针均为空
    lazyRemoval = new Bitmap ( M ); //记录懒惰删除位
}

template <typename K, typename V>
void Hashtable<K, V>::ensureInitialized() {
    if ( ht ) return;
    M = nextPrime ( 5 );
    ht = new Entry<K, V>*[M]();
    lazyRemoval = new Bitmap ( M );
    N = 0;
}

template <typename K, typename V>
Hashtable<K, V>::Hashtable ( Hashtable<K, V> const& other )
    : ht ( nullptr ), M ( 0 ), N ( 0 ), lazyRemoval ( nullptr ) {
    if ( !other.ht ) { //从已被移动的对象拷贝
        ensureInitialized();
        return;
    }
    M = other.M;
    N = other.N;
    ht = new Entry<K, V>*[M]();
    lazyRemoval = new Bitmap ( M );
    for ( int i = 0; i < M; ++i ) {
        if ( other.ht[i] ) ht[i] = new Entry<K, V> ( *other.ht[i] ); //深拷贝每个词条
        if ( other.lazyRemoval && other.lazyRemoval->test ( i ) ) lazyRemoval->set ( i ); //保留懒惰删除标记
    }
}

template <typename K, typename V>
Hashtable<K, V>::Hashtable ( Hashtable<K, V>&& other ) noexcept
    : ht ( other.ht ), M ( other.M ), N ( other.N ), lazyRemoval ( other.lazyRemoval ) {
    other.ht = nullptr;
    other.M = 0;
    other.N = 0;
    other.lazyRemoval = nullptr;
}

template <typename K, typename V>
Hashtable<K, V>& Hashtable<K, V>::operator= ( Hashtable<K, V> const& other ) {
    if ( this != &other ) {
        Hashtable<K, V> tmp ( other ); //先深拷贝；失败时this不变
        swap ( tmp );
    }
    return *this;
}

template <typename K, typename V>
Hashtable<K, V>& Hashtable<K, V>::operator= ( Hashtable<K, V>&& other ) noexcept {
    if ( this != &other ) {
        Hashtable<K, V> tmp ( std::move ( other ) );
        swap ( tmp );
    }
    return *this;
}

template <typename K, typename V>
void Hashtable<K, V>::swap ( Hashtable<K, V>& other ) noexcept {
    std::swap ( ht, other.ht );
    std::swap ( M, other.M );
    std::swap ( N, other.N );
    std::swap ( lazyRemoval, other.lazyRemoval );
}

template <typename K, typename V>
Hashtable<K, V>::~Hashtable() {
    if ( ht ) {
        for ( int i = 0; i < M; ++i )
            if ( ht[i] ) delete ht[i]; //释放非空桶中的词条
        delete[] ht; //释放桶数组
    }
    delete lazyRemoval; //释放位图
    ht = nullptr;
    lazyRemoval = nullptr;
    M = N = 0;
}

/* ---------------- 试探与重散列 ---------------- */

template <typename K, typename V>
int Hashtable<K, V>::probe4Hit ( const K& k ) {
    for ( int r = hashCode ( k ) % M; ; r = ( r + 1 ) % M ) {
        //跳过不匹配的非空桶；同时跳过被懒惰删除的空桶（它们不能截断查找链）
        if ( ht[r] ) {
            if ( keyEqual ( k, ht[r]->key ) ) return r;
        } else if ( !lazyRemoval->test ( r ) ) {
            return r; //真正的空桶：查找失败
        }
    }
}

template <typename K, typename V>
int Hashtable<K, V>::probe4Free ( const K& k ) {
    //首个可用空桶（包括已被懒惰删除的空桶）
    for ( int r = hashCode ( k ) % M; ; r = ( r + 1 ) % M )
        if ( !ht[r] ) return r;
}

template <typename K, typename V>
void Hashtable<K, V>::rehash() {
    int oldM = M;
    Entry<K, V>** oldHt = ht;
    int oldN = N;

    //新容量至少为4N（素数），使重散列后的装填因子不超过25%
    int target = oldN > 0 ? 4 * oldN : 5;
    if ( target < 5 ) target = 5;
    M = nextPrime ( target );
    ht = new Entry<K, V>*[M](); //新桶数组全部置空
    N = 0;
    delete lazyRemoval; //旧懒惰删除标记作废
    lazyRemoval = new Bitmap ( M );

    for ( int i = 0; i < oldM; ++i ) {
        if ( oldHt[i] ) {
            Entry<K, V>* e = oldHt[i];
            put ( e->key, e->value ); //按新表长重新散列并插入副本
            delete e; //释放旧词条，避免重散列造成内存泄漏
        }
    }
    delete[] oldHt; //旧桶数组本身
}

/* ---------------- 词典接口 ---------------- */

template <typename K, typename V>
bool Hashtable<K, V>::put ( K k, V v ) {
    if ( !ht ) ensureInitialized(); //移动后的对象重新投入使用

    if ( ht[probe4Hit ( k )] ) return false; //关键码雷同：忽略本次插入
    int r = probe4Free ( k ); //找一个可用空桶
    ht[r] = new Entry<K, V> ( k, v );
    ++N;
    lazyRemoval->clear ( r ); //若该桶曾被懒惰删除，清除标记
    if ( 2LL * ( N + lazyRemoval->size() ) > M ) rehash(); //装填因子（含懒惰删除）高于50%
    return true;
}

template <typename K, typename V>
V* Hashtable<K, V>::get ( K k ) {
    if ( !ht ) return nullptr;
    int r = probe4Hit ( k );
    return ht[r] ? &ht[r]->value : nullptr;
}

template <typename K, typename V>
bool Hashtable<K, V>::remove ( K k ) {
    if ( !ht ) return false;
    int r = probe4Hit ( k );
    if ( !ht[r] ) return false; //目标词条不存在
    delete ht[r];
    ht[r] = nullptr;
    --N;
    lazyRemoval->set ( r ); //留下懒惰删除标记，保证查找链不被截断
    return true;
}

#endif //UNTITLED1_HASHTABLE_CPP
