//
// 二叉树模板类：在 BinNode 的基础上维护规模 _size 与树根 _root。
//

#ifndef UNTITLED1_BINTREE_H
#define UNTITLED1_BINTREE_H

#include "BinNode.h"   //引入二叉树节点类
#include <functional>  //std::less
#include <utility>     //std::swap

template <typename T> class BinTree { //二叉树模板类
protected:
    int _size; BinNodePosi(T) _root; //规模、根节点

    virtual int updateHeight ( BinNodePosi(T) x ); //更新节点x的高度
    void updateHeightAbove ( BinNodePosi(T) x ); //更新节点x及其祖先的高度
    bool isInThisTree ( BinNodePosi(T) x ) const; //判断x是否为本文树中的合法位置
    static int release ( BinNodePosi(T) x ); //释放以x为根的整棵子树，返回释放的节点数
    static BinNodePosi(T) cloneSubtree ( BinNodePosi(T) x, BinNodePosi(T) parent ); //深拷贝子树
public:
    BinTree() : _size ( 0 ), _root ( NULL ) { } //构造函数
    BinTree ( BinTree<T> const& t ); //深拷贝构造
    BinTree ( BinTree<T>&& t ) noexcept; //移动构造
    virtual ~BinTree() { if ( 0 < _size ) remove ( _root ); } //析构函数
    BinTree<T>& operator= ( BinTree<T> const& t ); //深拷贝赋值
    BinTree<T>& operator= ( BinTree<T>&& t ) noexcept; //移动赋值
    void swap ( BinTree<T>& t ) noexcept //交换两棵树（只交换根指针与规模）
    { std::swap ( _size, t._size ); std::swap ( _root, t._root ); }
    int size() const { return _size; } //规模
    bool empty() const { return !_root; } //判空
    BinNodePosi(T) root() const { return _root; } //树根
    BinNodePosi(T) insertAsRoot ( T const& e ); //插入根节点
    BinNodePosi(T) insertAsLC ( BinNodePosi(T) x, T const& e ); //e作为x的左孩子（原无）插入
    BinNodePosi(T) insertAsRC ( BinNodePosi(T) x, T const& e ); //e作为x的右孩子（原无）插入
    BinNodePosi(T) attachAsLC ( BinNodePosi(T) x, BinTree<T>* &sub ); //sub作为x左子树接入
    BinNodePosi(T) attachAsRC ( BinNodePosi(T) x, BinTree<T>* &sub ); //sub作为x右子树接入
    int remove ( BinNodePosi(T) x ); //删除以位置x处节点为根的子树，返回该子树原先的规模
    BinTree<T>* secede ( BinNodePosi(T) x ); //将子树x从当前树中摘除，并将其转换为一棵独立子树
    template <typename VST> //操作器
    void travLevel ( VST& visit ) { if ( _root ) _root->travLevel ( visit ); } //层次遍历
    template <typename VST> //操作器
    void travPre ( VST& visit ) { if ( _root ) _root->travPre ( visit ); } //先序遍历
    template <typename VST> //操作器
    void travIn ( VST& visit ) { if ( _root ) _root->travIn ( visit ); } //中序遍历
    template <typename VST> //操作器
    void travPost ( VST& visit ) { if ( _root ) _root->travPost ( visit ); } //后序遍历
    bool operator< ( BinTree<T> const& t ) const //比较器：仅当两棵树均非空时比较根节点位置
    { return _root && t._root && std::less<BinNode<T>*>{}( _root, t._root ); }
    bool operator== ( BinTree<T> const& t ) const //判等器
    { return _root && t._root && ( _root == t._root ); }
}; //BinTree

// BinTree 是模板类，其成员函数的实现必须在使用点可见。
// BinTree.cpp 带有包含保护，因此既可以由本头文件包含，也可以单独作为编译单元。
#include "BinTree.cpp"

#endif //UNTITLED1_BINTREE_H
