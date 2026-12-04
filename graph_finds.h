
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

private:
    vector<vector<vector<int>>> paths;

    bool findPathRec(int current, int to,
                     vector<bool>& visited,
                     vector<int>& path);
};

template<typename N, typename E>
bool graph_finds<N,E>::findPathRec(int current, int to,
                                   vector<bool>& visited,
                                   vector<int>& path)
{
    visited[current] = true;
    path.push_back(current);

    if (current == to)
        return true;

    for (auto& e : this->nodes[current].edges)
    {
        if (!visited[e.to])
        {
            if (findPathRec(e.to, to, visited, path))
                return true;
        }
    }

    path.pop_back();
    return false;
}

template<typename N, typename E>
vector<int> graph_finds<N,E>::findPath(int from, int to)
{
    this->validateVertex(from);
    this->validateVertex(to);

    vector<int> path;
    vector<bool> visited(this->numVertices, false);

    findPathRec(from, to, visited, path);

    return path;
}

template<typename N, typename E>
void graph_finds<N,E>::precalcAllPaths()
{
    int n = this->numVertices;

    paths.assign(n, vector<vector<int>>(n));

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            paths[i][j] = findPath(i, j);
        }
    }
}

template<typename N, typename E>
vector<int> graph_finds<N,E>::findPathFromPreCalc(int from, int to)
{
    vector<int> path;

    path = paths[from][to];

    return path;
}
