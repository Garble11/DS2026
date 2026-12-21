//
// exp3：中国计量大学校园导航（仅必做功能）。
// 邻接矩阵使用 mystl::GraphMatrix；BFS 使用 mystl::Graph::bfs（内部为自编 Queue）；
// Dijkstra 使用 mystl::Graph::dijkstra；道路关闭/恢复直接修改邻接矩阵。
//

#include "../../mystl/GraphMatrix.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct CampusMap {
    GraphMatrix<int, int> graph;
    std::vector<std::string> code; //保留前导零的地点编号
    std::vector<std::string> name;
    std::map<std::string, int> index;
    std::map<std::pair<int, int>, int> roadWeight; //(min(u,v),max(u,v)) -> 距离
};

static std::pair<int, int> roadKey ( int u, int v ) {
    return u < v ? std::make_pair ( u, v ) : std::make_pair ( v, u );
}

static bool loadMap ( std::string const& path, CampusMap& cm ) {
    std::ifstream in ( path );
    if ( !in ) {
        std::cerr << "无法打开地图文件: " << path << '\n';
        return false;
    }
    int n = 0, m = 0;
    if ( !( in >> n >> m ) || n <= 0 || m < 0 ) {
        std::cerr << "地图文件头格式错误: " << path << '\n';
        return false;
    }
    cm.code.reserve ( n );
    cm.name.reserve ( n );
    for ( int i = 0; i < n; ++i ) {
        std::string id, nm;
        if ( !( in >> id >> nm ) ) {
            std::cerr << "地点记录缺失或格式错误\n";
            return false;
        }
        if ( cm.index.count ( id ) ) {
            std::cerr << "地点编号重复: " << id << '\n';
            return false;
        }
        cm.index[id] = i;
        cm.code.push_back ( id );
        cm.name.push_back ( nm );
        cm.graph.insert ( i ); //顶点数据仅作占位；编号/名称保存在上面的数组中
    }
    for ( int i = 0; i < m; ++i ) {
        std::string a, b;
        int w = 0;
        if ( !( in >> a >> b >> w ) ) {
            std::cerr << "道路记录缺失或格式错误\n";
            return false;
        }
        auto ia = cm.index.find ( a );
        auto ib = cm.index.find ( b );
        if ( ia == cm.index.end() || ib == cm.index.end() ) {
            std::cerr << "道路端点编号不存在: " << a << ' ' << b << '\n';
            return false;
        }
        int u = ia->second, v = ib->second;
        if ( u == v || w <= 0 ) {
            std::cerr << "道路必须连接两个不同地点且距离为正整数\n";
            return false;
        }
        if ( cm.graph.exists ( u, v ) || cm.graph.exists ( v, u ) ) {
            std::cerr << "道路重复: " << a << ' ' << b << '\n';
            return false;
        }
        cm.graph.insert ( w, w, u, v ); //一条双向道路只读入一次，录入矩阵的两个方向
        cm.graph.insert ( w, w, v, u );
        cm.roadWeight[roadKey ( u, v )] = w;
    }
    return true;
}

// 根据 Graph 中记录的前驱数组还原s到t的路径；不连通时返回false。
static bool extractPath ( GraphMatrix<int, int>& g, int s, int t, std::vector<int>& path ) {
    path.clear();
    if ( s == t ) {
        path.push_back ( s );
        return true;
    }
    for ( int v = t; v != -1; v = g.parent ( v ) ) {
        path.push_back ( v );
        if ( v == s ) break;
        if ( (int)path.size() > g.n ) break; //防御性检查
    }
    if ( path.empty() || path.back() != s ) return false;
    std::reverse ( path.begin(), path.end() );
    return true;
}

static long long pathDistance ( GraphMatrix<int, int>& g, std::vector<int> const& path ) {
    long long total = 0;
    for ( std::size_t i = 1; i < path.size(); ++i ) {
        if ( !g.exists ( path[i - 1], path[i] ) ) return -1;
        total += g.weight ( path[i - 1], path[i] );
    }
    return total;
}

