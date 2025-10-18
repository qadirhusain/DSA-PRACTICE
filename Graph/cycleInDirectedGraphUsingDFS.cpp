#include <bits/stdc++.h>
using namespace std;

bool checkCycleDFS(int node, unordered_map<int, bool> &visited, unordered_map<int, bool> &DFSVisited, unordered_map<int, vector<int>> &adj)
{
    visited[node] = true;
    DFSVisited[node] = true;

    for (auto neighbor : adj[node])
    {
        if (!visited[neighbor])
        {
            bool cycleDetected = checkCycleDFS(neighbor, visited, DFSVisited, adj);
            if (cycleDetected)
            {
                return true;
            }
        }
        else if (DFSVisited[neighbor])
        {
            return true;
        }
    }

    DFSVisited[node] = false;
    return false;
}

class Graph
{
public:
    unordered_map<int, vector<int>> adj;
    bool cycleIndirectedGraph(int n, vector<vector<int>> &edges)
    {
        // Creating adjacency list
        for (int i = 0; i < edges.size(); i++)
        {
            int u = edges[i][0];
            int v = edges[i][1];

            adj[u].push_back(v);
        }

        // To handle Disconnected Components
        unordered_map<int, bool> visited;
        unordered_map<int, bool> DFSVisited;
        for (int i = 1; i <= n; i++)
        {
            if (!visited[i])
            {
                bool cycleFound = checkCycleDFS(i, visited, DFSVisited, adj);
                if (cycleFound == true)
                {
                    return true;
                }
            }
        }
        return false;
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
    bool result = g.cycleIndirectedGraph(n, edges);
    if (result)
    {
        cout << "Cycle in graph? " << result << endl;
    }
    else
    {
        cout << "Cycle in graph? " << result << endl;
    }

    return 0;
}