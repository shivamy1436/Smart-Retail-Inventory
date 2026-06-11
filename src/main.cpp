#include <iostream>
#include <unordered_map>
#include <vector>
#include "CoreData.h"
#include "InventoryTree.h"
#include "LogisticsGraph.h"

// --- MANUAL SORTING FOR HIGH REPLENISHMENT URGENCY ---
void bubbleSortUrgent(std::vector<Product>& items) {
    int n = items.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (items[j].getUrgencyScore() < items[j + 1].getUrgencyScore()) {
                std::swap(items[j], items[j + 1]);
            }
        }
    }
}

int main() {
    // --- SAMPLE SEED DATA ---
    std::unordered_map<std::string, Product> fastIdentificationMap;
    InventoryAVL balancedDatabase;
    RequestQueue pipeline;
    RollbackStack operationalHistory;

    // Seeding items
    Product p1 = {"SKU102", "Apparel - Denim Jeans", 12, 15, 45.0, 5.2}; // Low Stock
    Product p2 = {"SKU889", "Electronics - Wireless Mouse", 40, 10, 25.0, 2.1}; 
    Product p3 = {"SKU401", "Home - Smart LED Bulb", 2, 20, 15.0, 8.5}; // Critically Low

    fastIdentificationMap[p1.sku] = p1;
    fastIdentificationMap[p2.sku] = p2;
    fastIdentificationMap[p3.sku] = p3;

    balancedDatabase.insertProduct(p1);
    balancedDatabase.insertProduct(p2);
    balancedDatabase.insertProduct(p3);

    // Network setup
    LogisticsGraph network(4);
    network.setLocationName(0, "Central Hub Warehouse");
    network.setLocationName(1, "Downtown Store A");
    network.setLocationName(2, "Suburban Store B");
    network.setLocationName(3, "Metro Distribution Node");

    network.addRoute(0, 1, 10);
    network.addRoute(0, 2, 25);
    network.addRoute(1, 3, 15);
    network.addRoute(2, 3, 5);

    int mainSelection = 0;
    while (mainSelection != 6) {
        std::cout << "\n=======================================================";
        std::cout << "\n   SMART RETAIL INVENTORY & SUPPLY CHAIN BACKEND";
        std::cout << "\n=======================================================";
        std::cout << "\n1. Fast Product Lookup (O(1) Hashing)";
        std::cout << "\n2. View Critical Replenishment Priorities (AVL Tree + Sorting)";
        std::cout << "\n3. File Store-to-Warehouse Supply Request (FIFO Queue)";
        std::cout << "\n4. Route Optimization Blueprint (Dijkstra's Pathfinding)";
        std::cout << "\n5. Undo Last Inventory Stock Action (Rollback Stack)";
        std::cout << "\n6. Exit Terminal Application Engine";
        std::cout << "\nSelect Operation [1-6]: ";
        std::cin >> mainSelection;

        if (mainSelection == 1) {
            std::string searchSku;
            std::cout << "Enter Product Barcode/SKU code to lookup: ";
            std::cin >> searchSku;
            if (fastIdentificationMap.find(searchSku) != fastIdentificationMap.end()) {
                Product found = fastIdentificationMap[searchSku];
                std::cout << "\n[Result Found] Name: " << found.name 
                          << " | Stock Status: " << found.current_stock << " units available.\n";
            } else {
                std::cout << "\n[!] Product target record does not exist.\n";
            }
        } 
        else if (mainSelection == 2) {
            std::vector<Product> depletionList;
            balancedDatabase.getLowStockItems(depletionList);
            bubbleSortUrgent(depletionList);

            std::cout << "\n--- CRITICAL REPLENISHMENT PRIORITIES ---\n";
            for (const auto& item : depletionList) {
                std::cout << "SKU: " << item.sku << " | Name: " << item.name 
                          << " | Urgent Priority Score: " << item.getUrgencyScore() << "\n";
            }
        } 
        else if (mainSelection == 3) {
            std::string store, targetSku;
            int quantity;
            std::cout << "Enter requesting Store Code: "; std::cin >> store;
            std::cout << "Enter requested SKU: "; std::cin >> targetSku;
            std::cout << "Enter Units quantity: "; std::cin >> quantity;

            pipeline.enqueue({store, targetSku, quantity});
            std::cout << "\n[✔] Supply request added safely to pipeline queue.\n";
        } 
        else if (mainSelection == 4) {
            int srcLoc, destLoc;
            std::cout << "Enter Origin Node ID (0: Central Hub, 1: Store A, 2: Store B, 3: Metro Node): ";
            std::cin >> srcLoc;
            std::cout << "Enter Destination Node ID: ";
            std::cin >> destLoc;
            network.findCheapestRoute(srcLoc, destLoc);
        } 
        else if (mainSelection == 5) {
            operationalHistory.push({"SKU102", 12});
            RollbackState rolled = operationalHistory.pop();
            std::cout << "\n[✔] Reverted Stock State for " << rolled.sku 
                      << " safely back to " << rolled.previous_stock << " items.\n";
        }
    }
    return 0;
}