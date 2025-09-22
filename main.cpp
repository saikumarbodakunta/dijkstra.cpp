#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <unordered_map>
#include <stack>

using namespace std;

// Dijkstra's algorithm to find shortest path
class Graph {
    unordered_map<string, vector<pair<string, int>>> adj; // adjacency list
public:
    void addEdge(const string& u, const string& v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w}); // undirected graph
    }

    void shortestPath(const string& start, const string& end) {
        unordered_map<string, int> dist;
        unordered_map<string, string> parent;
        for (auto& node : adj) {
            dist[node.first] = numeric_limits<int>::max();
        }

        dist[start] = 0;
        using P = pair<int, string>; // (distance, node)
        priority_queue<P, vector<P>, greater<P>> pq;
        pq.push({0, start});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u]) continue; // skip outdated distance

            for (auto& [v, w] : adj[u]) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[end] == numeric_limits<int>::max()) {
            cout << "No path exists between " << start << " and " << end << endl;
            return;
        }

        cout << "Shortest cost from " << start << " to " << end << " = " << dist[end] << endl;
        cout << "Path: ";

        // Reconstruct path
        stack<string> path;
        string curr = end;
        while (curr != start) {
            path.push(curr);
            curr = parent[curr];
        }
        path.push(start);

        while (!path.empty()) {
            cout << path.top();
            path.pop();
            if (!path.empty()) cout << " -> ";
        }
        cout << endl;
    }
};

int main() {
    Graph g;

    // Hardcoded graph example
    g.addEdge("A", "B", 4);
    g.addEdge("A", "C", 2);
    g.addEdge("B", "C", 1);
    g.addEdge("B", "D", 5);
    g.addEdge("C", "D", 8);
    g.addEdge("C", "E", 10);
    g.addEdge("D", "E", 2);
    g.addEdge("D", "Z", 6);
    g.addEdge("E", "Z", 3);

    // Auto-run from A to Z
    string start = "A";
    string end = "Z";

    cout << "Running Dijkstra's Algorithm from " << start << " to " << end << "...\n";
    g.shortestPath(start, end);

    return 0;
}
