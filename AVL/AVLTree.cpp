#include "AVLTree.h"
#include <iostream>
using namespace std;

AVLTree::AVLTree()
{
    root = NULL;
}

AVLTree::~AVLTree()
{
    destroyTree(root);
}

int AVLTree::maxValue(int a, int b)
{
    return (a > b) ? a : b;
}

int AVLTree::getHeight(AVLNode* node)
{
    if (node == NULL)
        return 0;
    return node->height;
}

int AVLTree::getBalance(AVLNode* node)
{
    if (node == NULL)
        return 0;
    return getHeight(node->left) - getHeight(node->right);
}

// Right rotation fixes a Left-Left imbalance.
AVLNode* AVLTree::rightRotate(AVLNode* y)
{
    AVLNode* x = y->left;
    AVLNode* middle = x->right;

    x->right = y;
    y->left = middle;

    y->height = 1 + maxValue(getHeight(y->left), getHeight(y->right));
    x->height = 1 + maxValue(getHeight(x->left), getHeight(x->right));

    return x;
}

// Left rotation fixes a Right-Right imbalance.
AVLNode* AVLTree::leftRotate(AVLNode* x)
{
    AVLNode* y = x->right;
    AVLNode* middle = y->left;

    y->left = x;
    x->right = middle;

    x->height = 1 + maxValue(getHeight(x->left), getHeight(x->right));
    y->height = 1 + maxValue(getHeight(y->left), getHeight(y->right));

    return y;
}

AVLNode* AVLTree::insertNode(AVLNode* node, Student student)
{
    int id = student.getRegistrationID();

    if (node == NULL)
        return new AVLNode(student);

    if (id < node->data.getRegistrationID())
        node->left = insertNode(node->left, student);
    else if (id > node->data.getRegistrationID())
        node->right = insertNode(node->right, student);
    else
        return node; // Duplicate registration ID is not allowed.

    node->height = 1 + maxValue(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);

    // Left-Left case.
    if (balance > 1 && id < node->left->data.getRegistrationID())
        return rightRotate(node);

    // Right-Right case.
    if (balance < -1 && id > node->right->data.getRegistrationID())
        return leftRotate(node);

    // Left-Right case.
    if (balance > 1 && id > node->left->data.getRegistrationID())
    {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right-Left case.
    if (balance < -1 && id < node->right->data.getRegistrationID())
    {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

bool AVLTree::insert(Student student)
{
    if (search(student.getRegistrationID()) != NULL)
        return false;

    root = insertNode(root, student);
    return true;
}

AVLNode* AVLTree::minimumNode(AVLNode* node)
{
    AVLNode* current = node;
    while (current != NULL && current->left != NULL)
        current = current->left;
    return current;
}

AVLNode* AVLTree::deleteNode(AVLNode* node, int id)
{
    if (node == NULL)
        return node;

    if (id < node->data.getRegistrationID())
        node->left = deleteNode(node->left, id);
    else if (id > node->data.getRegistrationID())
        node->right = deleteNode(node->right, id);
    else
    {
        // Node has zero or one child.
        if (node->left == NULL || node->right == NULL)
        {
            AVLNode* child = (node->left != NULL) ? node->left : node->right;
            delete node;
            return child;
        }

        // Node has two children: copy its inorder successor.
        AVLNode* successor = minimumNode(node->right);
        node->data = successor->data;
        node->right = deleteNode(node->right, successor->data.getRegistrationID());
    }

    node->height = 1 + maxValue(getHeight(node->left), getHeight(node->right));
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

bool AVLTree::remove(int id)
{
    if (search(id) == NULL)
        return false;
    root = deleteNode(root, id);
    return true;
}

AVLNode* AVLTree::searchNode(AVLNode* node, int id)
{
    if (node == NULL || node->data.getRegistrationID() == id)
        return node;

    if (id < node->data.getRegistrationID())
        return searchNode(node->left, id);

    return searchNode(node->right, id);
}

Student* AVLTree::search(int id)
{
    AVLNode* found = searchNode(root, id);
    if (found == NULL)
        return NULL;
    return &(found->data);
}

void AVLTree::inorderDisplay(AVLNode* node)
{
    if (node == NULL)
        return;

    inorderDisplay(node->left);
    node->data.displayDetails();
    cout << "------------------------" << endl;
    inorderDisplay(node->right);
}

void AVLTree::displayAll()
{
    if (root == NULL)
    {
        cout << "No students are registered.\n";
        return;
    }
    inorderDisplay(root);
}

int AVLTree::countNodes(AVLNode* node)
{
    if (node == NULL)
        return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

int AVLTree::countStudents()
{
    return countNodes(root);
}

// Copy students in sorted registration-ID order. Every recursive call checks
// the supplied capacity before writing, preventing an array overrun.
void AVLTree::copyInorder(AVLNode* node, Student students[], int& index, int capacity)
{
    if (node == NULL || index >= capacity || students == NULL)
        return;

    copyInorder(node->left, students, index, capacity);

    if (index < capacity)
    {
        students[index] = node->data;
        index++;
    }

    copyInorder(node->right, students, index, capacity);
}

// 'index' is updated with the number of records actually copied.
void AVLTree::getAllStudents(Student students[], int& index, int capacity)
{
    if (capacity <= 0 || students == NULL)
        return;

    copyInorder(root, students, index, capacity);
}

void AVLTree::destroyTree(AVLNode* node)
{
    if (node == NULL)
        return;

    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}
