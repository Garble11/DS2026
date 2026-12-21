//
// 基于邻接矩阵的图 GraphMatrix 模板类，以及顶点 Vertex、边 Edge。
//

#ifndef UNTITLED1_GRAPHMATRIX_H
#define UNTITLED1_GRAPHMATRIX_H

#include "Vector.h" //引入向量
#include "Graph.h"  //引入图ADT
#include <climits>

template <typename Tv> struct Vertex { //顶点对象（为简化起见，并未严格封装）
    Tv data; int inDegree, outDegree; VStatus status; //数据、出入度数、状态
    int dTime, fTime; //时间标签
    int parent; int priority; //在遍历树中的父节点、优先级数
    Vertex ( Tv const& d = Tv() ) : //构造新顶点（Tv为基本类型时默认值为0）
        data ( d ), inDegree ( 0 ), outDegree ( 0 ), status ( UNDISCOVERED ),
        dTime ( -1 ), fTime ( -1 ), parent ( -1 ), priority ( INT_MAX ) {} //暂不考虑权重溢出
};

template <typename Te> struct Edge { //边对象（为简化起见，并未严格封装）
    Te data; int weight; EType type; //数据、权重、类型
    Edge ( Te const& d, int w ) : data ( d ), weight ( w ), type ( UNDETERMINED ) {} //构造
};

template <typename Tv, typename Te> //顶点类型、边类型
class GraphMatrix : public Graph<Tv, Te> { //基于向量，以邻接矩阵形式实现的图
private:
    Vector<Vertex<Tv>> V; //顶点集（向量）
    Vector<Vector<Edge<Te>*>> E; //边集（邻接矩阵）
    void copyFrom ( GraphMatrix const& other ); //从另一邻接矩阵深拷贝
public:
    GraphMatrix(); //构造
    GraphMatrix ( GraphMatrix const& other ); //深拷贝构造
    GraphMatrix ( GraphMatrix&& other ) noexcept; //移动构造
    GraphMatrix& operator= ( GraphMatrix const& other ); //深拷贝赋值
    GraphMatrix& operator= ( GraphMatrix&& other ) noexcept; //移动赋值
    void swap ( GraphMatrix& other ) noexcept; //交换两图（O(1)）
    ~GraphMatrix() override; //析构
// 顶点的基本操作：查询第i个顶点（0 <= i < n）
    Tv& vertex ( int i ) override { return V[i].data; } //数据
    int inDegree ( int i ) override { return V[i].inDegree; } //入度
    int outDegree ( int i ) override { return V[i].outDegree; } //出度
    int firstNbr ( int i ) override { return nextNbr ( i, this->n ); } //首个邻接顶点
    int nextNbr ( int i, int j ) override //相对于顶点j的下一邻接顶点
    { while ( ( -1 < j ) && ( !exists ( i, --j ) ) ); return j; } //逆向线性试探
    VStatus& status ( int i ) override { return V[i].status; } //状态
    int& dTime ( int i ) override { return V[i].dTime; } //时间标签dTime
    int& fTime ( int i ) override { return V[i].fTime; } //时间标签fTime
    int& parent ( int i ) override { return V[i].parent; } //在遍历树中的父亲
    int& priority ( int i ) override { return V[i].priority; } //在遍历树中的优先级数
// 顶点的动态操作
    int insert ( Tv const& vertex ) override; //插入顶点，返回编号
    Tv remove ( int i ) override; //删除第i个顶点及其关联边（0 <= i < n）
// 边的确认操作
    bool exists ( int i, int j ) override; //边(i, j)是否存在
// 边的基本操作：查询顶点i与j之间的联边（0 <= i, j < n且exists(i, j)）
    EType& type ( int i, int j ) override { return E[i][j]->type; } //边(i, j)的类型
    Te& edge ( int i, int j ) override { return E[i][j]->data; } //边(i, j)的数据
    int& weight ( int i, int j ) override { return E[i][j]->weight; } //边(i, j)的权重
// 边的动态操作
    void insert ( Te const& edge, int w, int i, int j ) override; //插入权重为w的边e = (i, j)
    Te remove ( int i, int j ) override; //删除顶点i和j之间的联边（exists(i, j)）
}; //GraphMatrix

// GraphMatrix 是模板类，其成员函数的实现必须在使用点可见。
#include "GraphMatrix.cpp"

#endif //UNTITLED1_GRAPHMATRIX_H
