#ifndef STACKQUEUE_H
#define STACKQUEUE_H

#include "Data.h"

class ArrayStack
{
    private :
        Action arr[300] ;
        int top ;

    public :
        ArrayStack()
        {
            top = -1 ;
        }

        void push(int index , Complaint old_value)
        {
            if(top >= 299)
            {
                cout << "Undo history is full.\n" ;
                return ;
            }
            top++ ;
            arr[top].index = index ;
            arr[top].old_complaint = old_value ;
        }

        bool pop(Action &a)
        {
            if(top == -1)
                return false ;
            a = arr[top] ;
            top-- ;
            return true ;
        }
} ;

struct QueueNode
{
    int data ;
    QueueNode *next ;

    QueueNode(int val)
    {
        data = val ;
        next = NULL ;
    }
} ;

class LinkedQueue
{
    private :
        QueueNode *front ;
        QueueNode *rear ;

    public :
        LinkedQueue()
        {
            front = rear = NULL ;
        }

        void push(int val)
        {
            QueueNode *temp = new QueueNode(val) ;
            if(rear == NULL)
            {
                front = rear = temp ;
                return ;
            }
            rear->next = temp ;
            rear = temp ;
        }

        bool pop(int &val)
        {
            if(front == NULL)
                return false ;
            val = front->data ;
            QueueNode *temp = front ;
            front = front->next ;
            if(front == NULL)
                rear = NULL ;
            delete temp ;
            return true ;
        }

        bool empty()
        {
            return front == NULL ;
        }

        void clear()
        {
            int val ;
            while(pop(val)) { }
        }

        ~LinkedQueue()
        {
            clear() ;
        }
} ;

#endif
