
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
};

// Function to create a new node
Node* createNode(int value) {
    Node* newNode = new Node();
    newNode->data = value;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Insert data into BST
Node* insert(Node* root, int value) {
    if (root == NULL) 
        return createNode(value);
    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);
    return root;
}

// Find minimum value in BST
Node* findMin(Node* root) {
    while (root && root->left != NULL)
        root = root->left;
    return root;
}

// Find maximum value in BST
Node* findMax(Node* root) {
    while (root && root->right != NULL)
        root = root->right;
    return root;
}

// Find successor (next higher value)
Node* findSuccessor(Node* root, int value) {
    Node* successor = NULL;
    while (root != NULL) {
        if (value < root->data) {
            successor = root;
            root = root->left;
        }
        else
            root = root->right;
    }
    return successor;
}

// Find predecessor (next lower value)
Node* findPredecessor(Node* root, int value) {
    Node* predecessor = NULL;
    while (root != NULL) {
        if (value > root->data) {
            predecessor = root;
            root = root->right;
        }
        else
            root = root->left;
    }
    return predecessor;
}

// Delete a node from BST
Node* deleteNode(Node* root, int value) {
    if (root == NULL)
        return root;

    if (value < root->data)
        root->left = deleteNode(root->left, value);
    else if (value > root->data)
        root->right = deleteNode(root->right, value);
    else {
        // Node with one or no child
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Node with two children
        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

// Inorder traversal to show BST
void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

int main() {
    Node* root = NULL;

    root = insert(root, 50);
    insert(root, 30);
    insert(root, 70);
    insert(root, 20);
    insert(root, 40);
    insert(root, 60);
    insert(root, 80);

    cout << "Inorder traversal: ";
    inorder(root);
    cout << endl;

    cout << "Minimum value: " << findMin(root)->data << endl;
    cout << "Maximum value: " << findMax(root)->data << endl;

    int key = 40;
    Node* succ = findSuccessor(root, key);
    Node* pred = findPredecessor(root, key);
    if (succ)
        cout << "Successor of " << key << ": " << succ->data << endl;
    else
        cout << "No successor for " << key << endl;

    if (pred)
        cout << "Predecessor of " << key << ": " << pred->data << endl;
    else
        cout << "No predecessor for " << key << endl;

    cout << "Deleting 70..." << endl;
    root = deleteNode(root, 70);
    cout << "Inorder after deletion: ";
    inorder(root);
    cout << endl;

    return 0;
}
