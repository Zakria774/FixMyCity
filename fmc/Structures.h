#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <iostream>
#include <string>
using namespace std ;

const int MAX_COMPLAINTS = 300 ;
const int MAX_USERS = 80 ;

struct Complaint
{
    int id ;
    string citizen ;
    string category ;
    int area ;
    int severity ;
    string description ;
    string status ;
    string worker ;
    int reports ;
    int duplicate_of ;
} ;

struct User
{
    string name ;
    string password ;
    string role ;
    int area ;
} ;

// 1. Array-based queue: new complaints waiting for review.
class ArrayQueue
{
    private :
        int arr[MAX_COMPLAINTS] ;
        int front , rear , total ;

    public :
        ArrayQueue()
        {
            clear() ;
        }

        void clear()
        {
            front = rear = total = 0 ;
        }

        bool empty()
        {
            return total == 0 ;
        }

        void push(int val)
        {
            if(total == MAX_COMPLAINTS)
                return ;

            arr[rear] = val ;
            rear = (rear + 1) % MAX_COMPLAINTS ;
            total++ ;
        }

        int pop()
        {
            if(empty())
                return -1 ;

            int val = arr[front] ;
            front = (front + 1) % MAX_COMPLAINTS ;
            total-- ;
            return val ;
        }

        int peek()
        {
            if(empty())
                return -1 ;
            return arr[front] ;
        }

        int size()
        {
            return total ;
        }
} ;

// 2. Linked-list queue: jobs waiting for each maintenance worker.
struct queue_node
{
    int data ;
    queue_node *next ;

    queue_node(int val)
    {
        data = val ;
        next = NULL ;
    }
} ;

class LinkedQueue
{
    private :
        queue_node *front , *rear ;

    public :
        LinkedQueue()
        {
            front = rear = NULL ;
        }

        ~LinkedQueue()
        {
            clear() ;
        }

        void clear()
        {
            while(front != NULL)
            {
                queue_node *temp = front ;
                front = front->next ;
                delete temp ;
            }
            rear = NULL ;
        }

        void push(int val)
        {
            queue_node *temp = new queue_node(val) ;
            if(rear == NULL)
            {
                front = rear = temp ;
                return ;
            }
            rear->next = temp ;
            rear = temp ;
        }

        int pop()
        {
            if(front == NULL)
                return -1 ;

            queue_node *temp = front ;
            int val = temp->data ;
            front = front->next ;
            if(front == NULL)
                rear = NULL ;
            delete temp ;
            return val ;
        }

        int peek()
        {
            if(front == NULL)
                return -1 ;
            return front->data ;
        }

        queue_node *get_front()
        {
            return front ;
        }
} ;

// 3. Singly linked list: complaints that are still open.
struct single_node
{
    int data ;
    single_node *next ;

    single_node(int val)
    {
        data = val ;
        next = NULL ;
    }
} ;

class SinglyList
{
    private :
        single_node *head ;

    public :
        SinglyList()
        {
            head = NULL ;
        }

        ~SinglyList()
        {
            clear() ;
        }

        void clear()
        {
            while(head != NULL)
            {
                single_node *temp = head ;
                head = head->next ;
                delete temp ;
            }
        }

        void insert(int val)
        {
            single_node *temp = new single_node(val) ;
            if(head == NULL)
            {
                head = temp ;
                return ;
            }

            single_node *p = head ;
            while(p->next != NULL)
                p = p->next ;
            p->next = temp ;
        }

        single_node *get_head()
        {
            return head ;
        }
} ;

// 4. Doubly linked list: completed complaints can be viewed in both directions.
struct double_node
{
    int data ;
    double_node *next , *prev ;

    double_node(int val)
    {
        data = val ;
        next = prev = NULL ;
    }
} ;

class DoublyList
{
    private :
        double_node *head , *tail ;

    public :
        DoublyList()
        {
            head = tail = NULL ;
        }

        ~DoublyList()
        {
            clear() ;
        }

        void clear()
        {
            while(head != NULL)
            {
                double_node *temp = head ;
                head = head->next ;
                delete temp ;
            }
            tail = NULL ;
        }

        void insert(int val)
        {
            double_node *temp = new double_node(val) ;
            if(head == NULL)
            {
                head = tail = temp ;
                return ;
            }
            tail->next = temp ;
            temp->prev = tail ;
            tail = temp ;
        }

        double_node *get_head()
        {
            return head ;
        }

        double_node *get_tail()
        {
            return tail ;
        }
} ;

// 5. Circular linked list: assign workers one after another.
struct circle_node
{
    int data ;
    circle_node *next ;

    circle_node(int val)
    {
        data = val ;
        next = NULL ;
    }
} ;

class CircularList
{
    private :
        circle_node *tail , *current ;

    public :
        CircularList()
        {
            tail = current = NULL ;
        }

        ~CircularList()
        {
            clear() ;
        }

        void clear()
        {
            if(tail == NULL)
                return ;

            circle_node *p = tail->next ;
            tail->next = NULL ;
            while(p != NULL)
            {
                circle_node *temp = p ;
                p = p->next ;
                delete temp ;
            }
            tail = current = NULL ;
        }

