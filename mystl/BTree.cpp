//
// BTree 模板类的成员函数实现。
// 由 BTree.h 在末尾包含；也可单独作为编译单元参与构建。
//

#ifndef UNTITLED1_BTREE_CPP
#define UNTITLED1_BTREE_CPP

#include "BTree.h"

/* ---------------- 内部辅助 ---------------- */

// 关键码向量按升序排列；返回最后一个满足 key[r] <= e 的秩r，若不存在则返回-1。
// 注意：本项目Vector::search()是精确匹配语义，因此这里单独实现B-树所需的二分定位。
template <typename T>
int BTree<T>::rankOf ( BTNodePosi(T) v, const T& e ) {
    int lo = 0;
    int hi = v->key.size();
    while ( lo < hi ) {
        int mi = lo + ( hi - lo ) / 2;
        if ( !( e < v->key[mi] ) ) lo = mi + 1; //key[mi] <= e
        else hi = mi;
    }
    return lo - 1;
}

template <typename T>
void BTree<T>::release ( BTNodePosi(T) v ) {
    if ( !v ) return;
    for ( int i = 0; i < v->child.size(); ++i )
        if ( v->child[i] ) release ( v->child[i] );
    delete v;
}

template <typename T>
BTNodePosi(T) BTree<T>::cloneSubtree ( BTNodePosi(T) src, BTNodePosi(T) parent ) {
    if ( !src ) return nullptr;
    BTNodePosi(T) dst = new BTNode<T>();
    dst->parent = parent;
    dst->key = src->key;
    dst->child = src->child; //先复制孩子指针数组，再逐个替换为深拷贝
    for ( int i = 0; i < src->child.size(); ++i )
        dst->child[i] = cloneSubtree ( src->child[i], dst );
    return dst;
}

/* ---------------- 构造、析构、拷贝与移动 ---------------- */

template <typename T>
BTree<T>::BTree ( int order )
    : _size ( 0 ), _order ( order < 3 ? 3 : order ), _root ( nullptr ), _hot ( nullptr ) {
    _root = new BTNode<T>(); //空树也保留一个不含关键码的根节点
}

template <typename T>
BTree<T>::BTree ( BTree<T> const& other )
    : _size ( other._size ), _order ( other._order ), _root ( nullptr ), _hot ( nullptr ) {
    _root = cloneSubtree ( other._root, nullptr );
}

template <typename T>
BTree<T>::BTree ( BTree<T>&& other ) noexcept
    : _size ( other._size ), _order ( other._order ), _root ( other._root ), _hot ( nullptr ) {
    other._size = 0;
    other._root = nullptr;
    other._hot = nullptr;
}

template <typename T>
BTree<T>& BTree<T>::operator= ( BTree<T> const& other ) {
    if ( this != &other ) {
        BTree<T> tmp ( other ); //先深拷贝；若失败，this不变
        swap ( tmp );
    }
    return *this;
}

template <typename T>
BTree<T>& BTree<T>::operator= ( BTree<T>&& other ) noexcept {
    if ( this != &other ) {
        BTree<T> tmp ( std::move ( other ) );
        swap ( tmp );
    }
    return *this;
}

template <typename T>
void BTree<T>::swap ( BTree<T>& other ) noexcept {
    std::swap ( _size, other._size );
    std::swap ( _order, other._order );
    std::swap ( _root, other._root );
    _hot = nullptr;
    other._hot = nullptr;
}

template <typename T>
BTree<T>::~BTree() {
    if ( _root ) release ( _root );
    _root = nullptr;
    _size = 0;
}

/* ---------------- 查找、插入、删除 ---------------- */

template <typename T>
BTNodePosi(T) BTree<T>::search ( const T& e ) {
    _hot = nullptr;
    for ( BTNodePosi(T) v = _root; v; ) { //从根节点出发，逐层查找
        int r = rankOf ( v, e ); //当前节点中不大于e的最大关键码的秩
        if ( r != -1 && e == v->key[r] ) return v; //成功命中
        _hot = v; //记录当前访问的非空节点
        v = v->child[r + 1]; //转入对应子树
    }
    return nullptr; //失败：最终抵达外部空节点
}

template <typename T>
bool BTree<T>::insert ( const T& e ) {
    BTNodePosi(T) v = search ( e );
    if ( v ) return false; //关键码已存在，不重复插入

    if ( !_hot ) { //空树（或移动后被取空）：补建一个空根
        _root = _hot = new BTNode<T>();
    }
    int r = rankOf ( _hot, e ); //插入位置
    _hot->key.insert ( r + 1, e ); //新关键码插入对应位置
    _hot->child.insert ( r + 2, nullptr ); //同时补一个空孩子指针，保持child比key多一
    ++_size;
    solveOverflow ( _hot ); //若上溢则逐层分裂
    return true;
}

template <typename T>
bool BTree<T>::remove ( const T& e ) {
    BTNodePosi(T) v = search ( e );
    if ( !v ) return false; //关键码不存在

    int r = rankOf ( v, e ); //目标关键码在当前节点中的秩
    if ( v->child[0] ) { //若v不是叶节点，则目标关键码的中序后继必在某叶节点中
        BTNodePosi(T) u = v->child[r + 1];
        while ( u->child[0] ) u = u->child[0]; //在右子树中一直向左
        v->key[r] = u->key[0]; //用后继关键码替换待删除者
        v = u;
        r = 0; //转为删除最底层叶节点u中的最小关键码
    }
    v->key.remove ( r );
    v->child.remove ( r + 1 );
    --_size;
    solveUnderflow ( v ); //若下溢则旋转或合并
    return true;
}

