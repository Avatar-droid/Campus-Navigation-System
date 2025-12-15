#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <limits>
#include <algorithm>
#include <sstream> // Needed for splitting input if we wanted multiple words, but simple strings will suffice

using namespace std;

// --- Graph Class and Dijkstra's Algorithm (Unchanged, for brevity) ---
// (Assume the CampusGraph class and all its methods are defined here, 
// including the fix for the typo you pointed out!)

typedef pair<int, int> Edge; 

class CampusGraph {
private:
    map<string, int> node_name_to_id; 
    vector<string> node_id_to_name;
    vector<vector<Edge>> adj;
    int num_nodes = 0;

public:
    void add_node(const string& name) {
        if (node_name_to_id.find(name) == node_name_to_id.end()) {
            node_name_to_id[name] = num_nodes;
            node_id_to_name.push_back(name);
            adj.resize(num_nodes + 1);
            num_nodes++;
        }
    }

    void add_edge(const string& src_name, const string& dest_name, int weight) {
        if (node_name_to_id.find(src_name) == node_name_to_id.end() ||
            node_name_to_id.find(dest_name) == node_name_to_id.end()) {
            cout << "Error: One or both nodes do not exist in the graph." << endl;
            return;
        }

        int u = node_name_to_id[src_name];
        int v = node_name_to_id[dest_name]; // CORRECTED LINE: Used single assignment

        adj[u].push_back({weight, v});
        adj[v].push_back({weight, u}); 
    }

    // Method to display all available nodes to the user
    void list_nodes() const {
        cout << "\n--- Available Campus Locations ---" << endl;
        for (const string& name : node_id_to_name) {
            cout << "* " << name << endl;
        }
        cout << "----------------------------------" << endl;
    }

    // Dijkstra's Algorithm implementation (as before)
    void navi(const string& start_node_name, const string& end_node_name) {
        if (node_name_to_id.find(start_node_name) == node_name_to_id.end() ||
            node_name_to_id.find(end_node_name) == node_name_to_id.end()) {
            cout << "\nError: Start or end node not found in campus map. Check the spelling." << endl;
            return;
        }

        int start_id = node_name_to_id[start_node_name];
        int end_id = node_name_to_id[end_node_name];
        
        const int INF = numeric_limits<int>::max();
        vector<int> dist(num_nodes, INF);
        vector<int> prev(num_nodes, -1);

        // Min-Heap Priority Queue: pair<distance, node_id>
        priority_queue<Edge, vector<Edge>, greater<Edge>> pq;

        dist[start_id] = 0;
        pq.push({0, start_id});

        while (!pq.empty()) {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d > dist[u]) continue;
            if (u == end_id) break;

            for (const auto& edge : adj[u]) {
                int weight = edge.first;
                int v = edge.second;

                if (dist[u] != INF && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    prev[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        // --- Output ---
        cout << "\nPath Calculation Results" << endl;
        if (dist[end_id] == INF) {
            cout << "No path found from " << start_node_name << " to " << end_node_name << "." << endl;
        } else {
            // Reconstruct the path
            vector<string> path;
            int current = end_id;
            while (current != -1) {
                path.push_back(node_id_to_name[current]);
                current = prev[current];
            }
            reverse(path.begin(), path.end());

            cout << "Shortest path found:" << endl;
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

// --- Main Program with User Input ---
int main() {
    CampusGraph campus;

    // 1. Construct the Graph (Define Nodes and Edges)
    campus.add_node("Main Entrance");
    campus.add_node("Library");
    campus.add_node("Cafeteria");
    campus.add_node("Science Block");
    campus.add_node("Parking Lot");
    campus.add_node("Basketball Court");
    
    // Add edges with weight (distance in meters)
    campus.add_edge("Main Entrance", "Library", 400);
    campus.add_edge("Main Entrance", "Parking Lot", 10);
    campus.add_edge("Library", "Cafeteria", 50);
    campus.add_edge("Library", "Science Block", 100);
    campus.add_edge("Cafeteria", "Science Block", 70);
    campus.add_edge("Cafeteria", "Basketball Court", 30);
    campus.add_edge("Parking Lot", "Basketball Court", 250);
    
    // 2. User Input Section
    string start_node;
    string end_node;

    cout << "===========================================" << endl;
    cout << "   Campus Navigation Demo: Path Finder     " << endl;
    cout << "===========================================" << endl;

    // List nodes to help the user know the valid names
    campus.list_nodes();

    // Get the starting point from the user
    cout << "\nEnter your starting location: ";
    // Use getline to capture names with spaces (e.g., "Parking Lot A")
    getline(cin, start_node); 

    // Get the destination point from the user
    cout << "Enter your destination: ";
    getline(cin, end_node); 

    // 3. Run Algorithm (Dijkstra)
    campus.navi(start_node, end_node);

    return 0;
}