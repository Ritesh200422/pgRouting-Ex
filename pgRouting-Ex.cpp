#include <iostream>
#include <vector>
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/cycle_canceling.hpp>
#include <boost/graph/find_flow_cost.hpp>
#include <boost/graph/successive_shortest_path_nonnegative_weights.hpp>
#include <boost/graph/edmonds_karp_max_flow.hpp>

using namespace boost;

// Define the Graph structure
typedef adjacency_list_traits<vecS, vecS, directedS> Traits;
typedef adjacency_list<vecS, vecS, directedS,
    no_property,
    property<edge_capacity_t, double,
        property<edge_residual_capacity_t, double,
            property<edge_reverse_t, Traits::edge_descriptor,
                property<edge_weight_t, double>>>>> Graph;

int main() {
    Graph g;
    property_map<Graph, edge_capacity_t>::type capacity = get(edge_capacity, g);
    property_map<Graph, edge_residual_capacity_t>::type residual_capacity = get(edge_residual_capacity, g);
    property_map<Graph, edge_weight_t>::type weight = get(edge_weight, g);
    property_map<Graph, edge_reverse_t>::type rev = get(edge_reverse, g);

    auto add_network_edge = [&](int u, int v, double cap, double cost) {
        Traits::edge_descriptor e1, e2;
        e1 = add_edge(u, v, g).first;
        e2 = add_edge(v, u, g).first;
        capacity[e1] = cap;
        capacity[e2] = 0;
        weight[e1] = cost;
        weight[e2] = -cost;
        rev[e1] = e2;
        rev[e2] = e1;
    };

    // Representing your graph from the image (Node IDs shifted to 0-indexed)
    // Format: add_network_edge(source, target, capacity, cost)
    add_network_edge(0, 3, 5.0, 0.0);   // Top
    add_network_edge(3, 1, 2.0, 2.0);   // Curved
    add_network_edge(0, 2, 2.0, 4.0);   // Diagonal
    add_network_edge(3, 0, 1.0, -2.0);  // Reverse/Diagonal
    add_network_edge(2, 1, 2.0, -8.0);  // Bottom

    int s = 0, t = 1;

    // Step 1: Find initial Max Flow (Feasible Solution)
    edmonds_karp_max_flow(g, s, t);

    std::cout << "Initial Flow Cost: " << find_flow_cost(g) << std::endl;

    // Step 2: Cycle Canceling with Heuristic Optimization
    // BGL's cycle_canceling uses the negative cycle detection logic
    cycle_canceling(g);

    std::cout << "Optimized Minimum Flow Cost: " << find_flow_cost(g) << std::endl;

    // Output the optimized flow per edge
    graph_traits<Graph>::edge_iterator ei, ei_end;
    for (tie(ei, ei_end) = edges(g); ei != ei_end; ++ei) {
        if (capacity[*ei] > 0) { // Only show forward edges
            double flow = capacity[*ei] - residual_capacity[*ei];
            std::cout << "Edge " << source(*ei, g) << " -> " << target(*ei, g)
                      << " | Flow: " << flow << " | Cost: " << weight[*ei] << std::endl;
        }
    }

    return 0;
}
