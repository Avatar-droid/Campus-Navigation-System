#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <limits>
#include <algorithm>

using namespace std;

// --- 1. Graph Structure Design ---

// Define a Node (Building/Location)
// Although we don't strictly use a 'Node' class, we use a map key (string)
// to represent the node name and an integer 'id' for the vector index.
typedef pair<int, int> Edge; // pair<weight, destination_node_id>

class CampusGraph {
private:
    // Stores the actual node names and maps them to an index (int)
    map<string, int> node_name_to_id; 
    vector<string> node_id_to_name;

    // Adjacency List: vector of vectors of Edges (weight, destination)
    // index i represents the source node with id 'i'.
    vector<vector<Edge>> adj;
    int num_nodes = 0;

public:
    // Helper function to add a location (node) to the graph
    void add_node(const string& name) {
        if (node_name_to_id.find(name) == node_name_to_id.end()) {
            node_name_to_id[name] = num_nodes;
            node_id_to_name.push_back(name);
            adj.resize(num_nodes + 1); // Expand the adjacency list
            num_nodes++;
        }
    }

    // Add an edge (path) with a weight (distance/time)
    // Assuming the graph is Undirected (paths can be traveled both ways) [cite: 19]
    void add_edge(const string& src_name, const string& dest_name, int weight) {
        // Ensure both nodes exist
        if (node_name_to_id.find(src_name) == node_name_to_id.end() ||
            node_name_to_id.find(dest_name) == node_name_to_id.end()) {
            cout << "Error: One or both nodes do not exist in the graph." << endl;
            return;
        }

        int u = node_name_to_id[src_name]; 
        int v = node_name_to_id[dest_name]; 

        // Add edge u -> v
        adj[u].push_back({weight, v});
        // Add edge v -> u (for an Undirected graph)
        adj[v].push_back({weight, u}); 
    }

    // --- 2. Dijkstra's Algorithm Implementation ---
    // Finds the shortest path from start_node_name to all others.
    void navi(const string& start_node_name, const string& end_node_name) {
        if (node_name_to_id.find(start_node_name) == node_name_to_id.end() ||
            node_name_to_id.find(end_node_name) == node_name_to_id.end()) {
            cout << "\nError: Start or end node not found in campus map." << endl;
            return;
        }

        int start_id = node_name_to_id[start_node_name];
        int end_id = node_name_to_id[end_node_name];
        
        // Use an integer that represents a very large distance (infinity)
        const int INF = numeric_limits<int>::max();
        vector<int> dist(num_nodes, INF);
        vector<int> prev(num_nodes, -1); // To reconstruct the path

        // Min-Heap Priority Queue: pair<distance, node_id>
        // We use greater<pair<int, int>> to make it a min-heap based on distance
        priority_queue<Edge, vector<Edge>, greater<Edge>> pq;

        dist[start_id] = 0;
        pq.push({0, start_id});

        while (!pq.empty()) {
            int d = pq.top().first; // current shortest distance
            int u = pq.top().second; // current node id
            pq.pop();

            // Optimization: If the distance in the PQ is already worse than 
            // the shortest known distance, skip it.
            if (d > dist[u]) continue;

            // If we found the destination, we can stop early
            if (u == end_id) break;

            // Iterate through all neighbors (v) of the current node (u)
            for (const auto& edge : adj[u]) {
                int weight = edge.first;
                int v = edge.second;

                // Relaxation Step: Check if a shorter path to v is found through u
                if (dist[u] != INF && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    prev[v] = u; // Record the predecessor for path reconstruction
                    pq.push({dist[v], v});
                }
            }
        }

        // --- 3. Print or Visualize Output --- 
        
        cout << "\nPath Calculation Results" << endl;
        if (dist[end_id] == INF) {
            cout << "No path found from " << start_node_name << " to " << end_node_name << "." << endl;
        } else {
            // Reconstruct the path using the 'prev' vector
            vector<string> path;
            int current = end_id;
            while (current != -1) {
                path.push_back(node_id_to_name[current]);
                current = prev[current];
            }
            reverse(path.begin(), path.end());

            cout << " Shortest path found:" << endl;
            cout << "   Start: " << start_node_name << endl;
            cout << "   End:   " << end_node_name << endl;
            cout << "   Total Distance (in meters): " << dist[end_id] << endl;
            cout << "   Path: ";
            for (size_t i = 0; i < path.size(); ++i) {
                cout << path[i] << (i == path.size() - 1 ? "" : " -> ");
            }
            cout << endl;
        }
    }
};



