//
// 内置的优先级更新器：配合 Graph::pfs() 实现 Prim、Dijkstra、BFS、DFS。
//

#ifndef UNTITLED1_GRAPHPU_H
#define UNTITLED1_GRAPHPU_H

#include "Graph.h"

template <typename Tv, typename Te> struct PrimPU { //Prim算法的顶点优先级更新器
    void operator() ( Graph<Tv, Te>* g, int v, int u ) {
        if ( g->status ( u ) == UNDISCOVERED ) //只考虑尚未加入遍历树的顶点
            if ( g->priority ( u ) > g->weight ( v, u ) ) { //按Prim策略做松弛
                g->priority ( u ) = g->weight ( v, u );
                g->parent ( u ) = v;
            }
    }
};

template <typename Tv, typename Te> struct DijkPU { //Dijkstra算法的顶点优先级更新器
    void operator() ( Graph<Tv, Te>* g, int v, int u ) {
        if ( g->status ( u ) == UNDISCOVERED ) { //只考虑尚未加入遍历树的顶点
            long long candidate = static_cast<long long> ( g->priority ( v ) ) + g->weight ( v, u );
            if ( candidate < g->priority ( u ) ) { //按Dijkstra策略做松弛
                g->priority ( u ) = static_cast<int> ( candidate );
                g->parent ( u ) = v;
            }
        }
    }
};

template <typename Tv, typename Te> struct BfsPU { //BFS算法的顶点优先级更新器
    void operator() ( Graph<Tv, Te>* g, int v, int u ) {
        if ( g->status ( u ) == UNDISCOVERED )
            if ( g->priority ( u ) > g->priority ( v ) + 1 ) { //按距起点的跳数作为优先级
                g->priority ( u ) = g->priority ( v ) + 1;
                g->parent ( u ) = v;
            }
    }
};

template <typename Tv, typename Te> struct DfsPU { //DFS算法的顶点优先级更新器
    void operator() ( Graph<Tv, Te>* g, int v, int u ) {
        if ( g->status ( u ) == UNDISCOVERED )
            if ( g->priority ( u ) > g->priority ( v ) - 1 ) { //距起点越远优先级越高
                g->priority ( u ) = g->priority ( v ) - 1;
                g->parent ( u ) = v;
                return; //只更新一个邻接顶点，以便下一次优先沿它深入
            }
    }
};

#endif //UNTITLED1_GRAPHPU_H
