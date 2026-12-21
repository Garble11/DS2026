#include "Vector.h"
#include "List.h"
#include "Stack.h"
#include "Queue.h"
#include "Bitmap.h"
#include "PQ_ComplHeap.h"
#include "PQ_LeftHeap.h"
#include "SkipList.h"
#include "Hashtable.h"
#include "GraphMatrix.h"
#include "Sorting.h"

#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <set>

static int fails = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAIL line %d: %s\n", __LINE__, #x); ++fails; } } while (0)

struct AbsLess {
    bool operator()(int a, int b) const { return std::abs(a) < std::abs(b); }
};

int main() {
    {
        Vector<int> v;
        for (int i = 0; i < 50; ++i) v.insert(i % 7);
        Stack<int> s;
        for (int i = 0; i < 10; ++i) s.push(i);
        CHECK(s.top() == 9 && s.pop() == 9);
        Queue<int> q;
        for (int i = 0; i < 20000; ++i) q.enqueue(i);
        int sum = 0;
        while (!q.empty()) sum += q.dequeue();
        CHECK(sum == 19999 * 20000 / 2);
        for (int i = 0; i < 3000; ++i) q.enqueue(i);
        for (int i = 0; i < 1500; ++i) CHECK(q.dequeue() == i);
        for (int i = 3000; i < 4000; ++i) q.enqueue(i);
        CHECK(q.size() == 2500);
        for (int i = 1500; i < 3000; ++i) CHECK(q.dequeue() == i);
        for (int i = 3000; i < 4000; ++i) CHECK(q.dequeue() == i);
        CHECK(q.empty());
    }
    {
        List<int> l;
        for (int i = 1; i <= 5; ++i) l.insertAsLast(i);
        l.reverse();
        std::vector<int> a;
        auto visit = [&](int& x) { a.push_back(x); };
        l.traverse(visit);
        CHECK((a == std::vector<int>{5,4,3,2,1}));
        CHECK(l.remove(l.first()) == 5);
        l.insertAsFirst(9);
        CHECK(l.first()->data == 9 && l.last()->data == 1);
        l.sort();
        a.clear(); l.traverse(visit);
        CHECK((a == std::vector<int>{1,2,3,4,9}));
    }
    {
        PQ_ComplHeap<int> a;
        PQ_LeftHeap<int> b;
        for (int x : {3,1,4,2,9,5,8,7,6,0}) { a.insert(x); b.insert(x); }
        std::vector<int> va, vb;
        while (!a.empty()) va.push_back(a.delMax());
        while (!b.empty()) vb.push_back(b.delMax());
        CHECK(va == vb);
        CHECK((va == std::vector<int>{9,8,7,6,5,4,3,2,1,0}));
        PQ_LeftHeap<int> c(b);
        c.insert(100);
        CHECK(c.getMax() == 100 && b.empty());
    }
    {
        SkipList<int, int> sl;
        std::vector<int> keys;
        std::set<int> model;
        for (int i = 0; i < 500; ++i) {
            int k = (i * 7919) % 1000;
            keys.push_back(k);
            CHECK(sl.put(k, i));
            model.insert(k);
        }
        CHECK(sl.size() == (int)model.size());
        CHECK(!sl.put(keys[0], 999));
        CHECK(sl.get(keys[0]) && *sl.get(keys[0]) == 0);
        for (int i = 0; i < 500; i += 2) CHECK(sl.remove(keys[i]));
        for (int i = 0; i < 500; i += 2) model.erase(keys[i]);
        CHECK(sl.size() == 250);
        for (int i = 0; i < 500; ++i) CHECK((sl.get(keys[i]) != nullptr) == (i % 2 == 1));
        for (int i = 500; i < 1000; ++i) {
            bool got = sl.put(i, i);
            bool expect = model.insert(i).second;
            CHECK(got == expect);
        }
        CHECK(sl.size() == (int)model.size());
        for (int i = 0; i < 1000; ++i) CHECK((sl.get(i) != nullptr) == (model.count(i) > 0));
    }
    {
        Hashtable<int, int> h;
        for (int i = 0; i < 100; ++i) CHECK(h.put(i, i));
        for (int i = 0; i < 100; ++i) CHECK(h.get(i) && *h.get(i) == i);
        Bitmap b(100);
        b.set(99); b.set(1); CHECK(b.size() == 2 && b.test(99));
    }
    {
        // Sorting: expected shell example by absolute value
        std::vector<int> raw = {8,1,7,2,6,3,5,4};
        Vector<int> v;
        for (int x : raw) v.insert(x);
        AbsLess less;
        mystl::SortMetrics m;
        mystl::shellSort(v, less, m);
        std::vector<int> out;
        for (int i = 0; i < v.size(); ++i) out.push_back(std::abs(v[i]));
        CHECK((out == std::vector<int>{1,2,3,4,5,6,7,8}));
        std::printf("shell comparisons=%lld moves=%lld\n", m.comparisons, m.moves);

        std::vector<int> tests = {5,-3,8,1,0,-9,7,2,2,10,-1};
        for (int which = 0; which < 5; ++which) {
            Vector<int> w;
            for (int x : tests) w.insert(x);
            mystl::SortMetrics mm;
            if (which == 0) mystl::insertionSort(w, less, mm);
            else if (which == 1) mystl::shellSort(w, less, mm);
            else if (which == 2) mystl::quickSort(w, less, mm);
            else if (which == 3) mystl::mergeSort(w, less, mm);
            else mystl::heapSort(w, less, mm);
            for (int i = 1; i < w.size(); ++i) CHECK(!less(w[i], w[i-1]));
            std::printf("sort %d comps=%lld moves=%lld\n", which, mm.comparisons, mm.moves);
        }
    }
    {
        GraphMatrix<int,int> g;
        for (int i = 0; i < 4; ++i) g.insert(i);
        auto add = [&](int u, int v, int w) { g.insert(w, w, u, v); };
        add(0,1,1); add(1,2,1); add(2,3,1); add(0,3,10);
        g.bfs(0);
        CHECK(g.parent(3) == 0 && g.parent(2) == 1 && g.parent(1) == 0);
    }
    std::printf(fails == 0 ? "MYSTL SMOKE OK\n" : "%d FAILURES\n", fails);
    return fails ? 1 : 0;
}
