#include <bits/stdc++.h>
using namespace std;

class Graph
{

public:
    unordered_map<int, vector<int>> adjList;

    void addEdge(int u, int v, bool directed)
    {
        adjList[u].push_back(v);

        if (!directed)
        {
            adjList[v].push_back(u);
        }
    }

    void DFSHelper(int node, unordered_map<int, bool> &visited)
    {
        cout << node << " ";
        visited[node] = true;

        for (int neighbor : adjList[node])
        {
            if (!visited[neighbor])
            {
                DFSHelper(neighbor, visited);
            }
        }
    }

    void DFSDisconnected(int n)
    {
        unordered_map<int, bool> visited; // Keeps track of visited nodes

        cout << "DFS Traversal of the graph: ";
        for (int i = 0; i < n; i++)
        {
            if (!visited[i]) // Start a new DFS for unvisited nodes
            {
                DFSHelper(i, visited);
            }
        }
        cout << endl;
    }
};

int main()
{
    Graph g;

    int n, m;
    cout << "Enter the number of nodes: ";
    cin >> n;

    cout << "Enter the number of edges: ";
    cin >> m;

    cout << "Enter the edges (u v):" << endl;
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        g.addEdge(u, v, false); // Change `false` to `true` for directed graphs
    }

    g.DFSDisconnected(n);

    return 0;
}   