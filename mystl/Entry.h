//
// 词条模板类：关键码key与数值value绑定的基本单位。
//

#ifndef UNTITLED1_ENTRY_H
#define UNTITLED1_ENTRY_H

template <typename K, typename V> struct Entry { //词条模板类
    K key; //关键码
    V value; //数值
    Entry ( K k = K(), V v = V() ) : key ( k ), value ( v ) {} //默认构造函数
    Entry ( Entry<K, V> const& e ) : key ( e.key ), value ( e.value ) {} //克隆
    Entry<K, V>& operator= ( Entry<K, V> const& e ) {
        if ( this != &e ) {
            key = e.key;
            value = e.value;
        }
        return *this;
    }
    bool operator< ( Entry<K, V> const& e ) const { return key < e.key; } //小于
    bool operator> ( Entry<K, V> const& e ) const { return key > e.key; } //大于
    bool operator== ( Entry<K, V> const& e ) const { return key == e.key; } //等于
    bool operator!= ( Entry<K, V> const& e ) const { return key != e.key; } //不等
}; //Entry

#endif //UNTITLED1_ENTRY_H
