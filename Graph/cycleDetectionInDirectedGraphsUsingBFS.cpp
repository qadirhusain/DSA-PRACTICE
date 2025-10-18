#include <bits/stdc++.h>
using namespace std;

class Graph
{
public:
    bool detectCycleInDirectedGraph(int n, vector<vector<int>> &edges)
    {
        unordered_map<int, vector<int>> adj;

        for (int i = 1; i <= edges.size(); i++)
        {
            int u = edges[i][0];
            int v = edges[i][1];

            adj[u].push_back(v);
        }

        // Find all inDegrees
        vector<int> inDegree(n + 1, 0);

        for (auto i : adj)
        {
            for (auto j : i.second)
            {
                inDegree[j]++;
            }
        }

        // Push all 0 indegrees in queue
        queue<int> q;
        for (int i = 1; i <= n; i++)
        {
            if (inDegree[i] == 0)
            {
                q.push(i);
            }
        }

        // Do BFS
        int count = 0;
        while (!q.empty())
        {
            int front = q.front();
            q.pop();

            count++;

            // neighbor indegree update
            for (auto neighbor : adj[front])
            {
                inDegree[neighbor]--;
                if (inDegree[neighbor] == 0)
                {
                    q.push(neighbor);
                }
            }
        }

        if (count == n)
        {
            return false;
        }
        else
        {
            return true;
        }
    }
};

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

    // Input given
    // 1 2
    // 1 3
    // 2 4
    // 3 5
    Graph g;
    bool result = g.detectCycleInDirectedGraph(n, edges);
    if (result == false)
    {
        cout << "No Cycle present in the graph." << endl;
    }
    else
    {
        cout << "Cycle present in the graph." << endl;
    }

    return 0;
}