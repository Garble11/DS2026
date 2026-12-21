//
// 二叉搜索树 BST 模板类：在 BinTree 的基础上增加查找、插入、删除与局部旋转。
//

#ifndef UNTITLED1_BST_H
#define UNTITLED1_BST_H

#include "BinTree.h" //引入BinTree
#include <utility>   //std::move

template <typename T> class BST : public BinTree<T> { //由BinTree派生BST模板类
protected:
    BinNodePosi(T) _hot = nullptr; //“命中”节点的父亲
    BinNodePosi(T) connect34 ( //按照“3 + 4”结构，联接3个节点及四棵子树
        BinNodePosi(T), BinNodePosi(T), BinNodePosi(T),
        BinNodePosi(T), BinNodePosi(T), BinNodePosi(T), BinNodePosi(T) );
    BinNodePosi(T) rotateAt ( BinNodePosi(T) x ); //对x及其父亲、祖父做统一旋转调整
    BinNodePosi(T) removeAt ( BinNodePosi(T)& x, BinNodePosi(T)& hot ); //删除x所指节点，返回接替者
public:
    BST() : _hot ( nullptr ) {}
    BST ( BST<T> const& other ) : BinTree<T> ( other ), _hot ( nullptr ) {} //深拷贝，热点指针复位
    BST ( BST<T>&& other ) noexcept : BinTree<T> ( std::move ( other ) ), _hot ( nullptr ) {}
    ~BST() override = default;
    BST<T>& operator= ( BST<T> const& other ) {
        if ( this != &other ) {
            BinTree<T>::operator= ( other );
            _hot = nullptr;
        }
        return *this;
    }
    BST<T>& operator= ( BST<T>&& other ) noexcept {
        if ( this != &other ) {
            BinTree<T>::operator= ( std::move ( other ) );
            _hot = nullptr;
        }
        return *this;
    }
    void swap ( BST<T>& other ) noexcept { //交换后两棵树的旧热点均已失效
        BinTree<T>::swap ( other );
        _hot = nullptr;
        other._hot = nullptr;
    }
    //基本接口：以virtual修饰，强制要求所有派生类（BST变种）根据各自的规则对其重写
    virtual BinNodePosi(T) & search ( const T& e ); //查找
    virtual BinNodePosi(T) insert ( const T& e ); //插入
    virtual bool remove ( const T& e ); //删除
}; //BST

// BST 是模板类，其成员函数的实现必须在使用点可见。
#include "BST.cpp"

#endif //UNTITLED1_BST_H
