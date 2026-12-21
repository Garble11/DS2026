//
// 红黑树模板类：由BST派生，节点的height存放“黑高度”。
//

#ifndef UNTITLED1_REDBLACK_H
#define UNTITLED1_REDBLACK_H

#include "BST.h" //基于BST实现RedBlack
#include <utility>

template <typename T> class RedBlack : public BST<T> { //RedBlack树模板类
protected:
    static bool isRed ( BinNodePosi(T) p ) { return p && p->color == RB_RED; }
    static bool isBlack ( BinNodePosi(T) p ) { return !p || p->color == RB_BLACK; }
    static BinNodePosi(T) uncle ( BinNodePosi(T) x ) { //x的叔父
        BinNodePosi(T) p = x->parent;
        BinNodePosi(T) g = p->parent;
        return ( p == g->lc ) ? g->rc : g->lc;
    }
    static bool blackHeightUpdated ( BinNodePosi(T) x ) {
        //左右孩子的黑高度相等，且x自身的黑高度记录正确
        return stature ( x->lc ) == stature ( x->rc ) &&
               x->height == x->color + stature ( x->lc );
    }
    static int fixHeights ( BinNodePosi(T) x ); //自底向上重算黑高度（用于拷贝后）
    void solveDoubleRed ( BinNodePosi(T) x ); //双红修正
    void solveDoubleBlack ( BinNodePosi(T) x ); //双黑修正
    int updateHeight ( BinNodePosi(T) x ) override; //更新节点x的黑高度
public:
    RedBlack() : BST<T>() {}
    RedBlack ( RedBlack<T> const& other );
    RedBlack ( RedBlack<T>&& other ) noexcept;
    ~RedBlack() override = default;
    RedBlack<T>& operator= ( RedBlack<T> const& other );
    RedBlack<T>& operator= ( RedBlack<T>&& other ) noexcept;
    BinNodePosi(T) insert ( const T& e ) override; //插入（重写）
    bool remove ( const T& e ) override; //删除（重写）
// BST::search()等其余接口可直接沿用
}; //RedBlack

// RedBlack 是模板类，其成员函数的实现必须在使用点可见。
#include "RedBlack.cpp"

#endif //UNTITLED1_REDBLACK_H
