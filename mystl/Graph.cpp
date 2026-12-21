//
// Graph 模板类的成员函数实现。
// 由 Graph.h 在末尾包含；也可单独作为编译单元参与构建。
//

#ifndef UNTITLED1_GRAPH_CPP
#define UNTITLED1_GRAPH_CPP

#include "Graph.h"
#include "Queue.h"
#include <algorithm>
#include <utility>

/* ---------------- 广度优先搜索 ---------------- */

template <typename Tv, typename Te>
void Graph<Tv, Te>::bfs ( int s ) {
    if ( n <= 0 ) return;
    reset();
    s %= n; if ( s < 0 ) s += n; //合法化起点
    int dClock = 0;
    for ( int k = 0; k < n; ++k ) { //从s起顺次检查所有顶点
        int v = ( s + k ) % n;
        if ( UNDISCOVERED == status ( v ) ) BFS ( v, dClock );
    }
}

template <typename Tv, typename Te>
void Graph<Tv, Te>::BFS ( int v, int& dClock ) {
    Queue<int> Q;
    status ( v ) = DISCOVERED;
    Q.enqueue ( v );
    dTime ( v ) = dClock++; //起点入队
    int fClock = 0;
    while ( !Q.empty() ) {
        if ( dTime ( v ) < dTime ( Q.front() ) ) { //dTime增加说明进入新的一代
            ++dClock; fClock = 0;
        }
        v = Q.front(); Q.dequeue();
        for ( int u = firstNbr ( v ); -1 != u; u = nextNbr ( v, u ) ) {
            if ( UNDISCOVERED == status ( u ) ) { //尚未发现：引入树边
                status ( u ) = DISCOVERED;
                Q.enqueue ( u );
                dTime ( u ) = dClock;
                type ( v, u ) = TREE;
                parent ( u ) = v;
            } else { //已发现或已访问：非树边统一归为跨边
                type ( v, u ) = CROSS;
            }
        }
        status ( v ) = VISITED;
        fTime ( v ) = fClock++; //同一代内按出队次序编号
    }
}

/* ---------------- 深度优先搜索 ---------------- */

template <typename Tv, typename Te>
void Graph<Tv, Te>::dfs ( int s ) {
    if ( n <= 0 ) return;
    reset();
    s %= n; if ( s < 0 ) s += n;
    int clock = 0;
    for ( int k = 0; k < n; ++k ) { //从s起顺次检查所有顶点
        int v = ( s + k ) % n;
        if ( UNDISCOVERED == status ( v ) ) DFS ( v, clock );
    }
}

template <typename Tv, typename Te>
void Graph<Tv, Te>::DFS ( int v, int& clock ) {
    dTime ( v ) = clock++; //发现当前顶点
    status ( v ) = DISCOVERED;
    for ( int u = firstNbr ( v ); -1 != u; u = nextNbr ( v, u ) ) {
        switch ( status ( u ) ) {
            case UNDISCOVERED: //树边，继续深入
                type ( v, u ) = TREE;
                parent ( u ) = v;
                DFS ( u, clock );
                break;
            case DISCOVERED: //指向尚未访问完毕的祖先：后向边
                type ( v, u ) = BACKWARD;
                break;
            default: //u已访问完毕：按发现时间区分前向边与跨边
                type ( v, u ) = ( dTime ( v ) < dTime ( u ) ) ? FORWARD : CROSS;
                break;
        }
    }
    status ( v ) = VISITED;
    fTime ( v ) = clock++;
}

/* ---------------- 双连通分量分解 ---------------- */

template <typename Tv, typename Te>
void Graph<Tv, Te>::bcc ( int s ) {
    _bccs.clear();
    if ( n <= 0 ) return;
    reset();
    s %= n; if ( s < 0 ) s += n;
    int clock = 0;
    Stack<int> S; //栈S记录当前DFS路径上尚未归入某个BCC的顶点
    for ( int k = 0; k < n; ++k ) {
        int v = ( s + k ) % n;
        if ( UNDISCOVERED == status ( v ) ) {
            BCC ( v, clock, S );
            if ( !S.empty() ) S.pop(); //弹出当前连通域的根，它不属于任何尚未输出的分量
        }
    }
}

