//
// AVL 模板类的成员函数实现。
// 由 AVL.h 在末尾包含；也可单独作为编译单元参与构建。
//

#ifndef UNTITLED1_AVL_CPP
#define UNTITLED1_AVL_CPP

#include "AVL.h"

template <typename T>
BinNodePosi(T) AVL<T>::insert ( const T& e ) { //将关键码e插入AVL树中
    BinNodePosi(T)& x = this->search ( e );
    if ( x ) return x; //若已存在，不重复插入

    BinNodePosi(T) xx = x = new BinNode<T> ( e, this->_hot ); //创建新叶节点
    ++this->_size;

    // 插入后只有insert路径上的祖先可能失衡；自_hot向上找到最低失衡者，一次调整即可
    for ( BinNodePosi(T) g = this->_hot; g; ) {
        BinNodePosi(T) parent = g->parent;
        if ( !isBalanced ( g ) ) { //g失衡
            //3 + 4重构后子树高度恢复为插入前的高度，故更高祖先必然平衡，可直接退出
            this->rotateAt ( tallerChild ( tallerChild ( g ) ) );
            break;
        }
        this->updateHeight ( g ); //g仍平衡，但高度可能增加，需更新后继续上溯
        g = parent;
    }
    return xx;
}

template <typename T>
bool AVL<T>::remove ( const T& e ) { //从AVL树中删除关键码e
    BinNodePosi(T)& x = this->search ( e );
    if ( !x ) return false; //目标不存在

    this->removeAt ( x, this->_hot ); //先按BST规则删除，_hot指向实际被删节点的父亲
    --this->_size;

    // 删除后高度可能缩短，失衡会沿祖先链向上传播，因此必须一直上溯至树根
    for ( BinNodePosi(T) g = this->_hot; g; ) {
        BinNodePosi(T) parent = g->parent;
        if ( !isBalanced ( g ) ) {
            //rotateAt()会重构子树并把新子树根接回parent；随后继续检查其上方的祖先
            this->rotateAt ( tallerChild ( tallerChild ( g ) ) );
        } else {
            this->updateHeight ( g );
        }
        g = parent;
    }
    return true;
}

#endif //UNTITLED1_AVL_CPP
