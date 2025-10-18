#include <bits/stdc++.h>
using namespace std;

vector<int> shortestPath(vector<vector<int>> &edges, int n, int m, int s, int t)
{
    // Creating adjacency list
    unordered_map<int, vector<int>> adj;
    for (int i = 0; i < edges.size(); i++)
    {
        int u = edges[i][0];
        int v = edges[i][1];

        adj[u].push_back(v);
    }

    // Do BFS
    unordered_map<int, bool> visited;
    unordered_map<int, int> parent;
    queue<int> q;
    q.push(s);
    parent[s] = -1;
    visited[s] = true;

    while (!q.empty())
    {
        int front = q.front();
        q.pop();

        for (auto neighbor : adj[front])
        {
            if (!visited[neighbor])
            {
                visited[neighbor] = true;
                parent[neighbor] = front;
                q.push(neighbor);
            }
        }
    }

    // Prepare Shortest Path
    vector<int> ans;
    int currentNode = t;
    ans.push_back(t);

    while (currentNode != s)
    {
        currentNode = parent[currentNode];
        ans.push_back(currentNode);
    }

    reverse(ans.begin(), ans.end());
    return ans;
}

int main()
{
    int nodes, e;
    cout << "Enter the number of nodes and edges : " << endl;
    cin >> nodes >> e;

    vector<vector<int>> edges(e, vector<int>(2));
    cout << "Enter the edges (u, v):" << endl;
    for (int i = 0; i < e; i++)
    {
        cin >> edges[i][0] >> edges[i][1];
    }

    int source, target;
    cout << "Enter the source node and the target node : " << endl;
    cin >> source >> target;

    vector<int> result = shortestPath(edges, nodes, e, source, target);
    for (int i : result)
    {
        cout << i << " ";
    }
    cout << endl;

    return 0;
}