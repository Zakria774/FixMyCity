#ifndef AVL_H
#define AVL_H

#include "Data.h"

struct AVLNode
{
    int data ;
    AVLNode *next ;
    AVLNode *prev ;
    int height ;

    AVLNode(int val)
    {
        data = val ;
        next = prev = NULL ;
        height = 1 ;
    }
} ;

int avl_height(AVLNode *root)
{
    if(root == NULL)
        return 0 ;
    return root->height ;
}

int balancing_factor(AVLNode *root)
{
    if(root == NULL)
        return 0 ;
    return avl_height(root->prev) - avl_height(root->next) ;
}

AVLNode *rightrotate(AVLNode *root)
{
    AVLNode *temp = root->prev ;
    AVLNode *temp1 = temp->next ;

    temp->next = root ;
    root->prev = temp1 ;

    root->height = 1 + max(avl_height(root->prev) , avl_height(root->next)) ;
    temp->height = 1 + max(avl_height(temp->prev) , avl_height(temp->next)) ;
    return temp ;
}

AVLNode *leftrotate(AVLNode *root)
{
    AVLNode *temp = root->next ;
    AVLNode *temp1 = temp->prev ;

    temp->prev = root ;
    root->next = temp1 ;

    root->height = 1 + max(avl_height(root->prev) , avl_height(root->next)) ;
    temp->height = 1 + max(avl_height(temp->prev) , avl_height(temp->next)) ;
    return temp ;
}

AVLNode *avl_insert(AVLNode *root , int val)
{
    if(root == NULL)
        return new AVLNode(val) ;

    if(val < root->data)
        root->prev = avl_insert(root->prev , val) ;
    else if(val > root->data)
        root->next = avl_insert(root->next , val) ;
    else
        return root ;

    root->height = 1 + max(avl_height(root->prev) , avl_height(root->next)) ;
    int balance = balancing_factor(root) ;

    // Left Left
    if(balance > 1 && val < root->prev->data)
        return rightrotate(root) ;

    // Right Right
    if(balance < -1 && val > root->next->data)
        return leftrotate(root) ;

    // Left Right
    if(balance > 1 && val > root->prev->data)
    {
        root->prev = leftrotate(root->prev) ;
        return rightrotate(root) ;
    }

    // Right Left
    if(balance < -1 && val < root->next->data)
    {
        root->next = rightrotate(root->next) ;
        return leftrotate(root) ;
    }

    return root ;
}

bool avl_find(AVLNode *root , int val)
{
    if(root == NULL)
        return false ;
    if(root->data == val)
        return true ;
    if(val < root->data)
        return avl_find(root->prev , val) ;
    return avl_find(root->next , val) ;
}

void avl_inorder(AVLNode *root)
{
    if(root == NULL)
        return ;
    avl_inorder(root->prev) ;
    cout << root->data << " " ;
    avl_inorder(root->next) ;
}

void avl_delete_tree(AVLNode *root)
{
    if(root == NULL)
        return ;
    avl_delete_tree(root->prev) ;
    avl_delete_tree(root->next) ;
    delete root ;
}

#endif
