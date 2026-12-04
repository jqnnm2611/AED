#pragma once

#include "graph.h"

template<typename N, typename E>
class graph_finds : public Graph<N,E>
{
public:
    graph_finds(bool dir = false) : Graph<N,E>(dir) {}

    vector<int> findPath(int from, int to);
    void        precalcAllPaths();
    vector<int> findPathFromPreCalc(int from, int to);
};

template<typename N, typename E>
vector<int> graph_finds<N,E>::findPath(int from, int to)
{
    this->validateVertex(from);  this->validateVertex(to);
    vector<int> path;

    /* algorithm to find a path between 'from' and 'to', traversing the graph */

    return path;
}

template<typename N, typename E>
void graph_finds<N,E>::precalcAllPaths()
{
    /* algorithm to compute paths between all pairs of nodes and store them in a precomputed structure */
}

template<typename N, typename E>
vector<int> graph_finds<N,E>::findPathFromPreCalc(int from, int to)
{
    vector<int> path;

    /* retrieves the precomputed path between 'from' and 'to' in O(1), assumes precalcAllPaths() was called first */

    return path;
}
