#include <bits/stdc++.h>
using namespace std;

bool isCyclicBFS(int src, unordered_map<int, bool> &visited, unordered_map<int, vector<int>> &adj)
{
    unordered_map<int, int> parent;

    parent[src] = -1;
    visited[src] = 1;
    queue<int> q;
    q.push(src);

    while (!q.empty())
    {
        int front = q.front();
        q.pop();
        for (auto neighbor : adj[front])
        {
            if (visited[neighbor] == true && neighbor != parent[front]])
            {
                return true;
            }
            else if (!visited[neighbor])
            {
                q.push(neighbor);
                visited[neighbor] = 1;
                parent[neighbor] = front;
            }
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
                bool ans = isCyclicBFS(i, visited, adj);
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