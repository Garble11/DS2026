//
// 基于自编 Vector 的排序算法：直接插入、希尔、快速、归并、堆排序。
// 所有算法接收同一个严格弱序比较器 less(a,b)，并统计：
//   comparisons：关键码比较次数
//   moves：整条记录写入数组槽的次数（swap 按3次写入计，局部变量备份不计）
//

#ifndef DS2026_SORTING_H
#define DS2026_SORTING_H

#include "Vector.h"

namespace mystl {

struct SortMetrics {
    long long comparisons = 0;
    long long moves = 0;
};

template <typename T>
inline void swapAt ( T* a, int i, int j, SortMetrics& m ) {
    if ( i == j ) return;
    T tmp = a[i];
    a[i] = a[j];
    a[j] = tmp;
    m.moves += 3;
}

/* ---------------- 直接插入排序 ---------------- */

template <typename T, typename Cmp>
void insertionSortRange ( T* a, int lo, int hi, Cmp& less, SortMetrics& m ) {
    for ( int i = lo + 1; i < hi; ++i ) {
        T key = a[i]; //备份待插入记录（局部变量复制不计搬移）
        int j = i - 1;
        for ( ; j >= lo; --j ) {
            ++m.comparisons;
            if ( !less ( key, a[j] ) ) break; //key >= a[j]，找到插入位置
            a[j + 1] = a[j];
            ++m.moves;
        }
        a[j + 1] = key;
        ++m.moves;
    }
}

template <typename T, typename Cmp>
void insertionSort ( Vector<T>& v, Cmp less, SortMetrics& m ) {
    if ( v.size() < 2 ) return;
    insertionSortRange ( &v[0], 0, v.size(), less, m );
}

/* ---------------- 希尔排序（2^k - 1 增量） ---------------- */

template <typename T, typename Cmp>
void shellSort ( Vector<T>& v, Cmp less, SortMetrics& m ) {
    int n = v.size();
    if ( n < 2 ) return;
    T* a = &v[0];

    long long gaps[64];
    int gapCount = 0;
    for ( long long g = 1; g < n; g = 2 * g + 1 ) //1, 3, 7, 15, ... = 2^k - 1
        gaps[gapCount++] = g;

    for ( int gi = gapCount - 1; gi >= 0; --gi ) {
        int gap = static_cast<int> ( gaps[gi] );
        for ( int i = gap; i < n; ++i ) { //各组内做插入排序
            T key = a[i];
            int j = i - gap;
            for ( ; j >= 0; j -= gap ) {
                ++m.comparisons;
                if ( !less ( key, a[j] ) ) break;
                a[j + gap] = a[j];
                ++m.moves;
            }
            a[j + gap] = key;
            ++m.moves;
        }
    }
}

/* ---------------- 快速排序（三数取中 + 三路划分） ---------------- */

// 将a[x]、a[y]、a[z]原地排序，使三者的中位数落在位置y，返回y。
template <typename T, typename Cmp>
int medianOfThree ( T* a, int x, int y, int z, Cmp& less, SortMetrics& m ) {
    ++m.comparisons;
    if ( less ( a[y], a[x] ) ) swapAt ( a, x, y, m );
    ++m.comparisons;
    if ( less ( a[z], a[x] ) ) swapAt ( a, x, z, m );
    ++m.comparisons;
    if ( less ( a[y], a[z] ) ) swapAt ( a, y, z, m );
    return y;
}

template <typename T, typename Cmp>
void quickSortRange ( T* a, int lo, int hi, Cmp& less, SortMetrics& m ) {
    while ( hi - lo > 16 ) {
        int mid = lo + ( hi - lo ) / 2;
        int pivotPos = medianOfThree ( a, lo, mid, hi - 1, less, m );
        T pivot = a[pivotPos];

        // Dutch National Flag 三路划分：[lo,lt) < pivot, [lt,gt] == pivot, (gt,hi) > pivot
        int lt = lo;
        int i = lo;
        int gt = hi - 1;
        while ( i <= gt ) {
            ++m.comparisons;
            if ( less ( a[i], pivot ) ) {
                swapAt ( a, lt, i, m );
                ++lt;
                ++i;
            } else {
                ++m.comparisons;
                if ( less ( pivot, a[i] ) ) {
                    swapAt ( a, i, gt, m );
                    --gt;
                } else {
                    ++i; //与pivot相等，留在中间
                }
            }
        }

        // 递归处理较小区间，循环处理较大区间，保证递归深度O(log n)
        if ( lt - lo < hi - ( gt + 1 ) ) {
            quickSortRange ( a, lo, lt, less, m );
            lo = gt + 1;
        } else {
            quickSortRange ( a, gt + 1, hi, less, m );
            hi = lt;
        }
    }
    insertionSortRange ( a, lo, hi, less, m ); //小区间用插入排序收尾
}

template <typename T, typename Cmp>
void quickSort ( Vector<T>& v, Cmp less, SortMetrics& m ) {
    if ( v.size() < 2 ) return;
    quickSortRange ( &v[0], 0, v.size(), less, m );
}

/* ---------------- 归并排序 ---------------- */

template <typename T, typename Cmp>
void mergeSortRange ( T* a, T* b, int lo, int hi, Cmp& less, SortMetrics& m ) {
    if ( hi - lo < 2 ) return;
    int mi = lo + ( hi - lo ) / 2;
    mergeSortRange ( a, b, lo, mi, less, m );
    mergeSortRange ( a, b, mi, hi, less, m );

    int i = lo;
    int j = mi;
    int k = lo;
    while ( i < mi && j < hi ) {
        ++m.comparisons;
        if ( !less ( a[j], a[i] ) ) b[k++] = a[i++]; //相等时取左侧，保持稳定
        else b[k++] = a[j++];
        ++m.moves;
    }
    while ( i < mi ) { b[k++] = a[i++]; ++m.moves; }
    while ( j < hi ) { b[k++] = a[j++]; ++m.moves; }
    for ( int t = lo; t < hi; ++t ) { a[t] = b[t]; ++m.moves; }
}

template <typename T, typename Cmp>
void mergeSort ( Vector<T>& v, Cmp less, SortMetrics& m ) {
    int n = v.size();
    if ( n < 2 ) return;
    Vector<T> tmp ( n, 0, T() ); //分配辅助向量，容量n（暂不初始化前n个元素值）
    mergeSortRange ( &v[0], &tmp[0], 0, n, less, m );
}

/* ---------------- 堆排序 ---------------- */

template <typename T, typename Cmp>
void siftDown ( T* a, int i, int n, Cmp& less, SortMetrics& m ) {
    while ( true ) {
        int big = i;
        int l = 1 + ( i << 1 );
        int r = ( 1 + i ) << 1;
        if ( l < n ) {
            ++m.comparisons;
            if ( less ( a[big], a[l] ) ) big = l;
        }
        if ( r < n ) {
            ++m.comparisons;
            if ( less ( a[big], a[r] ) ) big = r;
        }
        if ( big == i ) break;
        swapAt ( a, i, big, m );
        i = big;
    }
}

template <typename T, typename Cmp>
void heapSort ( Vector<T>& v, Cmp less, SortMetrics& m ) {
    int n = v.size();
    if ( n < 2 ) return;
    T* a = &v[0];
    for ( int i = n / 2 - 1; i >= 0; --i ) siftDown ( a, i, n, less, m ); //自底向上建大顶堆
    for ( int end = n - 1; end > 0; --end ) {
        swapAt ( a, 0, end, m ); //堆顶（最大值）换到未排序区末尾
        siftDown ( a, 0, end, less, m );
    }
}

} //namespace mystl

#endif //DS2026_SORTING_H
