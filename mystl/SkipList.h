//
// 跳表 SkipList：基于多层有序链表和概率层高实现 Dictionary 接口。
//

#ifndef DS2026_SKIPLIST_H
#define DS2026_SKIPLIST_H

#include "Dictionary.h"
#include <cstdint>
#include <utility>
#include <vector>

template <typename K, typename V> class SkipList : public Dictionary<K, V> {
private:
    struct Node {
        Entry<K, V> entry;
        std::vector<Node*> next;
        Node ( int level, K const& k, V const& v ) : entry ( k, v ), next ( level + 1, nullptr ) {}
    };
    Node* header;
    int maxLevel;
    int currentLevel;
    int _size;
    uint64_t rngState;

    int randomLevel() { //以1/2概率向上增长，最高maxLevel
        int lv = 0;
        while ( lv < maxLevel ) {
            rngState = rngState * 6364136223846793005ULL + 1442695040888963407ULL;
            if ( ( ( rngState >> 33 ) & 1u ) == 0 ) break;
            ++lv;
        }
        return lv;
    }

public:
    explicit SkipList ( int maxL = 32 ) : maxLevel ( maxL < 1 ? 1 : maxL ), currentLevel ( 0 ), _size ( 0 ),
        rngState ( 0x9e3779b97f4a7c15ULL ) {
        header = new Node ( maxLevel, K(), V() );
        header->next.assign ( maxLevel + 1, nullptr );
    }
    ~SkipList() override {
        Node* p = header;
        while ( p ) {
            Node* next = p->next[0];
            delete p;
            p = next;
        }
    }
    int size() const override { return _size; }

    bool put ( K k, V v ) override {
        std::vector<Node*> update ( maxLevel + 1, header );
        Node* x = header;
        for ( int i = currentLevel; i >= 0; --i ) {
            while ( x->next[i] && x->next[i]->entry.key < k ) x = x->next[i];
            update[i] = x;
        }
        x = x->next[0];
        if ( x && !( k < x->entry.key ) && !( x->entry.key < k ) ) return false; //关键码已存在
        int lv = randomLevel();
        if ( lv > currentLevel ) {
            for ( int i = currentLevel + 1; i <= lv; ++i ) update[i] = header;
            currentLevel = lv;
        }
        Node* node = new Node ( lv, k, v );
        for ( int i = 0; i <= lv; ++i ) {
            node->next[i] = update[i]->next[i];
            update[i]->next[i] = node;
        }
        ++_size;
        return true;
    }

    V* get ( K k ) override {
        Node* x = header;
        for ( int i = currentLevel; i >= 0; --i ) {
            while ( x->next[i] && x->next[i]->entry.key < k ) x = x->next[i];
        }
        x = x->next[0];
        if ( x && !( k < x->entry.key ) && !( x->entry.key < k ) ) return &x->entry.value;
        return nullptr;
    }

    bool remove ( K k ) override {
        std::vector<Node*> update ( maxLevel + 1, header );
        Node* x = header;
        for ( int i = currentLevel; i >= 0; --i ) {
            while ( x->next[i] && x->next[i]->entry.key < k ) x = x->next[i];
            update[i] = x;
        }
        x = x->next[0];
        if ( !x || x->entry.key < k || k < x->entry.key ) return false;
        for ( int i = 0; i <= currentLevel; ++i ) {
            if ( update[i]->next[i] != x ) break;
            update[i]->next[i] = x->next[i];
        }
        delete x;
        --_size;
        while ( currentLevel > 0 && header->next[currentLevel] == nullptr ) --currentLevel;
        return true;
    }
}; //SkipList

#endif //DS2026_SKIPLIST_H
