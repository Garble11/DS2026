//
// Splay 模板类的成员函数实现。
// 由 Splay.h 在末尾包含；也可单独作为编译单元参与构建。
//

#ifndef UNTITLED1_SPLAY_CPP
#define UNTITLED1_SPLAY_CPP

#include "Splay.h"

/* ---------------- 双层伸展 ---------------- */

template <typename T>
BinNodePosi(T) Splay<T>::splay ( BinNodePosi(T) v ) {
    if ( !v ) return nullptr;
    BinNodePosi(T) p;
    BinNodePosi(T) g;
    while ( ( p = v->parent ) && ( g = p->parent ) ) { //自下而上反复做双层伸展
        BinNodePosi(T) gg = g->parent; //本轮结束后v应以gg为父
        if ( g->lc == p ) { //p是g的左孩子（zig）
            if ( p->lc == v ) { //zig-zig
                attachLc ( g, p->rc );
                attachLc ( p, v->rc );
                attachRc ( p, g );
                attachRc ( v, p );
            } else { //zig-zag
                attachRc ( p, v->lc );
                attachLc ( g, v->rc );
                attachRc ( v, g );
                attachLc ( v, p );
            }
        } else { //p是g的右孩子（zag）
            if ( p->rc == v ) { //zag-zag
                attachRc ( g, p->lc );
                attachRc ( p, v->lc );
                attachLc ( p, g );
                attachLc ( v, p );
            } else { //zag-zig
                attachLc ( p, v->rc );
                attachRc ( g, v->lc );
                attachLc ( v, g );
                attachRc ( v, p );
            }
        }
        //把v接回原曾祖父gg：注意此时g仍是gg原来的孩子（gg本身尚未被改动）
        if ( !gg ) v->parent = nullptr;
        else if ( gg->lc == g ) attachLc ( gg, v );
        else attachRc ( gg, v );
        this->updateHeight ( g );
        this->updateHeight ( p );
        this->updateHeight ( v );
    }
    if ( ( p = v->parent ) ) { //只剩v与其父p，额外做一次单旋
        if ( p->lc == v ) {
            attachLc ( p, v->rc );
            attachRc ( v, p );
        } else {
            attachRc ( p, v->lc );
            attachLc ( v, p );
        }
        this->updateHeight ( p );
        this->updateHeight ( v );
    }
    v->parent = nullptr;
    return v; //返回伸展后的新树根
}

/* ---------------- 查找、插入、删除 ---------------- */

template <typename T>
BinNodePosi(T)& Splay<T>::search ( const T& e ) {
    BinNodePosi(T) p = BST<T>::search ( e ); //先按普通BST规则查找
    //无论成功、失败还是空树，都把最后被访问的非空节点伸展至根
    BinNodePosi(T) v = p ? p : this->_hot;
    this->_root = splay ( v );
    return this->_root;
}

template <typename T>
BinNodePosi(T) Splay<T>::insert ( const T& e ) {
    if ( !this->_root ) { //原树为空
        this->_size = 1;
        return this->_root = new BinNode<T> ( e );
    }
    BinNodePosi(T) t = search ( e ); //目标若存在，则已伸展至根
    if ( e == t->data ) return t; //不重复插入

    if ( t->data < e ) { //e大于t：新根以t为左孩子、t原来的右子树为右孩子
        BinNodePosi(T) newRoot = new BinNode<T> ( e, nullptr, t, t->rc );
        t->parent = newRoot;
        if ( newRoot->rc ) newRoot->rc->parent = newRoot;
        t->rc = nullptr; //原来的右子树已交给newRoot
        this->_root = newRoot;
    } else { //e小于t：新根以t原来的左子树为左孩子、t为右孩子
        BinNodePosi(T) newRoot = new BinNode<T> ( e, nullptr, t->lc, t );
        t->parent = newRoot;
        if ( newRoot->lc ) newRoot->lc->parent = newRoot;
        t->lc = nullptr;
        this->_root = newRoot;
    }
    ++this->_size;
    this->updateHeightAbove ( t ); //t的高度可能变化，新根是t的父亲
    return this->_root;
}

template <typename T>
bool Splay<T>::remove ( const T& e ) {
    if ( !this->_root || e != search ( e )->data ) return false; //目标不存在，查找仍会伸展最后访问节点

    BinNodePosi(T) L = this->_root->lc;
    BinNodePosi(T) R = this->_root->rc;
    delete this->_root; //只释放根节点，两棵子树暂时保留

    if ( !R ) { //右子树为空：左子树直接成为余树
        if ( L ) L->parent = nullptr;
        this->_root = L;
    } else { //右子树非空
        this->_root = R;
        R->parent = nullptr;
        search ( e ); //在R中查找e必然失败，但会把R的最小节点伸展至根（它没有左孩子）
        attachLc ( this->_root, L ); //L中所有节点都小于R的最小节点，可作为其左子树
    }
    --this->_size;
    if ( this->_size > 0 ) this->updateHeight ( this->_root );
    return true;
}

#endif //UNTITLED1_SPLAY_CPP
