#include <bits/stdc++.h>
using namespace std;

bool isCyclicDFS(int node, int parent, unordered_map<int, bool> &visited, unordered_map<int, vector<int>> &adj)
{
    visited[node] = true;

    for (auto neighbor : adj[node])
    {
        if (!visited[neighbor])
        {
            bool cycleDetected = isCyclicDFS(neighbor, node, visited, adj);
            if (cycleDetected)
            {
                return true;
            }
        }
        else if (neighbor != parent)
        {
            return true;
        }
    }
    return false;
}

class Graph
{
public:
    unordered_map<int, vector<int>> adj;
    string cycleDetection(vector<vector<int>> &edges, int n, int m)
    {
        // Creating adjacency list
        for (int i = 0; i < m; i++)
        {
            int u = edges[i][0];
            int v = edges[i][1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        // To handle Disconnected Components
        unordered_map<int, bool> visited;
        for (int i = 0; i < n; i++)
        {
            if (!visited[i])
            {
                bool ans = isCyclicDFS(i, -1, visited, adj);
                if (ans == 1)
                {
                    return "Yes";
                }
            }
        }
        return "No";
    }
};

int main()
{
    int n, m;
    cout << "Enter the number of nodes and edges: ";
    cin >> n >> m;

    vector<vector<int>> edges(m, vector<int>(2));
    cout << "Enter the edges (u, v):" << endl;
    for (int i = 0; i < m; i++)
    {
        cin >> edges[i][0] >> edges[i][1];
    }

    Graph g;
    string result = g.cycleDetection(edges, n, m);
    cout << "Cycle in graph? " << result << endl;

    return 0;
}