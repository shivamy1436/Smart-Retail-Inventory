#ifndef INVENTORYTREE_H
#define INVENTORYTREE_H

#include "CoreData.h"
#include <algorithm>
#include <vector>

// --- AVL TREE FOR RANGE QUERIES & BALANCE SEARCHING ---
class InventoryAVL {
private:
    struct AVLNode {
        Product product;
        AVLNode* left;
        AVLNode* right;
        int height;
        AVLNode(Product p) : product(p), left(nullptr), right(nullptr), height(1) {}
    };

    AVLNode* root;

    int getHeight(AVLNode* n) { return n ? n->height : 0; }
    
    int getBalance(AVLNode* n) { return n ? getHeight(n->left) - getHeight(n->right) : 0; }

    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;
        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;
        return y;
    }

    AVLNode* insert(AVLNode* node, Product p) {
        if (!node) return new AVLNode(p);
        
        // Sorting tree nodes by SKU alphabetically
        if (p.sku < node->product.sku)
            node->left = insert(node->left, p);
        else if (p.sku > node->product.sku)
            node->right = insert(node->right, p);
        else
            return node; // Duplicate SKUs ignored

        node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        // Left Left Case
        if (balance > 1 && p.sku < node->left->product.sku)
            return rightRotate(node);
        // Right Right Case
        if (balance < -1 && p.sku > node->right->product.sku)
            return leftRotate(node);
        // Left Right Case
        if (balance > 1 && p.sku > node->left->product.sku) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        // Right Left Case
        if (balance < -1 && p.sku < node->right->product.sku) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    void collectLowStock(AVLNode* node, std::vector<Product>& list) {
        if (!node) return;
        collectLowStock(node->left, list);
        if (node->product.current_stock <= node->product.reorder_point) {
            list.push_back(node->product);
        }
        collectLowStock(node->right, list);
    }

public:
    InventoryAVL() : root(nullptr) {}
    
    void insertProduct(Product p) {
        root = insert(root, p);
    }

    void getLowStockItems(std::vector<Product>& list) {
        collectLowStock(root, list);
    }
};

#endif