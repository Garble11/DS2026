//
// exp4：计量检测记录按绝对误差排序（仅必做功能）。
// 排序在自编 Vector<Record> 上完成，算法来自 mystl/Sorting.h：
// 直接插入、希尔（2^k-1 增量）、快速、归并、堆排序。
//

#include "../../mystl/Vector.h"
#include "../../mystl/Sorting.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <climits>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Record {
    int id = 0;
    int station = 0;
    int error = 0; //带符号误差，单位μm
};

static inline long long absError ( Record const& r ) {
    return r.error < 0 ? -static_cast<long long> ( r.error ) : static_cast<long long> ( r.error );
}

struct AbsLess {
    bool operator() ( Record const& a, Record const& b ) const {
        return absError ( a ) < absError ( b );
    }
};

enum class Algorithm { Insertion, Shell, Quick, Merge, Heap };

static const char* algorithmName ( Algorithm a ) {
    switch ( a ) {
        case Algorithm::Insertion: return "insertion";
        case Algorithm::Shell: return "shell";
        case Algorithm::Quick: return "quick";
        case Algorithm::Merge: return "merge";
        default: return "heap";
    }
}

static const char* auxSpaceName ( Algorithm a ) {
    switch ( a ) {
        case Algorithm::Quick: return "O(logn)";
        case Algorithm::Merge: return "O(n)";
        default: return "O(1)";
    }
}

static void runSort ( Algorithm a, Vector<Record>& v, mystl::SortMetrics& metrics ) {
    AbsLess less;
    switch ( a ) {
        case Algorithm::Insertion: mystl::insertionSort ( v, less, metrics ); break;
        case Algorithm::Shell: mystl::shellSort ( v, less, metrics ); break;
        case Algorithm::Quick: mystl::quickSort ( v, less, metrics ); break;
        case Algorithm::Merge: mystl::mergeSort ( v, less, metrics ); break;
        default: mystl::heapSort ( v, less, metrics ); break;
    }
}

/* ---------------- 文件读写 ---------------- */

static bool readReadings ( std::string const& path, Vector<Record>& out ) {
    std::ifstream in ( path, std::ios::binary );
    if ( !in ) return false;
    long long nll = 0;
    if ( !( in >> nll ) || nll < 0 || nll > INT_MAX ) return false;
    int n = static_cast<int> ( nll );
    Vector<Record> v ( std::max ( n, (int)DEFAULT_CAPACITY ) ); //预先准备容量，避免插满后反复扩容
    for ( int i = 0; i < n; ++i ) {
        Record r;
        if ( !( in >> r.id >> r.station >> r.error ) ) return false;
        v.insert ( r );
    }
    if ( v.size() != n ) return false;
    out.swap ( v );
    return true;
}

static bool writeReadings ( std::string const& path, Vector<Record> const& v ) {
    std::ofstream out ( path, std::ios::binary );
    if ( !out ) return false;
    out << v.size() << '\n';
    for ( int i = 0; i < v.size(); ++i ) {
        Record const& r = v[i];
        out << r.id << ' ' << r.station << ' ' << r.error << '\n';
        if ( !out ) return false;
    }
    return static_cast<bool> ( out );
}

/* ---------------- 汇总统计 ---------------- */

struct Summary {
    long long p50 = 0;
    long long p95 = 0;
    long long p99 = 0;
    long long maxAbs = 0;
    long long out = 0;
};

static Summary summarize ( Vector<Record> const& sortedByAbs ) {
    Summary s;
    int n = sortedByAbs.size();
    if ( n == 0 ) return s;
    auto at = [&] ( long long oneBasedRank ) -> long long {
        return absError ( sortedByAbs[static_cast<int> ( oneBasedRank - 1 )] );
    };
    //最近秩法：第ceil(p*n)项，位置从1开始；采用整数运算避免浮点误差
    s.p50 = at ( ( 50LL * n + 99 ) / 100 );
    s.p95 = at ( ( 95LL * n + 99 ) / 100 );
    s.p99 = at ( ( 99LL * n + 99 ) / 100 );
    s.maxAbs = absError ( sortedByAbs[n - 1] );
    for ( int i = 0; i < n; ++i )
        if ( absError ( sortedByAbs[i] ) > 100 ) ++s.out;
    return s;
}

static void printSummary ( int n, Summary const& s ) {
    std::cout << "n=" << n << " P50=" << s.p50 << " P95=" << s.p95 << " P99=" << s.p99
              << " MAX=" << s.maxAbs << " OUT=" << s.out << '\n';
}

