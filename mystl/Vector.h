//
// Created by linyz on 2026/9/28.
//

#ifndef UNTITLED1_VECTOR_H
#define UNTITLED1_VECTOR_H

#include <cstdlib>

typedef int Rank; //秩
#ifndef DEFAULT_CAPACITY
#define DEFAULT_CAPACITY 3 //默认的初始容量（实际应用中可设置为更大）
#endif

template<typename T>
class Vector {
    //向量模板类
protected:
    Rank _size;
    int _capacity;
    T *_elem; //规模、容量、数据区
    void copyFrom(T const *A, Rank lo, Rank hi); //复制数组区间A[lo, hi)
    void expand(); //空间不足时扩容
    void shrink(); //装填因子过小时压缩
    bool bubble(Rank lo, Rank hi); //扫描交换
    void bubbleSort(Rank lo, Rank hi); //起泡排序算法
    Rank max(Rank lo, Rank hi); //选取最大元素
    void selectionSort(Rank lo, Rank hi); //选择排序算法
    void merge(Rank lo, Rank mi, Rank hi); //归并算法
    void mergeSort(Rank lo, Rank hi); //归并排序算法
    Rank partition(Rank lo, Rank hi); //轴点构造算法
    void quickSort(Rank lo, Rank hi); //快速排序算法
    void heapSort(Rank lo, Rank hi); //堆排序
public:
    // 构造函数
    Vector(int c = DEFAULT_CAPACITY, int s = 0, T v = T()); //容量为c、规模为s、所有元素初始为v
    Vector(T const *A, Rank n); //数组整体复制
    Vector(T const *A, Rank lo, Rank hi); //区间
    Vector(Vector<T> const &V); //向量整体复制
    Vector(Vector<T> const &V, Rank lo, Rank hi); //区间
    // 析构函数
    ~Vector(); //释放内部空间
    // 只读访问接口
    Rank size() const { return _size; } //规模
    bool empty() const { return !_size; } //判空
    int disordered() const; //判断向量是否已排序
    Rank find(T const &e) const { return find(e, 0, _size); } //无序向量整体查找
    Rank find(T const &e, Rank lo, Rank hi) const; //无序向量区间查找
    Rank search(T const &e) const //有序向量整体查找
    {
        return (0 >= _size) ? -1 : search(e, 0, _size);
    }

    Rank search(T const &e, Rank lo, Rank hi) const; //有序向量区间查找
    // 可写访问接口
    T &operator[](Rank r) const; //重载下标操作符，可以类似于数组形式引用各元素
    Vector<T> &operator=(Vector<T> const &); //重载赋值操作符，以便直接克隆向量
    void swap(Vector<T> &V) noexcept; //交换两个向量的内部状态（O(1)）
    T remove(Rank r); //删除秩为r的元素
    int remove(Rank lo, Rank hi); //删除秩在区间[lo, hi)之内的元素
    Rank insert(Rank r, T const &e); //插入元素
    Rank insert(T const &e) { return insert(_size, e); } //默认作为末元素插入
    void sort(Rank lo, Rank hi); //对[lo, hi)排序
    void sort() { sort(0, _size); } //整体排序
    void unsort(Rank lo, Rank hi); //对[lo, hi)置乱
    void unsort() { unsort(0, _size); } //整体置乱
    int deduplicate(); //无序去重
    int uniquify(); //有序去重
    // 遍历
    void traverse(void (*)(T &)); //遍历（使用函数指针，只读或局部性修改）
    template<typename VST>
    void traverse(VST &); //遍历（使用函数对象，可全局性修改）
}; //Vector

// Vector 是模板类，其成员函数的实现必须在使用点可见。
// Vector.cpp 带有包含保护，因此既可以由本头文件包含，也可以单独作为编译单元。
#include "Vector.cpp"

#endif //UNTITLED1_VECTOR_H
