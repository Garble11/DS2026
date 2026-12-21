//
// Created by linyz on 2026/12/14.
//

#ifndef UNTITLED1_STACK_H
#define UNTITLED1_STACK_H

#include "Vector.h" //以向量为基类，派生出栈模板类

template <typename T> class Stack: public Vector<T> { //将向量的首/末端作为栈底/顶
public: //size()、empty()以及其它开放接口，均可直接沿用
    void push ( T const& e ) { this->insert ( this->size(), e ); } //入栈：等效于将新元素作为向量的末元素插入
    T pop() { return this->remove ( this->size() - 1 ); } //出栈：等效于删除向量的末元素
    T& top() { return ( *this ) [this->size() - 1]; } //取顶：直接返回向量的末元素
};

#endif //UNTITLED1_STACK_H
