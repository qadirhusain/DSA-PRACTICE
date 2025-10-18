#include <bits/stdc++.h>
using namespace std;

class Graph
{
public:
    vector<pair<pair<int, int>, int>> CalculatePrimsMST(int n, int m, vector<pair<pair<int, int>, int>> &g)
    {
        unordered_map<int, vector<pair<int, int>>> adj;
        for (int i = 0; i < g.size(); i++)
        {
            int u = g[i].first.first;
            int v = g[i].first.second;
            int w = g[i].second;

            adj[u].push_back(make_pair(v, w));
            adj[v].push_back(make_pair(u, w));
        }

        vector<int> key(n + 1);
        vector<bool> mst(n + 1);
        vector<int> parent(n + 1);

        for (int i = 0; i <= n; i++)
        {
            key[i] = INT_MAX;
            mst[i] = false;
            parent[i] = -1;
        }

        // let's start the algo
        key[1] = 0;
        parent[1] = -1;

        for (int i = 1; i < n; i++)
        {
            int mini = INT_MAX;
            int u;

            // find the min node
            for (int v = 1; v <= n; v++)
            {
                if (mst[v] == false && key[v] < mini)
                {
                    u = v;
                    mini = key[v];
                }
            }

            // mark min node as true
            mst[u] = true;

            // check it's asjacent nodes
            for (auto it : adj[u])
            {
                int v = it.first;
                int w = it.second;
                if (mst[v] == false && w < key[v])
                {
                    parent[v] = u;
                    key[v] = w;
                }
            }
        }

        vector<pair<pair<int, int>, int>> result;
        for (int i = 2; i <= n; i++)
        {
            result.push_back({{parent[i], i}, key[i]});
        }
        return result;
    }
};

int main()
{
    // Smaple INput
    // 5 8
    // 1 2 12
    // 1 4 16
    // 2 3 13
    // 2 4 18
    // 2 5 15
    // 3 5 17
    // 4 5 19
    // 5 1 18

    int nodes, edges;
    cout << "Enter the number of nodes and edges : " << endl;
    cin >> nodes >> edges;

    vector<pair<pair<int, int>, int>> graph;

    cout << "Enter the value of u, v, and w (u -> v with weight w): " << endl;
    for (int i = 0; i < edges; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        graph.push_back({{u, v}, w});
    }

    Graph g;
    vector<pair<pair<int, int>, int>> mst = g.CalculatePrimsMST(nodes, edges, graph);

    cout << "The Minimum Spanning Tree is:" << endl;
    for (auto edge : mst)
    {
        cout << edge.first.first << " - " << edge.first.second << " : " << edge.second << endl;
    }
    
    return 0;
}