#ifndef FILEHANDLING_H
#define FILEHANDLING_H

#include "Data.h"
#include <fstream>
#include <sstream>
#include <cstdlib>

// These are classroom demo files, not secure account storage.
void save_users(User users[] , int n)
{
    ofstream file("users.txt") ;
    for(int i = 0 ; i < n ; i++)
    {
        file << users[i].name << "|" << users[i].password << "|"
             << users[i].role << "|" << users[i].area << endl ;
    }
}

void load_users(User users[] , int &n)
{
    ifstream file("users.txt") ;
    if(!file)
        return ;
    string line ;
    while(getline(file , line) && n < MAX_USERS)
    {
        stringstream ss(line) ;
        string area ;
        User u ;
        if(getline(ss , u.name , '|') && getline(ss , u.password , '|') &&
           getline(ss , u.role , '|') && getline(ss , area))
        {
            if(u.name == "" || u.role == "")
                continue ;
            u.area = atoi(area.c_str()) ;
            if(u.area < 0 || u.area >= 8)
                continue ;
            users[n++] = u ;
        }
    }
}

void save_complaints(Complaint arr[] , int n)
{
    ofstream file("complaints.txt") ;
    for(int i = 0 ; i < n ; i++)
    {
        Complaint c = arr[i] ;
        file << c.id << "|" << c.citizen << "|" << c.category << "|"
             << c.area << "|" << c.severity << "|" << c.description << "|"
             << c.status << "|" << c.worker << "|" << c.reports << "|"
             << c.duplicate_of << endl ;
    }
}

void load_complaints(Complaint arr[] , int &n)
{
    ifstream file("complaints.txt") ;
    if(!file)
        return ;
    string line ;
    while(getline(file , line) && n < MAX_COMPLAINTS)
    {
        stringstream ss(line) ;
        string id , area , severity , reports , duplicate ;
        Complaint c ;
        if(getline(ss , id , '|') && getline(ss , c.citizen , '|') &&
           getline(ss , c.category , '|') && getline(ss , area , '|') &&
           getline(ss , severity , '|') && getline(ss , c.description , '|') &&
           getline(ss , c.status , '|') && getline(ss , c.worker , '|') &&
           getline(ss , reports , '|') && getline(ss , duplicate))
        {
            c.id = atoi(id.c_str()) ;
            c.area = atoi(area.c_str()) ;
            c.severity = atoi(severity.c_str()) ;
            c.reports = atoi(reports.c_str()) ;
            c.duplicate_of = atoi(duplicate.c_str()) ;
            if(c.id <= 0 || c.area < 0 || c.area >= 8 || c.severity < 1 || c.severity > 5)
                continue ;
            arr[n++] = c ;
        }
    }
}

#endif
