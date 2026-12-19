
#include "AVLTree.h"
#include <iostream>
#include <algorithm>

// Dugum olusturma
AVLTree::Node::Node(Donation donation)
{
    data = donation;
    left = nullptr;
    right = nullptr;
    height = 1;
}

// Dugumun yuksekligini bulma
int AVLTree::getHeight(Node* node)
{
    if (node == nullptr)
        return 0;

    return node->height;
}

// Denge faktorunu hesaplama
int AVLTree::getBalance(Node* node)
{
    if (node == nullptr)
        return 0;

    return getHeight(node->left) - getHeight(node->right);
}

// Saga dondurme
AVLTree::Node* AVLTree::rightRotate(Node* y)
{
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = 1 + std::max(getHeight(y->left),
        getHeight(y->right));

    x->height = 1 + std::max(getHeight(x->left),
        getHeight(x->right));

    return x;
}

// Sola dondurme
AVLTree::Node* AVLTree::leftRotate(Node* x)
{
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = 1 + std::max(getHeight(x->left),
        getHeight(x->right));

    y->height = 1 + std::max(getHeight(y->left),
        getHeight(y->right));

    return y;
}

// Agaca yeni bagis ekleme
AVLTree::Node* AVLTree::insertNode(Node* node, Donation donation)
{
    if (node == nullptr)
        return new Node(donation);

    if (donation.id < node->data.id)
        node->left = insertNode(node->left, donation);

    else if (donation.id > node->data.id)
        node->right = insertNode(node->right, donation);

    else
        return node;

    node->height = 1 + std::max(getHeight(node->left),
        getHeight(node->right));

    int balance = getBalance(node);

    // Sol Sol durumu
    if (balance > 1 && donation.id < node->left->data.id)
        return rightRotate(node);

    // Sag Sag durumu
    if (balance < -1 && donation.id > node->right->data.id)
        return leftRotate(node);

    // Sol Sag durumu
    if (balance > 1 && donation.id > node->left->data.id)
    {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Sag Sol durumu
    if (balance < -1 && donation.id < node->right->data.id)
    {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// AVL Tree constructor
AVLTree::AVLTree()
{
    root = nullptr;
}

// Disaridan bagis ekleme
void AVLTree::insert(Donation donation)
{
    root = insertNode(root, donation);
}

// Sirali sekilde bagislari gosterme
void AVLTree::displayInOrder(Node* node)
{
    if (node == nullptr)
        return;

    displayInOrder(node->left);

    std::cout << "ID: " << node->data.id
        << " | Bagis: " << node->data.foodName
        << " | Miktar: " << node->data.quantity
        << std::endl;

    displayInOrder(node->right);
}

// Agaci ekrana yazdirma
void AVLTree::display()
{
    displayInOrder(root);
}


// Agacta bagis arama
AVLTree::Node* AVLTree::searchNode(Node* node, int id)
{
    if (node == nullptr || node->data.id == id)
        return node;

    if (id < node->data.id)
        return searchNode(node->left, id);

    return searchNode(node->right, id);
}

// Arama islemini disaridan kullanma
bool AVLTree::search(int id, Donation& result)
{
    Node* found = searchNode(root, id);

    if (found == nullptr)
        return false;

    result = found->data;
    return true;
}

AVLTree::Node* AVLTree::deleteNode(Node* node, int id)
{
    if (node == nullptr)
        return node;

    if (id < node->data.id)
        node->left = deleteNode(node->left, id);

    else if (id > node->data.id)
        node->right = deleteNode(node->right, id);

    else
    {
        if (node->left == nullptr || node->right == nullptr)
        {
            Node* temp = node->left ? node->left : node->right;

            if (temp == nullptr)
            {
                temp = node;
                node = nullptr;
            }
            else
            {
                *node = *temp;
            }

            delete temp;
        }
        else
        {
            Node* temp = node->right;

            while (temp->left != nullptr)
                temp = temp->left;

            node->data = temp->data;
            node->right = deleteNode(node->right, temp->data.id);
        }
    }

    if (node == nullptr)
        return node;

    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    if (balance > 1 && getBalance(node->left) >= 0)
        return rightRotate(node);

    if (balance > 1 && getBalance(node->left) < 0)
    {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && getBalance(node->right) <= 0)
        return leftRotate(node);

    if (balance < -1 && getBalance(node->right) > 0)
    {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void AVLTree::remove(int id)
{
    root = deleteNode(root, id);
}