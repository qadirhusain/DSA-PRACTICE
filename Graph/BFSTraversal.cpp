#include <bits/stdc++.h>
using namespace std;

class Graph
{
public:
    void bfs(int src, vector<bool> &visited, vector<vector<int>> &adj)
    {
        queue<int> q;
        q.push(src);

        visited[src] = true;

        while (!q.empty())
        {
            int node = q.front();
            q.pop();
            cout << node << " ";

            for (int neighbor : adj[node])
            {
                if (!visited[neighbor])
                {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
    }

    void bfsDisconnected(vector<vector<int>> &adj, int vertices)
    {
        vector<bool> visited(vertices, false);

        for (int i = 0; i < vertices; i++)
        {
            if (!visited[i])
            {
                bfs(i, visited, adj);
            }
        }
    }
};

int main()
{

    Graph g;

    int vertices = 7; // Number of vertices
    vector<vector<int>> adj(vertices);

    // Add edges to the graph (undirected)
    adj[0].push_back(1);
    adj[1].push_back(0);

    adj[0].push_back(2);
    adj[2].push_back(0);

    adj[1].push_back(3);
    adj[3].push_back(1);

    adj[4].push_back(5);
    adj[5].push_back(4);

    adj[4].push_back(6);
    adj[6].push_back(4);

    cout << "BFS Traversal of the graph: ";
    g.bfsDisconnected(adj, vertices);

    return 0;
}