//
// 队列 Queue：基于自编 Vector，用“队首下标 + 追加”实现 FIFO。
//

#ifndef DS2026_QUEUE_H
#define DS2026_QUEUE_H

#include "Vector.h"

template <typename T> class Queue {
private:
    Vector<T> _data; //有效元素位于 [_head, _data.size())
    Rank _head; //队首元素在向量中的秩

    void compact() { //丢弃已经出队的头部，把剩余元素搬到新向量
        Vector<T> tmp;
        for ( Rank i = _head; i < _data.size(); ++i ) tmp.insert ( _data[i] );
        _data.swap ( tmp );
        _head = 0;
    }
public:
    Queue() : _data(), _head ( 0 ) {}

    bool empty() const { return _head >= _data.size(); }
    int size() const { return _data.size() - _head; }
    T& front() { return _data[_head]; }
    T const& front() const { return _data[_head]; }

    void enqueue ( T const& e ) { _data.insert ( e ); }

    T dequeue() {
        if ( empty() ) return T(); //空队列保护
        T e = _data[_head++];
        if ( _head == _data.size() ) { //队列已空，及时归还空间
            _data = Vector<T>();
            _head = 0;
        } else if ( _head > 1024 && 2 * _head >= _data.size() ) {
            compact(); //回收已出队的前缀，避免向量无限增长
        }
        return e;
    }

    void clear() {
        _data = Vector<T>();
        _head = 0;
    }
}; //Queue

#endif //DS2026_QUEUE_H
