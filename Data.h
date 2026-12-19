#ifndef DATA_H
#define DATA_H

#include <iostream>
#include <string>
using namespace std ;

const int MAX_COMPLAINTS = 300 ;
const int MAX_USERS = 50 ;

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

struct Action
{
    int index ;
    Complaint old_complaint ;
} ;

#endif
