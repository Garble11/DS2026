//
// BinTree 模板类的成员函数实现。
// 由 BinTree.h 在末尾包含；也可单独作为编译单元参与构建。
//

#ifndef UNTITLED1_BINTREE_CPP
#define UNTITLED1_BINTREE_CPP

#include "BinTree.h"
#include <algorithm> //std::max
#include <utility>   //std::move
#include <vector>    //显式栈，用于释放子树

/* ---------------- 受保护辅助接口 ---------------- */

// 高度等于左右孩子高度的较大者加一；空节点高度约定为 -1。
template <typename T>
int BinTree<T>::updateHeight ( BinNodePosi(T) x ) {
    if ( !x ) return -1;
    return x->height = 1 + std::max ( stature ( x->lc ), stature ( x->rc ) );
}

// 自 x 向上逐个更新祖先高度。孩子的高度先于父节点更新，因此结果正确。
template <typename T>
void BinTree<T>::updateHeightAbove ( BinNodePosi(T) x ) {
    while ( x ) {
        updateHeight ( x );
        x = x->parent;
    }
}

// 沿 parent 指针回溯到树根，判断 x 是否属于当前这棵树。
template <typename T>
bool BinTree<T>::isInThisTree ( BinNodePosi(T) x ) const {
    if ( !x ) return false;
    while ( x->parent ) x = x->parent;
    return x == _root;
}

// 用显式栈遍历并释放整棵子树，避免退化树过深时递归爆栈。
template <typename T>
int BinTree<T>::release ( BinNodePosi(T) x ) {
    if ( !x ) return 0;
    int n = 0;
    std::vector<BinNodePosi(T)> stack;
    stack.push_back ( x );
    while ( !stack.empty() ) {
        BinNodePosi(T) cur = stack.back();
        stack.pop_back();
        if ( cur->lc ) stack.push_back ( cur->lc );
        if ( cur->rc ) stack.push_back ( cur->rc );
        delete cur; //左右孩子已先入栈，可以安全断开
        ++n;
    }
    return n;
}

// 递归复制以 x 为根的子树，parent 为副本根节点的父指针。
// 若复制途中分配失败，则释放已生成的副本并把异常继续向上抛出。
template <typename T>
BinNodePosi(T) BinTree<T>::cloneSubtree ( BinNodePosi(T) x, BinNodePosi(T) parent ) {
    if ( !x ) return nullptr;
    BinNodePosi(T) y = new BinNode<T> ( x->data, parent, nullptr, nullptr, x->height, x->npl, x->color );
    try {
        y->lc = cloneSubtree ( x->lc, y );
        y->rc = cloneSubtree ( x->rc, y );
    } catch ( ... ) {
        release ( y );
        throw;
    }
    y->height = 1 + std::max ( stature ( y->lc ), stature ( y->rc ) );
    return y;
}

/* ---------------- 构造、析构与赋值 ---------------- */

template <typename T>
BinTree<T>::BinTree ( BinTree<T> const& t ) : _size ( t._size ), _root ( nullptr ) {
    _root = cloneSubtree ( t._root, nullptr );
}

template <typename T>
BinTree<T>::BinTree ( BinTree<T>&& t ) noexcept : _size ( t._size ), _root ( t._root ) {
    t._size = 0;
    t._root = nullptr;
}

template <typename T>
BinTree<T>& BinTree<T>::operator= ( BinTree<T> const& t ) {
    if ( this != &t ) {
        BinTree<T> tmp ( t ); //先完成深拷贝；若失败，this 不受影响
        swap ( tmp );         //旧树交给 tmp，由析构函数释放
    }
    return *this;
}

template <typename T>
BinTree<T>& BinTree<T>::operator= ( BinTree<T>&& t ) noexcept {
    if ( this != &t ) {
        BinTree<T> tmp ( std::move ( t ) );
        swap ( tmp );
    }
    return *this;
}

/* ---------------- 插入与接入 ---------------- */

