//
// 散列表 Hashtable：采用除余法 + 线性试探 + 懒惰删除，装填因子过高时重散列。
//

#ifndef UNTITLED1_HASHTABLE_H
#define UNTITLED1_HASHTABLE_H

#include "Dictionary.h" //引入词典ADT
#include "Bitmap.h"     //引入位图
#include "Entry.h"
#include "HashCode.h"
#include <cstring>
#include <type_traits>
#include <utility>

template <typename K, typename V> //key、value
class Hashtable : public Dictionary<K, V> { //符合Dictionary接口的Hashtable模板类
private:
    Entry<K, V>** ht; //桶数组，存放词条指针
    int M; //桶数组容量
    int N; //词条数量
    Bitmap* lazyRemoval; //懒惰删除标记
    void ensureInitialized(); //移动后的空对象需要使用时补建空表
    static int nextPrime ( int n ); //不小于n的最小素数
    template <typename T>
    static bool keyEqual ( T const& a, T const& b ) { //关键码判等；C字符串按内容比较
        using D = std::remove_cv_t<std::remove_reference_t<T>>;
        if constexpr ( std::is_pointer_v<D> &&
                       std::is_same_v<std::remove_cv_t<std::remove_pointer_t<D>>, char> ) {
            if ( !a || !b ) return a == b;
            return std::strcmp ( a, b ) == 0;
        } else {
            return a == b;
        }
    }
protected:
    int probe4Hit ( const K& k ); //沿关键码k对应的查找链，找到词条匹配的桶
    int probe4Free ( const K& k ); //沿关键码k对应的查找链，找到首个可用空桶
    void rehash(); //重散列算法：扩充桶数组，保证装填因子在警戒线以下
public:
    Hashtable ( int c = 5 ); //创建一个容量不小于c的散列表（为测试暂时选用较小的默认值）
    Hashtable ( Hashtable<K, V> const& other ); //深拷贝
    Hashtable ( Hashtable<K, V>&& other ) noexcept; //移动
    Hashtable<K, V>& operator= ( Hashtable<K, V> const& other ); //深拷贝赋值
    Hashtable<K, V>& operator= ( Hashtable<K, V>&& other ) noexcept; //移动赋值
    void swap ( Hashtable<K, V>& other ) noexcept; //交换两个散列表
    ~Hashtable() override; //释放桶数组及其中各（非空）元素所指向的词条
    int size() const override { return N; } //当前的词条数目
    bool put ( K, V ) override; //插入（禁止雷同词条，故可能失败）
    V* get ( K k ) override; //读取
    bool remove ( K k ) override; //删除
}; //Hashtable

// Hashtable 是模板类，其成员函数的实现必须在使用点可见。
#include "Hashtable.cpp"

#endif //UNTITLED1_HASHTABLE_H