// fTime 在此处借用作 hca（highest connected ancestor，能通过后向边到达的最高祖先的dTime）
template <typename Tv, typename Te>
void Graph<Tv, Te>::BCC ( int v, int& clock, Stack<int>& S ) {
    fTime ( v ) = dTime ( v ) = ++clock;
    status ( v ) = DISCOVERED;
    S.push ( v );
    for ( int u = firstNbr ( v ); -1 != u; u = nextNbr ( v, u ) ) {
        switch ( status ( u ) ) {
            case UNDISCOVERED:
                parent ( u ) = v;
                type ( v, u ) = TREE;
                BCC ( u, clock, S ); //递归深入
                if ( fTime ( u ) < dTime ( v ) ) { //u的子树能连回v的真祖先
                    fTime ( v ) = std::min ( fTime ( v ), fTime ( u ) );
                } else {
                    //u及其下方顶点构成一个以v为根的BCC（v本身不在这次弹出的顶点里）
                    std::vector<int> component;
                    component.push_back ( v );
                    while ( !S.empty() ) {
                        int x = S.pop();
                        component.push_back ( x );
                        if ( x == u ) break;
                    }
                    std::sort ( component.begin(), component.end() );
                    _bccs.push_back ( std::move ( component ) );
                }
                break;
            case DISCOVERED:
                type ( v, u ) = BACKWARD;
                if ( u != parent ( v ) )
                    fTime ( v ) = std::min ( fTime ( v ), dTime ( u ) );
                break;
            default: //VISITED（有向图）
                type ( v, u ) = ( dTime ( v ) < dTime ( u ) ) ? FORWARD : CROSS;
                break;
        }
    }
    status ( v ) = VISITED;
}

/* ---------------- 拓扑排序 ---------------- */

template <typename Tv, typename Te>
Stack<Tv>* Graph<Tv, Te>::tSort ( int s ) {
    Stack<Tv>* S = new Stack<Tv>; //记录排序顶点的栈
    if ( n <= 0 ) return S;
    reset();
    int clock = 0;
    s %= n; if ( s < 0 ) s += n;
    for ( int k = 0; k < n; ++k ) {
        int v = ( s + k ) % n;
        if ( UNDISCOVERED == status ( v ) ) {
            if ( !TSort ( v, clock, S ) ) { //存在环，不存在拓扑排序
                while ( !S->empty() ) S->pop(); //清空已入栈的顶点
                break;
            }
        }
    }
    return S; //若为DAG，从左到右依次弹出即得拓扑序；否则栈为空
}

template <typename Tv, typename Te>
bool Graph<Tv, Te>::TSort ( int v, int& clock, Stack<Tv>* S ) {
    dTime ( v ) = ++clock;
    status ( v ) = DISCOVERED;
    for ( int u = firstNbr ( v ); -1 != u; u = nextNbr ( v, u ) ) {
        switch ( status ( u ) ) {
            case UNDISCOVERED:
                parent ( u ) = v;
                type ( v, u ) = TREE;
                if ( !TSort ( u, clock, S ) ) return false;
                break;
            case DISCOVERED: //后向边意味着存在环
                type ( v, u ) = BACKWARD;
                return false;
            default:
                type ( v, u ) = ( dTime ( v ) < dTime ( u ) ) ? FORWARD : CROSS;
                break;
        }
    }
    status ( v ) = VISITED;
    S->push ( vertex ( v ) ); //顶点访问完毕时入栈；自底向上得到逆拓扑序
    return true;
}

/* ---------------- 优先级搜索框架 ---------------- */

