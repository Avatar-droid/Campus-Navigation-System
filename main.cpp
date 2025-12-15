#include <iostream>
#include "Compass Navigation.hpp"

using namespace std;

int main() {
    CampusGraph campus;

    campus.add_node("Main Entrance"); 
    campus.add_node("Library");       
    campus.add_node("Cafeteria");     
    campus.add_node("Science Block"); 
    campus.add_node("Parking Lot A"); 
    campus.add_node("Football Field");
    
   
    campus.add_edge("Main Entrance", "Library", 200);
    campus.add_edge("Main Entrance", "Parking Lot A", 150);
    campus.add_edge("Library", "Cafeteria", 100);
    campus.add_edge("Library", "Science Block", 350);
    campus.add_edge("Cafeteria", "Science Block", 50);
    campus.add_edge("Cafeteria", "Football Field", 400);
    campus.add_edge("Parking Lot A", "Football Field", 250);

    string start_node = "Main Entrance";
    string end_node = "Football Field";

    cout << "Campus Navigation Demo - Shortest Path Finder" << endl;
    cout << "Finding the shortest path from: " << start_node << endl;
    cout << "To: " << end_node << endl;

    campus.navi(start_node, end_node);

    return 0;
}