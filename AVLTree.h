#include "Donation.h"

class AVLTree
{
private:

    struct Node
    {
        Donation data;
        Node* left;
        Node* right;
        int height;

        Node(Donation donation);
    };

    Node* root;

    int getHeight(Node* node);
    int getBalance(Node* node);

    Node* rightRotate(Node* y);
    Node* leftRotate(Node* x);

    Node* insertNode(Node* node, Donation donation);

    Node* deleteNode(Node* node, int id);

    void displayInOrder(Node* node);

    Node* searchNode(Node* node, int id);

public:

    AVLTree();

    void insert(Donation donation);

    void remove(int id);

    void display();

    bool search(int id, Donation& result);

};
