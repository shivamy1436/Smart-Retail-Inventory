#ifndef COREDATA_H
#define COREDATA_H

#include <string>
#include <iostream>

// Base Product Model
struct Product {
    std::string sku;
    std::string name;
    int current_stock;
    int reorder_point;
    double price;
    double demand_rate;
    
    double getUrgencyScore() const {
        if (current_stock == 0) return 9999.0; // Infinite urgency
        return demand_rate / (double)current_stock;
    }
};

// Supply Request Model for FIFO Processing
struct SupplyRequest {
    std::string store_id;
    std::string sku;
    int quantity_requested;
};

// --- QUEUE IMPLEMENTATION FOR SUPPLY REQUESTS (FIFO) ---
class RequestQueue {
private:
    struct Node {
        SupplyRequest request;
        Node* next;
        Node(SupplyRequest r) : request(r), next(nullptr) {}
    };
    Node* front;
    Node* rear;

public:
    RequestQueue() : front(nullptr), rear(nullptr) {}
    
    void enqueue(SupplyRequest r) {
        Node* newNode = new Node(r);
        if (!rear) {
            front = rear = newNode;
            return;
        }
        rear->next = newNode;
        rear = newNode;
    }

    SupplyRequest dequeue() {
        if (!front) return {"", "", 0};
        Node* temp = front;
        SupplyRequest req = temp->request;
        front = front->next;
        if (!front) rear = nullptr;
        delete temp;
        return req;
    }

    bool isEmpty() { return front == nullptr; }
};

// --- STACK IMPLEMENTATION FOR INVENTORY ROLLBACKS (LIFO) ---
struct RollbackState {
    std::string sku;
    int previous_stock;
};

class RollbackStack {
private:
    struct Node {
        RollbackState state;
        Node* next;
        Node(RollbackState s) : state(s), next(nullptr) {}
    };
    Node* topNode;

public:
    RollbackStack() : topNode(nullptr) {}

    void push(RollbackState s) {
        Node* newNode = new Node(s);
        newNode->next = topNode;
        topNode = newNode;
    }

    RollbackState pop() {
        if (!topNode) return {"", -1};
        Node* temp = topNode;
        RollbackState s = temp->state;
        topNode = topNode->next;
        delete temp;
        return s;
    }

    bool isEmpty() { return topNode == nullptr; }
};

#endif