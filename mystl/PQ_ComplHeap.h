//
// 完全二叉堆：借助多重继承同时实现 PQ 接口并复用 Vector 的数据存储。
//

#ifndef UNTITLED1_PQ_COMPLHEAP_H
#define UNTITLED1_PQ_COMPLHEAP_H

#include "Vector.h" //借助多重继承机制，基于向量
#include "PQ.h" //按照优先级队列ADT实现

template <typename T> class PQ_ComplHeap : public PQ<T>, public Vector<T> { //完全二叉堆
protected:
    Rank percolateDown ( Rank n, Rank i ); //下滤
    Rank percolateUp ( Rank i ); //上滤
    void heapify ( Rank n ); //Floyd建堆算法
public:
    PQ_ComplHeap() { } //默认构造
    PQ_ComplHeap ( T* A, Rank n ) { //批量构造
        //借助临时向量与交换完成复制：同时释放基类默认构造已分配的初始缓冲区，避免泄漏
        Vector<T> tmp ( A, n );
        Vector<T>::swap ( tmp );
        heapify ( n );
    }
    void insert ( T ) override; //按照比较器确定的优先级次序，插入词条
    T getMax() override; //读取优先级最高的词条
    T delMax() override; //删除优先级最高的词条
}; //PQ_ComplHeap

// PQ_ComplHeap 是模板类，其成员函数的实现必须在使用点可见。
#include "PQ_ComplHeap.cpp"

#endif //UNTITLED1_PQ_COMPLHEAP_H
