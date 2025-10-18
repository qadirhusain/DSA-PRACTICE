#include <iostream>
#include <vector>
using namespace std;

class Graph
{
private:
    int n; // Number of nodes
    vector<vector<int>> adjMatrix; // Adjacency matrix

public:
    // Constructor to initialize the adjacency matrix
    Graph(int nodes)
    {
        n = nodes;
        adjMatrix.resize(n, vector<int>(n, 0)); // Initialize n x n matrix with 0
    }

    // Function to add an edge
    void addEdge(int u, int v, bool directed)
    {
        adjMatrix[u][v] = 1; // Mark edge u -> v

        if (!directed)
        {
            adjMatrix[v][u] = 1; // Mark edge v -> u for undirected graph
        }
    }

    // Function to print the adjacency matrix
    void printAdjacencyMatrix()
    {
        cout << "Adjacency Matrix:" << endl;    
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                cout << adjMatrix[i][j] << " ";
            }
            cout << endl;
        }
    }
};

int main()
{
    int n, m;
    cout << "Enter the number of nodes: ";
    cin >> n;

    cout << "Enter the number of edges: ";
    cin >> m;

    Graph g(n);

    cout << "Enter the edges (u v):" << endl;
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        g.addEdge(u, v, false); // Change `false` to `true` for directed graphs
    }

    g.printAdjacencyMatrix();

    return 0;
}
