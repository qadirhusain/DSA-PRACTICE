#include <bits/stdc++.h>
using namespace std;

class Graph
{
public:
    int bellmanFord(int n, int m, int source, int destination, vector<vector<int>> &edges)
    {
        // Initialize distances to all vertices as infinite
        vector<int> dist(n + 1, INT_MAX);
        dist[source] = 0;

        // Relax all edges (n-1) times
        for (int i = 1; i <= n - 1; i++) // Only (n-1) iterations
        {
            for (int j = 0; j < m; j++)
            {
                int u = edges[j][0];
                int v = edges[j][1];
                int w = edges[j][2];

                // Relax the edge if the current distance to u is not infinite and can be minimized
                if (dist[u] != INT_MAX && (dist[u] + w < dist[v]))
                {
                    dist[v] = dist[u] + w;
                }
            }
        }

        // Use flag variable to check for negative weight cycles
        bool flag = false;

        for (int j = 0; j < m; j++)
        {
            int u = edges[j][0];
            int v = edges[j][1];
            int w = edges[j][2];

            // If further relaxation is possible, it means a negative cycle exists
            if (dist[u] != INT_MAX && (dist[u] + w < dist[v]))
            {
                flag = true;
            }
        }

        // If a negative weight cycle is detected, return -1
        if (flag)
        {
            return -1;
        }

        // If the destination is still unreachable (distance is INT_MAX), return -1 (EXCEPTIONAL CASE)
        if (dist[destination] == INT_MAX)
        {
            return -1;
        }

        // Return the shortest distance to the destination
        return dist[destination];
    }
};

int main()
{

    // Enter the number of vertices and edges: 3 3
    // Enter the edges (u v w) where u and v are vertices and w is the weight:
    // 1 2 2
    // 2 3 -1
    // 1 3 2
    // Enter the source vertex: 1
    // Enter the destination vertex: 3

    // Input the number of vertices and edges
    int vertices, edges;
    cout << "Enter the number of vertices and edges: ";
    cin >> vertices >> edges;

    // Input the edges (u, v, w) where u and v are vertices and w is the weight
    vector<vector<int>> vec(edges, vector<int>(3));
    cout << "Enter the edges (u v w) where u and v are vertices and w is the weight:\n";
    for (int i = 0; i < edges; i++)
    {
        cin >> vec[i][0] >> vec[i][1] >> vec[i][2];
    }

    // Input the source and destination vertices
    int source, destination;
    cout << "Enter the source vertex: ";
    cin >> source;
    cout << "Enter the destination vertex: ";
    cin >> destination;

    // Create a graph object and call the Bellman-Ford algorithm
    Graph g;
    int shortestDistance = g.bellmanFord(vertices, edges, source, destination, vec);

    // Output the shortest distance or an appropriate message if no path exists
    if (shortestDistance == -1)
    {
        cout << "Negative weight cycle detected or no path exists!" << endl;
    }
    else
    {
        cout << "Shortest distance from vertex " << source << " to vertex " << destination << " is: " << shortestDistance << endl;
    }

    return 0;
}