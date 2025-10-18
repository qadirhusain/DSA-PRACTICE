#include <bits/stdc++.h>
using namespace std;

class Graph
{
public:
    vector<int> dijkstra(vector<vector<int>> &vec, int vertices, int edges, int source)
    {
        unordered_map<int, vector<pair<int, int>>> adj;
        for (int i = 0; i < edges; i++)
        {
            int u = vec[i][0];
            int v = vec[i][1];
            int w = vec[i][2];

            adj[u].push_back(make_pair(v, w));
            adj[v].push_back(make_pair(u, w));
        }

        vector<int> dist(vertices);
        for (int i = 0; i < vertices; i++)
        {
            dist[i] = INT_MAX;
        }

        set<pair<int, int>> st;

        dist[source] = 0;
        st.insert(make_pair(0, source));

        while (!st.empty())
        {
            // fetch top record
            auto top = *(st.begin());

            int nodeDistance = top.first;
            int topNode = top.second;

            // remove top record now
            st.erase(st.begin());

            for (auto neighbor : adj[topNode])
            {
                if (nodeDistance + neighbor.second < dist[neighbor.first])
                {
                    auto record = st.find(make_pair(dist[neighbor.first], neighbor.first));
                    // if record found then erase it
                    if (record != st.end())
                    {
                        st.erase(record);
                    }

                    // update distance
                    dist[neighbor.first] = nodeDistance + neighbor.second;
                    // push record in set
                    st.insert(make_pair(dist[neighbor.first], neighbor.first));
                }
            }
        }
        return dist;
    }
};

int main()
{
    // Enter the number of vertices and edges: 5 7
    // Enter the edges (u v w) where u and v are vertices and w is the weight:
    // 0 1 7
    // 0 2 1
    // 0 3 2
    // 1 2 3
    // 1 3 5
    // 1 4 1
    // 3 4 7
    // Enter the source vertex: 0
    // Shortest distances from source 0:
    // 0 4 1 2 5

    int vertices, edges;
    cout << "Enter the number of vertices and edges: ";
    cin >> vertices >> edges;

    vector<vector<int>> vec(edges, vector<int>(3));
    cout << "Enter the edges (u v w) where u and v are vertices and w is the weight:\n";
    for (int i = 0; i < edges; i++)
    {
        cin >> vec[i][0] >> vec[i][1] >> vec[i][2];
    }

    int source;
    cout << "Enter the source vertex: ";
    cin >> source;

    Graph g;
    vector<int> shortestDistances = g.dijkstra(vec, vertices, edges, source);

    cout << "Shortest distances from source " << source << ":\n";
    for (int i = 0; i < vertices; i++)
    {
        if (shortestDistances[i] == INT_MAX)
            cout << "INF "; // If a vertex is unreachable, print "INF"
        else
            cout << shortestDistances[i] << " ";
    }
    cout << endl; // Ensure output stream is flushed

    return 0;
}