#ifndef LOGISTICSGRAPH_H
#define LOGISTICSGRAPH_H

#include <vector>
#include <string>
#include <iostream>
#include <climits>
#include <queue>

// --- GRAPH STRUCTURE FOR ROUTE OPTIMIZATION ---
class LogisticsGraph {
private:
    int num_vertices;
    // Adjacency Matrix representing distance/transport cost between locations
    std::vector<std::vector<int>> adjMatrix;
    std::vector<std::string> locationNames;

public:
    LogisticsGraph(int vertices) : num_vertices(vertices) {
        adjMatrix.resize(vertices, std::vector<int>(vertices, 0));
        locationNames.resize(vertices);
    }

    void setLocationName(int id, std::string name) {
        if (id >= 0 && id < num_vertices) locationNames[id] = name;
    }

    void addRoute(int src, int dest, int cost) {
        if (src >= 0 && src < num_vertices && dest >= 0 && dest < num_vertices) {
            adjMatrix[src][dest] = cost;
            adjMatrix[dest][src] = cost; // Undirected network graph
        }
    }

    // DIJKSTRA'S SHORTEST PATH ALGORITHM
    void findCheapestRoute(int src, int dest) {
        std::vector<int> dist(num_vertices, INT_MAX);
        std::vector<bool> visited(num_vertices, false);
        std::vector<int> parent(num_vertices, -1);

        dist[src] = 0;

        for (int count = 0; count < num_vertices - 1; count++) {
            int min = INT_MAX, min_index = -1;

            for (int v = 0; v < num_vertices; v++) {
                if (!visited[v] && dist[v] <= min) {
                    min = dist[v];
                    min_index = v;
                }
            }

            int u = min_index;
            if (u == -1) break;
            visited[u] = true;

            for (int v = 0; v < num_vertices; v++) {
                if (!visited[v] && adjMatrix[u][v] && dist[u] != INT_MAX 
                    && dist[u] + adjMatrix[u][v] < dist[v]) {
                    dist[v] = dist[u] + adjMatrix[u][v];
                    parent[v] = u;
                }
            }
        }

        // Print Optimized Path Route
        if (dist[dest] == INT_MAX) {
            std::cout << "\n[!] No active supply route found between locations." << std::endl;
            return;
        }

        std::cout << "\n[✔] Optimal Route Cost: " << dist[dest] << " units\n[✔] Path Tracked: ";
        printPath(parent, dest);
        std::cout << std::endl;
    }

    void printPath(const std::vector<int>& parent, int j) {
        if (parent[j] == -1) {
            std::cout << locationNames[j];
            return;
        }
        printPath(parent, parent[j]);
        std::cout << " -> " << locationNames[j];
    }
};

#endif