//
// exp2：Huffman 文本编解码（仅必做功能）。
// 使用 mystl::PQ_ComplHeap（把比较规则反转，使堆顶为最小权重）、
// mystl::BinTree 保存 Huffman 树、mystl::Bitmap 保存紧凑位串。
//

#include "../../mystl/BinTree.h"
#include "../../mystl/PQ_ComplHeap.h"
#include "../../mystl/Bitmap.h"

#include <array>
#include <cctype>
#include <climits>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

struct HuffSymbol {
    int weight;
    char ch; //叶子结点为a-z；内部结点为0
};

// 完全二叉堆默认是“大顶堆”。本实验需要每次取最小权，因此令
// “权重越小优先级越高”；权重相同时再按入堆编号小的优先，使结果确定。
struct HuffHeapItem {
    int weight;
    int id;
    HuffHeapItem ( int w = INT_MAX, int i = 0 ) : weight ( w ), id ( i ) {}
    bool operator< ( HuffHeapItem const& other ) const {
        if ( weight != other.weight ) return weight > other.weight; //反转：小权重大
        return id > other.id; //同权时小编号优先
    }
};

static std::array<int, 26> countLetters ( std::string const& text ) {
    std::array<int, 26> freq{};
    for ( unsigned char c : text ) {
        if ( c >= 'A' && c <= 'Z' ) ++freq[c - 'A'];
        else if ( c >= 'a' && c <= 'z' ) ++freq[c - 'a'];
    }
    return freq;
}

static std::string filterText ( std::string const& text ) {
    std::string out;
    for ( unsigned char c : text ) {
        if ( c >= 'A' && c <= 'Z' ) out.push_back ( static_cast<char> ( c - 'A' + 'a' ) );
        else if ( c >= 'a' && c <= 'z' ) out.push_back ( static_cast<char> ( c ) );
    }
    return out;
}

// 返回Huffman树根，码表写入code；weightedBits为按频数加权的总位数。
static BinTree<HuffSymbol>* buildHuffmanTree (
    std::array<int, 26> const& freq,
    std::array<std::string, 26>& code,
    long long& weightedBits
) {
    code.fill ( "" );
    weightedBits = 0;
    std::vector<BinTree<HuffSymbol>*> pool; //按编号持有尚未合并的树
    PQ_ComplHeap<HuffHeapItem> heap; //堆顶为当前权重最小的树

    for ( int i = 0; i < 26; ++i ) {
        if ( freq[i] <= 0 ) continue; //只把频数大于零的字母作为叶结点
        BinTree<HuffSymbol>* leaf = new BinTree<HuffSymbol>();
        leaf->insertAsRoot ( HuffSymbol{ freq[i], static_cast<char> ( 'a' + i ) } );
        pool.push_back ( leaf );
        heap.insert ( HuffHeapItem ( freq[i], static_cast<int> ( pool.size() ) - 1 ) );
    }
    if ( pool.empty() ) return nullptr;

    while ( heap.size() > 1 ) {
        HuffHeapItem a = heap.delMax(); //最小权重
        HuffHeapItem b = heap.delMax(); //次小权重
        BinTree<HuffSymbol>* left = pool[a.id];
        BinTree<HuffSymbol>* right = pool[b.id];

        BinTree<HuffSymbol>* merged = new BinTree<HuffSymbol>();
        merged->insertAsRoot ( HuffSymbol{ a.weight + b.weight, 0 } );
        merged->attachAsLC ( merged->root(), left ); //left被本树接管并置空
        merged->attachAsRC ( merged->root(), right );
        pool[a.id] = nullptr;
        pool[b.id] = nullptr;
        int id = static_cast<int> ( pool.size() );
        pool.push_back ( merged );
        heap.insert ( HuffHeapItem ( a.weight + b.weight, id ) );
    }

    HuffHeapItem rootItem = heap.delMax();
    BinTree<HuffSymbol>* tree = pool[rootItem.id];

    // 递归遍历生成码表：左分支记0，右分支记1
    if ( tree->root()->lc == nullptr && tree->root()->rc == nullptr ) {
        code[static_cast<unsigned char> ( tree->root()->data.ch ) - 'a'] = "0"; //单字母语料约定
    } else {
        struct Frame { BinNodePosi(HuffSymbol) node; std::string prefix; };
        std::vector<Frame> stack;
        stack.push_back ( Frame{ tree->root(), "" } );
        while ( !stack.empty() ) {
            Frame cur = stack.back();
            stack.pop_back();
            if ( cur.node->lc == nullptr && cur.node->rc == nullptr ) {
                code[static_cast<unsigned char> ( cur.node->data.ch ) - 'a'] = cur.prefix;
                continue;
            }
            if ( cur.node->rc ) stack.push_back ( Frame{ cur.node->rc, cur.prefix + "1" } );
            if ( cur.node->lc ) stack.push_back ( Frame{ cur.node->lc, cur.prefix + "0" } );
        }
    }
    for ( int i = 0; i < 26; ++i )
        if ( freq[i] > 0 ) weightedBits += 1LL * freq[i] * static_cast<long long> ( code[i].size() );
    return tree;
}

