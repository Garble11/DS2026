//
// 伸展树模板类：由 BST 派生，每次查找、插入、删除都把相关节点伸展至根。
//

#ifndef UNTITLED1_SPLAY_H
#define UNTITLED1_SPLAY_H

#include "BST.h" //基于BST实现Splay

template <typename T> class Splay : public BST<T> { //由BST派生的Splay树模板类
protected:
    //在节点p与左孩子lc（可能为空）之间建立父子关系
    static void attachLc ( BinNodePosi(T) p, BinNodePosi(T) lc ) {
        p->lc = lc;
        if ( lc ) lc->parent = p;
    }
    //在节点p与右孩子rc（可能为空）之间建立父子关系
    static void attachRc ( BinNodePosi(T) p, BinNodePosi(T) rc ) {
        p->rc = rc;
        if ( rc ) rc->parent = p;
    }
    BinNodePosi(T) splay ( BinNodePosi(T) v ); //将节点v伸展至根
public:
    BinNodePosi(T) & search ( const T& e ) override; //查找（重写）
    BinNodePosi(T) insert ( const T& e ) override; //插入（重写）
    bool remove ( const T& e ) override; //删除（重写）
}; //Splay

// Splay 是模板类，其成员函数的实现必须在使用点可见。
#include "Splay.cpp"

#endif //UNTITLED1_SPLAY_H
