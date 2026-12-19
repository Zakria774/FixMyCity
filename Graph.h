#ifndef GRAPH_H
#define GRAPH_H

#include "StackQueue.h"

class Graph
{
    private :
        int matrix[8][8] ;

        void dfs_visit(int u , bool visited[])
        {
            visited[u] = true ;
            cout << u << " " ;
            for(int i = 0 ; i < 8 ; i++)
            {
                if(matrix[u][i] == 1 && visited[i] == false)
                    dfs_visit(i , visited) ;
            }
        }

    public :
        Graph()
        {
            for(int i = 0 ; i < 8 ; i++)
            {
                for(int j = 0 ; j < 8 ; j++)
                    matrix[i][j] = 0 ;
            }
        }

        void add_edge(int u , int v)
        {
            if(u < 0 || u >= 8 || v < 0 || v >= 8)
                return ;
            matrix[u][v] = 1 ;
            matrix[v][u] = 1 ;
        }

        void print()
        {
            cout << "City connections:\n" ;
            for(int i = 0 ; i < 8 ; i++)
            {
                cout << i << " : " ;
                for(int j = 0 ; j < 8 ; j++)
                {
                    if(matrix[i][j] == 1)
                        cout << j << " " ;
                }
                cout << endl ;
            }
        }

        void BFS(int start)
        {
            if(start < 0 || start >= 8)
                return ;
            bool visited[8] = {false} ;
            LinkedQueue queue ;
            queue.push(start) ;
            visited[start] = true ;
            int current ;
            cout << "BFS: " ;
            while(queue.pop(current))
            {
                cout << current << " " ;
                for(int i = 0 ; i < 8 ; i++)
                {
                    if(matrix[current][i] == 1 && visited[i] == false)
                    {
                        visited[i] = true ;
                        queue.push(i) ;
                    }
                }
            }
            cout << endl ;
        }

        void DFS(int start)
        {
            if(start < 0 || start >= 8)
                return ;
            bool visited[8] = {false} ;
            cout << "DFS: " ;
            dfs_visit(start , visited) ;
            cout << endl ;
        }

        void route(int start , int end)
        {
            if(start < 0 || start >= 8 || end < 0 || end >= 8)
            {
                cout << "Invalid location.\n" ;
                return ;
            }
            bool visited[8] = {false} ;
            int parent[8] ;
            for(int i = 0 ; i < 8 ; i++)
                parent[i] = -1 ;
            LinkedQueue queue ;
            queue.push(start) ;
            visited[start] = true ;
            int current ;
            while(queue.pop(current))
            {
                if(current == end)
                    break ;
                for(int i = 0 ; i < 8 ; i++)
                {
                    if(matrix[current][i] == 1 && visited[i] == false)
                    {
                        visited[i] = true ;
                        parent[i] = current ;
                        queue.push(i) ;
                    }
                }
            }
            if(visited[end] == false)
            {
                cout << "No route found.\n" ;
                return ;
            }
            int path[8] ;
            int n = 0 ;
            int place = end ;
            while(place != -1)
            {
                path[n++] = place ;
                place = parent[place] ;
            }
            cout << "Route (minimum number of roads): " ;
            for(int i = n - 1 ; i >= 0 ; i--)
            {
                cout << path[i] ;
                if(i > 0)
                    cout << " -> " ;
            }
            cout << "\nNumber of roads: " << n - 1 << endl ;
        }
} ;

#endif
