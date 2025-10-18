#include <bits/stdc++.h>
using namespace std;

void dfs(int node, int parent, int &timer, vector<int> &discovery, vector<int> &low, vector<vector<int>> &result, unordered_map<int, vector<int>> &adj, unordered_map<int, bool> &visited)
{
    visited[node] = true;
    discovery[node] = low[node] = timer++;

    for (auto neighbor : adj[node])
    {
        if (neighbor == parent)
        {
            continue;
        }
        if (!visited[neighbor])
        {
            dfs(neighbor, node, timer, discovery, low, result, adj, visited);
            low[node] = min(low[node], low[neighbor]);

            // Bridge is present
            if (low[neighbor] > discovery[node])
            {
                vector<int> ans;
                ans.push_back(node);
                ans.push_back(neighbor);
                result.push_back(ans);
            }
        }
        else
        {
            // Back Edge
            // Node already visited and also not a parent
            low[node] = min(low[node], discovery[neighbor]);
        }
    }
}

vector<vector<int>> findBridges(vector<vector<int>> &edges, int v, int e)
{
    unordered_map<int, vector<int>> adj;
    for (int i = 0; i < edges.size(); i++)
    {
        int u = edges[i][0];
        int v = edges[i][1];

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> discovery(v);
    unordered_map<int, bool> visited;
    vector<int> low(v);
    int parent = -1;
    int timer = 0;
    vector<vector<int>> result;

    for (int i = 0; i < v; i++)
    {
        discovery[i] = -1;
        low[i] = -1;
    }

    // DFS
    for (int i = 0; i < v; i++)
    {
        if (!visited[i])
        {
            dfs(i, parent, timer, discovery, low, result, adj, visited);
        }
    }
    return result;
}

int main()
{
    // Enter the number of nodes and edges: 5 5
    // Enter the edges (u v):
    // 0 1
    // 0 2
    // 1 3
    // 2 3
    // 3 4
    // Bridges in the graph are:
    // 3 - 4

    int nodes, edges;
    cout << "Enter the number of nodes and edges: ";
    cin >> nodes >> edges;

    vector<vector<int>> edgesList;

    cout << "Enter the edges (u v):" << endl;
    for (int i = 0; i < edges; i++)
    {
        int u, v;
        cin >> u >> v;
        edgesList.push_back({u, v});
    }

    vector<vector<int>> bridges = findBridges(edgesList, nodes, edges);

    cout << "Bridges in the graph are: " << endl;
    for (auto bridge : bridges)
    {
        cout << bridge[0] << " - " << bridge[1] << endl;
    }

    return 0;
}