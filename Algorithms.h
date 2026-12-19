#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "Data.h"

int priority_score(Complaint c)
{
    return c.severity * 10 + c.reports * 5 ;
}

// Return true if complaint a should come before complaint b.
bool higher_priority(Complaint complaints[] , int a , int b)
{
    int score1 = priority_score(complaints[a]) ;
    int score2 = priority_score(complaints[b]) ;

    if(score1 != score2)
        return score1 > score2 ;
    return complaints[a].id < complaints[b].id ;
}

// Bubble sort: highest priority first.
void bubble_sort(Complaint complaints[] , int order[] , int n)
{
    for(int i = 0 ; i < n - 1 ; i++)
    {
        for(int j = 0 ; j < n - i - 1 ; j++)
        {
            if(higher_priority(complaints , order[j + 1] , order[j]))
            {
                int temp = order[j] ;
                order[j] = order[j + 1] ;
                order[j + 1] = temp ;
            }
        }
    }
}

// Selection sort: select the highest-priority complaint each time.
void selection_sort(Complaint complaints[] , int order[] , int n)
{
    for(int i = 0 ; i < n - 1 ; i++)
    {
        int best = i ;
        for(int j = i + 1 ; j < n ; j++)
        {
            if(higher_priority(complaints , order[j] , order[best]))
                best = j ;
        }
        int temp = order[i] ;
        order[i] = order[best] ;
        order[best] = temp ;
    }
}

// Insertion sort for priority-based complaint lists.
void insertion_sort_priority(Complaint complaints[] , int order[] , int n)
{
    for(int i = 1 ; i < n ; i++)
    {
        int val = order[i] ;
        int j = i - 1 ;
        while(j >= 0 && higher_priority(complaints , val , order[j]))
        {
            order[j + 1] = order[j] ;
            j-- ;
        }
        order[j + 1] = val ;
    }
}

void merge_parts(Complaint complaints[] , int order[] , int temp[] , int left , int mid , int right)
{
    int i = left , j = mid + 1 , k = left ;
    while(i <= mid && j <= right)
    {
        if(higher_priority(complaints , order[i] , order[j]))
            temp[k++] = order[i++] ;
        else
            temp[k++] = order[j++] ;
    }
    while(i <= mid)
        temp[k++] = order[i++] ;
    while(j <= right)
        temp[k++] = order[j++] ;
    for(int x = left ; x <= right ; x++)
        order[x] = temp[x] ;
}

void merge_sort_part(Complaint complaints[] , int order[] , int temp[] , int left , int right)
{
    if(left >= right)
        return ;
    int mid = (left + right) / 2 ;
    merge_sort_part(complaints , order , temp , left , mid) ;
    merge_sort_part(complaints , order , temp , mid + 1 , right) ;
    merge_parts(complaints , order , temp , left , mid , right) ;
}

// Merge sort uses recursion.
void merge_sort(Complaint complaints[] , int order[] , int n)
{
    int temp[MAX_COMPLAINTS] ;
    if(n > 0)
        merge_sort_part(complaints , order , temp , 0 , n - 1) ;
}

int quick_partition(Complaint complaints[] , int order[] , int low , int high)
{
    int pivot = order[high] ;
    int i = low - 1 ;
    for(int j = low ; j < high ; j++)
    {
        if(higher_priority(complaints , order[j] , pivot))
        {
            i++ ;
            int temp = order[i] ;
            order[i] = order[j] ;
            order[j] = temp ;
        }
    }
    int temp = order[i + 1] ;
    order[i + 1] = order[high] ;
    order[high] = temp ;
    return i + 1 ;
}

// Quick sort also uses recursion.
void quick_sort(Complaint complaints[] , int order[] , int low , int high)
{
    if(low >= high)
        return ;
    int p = quick_partition(complaints , order , low , high) ;
    quick_sort(complaints , order , low , p - 1) ;
    quick_sort(complaints , order , p + 1 , high) ;
}

// Insertion sort IDs for binary search.
void insertion_sort(int arr[] , int n)
{
    for(int i = 1 ; i < n ; i++)
    {
        int val = arr[i] ;
        int j = i - 1 ;
        while(j >= 0 && arr[j] > val)
        {
            arr[j + 1] = arr[j] ;
            j-- ;
        }
        arr[j + 1] = val ;
    }
}

int linear_search(Complaint complaints[] , int n , int id)
{
    for(int i = 0 ; i < n ; i++)
    {
        if(complaints[i].id == id)
            return i ;
    }
    return -1 ;
}

bool binary_search(int arr[] , int n , int val)
{
    int start = 0 ;
    int end = n - 1 ;
    while(start <= end)
    {
        int mid = (start + end) / 2 ;
        if(arr[mid] == val)
            return true ;
        if(val < arr[mid])
            end = mid - 1 ;
        else
            start = mid + 1 ;
    }
    return false ;
}

#endif