        void insert(int val)
        {
            circle_node *temp = new circle_node(val) ;
            if(tail == NULL)
            {
                tail = temp ;
                tail->next = tail ;
                current = tail ;
                return ;
            }
            temp->next = tail->next ;
            tail->next = temp ;
            tail = temp ;
        }

        void set_last(int val)
        {
            if(tail == NULL)
                return ;
            if(val == -1)
            {
                current = tail ;
                return ;
            }

            circle_node *p = tail->next ;
            do
            {
                if(p->data == val)
                {
                    current = p ;
                    return ;
                }
                p = p->next ;
            } while(p != tail->next) ;
        }

        int next_worker()
        {
            if(current == NULL)
                return -1 ;
            current = current->next ;
            return current->data ;
        }
} ;

// Save the previous version of a complaint for undo operations.
struct Action
{
    int id ;
    Complaint old ;
} ;

// 6. Array-based stack: undo the admin's last action.
class ArrayStack
{
    private :
        Action arr[MAX_COMPLAINTS] ;
        int top ;

    public :
        ArrayStack()
        {
            top = -1 ;
        }

        void push(Action a)
        {
            if(top < MAX_COMPLAINTS - 1)
                arr[++top] = a ;
        }

        bool pop(Action &a)
        {
            if(top == -1)
                return false ;
            a = arr[top--] ;
            return true ;
        }
} ;

// 7. Linked-list stack: undo the worker's last status update.
struct stack_node
{
    Action data ;
    stack_node *next ;

    stack_node(Action a)
    {
        data = a ;
        next = NULL ;
    }
} ;

class LinkedStack
{
    private :
        stack_node *top ;

    public :
        LinkedStack()
        {
            top = NULL ;
        }

        ~LinkedStack()
        {
            while(top != NULL)
            {
                stack_node *temp = top ;
                top = top->next ;
                delete temp ;
            }
        }

        void push(Action a)
        {
            stack_node *temp = new stack_node(a) ;
            temp->next = top ;
            top = temp ;
        }

        bool pop(Action &a)
        {
            if(top == NULL)
                return false ;
            stack_node *temp = top ;
            a = top->data ;
            top = top->next ;
            delete temp ;
            return true ;
        }
} ;

// 8. Priority queue (binary max heap): urgent complaints are handled first.
struct heap_node
{
    int id , score ;
} ;

class MaxHeap
{
    private :
        heap_node arr[MAX_COMPLAINTS] ;
        int total ;

        bool higher(heap_node a , heap_node b)
        {
            if(a.score != b.score)
                return a.score > b.score ;
            return a.id < b.id ;
        }

    public :
        MaxHeap()
        {
            total = 0 ;
        }

        void clear()
        {
            total = 0 ;
        }

        int size()
        {
            return total ;
        }

        void insert(int id , int score)
        {
            if(total == MAX_COMPLAINTS)
                return ;
            int i = total++ ;
            arr[i].id = id ;
            arr[i].score = score ;

            while(i > 0)
            {
                int p = (i - 1) / 2 ;
                if(!higher(arr[i], arr[p]))
                    break ;
                heap_node temp = arr[p] ;
                arr[p] = arr[i] ;
                arr[i] = temp ;
                i = p ;
            }
        }

        int pop()
        {
            if(total == 0)
                return -1 ;

            int id = arr[0].id ;
            arr[0] = arr[--total] ;
            int i = 0 ;

            while(true)
            {
                int left = 2 * i + 1 ;
                int right = 2 * i + 2 ;
                int best = i ;

                if(left < total && higher(arr[left], arr[best]))
                    best = left ;
                if(right < total && higher(arr[right], arr[best]))
                    best = right ;
                if(best == i)
                    break ;

                heap_node temp = arr[best] ;
                arr[best] = arr[i] ;
                arr[i] = temp ;
                i = best ;
            }
            return id ;
        }

        int peek()
        {
            if(total == 0)
                return -1 ;
            return arr[0].id ;
        }
} ;

// 9. Hash table with chaining: fast complaint lookup and duplicate checking.
struct hash_node
{
    string key ;
    int data ;
    hash_node *next ;

    hash_node(string k , int val)
    {
        key = k ;
        data = val ;
        next = NULL ;
    }
} ;

class HashTable
{
    private :
        static const int SIZE = 211 ;
        hash_node *table[SIZE] ;

        int hash_value(string key)
        {
            unsigned int h = 0 ;
            for(int i = 0 ; i < (int)key.length() ; i++)
                h = (h * 31 + (unsigned char)key[i]) % SIZE ;
            return (int)h ;
        }

    public :
        HashTable()
        {
            for(int i = 0 ; i < SIZE ; i++)
                table[i] = NULL ;
        }

        ~HashTable()
        {
            clear() ;
        }

        void clear()
        {
            for(int i = 0 ; i < SIZE ; i++)
            {
                while(table[i] != NULL)
                {
                    hash_node *temp = table[i] ;
                    table[i] = table[i]->next ;
                    delete temp ;
                }
            }
        }

