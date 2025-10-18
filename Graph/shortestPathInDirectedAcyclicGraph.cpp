#include <bits/stdc++.h>
using namespace std;

// 1. Topological sort

class Graph
{
public:
    // Creating adjacency list
    unordered_map<int, vector<pair<int, int>>> adj;

    void addEdge(int u, int v, int weight)
    {
        pair<int, int> p = make_pair(v, weight);
        adj[u].push_back(p);
    }

    void printAdj()
    {
        for (auto neighbor : adj)
        {
            cout << neighbor.first << " -> ";
            for (auto j : neighbor.second)
            {
                cout << "(" << j.first << " , " << j.second << "), ";
            }
            cout << endl;
        }
    }

    void dfs(int node, unordered_map<int, bool> &visited, stack<int> &topologicalSort)
    {
        visited[node] = true;

        for (auto neighbor : adj[node])
        {
            if (!visited[neighbor.first])
            {
                dfs(neighbor.first, visited, topologicalSort);
            }
        }
        topologicalSort.push(node);
    }

    void getShortestPath(int source, vector<int> &distance, stack<int> &topologicalSort)
    {
        distance[source] = 0;   

        while (!topologicalSort.empty())
        {
            int top = topologicalSort.top();
            topologicalSort.pop();

            if (distance[top] != INT_MAX)
            {
                for (auto neighbor : adj[top])
                {
                    if (distance[top] + neighbor.second < distance[neighbor.first])
                    {
                        distance[neighbor.first] = distance[top] + neighbor.second;
                    }
                }
            }
        }
    }
};

int main()
{
    Graph g;
    g.addEdge(0, 1, 5);
    g.addEdge(0, 2, 3);
    g.addEdge(1, 2, 2);
    g.addEdge(1, 3, 6);
    g.addEdge(2, 3, 7);
    g.addEdge(2, 4, 4);
    g.addEdge(2, 5, 2);
    g.addEdge(3, 4, -1);
    g.addEdge(4, 5, -2);

    g.printAdj();

    int n = 6;
    unordered_map<int, bool> visited;
    stack<int> s;
    // topological sort
    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            g.dfs(i, visited, s);
        }
    }

    int source = 1;
    vector<int> distance(n, INT_MAX);

    for (int i = 0; i < n; i++)
    {
        distance[i] = INT_MAX;
    }

    g.getShortestPath(source, distance, s);

    cout << "Answer is : " << endl;

    for (int i = 0; i < distance.size(); i++)
    {
        cout << distance[i] << " ";
    }
    cout << endl;

    return 0;
}