template <typename T>
BinNodePosi(T) BinTree<T>::insertAsRoot ( T const& e ) {
    if ( _root ) return nullptr; //只有空树才能插入根节点
    _root = new BinNode<T> ( e );
    _size = 1;
    updateHeightAbove ( _root );
    return _root;
}

template <typename T>
BinNodePosi(T) BinTree<T>::insertAsLC ( BinNodePosi(T) x, T const& e ) {
    if ( !x || x->lc || !isInThisTree ( x ) ) return nullptr; //位置非法或左孩子已存在
    x->insertAsLC ( e );
    ++_size;
    updateHeightAbove ( x ); //x 及其祖先的高度都可能改变
    return x->lc;
}

template <typename T>
BinNodePosi(T) BinTree<T>::insertAsRC ( BinNodePosi(T) x, T const& e ) {
    if ( !x || x->rc || !isInThisTree ( x ) ) return nullptr; //位置非法或右孩子已存在
    x->insertAsRC ( e );
    ++_size;
    updateHeightAbove ( x );
    return x->rc;
}

// 将 sub 整棵树作为 x 的左子树接入；接入后 sub 被置为 nullptr。
template <typename T>
BinNodePosi(T) BinTree<T>::attachAsLC ( BinNodePosi(T) x, BinTree<T>* &sub ) {
    if ( !x || x->lc || !isInThisTree ( x ) ) return nullptr;
    if ( !sub || !sub->_root || sub == this ) return nullptr;

    x->lc = sub->_root;
    x->lc->parent = x;             //维护父指针
    _size += sub->_size;           //更新全树规模
    updateHeightAbove ( x );       //更新 x 及其祖先的高度

    sub->_root = nullptr;          //sub 的节点已归本树所有
    sub->_size = 0;
    delete sub;                    //释放空的树对象外壳
    sub = nullptr;                 //调用者的指针同步置空，避免悬空
    return x->lc;
}

// 将 sub 整棵树作为 x 的右子树接入；接入后 sub 被置为 nullptr。
template <typename T>
BinNodePosi(T) BinTree<T>::attachAsRC ( BinNodePosi(T) x, BinTree<T>* &sub ) {
    if ( !x || x->rc || !isInThisTree ( x ) ) return nullptr;
    if ( !sub || !sub->_root || sub == this ) return nullptr;

    x->rc = sub->_root;
    x->rc->parent = x;
    _size += sub->_size;
    updateHeightAbove ( x );

    sub->_root = nullptr;
    sub->_size = 0;
    delete sub;
    sub = nullptr;
    return x->rc;
}

/* ---------------- 删除与摘除 ---------------- */

template <typename T>
int BinTree<T>::remove ( BinNodePosi(T) x ) {
    if ( !isInThisTree ( x ) ) return 0; //空位置或不属于本树

    BinNodePosi(T) p = x->parent;
    if ( p ) {
        if ( p->lc == x ) p->lc = nullptr;
        else if ( p->rc == x ) p->rc = nullptr;
        else return 0; //父指针与孩子指针不一致，拒绝破坏性操作
    } else {
        _root = nullptr; //删除的是树根
    }

    x->parent = nullptr;
    int n = release ( x ); //释放整棵子树并统计节点数
    _size -= n;
    if ( p ) updateHeightAbove ( p ); //原祖先的高度可能降低
    return n;
}

template <typename T>
BinTree<T>* BinTree<T>::secede ( BinNodePosi(T) x ) {
    if ( !isInThisTree ( x ) ) return nullptr;

    BinTree<T>* S = new BinTree<T>; //先分配新树外壳，失败时原树保持不变
    int n = x->size();              //摘除前统计子树规模
    BinNodePosi(T) p = x->parent;
    if ( p ) {
        if ( p->lc == x ) p->lc = nullptr;
        else if ( p->rc == x ) p->rc = nullptr;
        else { delete S; return nullptr; }
    } else {
        _root = nullptr; //摘除的是整棵树
    }

    x->parent = nullptr; //x 成为新树的根
    S->_root = x;
    S->_size = n;
    _size -= n;
    if ( p ) updateHeightAbove ( p );
    return S;
}

#endif //UNTITLED1_BINTREE_CPP
