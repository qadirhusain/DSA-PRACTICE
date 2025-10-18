#include <bits/stdc++.h>
using namespace std;

void toposort(int node, unordered_map<int, bool> &visited, stack<int> &s, unordered_map<int, vector<int>> &adj)
{
    visited[node] = true;

    for (auto neighbor : adj[node])
    {
        if (!visited[neighbor])
        {
            toposort(neighbor, visited, s, adj);
        }
    }

    s.push(node);
}

vector<int> topoloicalSort(vector<vector<int>> &edges, int v, int e)
{
    unordered_map<int, vector<int>> adj;
    
    for (int i = 0; i < e; i++)
    {
        int u = edges[i][0];
        int v = edges[i][1];

        adj[u].push_back(v);
    }

    unordered_map<int, bool> visited;
    stack<int> s;
    for (int i = 0; i < v; i++)
    {
        if (!visited[i])
        {
            toposort(i, visited, s, adj);
        }
    }

    vector<int> ans;

    while (!s.empty())
    {
        ans.push_back(s.top());
        s.pop();
    }

    return ans;
}

int main()
{
    int n, e;
    cout << "Enter the number of nodes and edges: ";
    cin >> n >> e;

    vector<vector<int>> edges(e, vector<int>(2));
    cout << "Enter the edges (u, v):" << endl;
    for (int i = 0; i < e; i++)
    {
        cin >> edges[i][0] >> edges[i][1];
    }

    vector<int> result = topoloicalSort(edges, n, e);
    for (int i : result)
    {
        cout << i << " ";
    }
    cout << endl;

    return 0;
}