template <typename Tv, typename Te>
template <typename PU>
void Graph<Tv, Te>::pfs ( int s, PU prioUpdater ) {
    if ( n <= 0 ) return;
    reset();
    s %= n; if ( s < 0 ) s += n;
    for ( int k = 0; k < n; ++k ) { //逐一检查所有顶点，覆盖所有连通分量
        int v = ( s + k ) % n;
        if ( UNDISCOVERED == status ( v ) ) PFS ( v, prioUpdater );
    }
}

template <typename Tv, typename Te>
template <typename PU>
void Graph<Tv, Te>::PFS ( int v, PU prioUpdater ) {
    priority ( v ) = 0;
    status ( v ) = VISITED; //起点v加入遍历树
    for ( int k = 1; k < n; ++k ) { //每轮加入一个顶点和一条边
        for ( int u = firstNbr ( v ); -1 != u; u = nextNbr ( v, u ) )
            prioUpdater ( this, v, u ); //更新v的邻居的优先级与父亲
        int shortest = INT_MAX;
        int next = -1;
        for ( int u = 0; u < n; ++u ) { //选取尚未加入且优先级最高的顶点
            if ( UNDISCOVERED == status ( u ) && priority ( u ) < shortest ) {
                shortest = priority ( u );
                next = u;
            }
        }
        if ( next == -1 ) break; //当前连通分量已无可达顶点
        v = next;
        status ( v ) = VISITED;
        if ( parent ( v ) != -1 ) type ( parent ( v ), v ) = TREE;
    }
}

/* ---------------- 最小支撑树：Prim ---------------- */

template <typename Tv, typename Te>
void Graph<Tv, Te>::prim ( int s ) {
    if ( n <= 0 ) return;
    reset();
    s %= n; if ( s < 0 ) s += n;
    priority ( s ) = 0;
    for ( int i = 0; i < n; ++i ) {
        if ( s == -1 ) break; //本分量已处理完
        status ( s ) = VISITED;
        if ( parent ( s ) != -1 ) type ( parent ( s ), s ) = TREE; //引入当前顶点
        for ( int j = firstNbr ( s ); -1 != j; j = nextNbr ( s, j ) ) {
            if ( status ( j ) == UNDISCOVERED && priority ( j ) > weight ( s, j ) ) {
                priority ( j ) = weight ( s, j ); //Prim策略：取最小跨边权
                parent ( j ) = s;
            }
        }
        int shortest = INT_MAX;
        int next = -1;
        for ( int j = 0; j < n; ++j ) {
            if ( status ( j ) == UNDISCOVERED && priority ( j ) < shortest ) {
                shortest = priority ( j );
                next = j;
            }
        }
        s = next;
    }
}

/* ---------------- 最短路径：Dijkstra ---------------- */

template <typename Tv, typename Te>
void Graph<Tv, Te>::dijkstra ( int s ) {
    if ( n <= 0 ) return;
    reset();
    s %= n; if ( s < 0 ) s += n;
    priority ( s ) = 0;
    for ( int i = 0; i < n; ++i ) {
        if ( s == -1 ) break; //本分量已处理完
        status ( s ) = VISITED;
        if ( parent ( s ) != -1 ) type ( parent ( s ), s ) = TREE;
        for ( int j = firstNbr ( s ); -1 != j; j = nextNbr ( s, j ) ) {
            if ( status ( j ) == UNDISCOVERED ) {
                long long candidate = static_cast<long long> ( priority ( s ) ) + weight ( s, j );
                if ( candidate < priority ( j ) ) { //Dijkstra策略：按路径长度松弛
                    priority ( j ) = static_cast<int> ( candidate );
                    parent ( j ) = s;
                }
            }
        }
        int shortest = INT_MAX;
        int next = -1;
        for ( int j = 0; j < n; ++j ) {
            if ( status ( j ) == UNDISCOVERED && priority ( j ) < shortest ) {
                shortest = priority ( j );
                next = j;
            }
        }
        s = next;
    }
}

#endif //UNTITLED1_GRAPH_CPP
