#include <bits/stdc++.h>
using namespace std;

class Graph
{
public:
    vector<int> toplogicalSort(vector<vector<int>> &edges, int v, int e)
    {
        unordered_map<int, vector<int>> adj;

        for (int i = 0; i < e; i++)
        {
            int u = edges[i][0];
            int v = edges[i][1];

            adj[u].push_back(v);
        }

        // Find all inDegrees
        vector<int> inDegree(v);

        for (auto i : adj)
        {
            for (auto j : i.second)
            {
                inDegree[j]++;
            }
        }

        // Push all 0 indegrees in queue
        queue<int> q;
        for (int i = 0; i < v; i++)
        {
            if (inDegree[i] == 0)
            {
                q.push(i);
            }
        }

        // Do BFS
        vector<int> ans;
        while (!q.empty())
        {
            int front = q.front();
            q.pop();

            ans.push_back(front);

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

        if (ans.size() != v)
        {
            cout << "Cycle detected! Topological sort not possible." << endl;
            return {};
        }

        return ans;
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
    // 0 1
    // 0 2
    // 1 3
    // 2 4
    Graph g;
    vector<int> result = g.toplogicalSort(edges, n, e);
    for (int i : result)
    {
        cout << i << " ";
    }
    cout << endl;

    return 0;
}