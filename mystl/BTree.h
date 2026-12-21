//
// B-树模板类：默认3阶，支持查找、插入、删除，以及上溢分裂与下溢旋转/合并。
//

#ifndef UNTITLED1_BTREE_H
#define UNTITLED1_BTREE_H

#include "BTNode.h" //引入B-树节点类
#include <utility>  //std::move

template <typename T> class BTree { //B-树模板类
protected:
    int _size; //存放的关键码总数
    int _order; //B-树的阶次，至少为3——创建时指定，一般不能修改
    BTNodePosi(T) _root; //根节点
    BTNodePosi(T) _hot; //BTree::search()最后访问的非空（除非树空）的节点位置
    static void release ( BTNodePosi(T) ); //释放整棵子树
    static BTNodePosi(T) cloneSubtree ( BTNodePosi(T), BTNodePosi(T) ); //深拷贝子树
    static int rankOf ( BTNodePosi(T) v, const T& e ); //v中最后一个不大于e的关键码的秩（无则为-1）
    void solveOverflow ( BTNodePosi(T) ); //因插入而上溢之后的分裂处理
    void solveUnderflow ( BTNodePosi(T) ); //因删除而下溢之后的合并处理
public:
    BTree ( int order = 3 ); //构造函数：默认为最低的3阶
    BTree ( BTree<T> const& ); //深拷贝构造
    BTree ( BTree<T>&& ) noexcept; //移动构造
    BTree<T>& operator= ( BTree<T> const& ); //深拷贝赋值
    BTree<T>& operator= ( BTree<T>&& ) noexcept; //移动赋值
    void swap ( BTree<T>& ) noexcept; //交换两棵B-树
    ~BTree(); //析构函数：释放所有节点
    int order() const { return _order; } //阶次
    int size() const { return _size; } //规模
    BTNodePosi(T) & root() { return _root; } //树根
    bool empty() const { return 0 == _size; } //判空
    BTNodePosi(T) search ( const T& e ); //查找
    bool insert ( const T& e ); //插入
    bool remove ( const T& e ); //删除
}; //BTree

// BTree 是模板类，其成员函数的实现必须在使用点可见。
#include "BTree.cpp"

#endif //UNTITLED1_BTREE_H
