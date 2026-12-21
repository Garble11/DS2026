//
// 左式堆：基于 BinNode 的可合并优先级队列，左孩子的 npl 不小于右孩子。
//

#ifndef DS2026_PQ_LEFTHEAP_H
#define DS2026_PQ_LEFTHEAP_H

#include "PQ.h"
#include "BinNode.h"
#include <utility>

template <typename T> class PQ_LeftHeap : public PQ<T> {
private:
    BinNodePosi(T) _root;
    int _size;

    static int npl ( BinNodePosi(T) x ) { return x ? x->npl : 0; }

    static void setChild ( BinNodePosi(T) p, BinNodePosi(T) lc, BinNodePosi(T) rc ) {
        p->lc = lc;
        p->rc = rc;
        if ( lc ) lc->parent = p;
        if ( rc ) rc->parent = p;
    }

    static BinNodePosi(T) merge ( BinNodePosi(T) a, BinNodePosi(T) b ) {
        if ( !a ) { if ( b ) b->parent = nullptr; return b; }
        if ( !b ) { a->parent = nullptr; return a; }
        if ( lt ( a->data, b->data ) ) std::swap ( a, b ); //保证a的根优先级不低于b
        a->rc = merge ( a->rc, b );
        if ( a->rc ) a->rc->parent = a;
        if ( npl ( a->lc ) < npl ( a->rc ) ) std::swap ( a->lc, a->rc ); //保持左倾性质
        if ( a->lc ) a->lc->parent = a;
        if ( a->rc ) a->rc->parent = a;
        a->npl = npl ( a->rc ) + 1;
        a->parent = nullptr;
        return a;
    }

    static void release ( BinNodePosi(T) x ) {
        if ( !x ) return;
        release ( x->lc );
        release ( x->rc );
        delete x;
    }

    static BinNodePosi(T) clone ( BinNodePosi(T) x, BinNodePosi(T) parent ) {
        if ( !x ) return nullptr;
        BinNodePosi(T) y = new BinNode<T> ( x->data, parent, nullptr, nullptr, x->height, x->npl, x->color );
        y->lc = clone ( x->lc, y );
        y->rc = clone ( x->rc, y );
        return y;
    }
public:
    PQ_LeftHeap() : _root ( nullptr ), _size ( 0 ) {}
    PQ_LeftHeap ( PQ_LeftHeap<T> const& other ) : _root ( clone ( other._root, nullptr ) ), _size ( other._size ) {}
    PQ_LeftHeap ( PQ_LeftHeap<T>&& other ) noexcept : _root ( other._root ), _size ( other._size ) {
        other._root = nullptr;
        other._size = 0;
    }
    PQ_LeftHeap<T>& operator= ( PQ_LeftHeap<T> const& other ) {
        if ( this != &other ) {
            PQ_LeftHeap<T> tmp ( other );
            swap ( tmp );
        }
        return *this;
    }
    PQ_LeftHeap<T>& operator= ( PQ_LeftHeap<T>&& other ) noexcept {
        if ( this != &other ) {
            PQ_LeftHeap<T> tmp ( std::move ( other ) );
            swap ( tmp );
        }
        return *this;
    }
    void swap ( PQ_LeftHeap<T>& other ) noexcept {
        std::swap ( _root, other._root );
        std::swap ( _size, other._size );
    }
    ~PQ_LeftHeap() override { release ( _root ); }

    void insert ( T e ) override {
        BinNodePosi(T) x = new BinNode<T> ( e );
        x->npl = 1;
        _root = merge ( _root, x );
        ++_size;
    }
    T getMax() override { return _root ? _root->data : T(); }
    T delMax() override {
        if ( !_root ) return T();
        T e = _root->data;
        BinNodePosi(T) old = _root;
        _root = merge ( old->lc, old->rc );
        old->lc = old->rc = nullptr;
        delete old;
        --_size;
        return e;
    }
    bool empty() const { return _size == 0; }
    int size() const { return _size; }
}; //PQ_LeftHeap

#endif //DS2026_PQ_LEFTHEAP_H
