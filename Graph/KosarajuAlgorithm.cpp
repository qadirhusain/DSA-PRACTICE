#include <bits/stdc++.h>
using namespace std;

void dfs(int node, unordered_map<int, bool> &visited, stack<int> &topo, unordered_map<int, vector<int>> &adj)
{
    visited[node] = true;

    for (auto neighbor : adj[node])
    {
        if (!visited[neighbor])
        {
            dfs(neighbor, visited, topo, adj);
        }
    }

    topo.push(node);
}

void revDFS(int node, unordered_map<int, bool> &visited, unordered_map<int, vector<int>> &adj)
{
    visited[node] = true;

    for (auto neighbor : adj[node])
    {
        if (!visited[neighbor])
        {
            revDFS(neighbor, visited, adj);
        }
    }
}

int stronglyConnectedComponents(int vertices, vector<vector<int>> &edges)
{

    // Steps for  stronglyConnectedComponents
    // 1. Topological sort
    // 2. Transpose thhe Graph
    // 3. DFS
    unordered_map<int, vector<int>> adj;
    for (int i = 0; i < edges.size(); i++)
    {
        int u = edges[i][0];
        int v = edges[i][1];

        adj[u].push_back(v);
    }

    // topo sort
    unordered_map<int, bool> visited;
    stack<int> topo;

    for (int i = 0; i < vertices; i++)
    {
        if (!visited[i])
        {
            dfs(i, visited, topo, adj);
        }
    }

    // Transpose the graph

    unordered_map<int, vector<int>> transpose;
    for (int i = 0; i < vertices; i++)
    {
        visited[i] = false;
        for (auto neighbor : adj[i])
        {
            transpose[neighbor].push_back(i);
        }
    }

    // DFS call using above ordering
    int count = 0;
    while (!topo.empty())
    {
        int top = topo.top();
        topo.pop();
        if (!visited[top])
        {
            count++;
            revDFS(top, visited, transpose);
        }
    }
    return count;
}

int main()
{
    int n = 5;
    int e = 5;

    vector<vector<int>> edges = {
        {1, 0},
        {0, 2},
        {2, 1},
        {3, 3},
        {3, 4}};

    cout << "No of strongly connected components in the graph are : " << stronglyConnectedComponents(n, edges);

    return 0;
}
