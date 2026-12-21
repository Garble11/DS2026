//
// BST 模板类的成员函数实现。
// 由 BST.h 在末尾包含；也可单独作为编译单元参与构建。
//

#ifndef UNTITLED1_BST_CPP
#define UNTITLED1_BST_CPP

#include "BST.h"
#include <utility>

/* ---------------- 查找、插入、删除 ---------------- */

template <typename T>
BinNodePosi(T)& BST<T>::search ( const T& e ) {
    //空树或恰在树根命中：此时命中节点没有父亲，故_hot为空
    if ( !this->_root || e == this->_root->data ) {
        this->_hot = nullptr;
        return this->_root;
    }
    for ( this->_hot = this->_root; ; ) { //自顶而下
        BinNodePosi(T)& v = ( e < this->_hot->data ) ? this->_hot->lc : this->_hot->rc;
        if ( !v || e == v->data ) return v;
        this->_hot = v;
    }
    //返回目标节点位置的引用：命中时指向该节点，失败时指向其应插入的空指针域
    //无论命中还是失败，_hot均指向返回位置v的父亲（v为树根时_hot为空）
}

template <typename T>
BinNodePosi(T) BST<T>::insert ( const T& e ) {
    BinNodePosi(T)& x = search ( e );
    if ( x ) return x; //若已存在，不重复插入
    x = new BinNode<T> ( e, this->_hot ); //直接挂到查找失败的位置上
    ++this->_size;
    this->updateHeightAbove ( x ); //更新新节点及其祖先的高度
    return x;
}

template <typename T>
bool BST<T>::remove ( const T& e ) {
    BinNodePosi(T)& x = search ( e );
    if ( !x ) return false; //目标不存在
    removeAt ( x, this->_hot ); //按BST规则删除节点，_hot记录实际被删节点的父亲
    --this->_size;
    this->updateHeightAbove ( this->_hot ); //更新受影响的祖先高度
    return true;
}

// 删除x所指向的节点：若有两个孩子，则与其直接后继交换数据后删除后继节点。
// 返回实际被删除节点的接替者；hot被设为实际被删除节点的父亲。
template <typename T>
BinNodePosi(T) BST<T>::removeAt ( BinNodePosi(T)& x, BinNodePosi(T)& hot ) {
    BinNodePosi(T) w = x; //实际被摘除的节点，初值同x
    BinNodePosi(T) succ = nullptr; //实际被删除节点的接替者
    if ( !x->lc ) { //无左孩子：直接用右孩子接替
        succ = x = x->rc;
    } else if ( !x->rc ) { //无右孩子：直接用左孩子接替
        succ = x = x->lc;
    } else { //左右孩子都有：选择中序直接后继作为实际被摘除的节点
        w = w->succ(); //后继一定在x的右子树中，且没有左孩子
        std::swap ( x->data, w->data );
        BinNodePosi(T) u = w->parent;
        if ( u == x ) u->rc = succ = w->rc; //w恰为x的右孩子
        else u->lc = succ = w->rc; //w为u的左孩子
    }
    hot = w->parent; //记录实际被删除节点的父亲
    if ( succ ) succ->parent = hot; //接替者与hot相联
    delete w; //释放被摘除的节点
    return succ;
}

/* ---------------- 3 + 4 重构与统一旋转 ---------------- */

template <typename T>
BinNodePosi(T) BST<T>::connect34 (
    BinNodePosi(T) a, BinNodePosi(T) b, BinNodePosi(T) c,
    BinNodePosi(T) T0, BinNodePosi(T) T1, BinNodePosi(T) T2, BinNodePosi(T) T3
) {
    a->lc = T0; if ( T0 ) T0->parent = a;
    a->rc = T1; if ( T1 ) T1->parent = a;
    this->updateHeight ( a );

    c->lc = T2; if ( T2 ) T2->parent = c;
    c->rc = T3; if ( T3 ) T3->parent = c;
    this->updateHeight ( c );

    b->lc = a; a->parent = b;
    b->rc = c; c->parent = b;
    this->updateHeight ( b );
    return b; //该局部子树的新根
    //b与上层节点（b原先的父节点）之间的联接由rotateAt()或调用者负责
}

// 传入节点v为孙辈；按v、p、g的四种相对位置统一重构，并把新子树根接回原树。
template <typename T>
BinNodePosi(T) BST<T>::rotateAt ( BinNodePosi(T) x ) {
    BinNodePosi(T) p = x->parent;
    BinNodePosi(T) g = p->parent;
    BinNodePosi(T) gg = g->parent; //原曾祖父节点
    bool gWasLeft = gg && ( gg->lc == g ); //g原来是gg的哪一侧孩子
    BinNodePosi(T) newRoot;

    if ( g->lc == p ) { //p是g的左孩子（zig）
        if ( p->lc == x ) { //v是p的左孩子：zig-zig
            p->parent = gg;
            newRoot = connect34 ( x, p, g, x->lc, x->rc, p->rc, g->rc );
        } else { //v是p的右孩子：zig-zag
            x->parent = gg;
            newRoot = connect34 ( p, x, g, p->lc, x->lc, x->rc, g->rc );
        }
    } else { //p是g的右孩子（zag）
        if ( p->lc == x ) { //v是p的左孩子：zag-zig
            x->parent = gg;
            newRoot = connect34 ( g, x, p, g->lc, x->lc, x->rc, p->rc );
        } else { //v是p的右孩子：zag-zag
            p->parent = gg;
            newRoot = connect34 ( g, p, x, g->lc, p->lc, x->lc, x->rc );
        }
    }

    //connect34()已把newRoot->parent置为gg，这里只需更新gg的孩子指针或树根
    if ( gg ) {
        if ( gWasLeft ) gg->lc = newRoot;
        else gg->rc = newRoot;
    } else {
        this->_root = newRoot;
    }
    return newRoot;
}

#endif //UNTITLED1_BST_CPP
