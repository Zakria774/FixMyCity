#ifndef TREE_H
#define TREE_H

#include "Data.h"

struct TreeNode
{
    int data ;
    TreeNode *next ;
    TreeNode *prev ;

    TreeNode(int val)
    {
        data = val ;
        next = prev = NULL ;
    }
} ;

TreeNode *insert(TreeNode *root , int val)
{
    if(root == NULL)
        return new TreeNode(val) ;

    if(val < root->data)
        root->prev = insert(root->prev , val) ;
    else if(val > root->data)
        root->next = insert(root->next , val) ;
    return root ;
}

bool find(TreeNode *root , int val)
{
    if(root == NULL)
        return false ;
    if(root->data == val)
        return true ;
    if(val < root->data)
        return find(root->prev , val) ;
    return find(root->next , val) ;
}

void inorder(TreeNode *root)
{
    if(root == NULL)
        return ;
    inorder(root->prev) ;
    cout << root->data << " " ;
    inorder(root->next) ;
}

void delete_tree(TreeNode *root)
{
    if(root == NULL)
        return ;
    delete_tree(root->prev) ;
    delete_tree(root->next) ;
    delete root ;
}

#endif
