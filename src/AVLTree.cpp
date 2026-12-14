#include "AVLTree.h"

AVLTree::AVLTree()
{
    root=NULL;
    size=0;
}

// Find height
int AVLTree::height(AVLNode* p)
{
    if(p==NULL)
        return -1;

    return p->height;
}

// Update height
void AVLTree::updateHeight(AVLNode* p)
{
    int l=height(p->left);
    int r=height(p->right);

    if(l>r)
        p->height=l+1;
    else
        p->height=r+1;
}

// Calculate balance factor
int AVLTree::balanceFactor(AVLNode* p)
{
    return height(p->left)-height(p->right);
}

// Left rotation
AVLNode* AVLTree::leftRotate(AVLNode* p)
{
    AVLNode* temp=p->right;

    p->right=temp->left;
    temp->left=p;

    updateHeight(p);
    updateHeight(temp);

    return temp;
}

// Right rotation
AVLNode* AVLTree::rightRotate(AVLNode* p)
{
    AVLNode* temp=p->left;

    p->left=temp->right;
    temp->right=p;

    updateHeight(p);
    updateHeight(temp);

    return temp;
}

// Balance the tree
AVLNode* AVLTree::balance(AVLNode* p)
{
    updateHeight(p);

    int b=balanceFactor(p);

    // Left side is heavier
    if(b>1)
    {
        if(balanceFactor(p->left)<0)
            p->left=leftRotate(p->left);

        return rightRotate(p);
    }

    // Right side is heavier
    if(b<-1)
    {
        if(balanceFactor(p->right)>0)
            p->right=rightRotate(p->right);

        return leftRotate(p);
    }

    return p;
}

// Recursive insertion
AVLNode* AVLTree::insertNode(AVLNode* p,Alert a)
{
    if(p==NULL)
        return new AVLNode(a);

    if(higherPriority(a,p->data))
        p->right=insertNode(p->right,a);
    else
        p->left=insertNode(p->left,a);

    return balance(p);
}

// Insert an alert
void AVLTree::insert(Alert a)
{
    root=insertNode(root,a);
    size++;
}

// Find highest priority alert
Alert AVLTree::peek()
{
    if(root==NULL)
        return Alert{};

    AVLNode* temp=root;

    while(temp->right!=NULL)
    {
        temp=temp->right;
    }

    return temp->data;
}

// Delete rightmost node
AVLNode* AVLTree::deleteNode(AVLNode* p)
{
    if(p->right==NULL)
    {
        AVLNode* temp=p->left;
        delete p;
        return temp;
    }

    p->right=deleteNode(p->right);

    return balance(p);
}

// Remove highest priority alert
Alert AVLTree::remove()
{
    if(root==NULL)
        return Alert{};

    Alert a=peek();

    root=deleteNode(root);
    size--;

    return a;
}

// Return total alerts
int AVLTree::getSize()
{
    return size;
}

// Delete all nodes
void AVLTree::destroy(AVLNode* p)
{
    if(p==NULL)
        return;

    destroy(p->left);
    destroy(p->right);

    delete p;
}

// Destructor
AVLTree::~AVLTree()
{
    destroy(root);
}