static void printPath ( CampusMap& cm, std::vector<int> const& path, long long distance ) {
    for ( std::size_t i = 0; i < path.size(); ++i ) {
        if ( i ) std::cout << " → ";
        int v = path[i];
        std::cout << cm.code[v] << ' ' << cm.name[v];
    }
    std::cout << "，" << ( path.empty() ? 0 : (int)path.size() - 1 ) << " 段、" << distance << " 米\n";
}

static bool decodeId ( CampusMap& cm, std::string const& token, int& idx ) {
    auto it = cm.index.find ( token );
    if ( it == cm.index.end() ) {
        std::cout << "无效地点编号: " << token << '\n';
        return false;
    }
    idx = it->second;
    return true;
}

static void queryBFS ( CampusMap& cm, std::string const& a, std::string const& b ) {
    int s = -1, t = -1;
    if ( !decodeId ( cm, a, s ) || !decodeId ( cm, b, t ) ) return;
    cm.graph.bfs ( s );
    std::vector<int> path;
    if ( !extractPath ( cm.graph, s, t, path ) ) {
        std::cout << "不可达: " << a << " → " << b << '\n';
        return;
    }
    long long dist = pathDistance ( cm.graph, path );
    printPath ( cm, path, dist );
}

static void queryDistance ( CampusMap& cm, std::string const& a, std::string const& b,
                            std::string const* viaToken ) {
    int s = -1, t = -1, via = -1;
    if ( !decodeId ( cm, a, s ) || !decodeId ( cm, b, t ) ) return;
    if ( viaToken ) {
        if ( !decodeId ( cm, *viaToken, via ) ) return;
    }

    std::vector<int> path;
    if ( !viaToken ) {
        cm.graph.dijkstra ( s );
        if ( !extractPath ( cm.graph, s, t, path ) ) {
            std::cout << "不可达: " << a << " → " << b << '\n';
            return;
        }
        long long dist = pathDistance ( cm.graph, path );
        printPath ( cm, path, dist );
        return;
    }

    std::vector<int> first, second;
    cm.graph.dijkstra ( s );
    if ( !extractPath ( cm.graph, s, via, first ) ) {
        std::cout << "不可达: " << a << " → 经停点 " << *viaToken << '\n';
        return;
    }
    cm.graph.dijkstra ( via );
    if ( !extractPath ( cm.graph, via, t, second ) ) {
        std::cout << "不可达: 经停点 " << *viaToken << " → " << b << '\n';
        return;
    }
    path = first;
    for ( std::size_t i = 1; i < second.size(); ++i ) path.push_back ( second[i] );
    long long dist = pathDistance ( cm.graph, path );
    if ( dist < 0 ) {
        std::cout << "不可达: " << a << " → " << b << '\n';
        return;
    }
    printPath ( cm, path, dist );
}

static void changeRoad ( CampusMap& cm, std::string const& a, std::string const& b, bool close ) {
    int u = -1, v = -1;
    if ( !decodeId ( cm, a, u ) || !decodeId ( cm, b, v ) ) return;
    auto it = cm.roadWeight.find ( roadKey ( u, v ) );
    if ( it == cm.roadWeight.end() ) {
        std::cout << "道路不存在: " << a << "—" << b << '\n';
        return;
    }
    int w = it->second;
    if ( close ) {
        if ( !cm.graph.exists ( u, v ) && !cm.graph.exists ( v, u ) ) {
            std::cout << "道路已经关闭: " << a << "—" << b << '\n';
            return;
        }
        if ( cm.graph.exists ( u, v ) ) cm.graph.remove ( u, v );
        if ( cm.graph.exists ( v, u ) ) cm.graph.remove ( v, u );
        std::cout << "已关闭道路: " << a << "—" << b << '\n';
    } else {
        if ( cm.graph.exists ( u, v ) && cm.graph.exists ( v, u ) ) {
            std::cout << "道路本来就是通的: " << a << "—" << b << '\n';
            return;
        }
        if ( !cm.graph.exists ( u, v ) ) cm.graph.insert ( w, w, u, v );
        if ( !cm.graph.exists ( v, u ) ) cm.graph.insert ( w, w, v, u );
        std::cout << "已恢复道路: " << a << "—" << b << '\n';
    }
}