static bool checkSorted ( Vector<Record> const& v, int expectedSize = -1 ) {
    if ( expectedSize >= 0 && v.size() != expectedSize ) return false;
    for ( int i = 1; i < v.size(); ++i )
        if ( absError ( v[i] ) < absError ( v[i - 1] ) ) return false;
    return true;
}

/* ---------------- 演示：小样例与希尔排序每趟 ---------------- */

static void printAbsSequence ( Vector<Record> const& v ) {
    for ( int i = 0; i < v.size(); ++i ) {
        if ( i ) std::cout << ' ';
        std::cout << absError ( v[i] );
    }
    std::cout << '\n';
}

static void demoShellPasses ( Vector<Record> const& input ) {
    Vector<Record> v = input;
    AbsLess less;
    std::cout << "初始: ";
    printAbsSequence ( v );

    long long gaps[64];
    int gapCount = 0;
    for ( long long g = 1; g < v.size(); g = 2 * g + 1 ) gaps[gapCount++] = g;
    for ( int gi = gapCount - 1; gi >= 0; --gi ) {
        int gap = static_cast<int> ( gaps[gi] );
        for ( int i = gap; i < v.size(); ++i ) {
            Record key = v[i];
            int j = i - gap;
            while ( j >= 0 && less ( key, v[j] ) ) {
                v[j + gap] = v[j];
                j -= gap;
            }
            v[j + gap] = key;
        }
        std::cout << "增量 " << gap << " 后: ";
        printAbsSequence ( v );
    }
}

static void printFullList ( Vector<Record> const& v ) {
    for ( int i = 0; i < v.size(); ++i )
        std::cout << v[i].id << ' ' << v[i].station << ' ' << v[i].error << '\n';
}

static int demo() {
    Vector<Record> input;
    if ( !readReadings ( "exp/exp4/data/readings_demo.txt", input ) ) {
        std::cerr << "无法读取演示文件 exp/exp4/data/readings_demo.txt（请从仓库根目录运行）\n";
        return 1;
    }
    std::cout << "== exp4 演示：8条记录的希尔排序（按绝对误差） ==\n";
    demoShellPasses ( input );

    Vector<Record> sorted = input;
    mystl::SortMetrics metrics;
    AbsLess less;
    mystl::mergeSort ( sorted, less, metrics ); //演示导出使用自编归并排序
    std::cout << "排序后完整清单（编号 工位 误差）:\n";
    printFullList ( sorted );
    Summary s = summarize ( sorted );
    printSummary ( sorted.size(), s );
    std::cout << "用法: exp4 <输入文件> [输出文件]   按绝对误差排序并导出（默认 sorted.txt）\n"
              << "      exp4 --summary <输入文件>      只输出统计量\n"
              << "      exp4 --benchmark               运行必做基准并输出CSV\n";
    return checkSorted ( sorted ) ? 0 : 1;
}

/* ---------------- 必做基准 ---------------- */

static double median3 ( double a, double b, double c ) {
    std::array<double, 3> t{ a, b, c };
    std::sort ( t.begin(), t.end() );
    return t[1];
}