static bool decodeBits ( Bitmap& bits, int bitLen, BinNodePosi(HuffSymbol) root, std::string& decoded ) {
    decoded.clear();
    if ( !root ) return false;
    if ( root->lc == nullptr && root->rc == nullptr ) { //单字母树：约定每个0对应一个该字母
        for ( int i = 0; i < bitLen; ++i ) {
            if ( bits.test ( i ) ) return false;
            decoded.push_back ( root->data.ch );
        }
        return true;
    }
    BinNodePosi(HuffSymbol) cur = root;
    for ( int i = 0; i < bitLen; ++i ) {
        cur = bits.test ( i ) ? cur->rc : cur->lc;
        if ( !cur ) return false; //非法/截断的位串
        if ( cur->lc == nullptr && cur->rc == nullptr ) {
            decoded.push_back ( cur->data.ch );
            cur = root;
        }
    }
    return cur == root; //必须恰好停在整字符边界
}

static void printTable ( std::array<int, 26> const& freq, std::array<std::string, 26> const& code ) {
    std::cout << "字母 频数 码字\n";
    for ( int i = 0; i < 26; ++i ) {
        if ( freq[i] > 0 )
            std::cout << static_cast<char> ( 'a' + i ) << ' ' << freq[i] << ' ' << code[i] << '\n';
    }
}

static bool runCodec ( std::array<int, 26> const& freq, std::string const& inputText,
                       std::string const& title, bool showWeightedBits ) {
    std::cout << "== " << title << " ==\n";
    long long total = 0;
    int kinds = 0;
    for ( int i = 0; i < 26; ++i ) {
        total += freq[i];
        if ( freq[i] > 0 ) ++kinds;
    }
    std::cout << "语料字母总数: " << total << "，参与建树的字母种类: " << kinds << '\n';
    if ( total == 0 ) {
        std::cout << "错误：空语料（语料中没有 A-Z 字母，无法建树）\n";
        return false;
    }

    std::array<std::string, 26> code;
    long long weightedBits = 0;
    std::unique_ptr<BinTree<HuffSymbol>> tree ( buildHuffmanTree ( freq, code, weightedBits ) );
    printTable ( freq, code );
    if ( showWeightedBits )
        std::cout << "按频数计全文编码有效载荷: " << weightedBits << " 位\n";

    std::string filtered = filterText ( inputText );
    std::cout << "待编码文本（只保留A-Z并转小写）: " << filtered << '\n';

    bool missing[26] = { false };
    bool hasMissing = false;
    for ( char c : filtered ) {
        if ( code[static_cast<unsigned char> ( c ) - 'a'].empty() ) {
            missing[static_cast<unsigned char> ( c ) - 'a'] = true;
            hasMissing = true;
        }
    }
    if ( hasMissing ) {
        std::cout << "错误：待编码文本包含码表未收录的字母:";
        for ( int i = 0; i < 26; ++i ) if ( missing[i] ) std::cout << ' ' << static_cast<char> ( 'a' + i );
        std::cout << '\n';
        return false;
    }

    //编码：用自编Bitmap逐位记录，bitLen为有效长度
    Bitmap bits ( 8 );
    int bitLen = 0;
    for ( char c : filtered ) {
        for ( char b : code[static_cast<unsigned char> ( c ) - 'a'] ) {
            if ( b == '1' ) bits.set ( bitLen );
            ++bitLen;
        }
    }

    std::string bitString;
    bitString.reserve ( bitLen );
    for ( int i = 0; i < bitLen; ++i ) bitString.push_back ( bits.test ( i ) ? '1' : '0' );
    std::cout << "编码位串: " << bitString << '\n';
    std::cout << "有效位数: " << bitLen << '\n';

    std::string decoded;
    bool ok = decodeBits ( bits, bitLen, tree->root(), decoded );
    std::cout << "解码文本: " << decoded << '\n';
    if ( !ok ) {
        std::cout << "错误：位串截断或非法\n";
        return false;
    }
    if ( decoded != filtered ) {
        std::cout << "错误：解码文本与过滤后的原文不一致\n";
        return false;
    }
    std::cout << "回验: 解码文本 == 过滤并转小写后的待编码文本\n";
    return true;
}

