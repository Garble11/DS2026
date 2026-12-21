//
// 位图 Bitmap：用紧凑的位数组表示一组非负整数，支持动态扩展。
//

#ifndef UNTITLED1_BITMAP_H
#define UNTITLED1_BITMAP_H

class Bitmap { //位图模板类
private:
    unsigned char* _M; //位图所存放的空间
    int _capacity; //当前可容纳的最大位数
    int _bytes; //_M实际占用的字节数
    int _size; //当前置1的位数（集合规模）
    void expand ( int k ); //确保第k位可访问
public:
    Bitmap ( int n = 8 ); //按指定规模创建位图
    Bitmap ( Bitmap const& other ); //深拷贝
    Bitmap ( Bitmap&& other ) noexcept; //移动
    Bitmap& operator= ( Bitmap const& other ); //深拷贝赋值
    Bitmap& operator= ( Bitmap&& other ) noexcept; //移动赋值
    void swap ( Bitmap& other ) noexcept; //交换两个位图
    ~Bitmap(); //释放位图空间
    bool test ( int k ); //测试第k位是否为1
    void set ( int k ); //将第k位置1（若尚未置位，则集合规模加一）
    void clear ( int k ); //将第k位清零（若原来为1，则集合规模减一）
    int size() const { return _size; } //当前置1的位数
    int capacity() const { return _capacity; } //当前位容量
}; //Bitmap

// Bitmap 的方法以 inline 定义在 Bitmap.cpp 中，并由本头文件包含；
// 这样单独包含 Bitmap.h 即可完成链接，同时 Bitmap.cpp 仍可作为独立编译单元参与构建。
#include "Bitmap.cpp"

#endif //UNTITLED1_BITMAP_H