        void insert(string key , int val)
        {
            int h = hash_value(key) ;
            hash_node *p = table[h] ;
            while(p != NULL)
            {
                if(p->key == key)
                {
                    p->data = val ;
                    return ;
                }
                p = p->next ;
            }
            hash_node *temp = new hash_node(key , val) ;
            temp->next = table[h] ;
            table[h] = temp ;
        }

        int find(string key)
        {
            int h = hash_value(key) ;
            hash_node *p = table[h] ;
            while(p != NULL)
            {
                if(p->key == key)
                    return p->data ;
                p = p->next ;
            }
            return -1 ;
        }
} ;

// 10. Binary search tree: display and search complaint IDs recursively.
struct tree_node
{
    int data ;
    tree_node *prev , *next ;

    tree_node(int val)
    {
        data = val ;
        prev = next = NULL ;
    }
} ;

class BST
{
    private :
        tree_node *root ;

        tree_node *insert(tree_node *p , int val)
        {
            if(p == NULL)
                return new tree_node(val) ;
            if(val < p->data)
                p->prev = insert(p->prev , val) ;
            else if(val > p->data)
                p->next = insert(p->next , val) ;
            return p ;
        }

        bool find(tree_node *p , int val)
        {
            if(p == NULL)
                return false ;
            if(p->data == val)
                return true ;
            if(val < p->data)
                return find(p->prev , val) ;
            return find(p->next , val) ;
        }

        void inorder(tree_node *p)
        {
            if(p == NULL)
                return ;
            inorder(p->prev) ;
            cout << p->data << " " ;
            inorder(p->next) ;
        }

        void destroy(tree_node *p)
        {
            if(p == NULL)
                return ;
            destroy(p->prev) ;
            destroy(p->next) ;
            delete p ;
        }

    public :
        BST()
        {
            root = NULL ;
        }

        ~BST()
        {
            clear() ;
        }

        void clear()
        {
            destroy(root) ;
            root = NULL ;
        }

        void insert(int val)
        {
            root = insert(root , val) ;
        }

        bool find(int val)
        {
            return find(root , val) ;
        }

        void inorder()
        {
            inorder(root) ;
            cout << endl ;
        }
} ;

// 11. Sorting algorithms: sort indexes of the complaint array.
inline bool comes_before(int a , int b , int mode , Complaint complaints[])
{
    if(mode == 1)
    {
        if(complaints[a].severity != complaints[b].severity)
            return complaints[a].severity > complaints[b].severity ;
    }
    else if(mode == 2)
    {
        if(complaints[a].area != complaints[b].area)
            return complaints[a].area < complaints[b].area ;
    }
    return complaints[a].id < complaints[b].id ;
}

inline void bubble_sort(int arr[] , int n , int mode , Complaint complaints[])
{
    for(int i = 0 ; i < n - 1 ; i++)
    {
        for(int j = 0 ; j < n - i - 1 ; j++)
        {
            if(!comes_before(arr[j], arr[j + 1], mode, complaints))
            {
                int temp = arr[j] ;
                arr[j] = arr[j + 1] ;
                arr[j + 1] = temp ;
            }
        }
    }
}

inline void insertion_sort(int arr[] , int n , int mode , Complaint complaints[])
{
    for(int i = 1 ; i < n ; i++)
    {
        int temp = arr[i] ;
        int j = i - 1 ;
        while(j >= 0 && comes_before(temp, arr[j], mode, complaints))
        {
            arr[j + 1] = arr[j] ;
            j-- ;
        }
        arr[j + 1] = temp ;
    }
}

inline void merge(int arr[] , int left , int mid , int right , int mode , Complaint complaints[])
{
    int temp[MAX_COMPLAINTS] ;
    int i = left , j = mid + 1 , k = 0 ;
    while(i <= mid && j <= right)
    {
        if(comes_before(arr[i], arr[j], mode, complaints))
            temp[k++] = arr[i++] ;
        else
            temp[k++] = arr[j++] ;
    }
    while(i <= mid)
        temp[k++] = arr[i++] ;
    while(j <= right)
        temp[k++] = arr[j++] ;

    for(int p = 0 ; p < k ; p++)
        arr[left + p] = temp[p] ;
}

inline void merge_sort(int arr[] , int left , int right , int mode , Complaint complaints[])
{
    if(left >= right)
        return ;
    int mid = (left + right) / 2 ;
    merge_sort(arr, left, mid, mode, complaints) ;
    merge_sort(arr, mid + 1, right, mode, complaints) ;
    merge(arr, left, mid, right, mode, complaints) ;
}

inline int binary_search(int arr[] , int n , int id , Complaint complaints[])
{
    int left = 0 , right = n - 1 ;
    while(left <= right)
    {
        int mid = (left + right) / 2 ;
        if(complaints[arr[mid]].id == id)
            return arr[mid] ;
        if(complaints[arr[mid]].id < id)
            left = mid + 1 ;
        else
            right = mid - 1 ;
    }
    return -1 ;
}

inline int linear_search(int n , int id , Complaint complaints[])
{
    for(int i = 0 ; i < n ; i++)
    {
        if(complaints[i].id == id)
            return i ;
    }
    return -1 ;
}

#endif
