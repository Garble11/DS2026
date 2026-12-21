//
// GraphMatrix 模板类的成员函数实现。
// 由 GraphMatrix.h 在末尾包含；也可单独作为编译单元参与构建。
//

#ifndef UNTITLED1_GRAPHMATRIX_CPP
#define UNTITLED1_GRAPHMATRIX_CPP

#include "GraphMatrix.h"
#include <utility>

/* ---------------- 构造、析构、拷贝与移动 ---------------- */

template <typename Tv, typename Te>
GraphMatrix<Tv, Te>::GraphMatrix() {
    this->n = 0;
    this->e = 0;
}

template <typename Tv, typename Te>
GraphMatrix<Tv, Te>::GraphMatrix ( GraphMatrix const& other ) {
    copyFrom ( other );
}

template <typename Tv, typename Te>
GraphMatrix<Tv, Te>::GraphMatrix ( GraphMatrix&& other ) noexcept {
    V.swap ( other.V );
    E.swap ( other.E );
    std::swap ( this->n, other.n );
    std::swap ( this->e, other.e );
    this->_bccs.swap ( other._bccs );
}

template <typename Tv, typename Te>
void GraphMatrix<Tv, Te>::copyFrom ( GraphMatrix const& other ) {
    this->n = other.n;
    this->e = other.e;
    V = other.V;
    E = other.E; //先复制指针矩阵，再把每个非空指针换成新分配的副本
    for ( int i = 0; i < this->n; ++i ) {
        for ( int j = 0; j < this->n; ++j ) {
            if ( other.E[i][j] ) E[i][j] = new Edge<Te> ( *other.E[i][j] );
            else E[i][j] = nullptr;
        }
    }
    this->_bccs = other._bccs;
}

template <typename Tv, typename Te>
GraphMatrix<Tv, Te>& GraphMatrix<Tv, Te>::operator= ( GraphMatrix const& other ) {
    if ( this != &other ) {
        GraphMatrix tmp ( other ); //先深拷贝；若失败，this 不变
        swap ( tmp );
    }
    return *this;
}

template <typename Tv, typename Te>
GraphMatrix<Tv, Te>& GraphMatrix<Tv, Te>::operator= ( GraphMatrix&& other ) noexcept {
    if ( this != &other ) {
        GraphMatrix tmp ( std::move ( other ) );
        swap ( tmp );
    }
    return *this;
}

template <typename Tv, typename Te>
void GraphMatrix<Tv, Te>::swap ( GraphMatrix& other ) noexcept {
    V.swap ( other.V );
    E.swap ( other.E );
    std::swap ( this->n, other.n );
    std::swap ( this->e, other.e );
    this->_bccs.swap ( other._bccs );
}

template <typename Tv, typename Te>
GraphMatrix<Tv, Te>::~GraphMatrix() { //析构
    for ( int j = 0; j < this->n; ++j ) //所有动态创建的
        for ( int k = 0; k < this->n; ++k ) //边记录
            delete E[j][k]; //逐条清除
}

/* ---------------- 顶点的动态操作 ---------------- */

template <typename Tv, typename Te>
int GraphMatrix<Tv, Te>::insert ( Tv const& vertex ) { //插入顶点，返回编号
    for ( int j = 0; j < this->n; ++j ) E[j].insert ( nullptr ); //各旧顶点预留一条潜在的关联边
    ++this->n;
    E.insert ( Vector<Edge<Te>*> ( this->n, this->n, ( Edge<Te>* ) nullptr ) ); //新顶点对应的边向量
    return V.insert ( Vertex<Tv> ( vertex ) ); //顶点向量增加一个顶点
}

template <typename Tv, typename Te>
Tv GraphMatrix<Tv, Te>::remove ( int i ) { //删除第i个顶点及其关联边（0 <= i < n）
    Tv vBak = vertex ( i );
    for ( int j = 0; j < this->n; ++j ) { //所有出边
        if ( exists ( i, j ) ) {
            delete E[i][j];
            E[i][j] = nullptr;
            --V[j].inDegree;
            --this->e;
        }
    }
    E.remove ( i );
    --this->n; //删除第i行
    V.remove ( i ); //删除顶点i
    for ( int j = 0; j < this->n; ++j ) { //删除其余顶点指向i的入边（现位于第i列）
        if ( Edge<Te>* edgePtr = E[j].remove ( i ) ) {
            delete edgePtr;
            --V[j].outDegree;
            --this->e;
        }
    }
    return vBak; //返回被删除顶点的信息
}

/* ---------------- 边的确认与动态操作 ---------------- */

template <typename Tv, typename Te>
bool GraphMatrix<Tv, Te>::exists ( int i, int j ) { //边(i, j)是否存在
    return ( i >= 0 ) && ( i < this->n ) && ( j >= 0 ) && ( j < this->n ) && ( E[i][j] != nullptr );
}

template <typename Tv, typename Te>
void GraphMatrix<Tv, Te>::insert ( Te const& edge, int w, int i, int j ) { //插入权重为w的边(i, j)
    if ( i < 0 || i >= this->n || j < 0 || j >= this->n ) return; //顶点必须存在
    if ( exists ( i, j ) ) return; //确保该边尚不存在
    E[i][j] = new Edge<Te> ( edge, w ); //创建新边
    ++this->e;
    ++V[i].outDegree;
    ++V[j].inDegree; //更新边计数与关联顶点的度数
}

template <typename Tv, typename Te>
Te GraphMatrix<Tv, Te>::remove ( int i, int j ) { //删除顶点i和j之间的联边（exists(i, j)）
    Te eBak = edge ( i, j );
    delete E[i][j];
    E[i][j] = nullptr; //备份后删除边记录
    --this->e;
    --V[i].outDegree;
    --V[j].inDegree; //更新边计数与关联顶点的度数
    return eBak; //返回被删除边的信息
}

#endif //UNTITLED1_GRAPHMATRIX_CPP