/* ---------------- 上溢处理：节点分裂 ---------------- */

template <typename T>
void BTree<T>::solveOverflow ( BTNodePosi(T) v ) {
    while ( _order <= v->key.size() ) { //只要当前节点上溢
        int s = _order / 2; //分裂轴点的秩
        BTNodePosi(T) u = new BTNode<T>(); //右侧新节点（初始含一个空孩子）
        for ( int j = 0; j < _order - s - 1; ++j ) { //将v右侧的关键码及对应孩子移到u
            u->key.insert ( j, v->key.remove ( s + 1 ) );
            u->child.insert ( j, v->child.remove ( s + 1 ) );
        }
        u->child[_order - s - 1] = v->child.remove ( s + 1 ); //v最靠右的孩子
        if ( u->child[0] ) //若u的孩子非空，令它们的父亲指向u
            for ( int j = 0; j < _order - s; ++j )
                u->child[j]->parent = u;

        BTNodePosi(T) p = v->parent; //v的父亲
        if ( !p ) { //v原来是根：创建新根，树高增加一层
            _root = p = new BTNode<T>();
            p->child[0] = v;
            v->parent = p;
        }
        int r = 1 + rankOf ( p, v->key[0] ); //p中指向v的指针的秩
        p->key.insert ( r, v->key.remove ( s ) ); //轴点关键码上升至p
        p->child.insert ( r + 1, u );
        u->parent = p; //新节点u与p互联

        v = p; //继续检查父节点是否也上溢
    }
}

/* ---------------- 下溢处理：旋转或合并 ---------------- */

template <typename T>
void BTree<T>::solveUnderflow ( BTNodePosi(T) v ) {
    while ( ( _order + 1 ) / 2 > v->child.size() ) { //只要当前节点下溢
        BTNodePosi(T) p = v->parent;
        if ( !p ) { //已到根节点：根可以只含两个孩子
            if ( !v->key.size() && v->child[0] ) {
                //根节点已不含关键码，却有唯一非空孩子：将该孩子提升为根，原根被跳过并释放
                _root = v->child[0];
                _root->parent = nullptr;
                v->child[0] = nullptr;
                delete v;
            }
            return;
        }

        int r = 0;
        while ( p->child[r] != v ) ++r; //确定v是p的第r个孩子

        // 情况1：向左兄弟借关键码
        if ( r > 0 ) {
            BTNodePosi(T) ls = p->child[r - 1];
            if ( ( _order + 1 ) / 2 < ls->child.size() ) { //左兄弟足够“胖”
                v->key.insert ( 0, p->key[r - 1] ); //p割让一个关键码给v
                p->key[r - 1] = ls->key.remove ( ls->key.size() - 1 ); //ls的最大关键码上升至p
                v->child.insert ( 0, ls->child.remove ( ls->child.size() - 1 ) ); //ls最右孩子过继给v
                if ( v->child[0] ) v->child[0]->parent = v;
                return; //下溢已修复
            }
        }

        // 情况2：向右兄弟借关键码
        if ( p->child.size() - 1 > r ) {
            BTNodePosi(T) rs = p->child[r + 1];
            if ( ( _order + 1 ) / 2 < rs->child.size() ) { //右兄弟足够“胖”
                v->key.insert ( v->key.size(), p->key[r] ); //p割让一个关键码给v
                p->key[r] = rs->key.remove ( 0 ); //rs的最小关键码上升至p
                v->child.insert ( v->child.size(), rs->child.remove ( 0 ) ); //rs最左孩子过继给v
                if ( v->child[v->child.size() - 1] )
                    v->child[v->child.size() - 1]->parent = v;
                return; //下溢已修复
            }
        }

        // 情况3：左、右兄弟都不够借，只能与其中一个兄弟合并
        if ( r > 0 ) { //与左兄弟合并
            BTNodePosi(T) ls = p->child[r - 1];
            ls->key.insert ( ls->key.size(), p->key.remove ( r - 1 ) ); //p的分隔关键码下移至ls
            p->child.remove ( r ); //v不再是p的孩子
            ls->child.insert ( ls->child.size(), v->child.remove ( 0 ) );
            if ( ls->child[ls->child.size() - 1] )
                ls->child[ls->child.size() - 1]->parent = ls;
            while ( !v->key.empty() ) { //v剩余的关键码与孩子依次转入ls
                ls->key.insert ( ls->key.size(), v->key.remove ( 0 ) );
                ls->child.insert ( ls->child.size(), v->child.remove ( 0 ) );
                if ( ls->child[ls->child.size() - 1] )
                    ls->child[ls->child.size() - 1]->parent = ls;
            }
            delete v;
        } else { //与右兄弟合并
            BTNodePosi(T) rs = p->child[r + 1];
            rs->key.insert ( 0, p->key.remove ( r ) ); //p的分隔关键码下移至rs
            p->child.remove ( r ); //v不再是p的孩子
            rs->child.insert ( 0, v->child.remove ( v->child.size() - 1 ) );
            if ( rs->child[0] ) rs->child[0]->parent = rs;
            while ( !v->key.empty() ) { //v剩余的关键码与孩子依次转入rs
                rs->key.insert ( 0, v->key.remove ( v->key.size() - 1 ) );
                rs->child.insert ( 0, v->child.remove ( v->child.size() - 1 ) );
                if ( rs->child[0] ) rs->child[0]->parent = rs;
            }
            delete v;
        }
        v = p; //继续检查父节点是否也下溢
    }
}

#endif //UNTITLED1_BTREE_CPP
