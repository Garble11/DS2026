//
// AVL 树模板类：由 BST 派生，插入和删除后通过 3 + 4 重构保持平衡。
//

#ifndef UNTITLED1_AVL_H
#define UNTITLED1_AVL_H

#include "BST.h" //基于BST实现AVL树

template <typename T> class AVL : public BST<T> { //由BST派生AVL树模板类
protected:
    static bool isBalanced ( BinNodePosi(T) g ) { //平衡因子在[-1, 1]内
        if ( !g ) return true;
        int bf = stature ( g->lc ) - stature ( g->rc );
        return -1 <= bf && bf <= 1;
    }
    static BinNodePosi(T) tallerChild ( BinNodePosi(T) x ) { //取x的更高孩子
        if ( stature ( x->lc ) > stature ( x->rc ) ) return x->lc;
        if ( stature ( x->lc ) < stature ( x->rc ) ) return x->rc;
        //等高时优先选择与x相对其父同侧者（便于用一次单旋恢复平衡）
        return ( x->parent && x == x->parent->lc ) ? x->lc : x->rc;
    }
public:
    BinNodePosi(T) insert ( const T& e ) override; //插入（重写）
    bool remove ( const T& e ) override; //删除（重写）
    // BST::search()等其余接口可直接沿用
}; //AVL

// AVL 是模板类，其成员函数的实现必须在使用点可见。
#include "AVL.cpp"

#endif //UNTITLED1_AVL_H
