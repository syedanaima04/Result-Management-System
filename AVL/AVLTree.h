#ifndef AVLTREE_H
#define AVLTREE_H

#include "AVLNode.h"

class AVLTree
{
private:
    AVLNode* root;

    int getHeight(AVLNode* node);
    int getBalance(AVLNode* node);
    int maxValue(int a, int b);

    AVLNode* rightRotate(AVLNode* y);
    AVLNode* leftRotate(AVLNode* x);

    AVLNode* insertNode(AVLNode* node, Student student);
    AVLNode* deleteNode(AVLNode* node, int registrationID);
    AVLNode* minimumNode(AVLNode* node);
    AVLNode* searchNode(AVLNode* node, int registrationID);

    void inorderDisplay(AVLNode* node);
    void copyInorder(AVLNode* node, Student students[], int& index, int capacity);
    int countNodes(AVLNode* node);
    void destroyTree(AVLNode* node);

public:
    AVLTree();
    ~AVLTree();

    bool insert(Student student);
    bool remove(int registrationID);
    Student* search(int registrationID);
    void displayAll();
    int countStudents();
    void getAllStudents(Student students[], int& index, int capacity);
};

#endif
