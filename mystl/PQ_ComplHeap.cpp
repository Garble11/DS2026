//
// PQ_ComplHeap 模板类的成员函数实现。
// 由 PQ_ComplHeap.h 在末尾包含；也可单独作为编译单元参与构建。
//

#ifndef UNTITLED1_PQ_COMPLHEAP_CPP
#define UNTITLED1_PQ_COMPLHEAP_CPP

#include "PQ_ComplHeap.h"
#include <utility>

/* ---------------- 上滤、下滤与建堆 ---------------- */

template <typename T>
Rank PQ_ComplHeap<T>::percolateUp ( Rank i ) {
    while ( ParentValid ( i ) ) { //只要i还有父亲
        Rank p = Parent ( i );
        if ( !lt ( this->_elem[p], this->_elem[i] ) ) break; //父节点优先级不低于i，无需再上滤
        std::swap ( this->_elem[p], this->_elem[i] ); //父子逆序则交换
        i = p; //继续考察原父亲位置
    }
    return i; //返回上滤的最终位置
}

template <typename T>
Rank PQ_ComplHeap<T>::percolateDown ( Rank n, Rank i ) {
    if ( n <= 0 ) return i;
    while ( true ) {
        Rank j = ProperParent ( this->_elem, n, i ); //取i、左孩子、右孩子中的最大者
        if ( j == i ) break; //i已经是父子三者中的最大者
        std::swap ( this->_elem[i], this->_elem[j] );
        i = j; //下滤到原来较大的孩子处继续检查
    }
    return i; //返回下滤的最终位置
}

template <typename T>
void PQ_ComplHeap<T>::heapify ( Rank n ) {
    if ( n < 2 ) return;
    for ( Rank i = LastInternal ( n ); InHeap ( n, i ); --i ) //自底向上，逐个内部节点下滤
        percolateDown ( n, i );
}

/* ---------------- PQ 接口 ---------------- */

template <typename T>
void PQ_ComplHeap<T>::insert ( T e ) {
    this->Vector<T>::insert ( this->size(), e ); //作为末元素插入（保持完全二叉树形态）
    percolateUp ( this->size() - 1 ); //新词条按优先级上滤
}

template <typename T>
T PQ_ComplHeap<T>::getMax() {
    if ( this->empty() ) return T(); //空堆保护
    return this->_elem[0]; //堆顶即优先级最高者
}

template <typename T>
T PQ_ComplHeap<T>::delMax() {
    if ( this->empty() ) return T(); //空堆保护
    T maxElem = this->_elem[0]; //备份当前堆顶
    this->_elem[0] = this->_elem[--this->_size]; //用末元素替换堆顶，等价于摘除堆顶
    percolateDown ( this->_size, 0 ); //对新堆顶实施下滤
    return maxElem;
}

#endif //UNTITLED1_PQ_COMPLHEAP_CPP
