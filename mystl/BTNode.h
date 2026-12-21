//
// B-树节点模板类：每个节点保存一组有序关键码和一组孩子指针。
//

#ifndef UNTITLED1_BTNODE_H
#define UNTITLED1_BTNODE_H

#include "Vector.h"
#include <cstddef>

#define BTNodePosi(T) BTNode<T>* //B-树节点位置

template <typename T> struct BTNode { //B-树节点模板类
// 成员（为简化描述起见统一开放）
    BTNodePosi(T) parent; //父节点
    Vector<T> key; //关键码向量
    Vector<BTNodePosi(T)> child; //孩子向量（其长度总比key多一）
// 构造函数（注意：BTNode只能作为根节点创建，而且初始时有0个关键码和1个空孩子指针）
    BTNode() {
        parent = nullptr;
        child.insert ( 0, nullptr );
    }
    BTNode ( T e, BTNodePosi(T) lc = nullptr, BTNodePosi(T) rc = nullptr ) {
        parent = nullptr; //作为根节点，而且初始时
        key.insert ( 0, e ); //只有一个关键码，以及
        child.insert ( 0, lc );
        child.insert ( 1, rc ); //两个孩子
        if ( lc ) lc->parent = this;
        if ( rc ) rc->parent = this;
    }
}; //BTNode

#endif //UNTITLED1_BTNODE_H
