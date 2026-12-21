//
// RedBlack 模板类的成员函数实现。
// 本项目约定：空节点高度为-1，红节点贡献0层黑高度，黑节点贡献1层。
//

#ifndef UNTITLED1_REDBLACK_CPP
#define UNTITLED1_REDBLACK_CPP

#include "RedBlack.h"
#include <algorithm>
#include <utility>

/* ---------------- 黑高度与构造、拷贝、移动 ---------------- */

template <typename T>
int RedBlack<T>::updateHeight ( BinNodePosi(T) x ) {
    if ( !x ) return -1;
    return x->height = x->color + std::max ( stature ( x->lc ), stature ( x->rc ) );
}

template <typename T>
int RedBlack<T>::fixHeights ( BinNodePosi(T) x ) {
    if ( !x ) return -1;
    int l = fixHeights ( x->lc );
    int r = fixHeights ( x->rc );
    x->height = x->color + std::max ( l, r );
    return x->height;
}

template <typename T>
RedBlack<T>::RedBlack ( RedBlack<T> const& other ) : BST<T> ( other ) {
    fixHeights ( this->_root ); //基类的深拷贝按普通高度计算，这里改为黑高度
}

template <typename T>
RedBlack<T>::RedBlack ( RedBlack<T>&& other ) noexcept : BST<T> ( std::move ( other ) ) {}

template <typename T>
RedBlack<T>& RedBlack<T>::operator= ( RedBlack<T> const& other ) {
    if ( this != &other ) {
        BST<T>::operator= ( other );
        fixHeights ( this->_root );
    }
    return *this;
}

template <typename T>
RedBlack<T>& RedBlack<T>::operator= ( RedBlack<T>&& other ) noexcept {
    BST<T>::operator= ( std::move ( other ) );
    return *this;
}

/* ---------------- 插入与双红修正 ---------------- */

template <typename T>
BinNodePosi(T) RedBlack<T>::insert ( const T& e ) { //将e插入红黑树
    BinNodePosi(T)& x = this->search ( e );
    if ( x ) return x; //关键码已存在

    //新节点为红叶子。按本项目的空高度-1约定，红叶子黑高度为-1
    x = new BinNode<T> ( e, this->_hot, nullptr, nullptr, -1, 1, RB_RED );
    ++this->_size;
    BinNodePosi(T) xOld = x;
    solveDoubleRed ( x ); //如有双红缺陷则修正之
    return xOld; //返回新插入的节点位置
}

template <typename T>
void RedBlack<T>::solveDoubleRed ( BinNodePosi(T) x ) { //x当前必为红
    while ( true ) {
        if ( !x->parent ) { //已到树根：染黑，整树黑高度随之增加一层
            x->color = RB_BLACK;
            ++x->height;
            return;
        }
        BinNodePosi(T) p = x->parent;
        if ( isBlack ( p ) ) return; //父亲为黑，双红缺陷已消除
        BinNodePosi(T) g = p->parent; //祖父必存在且为黑
        BinNodePosi(T) u = uncle ( x ); //叔父

        if ( isBlack ( u ) ) { //RR-1：叔父为黑（含空），通过一次旋转完成修复
            bool xLeft = ( x == p->lc );
            bool pLeft = ( p == g->lc );
            //若x与p同侧，则p由红转黑；否则x由红转黑
            ( ( xLeft == pLeft ) ? p : x )->color = RB_BLACK;
            g->color = RB_RED;
            this->rotateAt ( x ); //统一旋转，并自动接回原树
            return;
        } else { //RR-2：叔父为红，父子叔三人颜色翻转，然后继续上溯
            p->color = RB_BLACK;
            ++p->height;
            u->color = RB_BLACK;
            ++u->height;
            g->color = RB_RED;
            x = g;
        }
    }
}

/* ---------------- 删除与双黑修正 ---------------- */

template <typename T>
bool RedBlack<T>::remove ( const T& e ) { //从红黑树中删除关键码e
    BinNodePosi(T)& x = this->search ( e );
    if ( !x ) return false; //目标不存在

    BinNodePosi(T) r = this->removeAt ( x, this->_hot ); //按BST规则删除，_hot指向实际被删节点的父亲
    if ( !( --this->_size ) ) return true; //原树仅有一个节点

    if ( !this->_hot ) { //删除的是根节点：令新根为黑，并更新其黑高度
        this->_root->color = RB_BLACK;
        this->updateHeight ( this->_root );
        return true;
    }
    if ( blackHeightUpdated ( this->_hot ) ) return true; //祖先黑高度仍平衡，无需调整
    if ( isRed ( r ) ) { //r为红：直接染黑，补回失去的一层黑高度
        r->color = RB_BLACK;
        ++r->height;
        return true;
    }
    solveDoubleBlack ( r ); //r与它替代的节点同为黑：双黑修正
    return true;
}

template <typename T>
void RedBlack<T>::solveDoubleBlack ( BinNodePosi(T) r ) {
    while ( true ) {
        BinNodePosi(T) p = r ? r->parent : this->_hot;
        if ( !p ) return; //已越过树根，调整结束
        BinNodePosi(T) s = ( r == p->lc ) ? p->rc : p->lc; //r的兄弟
        if ( isBlack ( s ) ) { //兄弟为黑
            //s的红孩子t：左右皆红时左者优先；无红孩子时为NULL
            BinNodePosi(T) t = isRed ( s->lc ) ? s->lc : ( isRed ( s->rc ) ? s->rc : nullptr );
            if ( t ) { //BB-1：黑兄弟有红孩子，旋转后重染颜色即可
                RBColor oldColor = p->color;
                BinNodePosi(T) b = this->rotateAt ( t );
                if ( b->lc ) {
                    b->lc->color = RB_BLACK;
                    this->updateHeight ( b->lc );
                }
                if ( b->rc ) {
                    b->rc->color = RB_BLACK;
                    this->updateHeight ( b->rc );
                }
                b->color = oldColor;
                this->updateHeight ( b );
                return;
            } else { //黑兄弟没有红孩子
                s->color = RB_RED;
                --s->height; //s转红，其黑高度降低一层
                if ( isRed ( p ) ) { //BB-2R：父亲为红，染黑即可
                    p->color = RB_BLACK;
                    return;
                } else { //BB-2B：父亲为黑，双黑缺陷向上传播一层
                    --p->height;
                    r = p;
                }
            }
        } else { //BB-3：兄弟为红
            s->color = RB_BLACK;
            p->color = RB_RED; //先交换s与p的颜色
            BinNodePosi(T) t = ( s == p->lc ) ? s->lc : s->rc; //t取与s同侧的孩子
            this->_hot = p;
            this->rotateAt ( t ); //旋转后转为BB-1或BB-2R
        }
    }
}

#endif //UNTITLED1_REDBLACK_CPP
