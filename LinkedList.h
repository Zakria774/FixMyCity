#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Data.h"

struct node
{
    int data ;
    node *next ;
    node *prev ;

    node(int val)
    {
        data = val ;
        next = prev = NULL ;
    }
} ;

class DoublyList
{
    private :
        node *head ;
        node *tail ;

    public :
        DoublyList()
        {
            head = tail = NULL ;
        }

        void insert(int val)
        {
            node *temp = new node(val) ;
            if(head == NULL)
            {
                head = tail = temp ;
                return ;
            }
            tail->next = temp ;
            temp->prev = tail ;
            tail = temp ;
        }

        void display()
        {
            if(head == NULL)
            {
                cout << "No resolved complaints.\n" ;
                return ;
            }
            cout << "Oldest to newest: " ;
            node *temp = head ;
            while(temp != NULL)
            {
                cout << temp->data << " " ;
                temp = temp->next ;
            }
            cout << "\nNewest to oldest: " ;
            temp = tail ;
            while(temp != NULL)
            {
                cout << temp->data << " " ;
                temp = temp->prev ;
            }
            cout << endl ;
        }

        void clear()
        {
            while(head != NULL)
            {
                node *temp = head ;
                head = head->next ;
                delete temp ;
            }
            tail = NULL ;
        }

        ~DoublyList()
        {
            clear() ;
        }
} ;

#endif
