//
// Created by linyz on 2026/12/14.
//

#ifndef UNTITLED1_BINNODE_CPP
#define UNTITLED1_BINNODE_CPP

#include "BinNode.h"

#include <queue> // 用于层次遍历

// 1. 统计以当前节点为根的子树规模（节点总数）
template <typename T>
int BinNode<T>::size() {
    int s = 1; // 计入当前节点自身
    if (lc) s += lc->size(); // 递归累加左子树规模
    if (rc) s += rc->size(); // 递归累加右子树规模
    return s;
}

// 2. 作为当前节点的左孩子插入新节点
template <typename T>
BinNodePosi(T) BinNode<T>::insertAsLC ( T const& e ) {
    return lc = new BinNode ( e, this ); // 新建节点，父指针指向 this
}

// 3. 作为当前节点的右孩子插入新节点
template <typename T>
BinNodePosi(T) BinNode<T>::insertAsRC ( T const& e ) {
    return rc = new BinNode ( e, this ); // 新建节点，父指针指向 this
}

// 4. 取当前节点的中序直接后继
template <typename T>
BinNodePosi(T) BinNode<T>::succ() {
    BinNodePosi(T) s = this;
    if (rc) { // 若有右孩子，直接后继必在右子树中
        s = rc;
        while (s->lc) s = s->lc; // 右子树中的最左节点
    } else { // 否则，向上回溯，直到当前节点是父节点的左孩子
        while (s->parent && (s == s->parent->rc))
            s = s->parent;
        s = s->parent; // 若到达根仍无，则返回 NULL
    }
    return s;
}

// 5. 层次遍历（广度优先，借助队列）
template <typename T> template <typename VST>
void BinNode<T>::travLevel ( VST& visit ) {
    std::queue<BinNodePosi(T)> Q;
    Q.push(this);
    while (!Q.empty()) {
        BinNodePosi(T) x = Q.front(); Q.pop();
        visit(x->data);
        if (x->lc) Q.push(x->lc);
        if (x->rc) Q.push(x->rc);
    }
}

// 6. 先序遍历（根 -> 左 -> 右）
template <typename T> template <typename VST>
void BinNode<T>::travPre ( VST& visit ) {
    visit(data);
    if (lc) lc->travPre(visit);
    if (rc) rc->travPre(visit);
}

// 7. 中序遍历（左 -> 根 -> 右）
template <typename T> template <typename VST>
void BinNode<T>::travIn ( VST& visit ) {
    if (lc) lc->travIn(visit);
    visit(data);
    if (rc) rc->travIn(visit);
}

// 8. 后序遍历（左 -> 右 -> 根） 
template <typename T> template <typename VST>
void BinNode<T>::travPost ( VST& visit ) {
    if (lc) lc->travPost(visit);
    if (rc) rc->travPost(visit);
    visit(data);
}

#endif //UNTITLED1_BINNODE_CPP