static int benchmark() {
    const int sizes[] = { 10000, 100000, 1000000 };
    const char* patterns[] = { "random", "nearly_sorted", "by_station" };
    std::cout << "pattern,n,algorithm,median_ms,comparisons,moves,aux_space\n";
    std::cout << std::fixed << std::setprecision ( 3 );

    for ( int n : sizes ) {
        for ( const char* pattern : patterns ) {
            std::string path = std::string ( "exp/exp4/data/benchmark/" ) + pattern + "_" + std::to_string ( n ) + ".txt";
            Vector<Record> original;
            if ( !readReadings ( path, original ) ) {
                std::cerr << "无法读取基准文件: " << path << "（请从仓库根目录运行）\n";
                return 1;
            }
            std::cerr << "benchmark " << pattern << " n=" << n << '\n';

            Algorithm algos[] = { Algorithm::Shell, Algorithm::Quick, Algorithm::Merge, Algorithm::Heap };
            int algoCount = 4;
            for ( int ai = 0; ai < algoCount; ++ai ) {
                Algorithm alg = algos[ai];
                double times[3] = { 0, 0, 0 };
                mystl::SortMetrics last{};
                for ( int r = 0; r < 3; ++r ) {
                    Vector<Record> work = original; //每次从同一原始序列的副本开始（复制在计时外）
                    mystl::SortMetrics metrics;
                    auto t0 = std::chrono::steady_clock::now();
                    runSort ( alg, work, metrics );
                    auto t1 = std::chrono::steady_clock::now();
                    times[r] = std::chrono::duration<double, std::milli> ( t1 - t0 ).count();
                    last = metrics;
                    if ( !checkSorted ( work, n ) ) {
                        std::cerr << "排序校验失败: " << algorithmName ( alg ) << ' ' << path << '\n';
                        return 1;
                    }
                }
                double med = median3 ( times[0], times[1], times[2] );
                std::cout << pattern << ',' << n << ',' << algorithmName ( alg ) << ','
                          << med << ',' << last.comparisons << ',' << last.moves << ','
                          << auxSpaceName ( alg ) << '\n';
            }

            if ( n == 10000 ) { //直接插入排序只在1万条的三种输入上另外运行
                Algorithm alg = Algorithm::Insertion;
                double times[3] = { 0, 0, 0 };
                mystl::SortMetrics last{};
                for ( int r = 0; r < 3; ++r ) {
                    Vector<Record> work = original;
                    mystl::SortMetrics metrics;
                    auto t0 = std::chrono::steady_clock::now();
                    runSort ( alg, work, metrics );
                    auto t1 = std::chrono::steady_clock::now();
                    times[r] = std::chrono::duration<double, std::milli> ( t1 - t0 ).count();
                    last = metrics;
                    if ( !checkSorted ( work, n ) ) {
                        std::cerr << "排序校验失败: insertion " << path << '\n';
                        return 1;
                    }
                }
                double med = median3 ( times[0], times[1], times[2] );
                std::cout << pattern << ',' << n << ',' << algorithmName ( alg ) << ','
                          << med << ',' << last.comparisons << ',' << last.moves << ','
                          << auxSpaceName ( alg ) << '\n';
            }
        }
    }
    return 0;
}

static int sortFile ( std::string const& inputPath, std::string const& outputPath ) {
    Vector<Record> data;
    if ( !readReadings ( inputPath, data ) ) {
        std::cerr << "无法读取输入文件或格式错误: " << inputPath << '\n';
        return 1;
    }
    mystl::SortMetrics metrics;
    AbsLess less;
    mystl::mergeSort ( data, less, metrics ); //正式求解使用自编归并排序
    if ( !checkSorted ( data ) ) {
        std::cerr << "内部错误：排序结果校验失败\n";
        return 1;
    }
    if ( !outputPath.empty() && !writeReadings ( outputPath, data ) ) {
        std::cerr << "无法写入导出文件: " << outputPath << '\n';
        return 1;
    }
    Summary s = summarize ( data );
    printSummary ( data.size(), s );
    if ( !outputPath.empty() ) std::cout << "已导出排序清单: " << outputPath << '\n';
    return 0;
}

static int summaryFile ( std::string const& inputPath ) {
    Vector<Record> data;
    if ( !readReadings ( inputPath, data ) ) {
        std::cerr << "无法读取输入文件或格式错误: " << inputPath << '\n';
        return 1;
    }
    mystl::SortMetrics metrics;
    AbsLess less;
    mystl::mergeSort ( data, less, metrics );
    if ( !checkSorted ( data ) ) {
        std::cerr << "内部错误：排序结果校验失败\n";
        return 1;
    }
    printSummary ( data.size(), summarize ( data ) );
    return 0;
}

int main ( int argc, char** argv ) {
    std::ios::sync_with_stdio ( false );
    std::cin.tie ( nullptr );
    if ( argc == 1 ) return demo();
    std::string arg = argv[1];
    if ( arg == "demo" || arg == "--demo" ) return demo();
    if ( arg == "--benchmark" ) return benchmark();
    if ( arg == "--summary" ) {
        if ( argc != 3 ) {
            std::cerr << "用法: exp4 --summary <输入文件>\n";
            return 1;
        }
        return summaryFile ( argv[2] );
    }
    if ( arg == "--help" || arg == "-h" ) {
        std::cout << "用法:\n"
                  << "  exp4                         演示小样例与每趟结果\n"
                  << "  exp4 <输入文件> [输出文件]    排序并导出，默认输出 sorted.txt\n"
                  << "  exp4 --summary <输入文件>     只输出统计量\n"
                  << "  exp4 --benchmark              运行必做基准，输出CSV\n";
        return 0;
    }
    if ( argc > 3 ) {
        std::cerr << "参数过多；用法: exp4 <输入文件> [输出文件]\n";
        return 1;
    }
    std::string output = argc == 3 ? argv[2] : "sorted.txt";
    return sortFile ( arg, output );
}
