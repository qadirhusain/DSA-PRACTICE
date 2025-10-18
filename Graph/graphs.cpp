#include <bits/stdc++.h>
#include <iostream>
using namespace std;

class Graph
{
public:
    unordered_map<int, vector<int>> adj;

    void addEdge(int u, int v, bool directed)
    {
        // Direction = 0 -> Undirected Graph
        // Direction = 1 -> Directed Graph

        adj[u].push_back(v);

        if (directed == 0)
        {
            adj[v].push_back(u);
        }
    }

    void printAdjacencyList()
    {
        for (auto i : adj)
        {
            cout << i.first << " -> ";
            for (auto j : i.second)
            {
                cout << j << ", ";
            }
            cout << endl;
        }
    }
};

int main()
{
    int n;
    cout << "Enter the number of node : " << endl;
    cin >> n;

    int m;
    cout << "Enter the number of edges : " << endl;
    cin >> m;

    Graph g;

    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;

        g.addEdge(u, v, 0);
    }

    g.printAdjacencyList();

    return 0;
}