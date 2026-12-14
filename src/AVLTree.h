#ifndef AVLTREE_H
#define AVLTREE_H

#include "Alert.h"

struct AVLNode
{
    Alert data;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(Alert a)
    {
        data=a;
        left=NULL;
        right=NULL;
        height=0;
    }
};

class AVLTree
{
private:
    AVLNode* root;
    int size;

    int height(AVLNode* p);
    void updateHeight(AVLNode* p);
    int balanceFactor(AVLNode* p);

    AVLNode* leftRotate(AVLNode* p);
    AVLNode* rightRotate(AVLNode* p);
    AVLNode* balance(AVLNode* p);

    AVLNode* insertNode(AVLNode* p,Alert a);
    AVLNode* deleteNode(AVLNode* p);

    void destroy(AVLNode* p);

public:
    AVLTree();
    ~AVLTree();

    void insert(Alert a);
    Alert remove();
    Alert peek();
    int getSize();
};

#endif