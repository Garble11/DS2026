//
// 词典 Dictionary 抽象模板类。
//

#ifndef UNTITLED1_DICTIONARY_H
#define UNTITLED1_DICTIONARY_H

#include "Entry.h"

template <typename K, typename V> struct Dictionary { //词典Dictionary模板类
    virtual ~Dictionary() = default;
    virtual int size() const = 0; //当前词条总数
    virtual bool put ( K, V ) = 0; //插入词条（禁止雷同词条时可能失败）
    virtual V* get ( K k ) = 0; //读取词条
    virtual bool remove ( K k ) = 0; //删除词条
}; //Dictionary

#endif //UNTITLED1_DICTIONARY_H
