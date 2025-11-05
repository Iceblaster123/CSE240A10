#ifndef DICT_H
#define DICT_H

#include <iostream>
using namespace std;

/*
Basic Binary search tree class, has a node that holds the value, key, left and right node
*/
template <typename K, typename V>
class BinarySearchTree {
public:
    struct node {
        K key;
        V value;
        node* left;
        node* right;
        node(K k, V v) : key(k), value(v), left(nullptr), right(nullptr) {}
    };
    //basic constructor
    BinarySearchTree(){
        this->root = nullptr;
    }

    void insert(K key, V value) {
        root = insertRec(root, key, value); // this is a call to the private function insertRec to uphold oop programming standards
    }

    V getValue(K key) {
        node* n = getValueRec(root, key); // this is a call to the private function insertRec to uphold oop programming standards
        if (n == nullptr) throw runtime_error("Key not found"); // if there is no node then we throw the error Key not found
        return n->value; // else we return the value
    }

private:
    node* root;
    //basic recurssive call to insert node into the bst
    node* insertRec(node* root, K key, V value) {
        if (root == nullptr)
            return new node(key, value);
        if (key < root->key)
            root->left = insertRec(root->left, key, value);
        else if (key > root->key)
            root->right = insertRec(root->right, key, value);
        return root;
    }
    //basic reccursive call to search the bst for a certain key
    node* getValueRec(node* root, K key) {
        if (root == nullptr) return nullptr;
        if (key == root->key) return root;
        if (key < root->key) return getValueRec(root->left, key);
        return getValueRec(root->right, key);
    }
};

template <typename K, typename V>
class Dict {
public:
    void add(K key, V value) { bt.insert(key, value); } // this using the bst funtions to insert people
    V operator[](K key) { return bt.getValue(key); } // using the bst functions to get the person at a certain key

private:
    BinarySearchTree<K, V> bt; // has a bst implemented in the background
};

#endif