//返回false表示收到quit/exit命令。
static bool executeCommand ( CampusMap& cm, std::string const& line ) {
    std::istringstream in ( line );
    std::vector<std::string> token;
    std::string s;
    while ( in >> s ) token.push_back ( s );
    if ( token.empty() ) return true;
    std::string const& cmd = token[0];
    if ( cmd == "quit" || cmd == "exit" ) return false;
    if ( cmd == "bfs" ) {
        if ( token.size() != 3 ) { std::cout << "用法: bfs <起点编号> <终点编号>\n"; return true; }
        queryBFS ( cm, token[1], token[2] );
    } else if ( cmd == "distance" ) {
        if ( token.size() != 3 && token.size() != 4 ) {
            std::cout << "用法: distance <起点编号> <终点编号> [经停点编号]\n";
            return true;
        }
        if ( token.size() == 3 ) queryDistance ( cm, token[1], token[2], nullptr );
        else queryDistance ( cm, token[1], token[2], &token[3] );
    } else if ( cmd == "close" ) {
        if ( token.size() != 3 ) { std::cout << "用法: close <端点1> <端点2>\n"; return true; }
        changeRoad ( cm, token[1], token[2], true );
    } else if ( cmd == "open" ) {
        if ( token.size() != 3 ) { std::cout << "用法: open <端点1> <端点2>\n"; return true; }
        changeRoad ( cm, token[1], token[2], false );
    } else {
        std::cout << "未知命令: " << cmd << "（支持 bfs/distance/close/open/quit）\n";
    }
    return true;
}

static int runCommands ( std::string const& mapPath, int argc, char** argv, int startArg ) {
    CampusMap cm;
    if ( !loadMap ( mapPath, cm ) ) return 1;
    if ( startArg < argc ) { //把余下参数拼成一条命令
        std::string line;
        for ( int i = startArg; i < argc; ++i ) {
            if ( i > startArg ) line.push_back ( ' ' );
            line += argv[i];
        }
        executeCommand ( cm, line );
        return 0;
    }
    std::string line;
    while ( std::getline ( std::cin, line ) ) {
        if ( !executeCommand ( cm, line ) ) break;
    }
    return 0;
}

static int demo() {
    std::cout << "== exp3 校园导航演示：主地图 ==\n";
    {
        CampusMap cm;
        if ( !loadMap ( "exp/exp3/data/campus_map.txt", cm ) ) return 1;
        const char* cmds[] = {
            "bfs 01 08",
            "distance 01 08",
            "distance 01 08 02",
            "close 09 30",
            "distance 01 08",
            "bfs 01 08",
            "open 09 30",
            "distance 01 08",
            "distance 02 02",
            "distance 99 08",
            "close 09 30"
        };
        for ( const char* line : cmds ) {
            std::cout << "> " << line << '\n';
            executeCommand ( cm, line );
        }
    }
    std::cout << "== 测试地图：终点不可达 ==\n";
    {
        CampusMap cm;
        if ( !loadMap ( "exp/exp3/data/campus_map_unreachable.txt", cm ) ) return 1;
        const char* cmds[] = { "distance 01 15", "bfs 01 15" };
        for ( const char* line : cmds ) {
            std::cout << "> " << line << '\n';
            executeCommand ( cm, line );
        }
    }
    std::cout << "用法: exp3 <地图文件>           从标准输入逐行读取查询\n"
              << "      exp3 <地图文件> <一条查询...>  例如 exp3 exp/exp3/data/campus_map.txt distance 01 08\n";
    return 0;
}

int main ( int argc, char** argv ) {
    std::ios::sync_with_stdio ( false );
    std::cin.tie ( nullptr );
    if ( argc == 1 ) return demo();
    if ( std::string ( argv[1] ) == "--demo" ) return demo();
    return runCommands ( argv[1], argc, argv, 2 );
}