static bool readWholeFile ( std::string const& path, std::string& content ) {
    std::ifstream in ( path, std::ios::binary );
    if ( !in ) return false;
    std::ostringstream ss;
    ss << in.rdbuf();
    content = ss.str();
    return true;
}

static bool readFrequencyFile ( std::string const& path, std::array<int, 26>& freq ) {
    std::ifstream in ( path );
    if ( !in ) return false;
    freq.fill ( 0 );
    std::string letter;
    long long count = 0;
    while ( in >> letter >> count ) {
        if ( letter.size() != 1 || count < 0 ) return false;
        char c = static_cast<char> ( std::tolower ( static_cast<unsigned char> ( letter[0] ) ) );
        if ( c < 'a' || c > 'z' ) return false;
        freq[c - 'a'] += static_cast<int> ( count );
    }
    return true;
}

static void showUsage() {
    std::cerr << "用法:\n"
              << "  exp2                              aaabbc 内置演示\n"
              << "  exp2 <语料文件> <待编码文本文件>  从正文统计频数并编码\n"
              << "  exp2 --freqs <频数文件> <文本>    用给定字母频数建树（文本可含空格，需加引号）\n";
}

int main ( int argc, char** argv ) {
    std::ios::sync_with_stdio ( false );
    std::cin.tie ( nullptr );

    if ( argc == 1 ) {
        std::array<int, 26> freq{};
        freq['a' - 'a'] = 3;
        freq['b' - 'a'] = 2;
        freq['c' - 'a'] = 1;
        bool ok = runCodec ( freq, "aaabbc", "Huffman 演示：语料 aaabbc，编码 aaabbc", false );
        std::cout << "用法：exp2 <语料文件> <待编码文本文件>\n";
        std::cout << "      exp2 --freqs exp/exp2/data/avalon_frequencies.txt \"Dream!\"\n";
        return ok ? 0 : 1;
    }

    if ( std::string ( argv[1] ) == "--freqs" ) {
        if ( argc < 4 ) { showUsage(); return 1; }
        std::array<int, 26> freq{};
        if ( !readFrequencyFile ( argv[2], freq ) ) {
            std::cerr << "无法读取频数文件或格式错误: " << argv[2] << '\n';
            return 1;
        }
        std::string text;
        for ( int i = 3; i < argc; ++i ) {
            if ( i > 3 ) text.push_back ( ' ' );
            text += argv[i];
        }
        return runCodec ( freq, text, "Avalon 参考频数码表", true ) ? 0 : 1;
    }

    if ( argc == 3 ) {
        std::string corpus, text;
        if ( !readWholeFile ( argv[1], corpus ) ) {
            std::cerr << "无法读取语料文件: " << argv[1] << '\n';
            return 1;
        }
        if ( !readWholeFile ( argv[2], text ) ) {
            std::cerr << "无法读取待编码文本文件: " << argv[2] << '\n';
            return 1;
        }
        std::array<int, 26> freq = countLetters ( corpus );
        return runCodec ( freq, text, "Huffman 正文统计与编解码", true ) ? 0 : 1;
    }

    showUsage();
    return 1;
}
