#ifndef HASHING_H
#define HASHING_H

#include "Data.h"
#include <cctype>

struct HashNode
{
    string key ;
    int value ;
    HashNode *next ;

    HashNode(string k , int v)
    {
        key = k ;
        value = v ;
        next = NULL ;
    }
} ;

class HashTable
{
    private :
        HashNode *table[101] ;

        int hash(string key)
        {
            unsigned int sum = 0 ;
            for(int i = 0 ; i < (int)key.length() ; i++)
                sum = (sum * 31 + (unsigned char)key[i]) % 101 ;
            return (int)sum ;
        }

    public :
        HashTable()
        {
            for(int i = 0 ; i < 101 ; i++)
                table[i] = NULL ;
        }

        void insert(string key , int val)
        {
            int pos = hash(key) ;
            HashNode *temp = table[pos] ;
            while(temp != NULL)
            {
                if(temp->key == key)
                {
                    temp->value = val ;
                    return ;
                }
                temp = temp->next ;
            }
            HashNode *n = new HashNode(key , val) ;
            n->next = table[pos] ;
            table[pos] = n ;
        }

        int find(string key)
        {
            int pos = hash(key) ;
            HashNode *temp = table[pos] ;
            while(temp != NULL)
            {
                if(temp->key == key)
                    return temp->value ;
                temp = temp->next ;
            }
            return -1 ;
        }

        void clear()
        {
            for(int i = 0 ; i < 101 ; i++)
            {
                while(table[i] != NULL)
                {
                    HashNode *temp = table[i] ;
                    table[i] = temp->next ;
                    delete temp ;
                }
            }
        }

        ~HashTable()
        {
            clear() ;
        }
} ;

string normalize(string s)
{
    string result = "" ;
    bool space = false ;
    for(int i = 0 ; i < (int)s.length() ; i++)
    {
        char ch = (char)tolower((unsigned char)s[i]) ;
        if(ch == ' ' || ch == '\t')
        {
            if(result != "")
                space = true ;
        }
        else
        {
            if(space)
                result += ' ' ;
            result += ch ;
            space = false ;
        }
    }
    return result ;
}

string duplicate_key(Complaint c)
{
    return to_string(c.area) + "_" + normalize(c.category) + "_" + normalize(c.description) ;
}

#endif
