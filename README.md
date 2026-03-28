This is the application of cycleCancling algoritm for the simple example nodes i.e
add_network_edge(0, 3, 5.0, 0.0);  
add_network_edge(3, 1, 2.0, 2.0);   
add_network_edge(0, 2, 2.0, 4.0);   
add_network_edge(3, 0, 1.0, -2.0);  
add_network_edge(2, 1, 2.0, -8.0);  
$ g++ -O3 pgRouting-Ex.cpp -o pgRouting-Ex -I /usr/include
$ ./pgRouting-Ex

// Program Output
Initial Flow Cost: -4
Optimized Minimum Flow Cost: -6

Edge 0 -> 3 | Flow: 3 | Cost: 0
Edge 0 -> 2 | Flow: 2 | Cost: 4
Edge 2 -> 1 | Flow: 2 | Cost: -8
Edge 3 -> 1 | Flow: 2 | Cost: 2
Edge 3 -> 0 | Flow: 1 | Cost: -2
