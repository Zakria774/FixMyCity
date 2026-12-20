#include <iostream>
#include <string>
#include <limits>
#include "Data.h"
#include "LinkedList.h"
#include "StackQueue.h"
#include "Tree.h"
#include "AVL.h"
#include "Graph.h"
#include "Hashing.h"
#include "Algorithms.h"
#include "FileHandling.h"

using namespace std ;

Complaint complaints[MAX_COMPLAINTS] ;
User users[MAX_USERS] ;
int total_complaints = 0 ;
int total_users = 0 ;
int next_id = 1001 ;
int last_worker = -1 ;

DoublyList history ;
ArrayStack undo_stack ;
HashTable id_hash ;
HashTable duplicate_hash ;
TreeNode *root = NULL ;
AVLNode *avl_root = NULL ;
Graph city ;

int read_number(string message)
{
    int val ;
    while(true)
    {
        cout << message ;
        if(cin >> val)
        {
            cin.ignore(10000 , '\n') ;
            return val ;
        }
        if(cin.eof())
            return -1 ;
        cin.clear() ;
        cin.ignore(10000 , '\n') ;
        cout << "Please enter a valid number.\n" ;
    }
}

string read_text(string message)
{
    string val ;
    cout << message ;
    getline(cin , val) ;
    for(int i = 0 ; i < (int)val.length() ; i++)
    {
        if(val[i] == '|')
            val[i] = '-' ;
    }
    return val ;
}

void save_all()
{
    save_users(users , total_users) ;
    save_complaints(complaints , total_complaints) ;
}

string area_name(int i)
{
    string names[] = {"City Hall", "Market", "University", "Hospital",
                      "Residential", "Bus Stop", "Industrial", "Park"} ;
    if(i < 0 || i >= 8)
        return "Unknown" ;
    return names[i] ;
}

void show_areas()
{
    for(int i = 0 ; i < 8 ; i++)
        cout << i << ". " << area_name(i) << endl ;
}

void build_city()
{
    city.add_edge(0 , 1) ;
    city.add_edge(0 , 2) ;
    city.add_edge(1 , 3) ;
    city.add_edge(1 , 4) ;
    city.add_edge(2 , 3) ;
    city.add_edge(2 , 5) ;
    city.add_edge(3 , 6) ;
    city.add_edge(4 , 5) ;
    city.add_edge(4 , 7) ;
    city.add_edge(5 , 6) ;
    city.add_edge(6 , 7) ;
}

int find_user(string name)
{
    for(int i = 0 ; i < total_users ; i++)
    {
        if(users[i].name == name)
            return i ;
    }
    return -1 ;
}

int find_complaint(int id)
{
    return id_hash.find(to_string(id)) ;
}

void rebuild_indexes()
{
    id_hash.clear() ;
    duplicate_hash.clear() ;
    history.clear() ;
    delete_tree(root) ;
    avl_delete_tree(avl_root) ;
    root = NULL ;
    avl_root = NULL ;

    for(int i = 0 ; i < total_complaints ; i++)
    {
        id_hash.insert(to_string(complaints[i].id) , i) ;
        root = insert(root , complaints[i].id) ;
        avl_root = avl_insert(avl_root , complaints[i].id) ;
        if(complaints[i].status == "Resolved")
            history.insert(complaints[i].id) ;
        if(complaints[i].duplicate_of == 0 && complaints[i].status != "Resolved")
            duplicate_hash.insert(duplicate_key(complaints[i]) , i) ;
    }
}

void update_linked(int master_id)
{
    int index = find_complaint(master_id) ;
    if(index == -1)
        return ;
    for(int i = 0 ; i < total_complaints ; i++)
    {
        if(complaints[i].duplicate_of == master_id)
        {
            if(complaints[index].status == "Resolved")
                complaints[i].status = "Resolved" ;
            else
                complaints[i].status = "Linked" ;
        }
    }
}

void print_complaint(Complaint c)
{
    cout << "\nID: " << c.id << " | Citizen: " << c.citizen << endl ;
    cout << "Category: " << c.category << " | Area: " << area_name(c.area) << endl ;
    cout << "Severity: " << c.severity << " | Status: " << c.status << endl ;
    cout << "Problem: " << c.description << endl ;
    if(c.duplicate_of != 0)
    {
        cout << "Linked to complaint: " << c.duplicate_of << endl ;
        int m = find_complaint(c.duplicate_of) ;
        if(m != -1)
            cout << "Main complaint status: " << complaints[m].status << endl ;
    }
    else
    {
        cout << "Reports: " << c.reports << " | Worker: " << c.worker << endl ;
    }
}

void register_citizen()
{
    if(total_users >= MAX_USERS)
    {
        cout << "User limit reached.\n" ;
        return ;
    }
    string name = read_text("Choose username: ") ;
    if(name == "" || find_user(name) != -1)
    {
        cout << "Invalid or already used username.\n" ;
        return ;
    }
    string password = read_text("Choose password: ") ;
    if(password == "")
    {
        cout << "Password cannot be empty.\n" ;
        return ;
    }
    users[total_users++] = {name , password , "Citizen" , 0} ;
    save_all() ;
    cout << "Citizen registered.\n" ;
}

void add_worker()
{
    if(total_users >= MAX_USERS)
    {
        cout << "User limit reached.\n" ;
        return ;
    }
    string name = read_text("Worker username: ") ;
    if(name == "" || find_user(name) != -1)
    {
        cout << "Invalid or already used username.\n" ;
        return ;
    }
    string password = read_text("Worker password: ") ;
    if(password == "")
        return ;
    show_areas() ;
    int area = read_number("Worker location (0-7): ") ;
    if(area < 0 || area >= 8)
    {
        cout << "Invalid location.\n" ;
        return ;
    }
    users[total_users++] = {name , password , "Worker" , area} ;
    save_all() ;
    cout << "Worker added.\n" ;
}

void submit_complaint(int user_index)
{
    if(total_complaints >= MAX_COMPLAINTS)
    {
        cout << "Complaint limit reached.\n" ;
        return ;
    }
    cout << "\n1. Road  2. Water  3. Garbage  4. Streetlight  5. Other\n" ;
    int type = read_number("Choose category: ") ;
    string categories[] = {"Road", "Water", "Garbage", "Streetlight", "Other"} ;
    if(type < 1 || type > 5)
    {
        cout << "Invalid category.\n" ;
        return ;
    }
    show_areas() ;
    int area = read_number("Area (0-7): ") ;
    int severity = read_number("Severity (1-5): ") ;
    string description = read_text("Describe the problem: ") ;
    if(area < 0 || area >= 8 || severity < 1 || severity > 5 || description == "")
    {
        cout << "Invalid complaint details.\n" ;
        return ;
    }
    Complaint c ;
    c.id = next_id++ ;
    c.citizen = users[user_index].name ;
    c.category = categories[type - 1] ;
    c.area = area ;
    c.severity = severity ;
    c.description = description ;
    c.status = "Submitted" ;
    c.worker = "None" ;
    c.reports = 1 ;
    c.duplicate_of = 0 ;

    int old = duplicate_hash.find(duplicate_key(c)) ;
    if(old != -1)
    {
        c.duplicate_of = complaints[old].id ;
        c.status = "Linked" ;
        complaints[old].reports++ ;
        if(c.severity > complaints[old].severity)
            complaints[old].severity = c.severity ;
        cout << "Possible duplicate: linked to complaint " << c.duplicate_of << endl ;
    }
    complaints[total_complaints++] = c ;
    rebuild_indexes() ;
    save_all() ;
    cout << "Complaint submitted. Your ID: " << c.id << endl ;
}

void my_complaints(int user_index)
{
    bool found = false ;
    for(int i = 0 ; i < total_complaints ; i++)
    {
        if(complaints[i].citizen == users[user_index].name)
        {
            print_complaint(complaints[i]) ;
            found = true ;
        }
    }
    if(!found)
        cout << "You have no complaints.\n" ;
}

void track_complaint(int user_index)
{
    int id = read_number("Complaint ID: ") ;
    int index = find_complaint(id) ;
    if(index == -1 || complaints[index].citizen != users[user_index].name)
    {
        cout << "Complaint not found in your account.\n" ;
        return ;
    }
    print_complaint(complaints[index]) ;
}

void notifications(int user_index)
{
    cout << "\nComplaint status updates:\n" ;
    my_complaints(user_index) ;
}

void view_all()
{
    if(total_complaints == 0)
        cout << "No complaints yet.\n" ;
    for(int i = 0 ; i < total_complaints ; i++)
        print_complaint(complaints[i]) ;
}

void review_next()
{
    LinkedQueue queue ;
    for(int i = 0 ; i < total_complaints ; i++)
    {
        if(complaints[i].status == "Submitted")
            queue.push(i) ;
    }
    int index ;
    if(!queue.pop(index))
    {
        cout << "No new complaints.\n" ;
        return ;
    }
    undo_stack.push(index , complaints[index]) ;
    complaints[index].status = "Pending" ;
    cout << "Reviewed complaint " << complaints[index].id << " (now Pending).\n" ;
    rebuild_indexes() ;
    save_all() ;
}

void show_sorted()
{
    if(total_complaints == 0)
    {
        cout << "No complaints yet.\n" ;
        return ;
    }

    cout << "\n1. Bubble Sort  2. Selection Sort  3. Insertion Sort\n" ;
    cout << "4. Merge Sort   5. Quick Sort\n" ;
    int choice = read_number("Choose sorting algorithm: ") ;
    if(choice < 1 || choice > 5)
    {
        cout << "Invalid choice.\n" ;
        return ;
    }

    int order[MAX_COMPLAINTS] ;
    for(int i = 0 ; i < total_complaints ; i++)
        order[i] = i ;

    if(choice == 1) bubble_sort(complaints , order , total_complaints) ;
    else if(choice == 2) selection_sort(complaints , order , total_complaints) ;
    else if(choice == 3) insertion_sort_priority(complaints , order , total_complaints) ;
    else if(choice == 4) merge_sort(complaints , order , total_complaints) ;
    else if(choice == 5) quick_sort(complaints , order , 0 , total_complaints - 1) ;

    cout << "\nComplaints sorted by priority (highest first):\n" ;
    for(int i = 0 ; i < total_complaints ; i++)
    {
        Complaint c = complaints[order[i]] ;
        if(c.duplicate_of == 0 && c.status != "Resolved")
            cout << "ID " << c.id << " | Score " << priority_score(c)
                 << " | " << c.status << " | " << c.category << endl ;
    }
}

void assign_next()
{
    int order[MAX_COMPLAINTS] ;
    for(int i = 0 ; i < total_complaints ; i++)
        order[i] = i ;
    bubble_sort(complaints , order , total_complaints) ;
    int index = -1 ;
    for(int i = 0 ; i < total_complaints ; i++)
    {
        if(complaints[order[i]].status == "Pending")
        {
            index = order[i] ;
            break ;
        }
    }
    if(index == -1)
    {
        cout << "No pending complaints. Review new reports first.\n" ;
        return ;
    }
    int worker = -1 ;
    for(int step = 1 ; step <= total_users ; step++)
    {
        int next = (last_worker + step) % total_users ;
        if(users[next].role == "Worker")
        {
            worker = next ;
            break ;
        }
    }
    if(worker == -1)
    {
        cout << "No workers available.\n" ;
        return ;
    }
    undo_stack.push(index , complaints[index]) ;
    complaints[index].status = "Assigned" ;
    complaints[index].worker = users[worker].name ;
    last_worker = worker ;
    cout << "Assigned complaint " << complaints[index].id << " to " << users[worker].name << endl ;
    rebuild_indexes() ;
    save_all() ;
}

void change_priority()
{
    int id = read_number("Complaint ID: ") ;
    int index = find_complaint(id) ;
    if(index == -1 || complaints[index].duplicate_of != 0 || complaints[index].status == "Resolved")
    {
        cout << "Cannot change this complaint.\n" ;
        return ;
    }
    int value = read_number("New severity (1-5): ") ;
    if(value < 1 || value > 5)
    {
        cout << "Invalid severity.\n" ;
        return ;
    }
    undo_stack.push(index , complaints[index]) ;
    complaints[index].severity = value ;
    rebuild_indexes() ;
    save_all() ;
    cout << "Severity updated.\n" ;
}

void search_menu()
{
    int id = read_number("Complaint ID: ") ;
    int index = find_complaint(id) ;
    int ids[MAX_COMPLAINTS] ;
    for(int i = 0 ; i < total_complaints ; i++)
        ids[i] = complaints[i].id ;
    insertion_sort(ids , total_complaints) ;
    cout << "Hash search: " << (index != -1 ? "Found" : "Not found") << endl ;
    cout << "BST search: " << (find(root , id) ? "Found" : "Not found") << endl ;
    cout << "AVL search: " << (avl_find(avl_root , id) ? "Found" : "Not found") << endl ;
    cout << "Linear search: " << (linear_search(complaints , total_complaints , id) != -1 ? "Found" : "Not found") << endl ;
    cout << "Binary search: " << (binary_search(ids , total_complaints , id) ? "Found" : "Not found") << endl ;
    if(index != -1)
        print_complaint(complaints[index]) ;
}

void undo_admin()
{
    Action a ;
    if(!undo_stack.pop(a))
    {
        cout << "Nothing to undo in this session.\n" ;
        return ;
    }
    complaints[a.index] = a.old_complaint ;
    update_linked(complaints[a.index].id) ;
    rebuild_indexes() ;
    save_all() ;
    cout << "Last admin change undone.\n" ;
}

void worker_jobs(int user_index)
{
    LinkedQueue queue ;
    for(int i = 0 ; i < total_complaints ; i++)
    {
        if(complaints[i].worker == users[user_index].name &&
           (complaints[i].status == "Assigned" || complaints[i].status == "In Progress"))
            queue.push(i) ;
    }
    int index ;
    bool found = false ;
    while(queue.pop(index))
    {
        print_complaint(complaints[index]) ;
        found = true ;
    }
    if(!found)
        cout << "No active jobs.\n" ;
}

void worker_route(int user_index)
{
    int id = read_number("Assigned complaint ID: ") ;
    int index = find_complaint(id) ;
    if(index == -1 || complaints[index].worker != users[user_index].name ||
       complaints[index].status == "Resolved")
    {
        cout << "This job is not assigned to you.\n" ;
        return ;
    }
    cout << "From " << area_name(users[user_index].area) << " to "
         << area_name(complaints[index].area) << endl ;
    city.route(users[user_index].area , complaints[index].area) ;
}

void update_job(int user_index , bool resolve)
{
    int id = read_number("Assigned complaint ID: ") ;
    int index = find_complaint(id) ;
    if(index == -1 || complaints[index].worker != users[user_index].name ||
       (complaints[index].status != "Assigned" && complaints[index].status != "In Progress"))
    {
        cout << "Job not found or not active.\n" ;
        return ;
    }
    if(resolve)
    {
        complaints[index].status = "Resolved" ;
        update_linked(complaints[index].id) ;
        cout << "Complaint resolved.\n" ;
    }
    else
    {
        complaints[index].status = "In Progress" ;
        cout << "Work started.\n" ;
    }
    rebuild_indexes() ;
    save_all() ;
}

void admin_stats()
{
    int submitted = 0 , pending = 0 , assigned = 0 , resolved = 0 , linked = 0 ;
    for(int i = 0 ; i < total_complaints ; i++)
    {
        if(complaints[i].duplicate_of != 0)
            linked++ ;
        if(complaints[i].status == "Submitted") submitted++ ;
        if(complaints[i].status == "Pending") pending++ ;
        if(complaints[i].status == "Assigned" || complaints[i].status == "In Progress") assigned++ ;
        if(complaints[i].status == "Resolved") resolved++ ;
    }
    cout << "Total: " << total_complaints << " | New: " << submitted
         << " | Pending: " << pending << " | Assigned: " << assigned
         << " | Resolved: " << resolved << " | Linked duplicates: " << linked << endl ;
}

void complexity_info()
{
    cout << "\nLinked queue push/pop: O(1)\n" ;
    cout << "Array stack push/pop: O(1)\n" ;
    cout << "Hash lookup: O(1) average; O(n) worst\n" ;
    cout << "BST search: O(h), worst case O(n)\n" ;
    cout << "AVL search/insert: O(log n)\n" ;
    cout << "Bubble / selection / insertion sort: O(n^2) worst\n" ;
    cout << "Merge sort: O(n log n) | Quick sort: O(n^2) worst\n" ;
    cout << "Linear search: O(n) | Binary search on sorted IDs: O(log n)\n" ;
    cout << "BFS / DFS with matrix: O(V^2)\n" ;
}

void citizen_menu(int user_index)
{
    while(true)
    {
        cout << "\n=== CITIZEN ===\n1. Submit complaint\n2. My complaints\n"
             << "3. Track complaint\n4. Status notifications\n5. Logout\n" ;
        int choice = read_number("Choice: ") ;
        if(choice == 1) submit_complaint(user_index) ;
        else if(choice == 2) my_complaints(user_index) ;
        else if(choice == 3) track_complaint(user_index) ;
        else if(choice == 4) notifications(user_index) ;
        else if(choice == 5 || choice == -1) return ;
        else cout << "Invalid choice.\n" ;
    }
}

void admin_menu()
{
    while(true)
    {
        cout << "\n=== ADMIN ===\n1. View complaints\n2. Review next new complaint\n"
             << "3. Assign highest-priority pending job\n4. Change severity\n"
             << "5. Sort by priority\n6. Search complaints\n7. Resolved history\n"
             << "8. City graph / BFS / DFS\n9. Undo last admin change\n"
             << "10. Add worker\n11. Dashboard\n12. Time complexity\n"
             << "13. AVL tree inorder\n14. Logout\n" ;
        int choice = read_number("Choice: ") ;
        if(choice == 1) view_all() ;
        else if(choice == 2) review_next() ;
        else if(choice == 3) assign_next() ;
        else if(choice == 4) change_priority() ;
        else if(choice == 5) show_sorted() ;
        else if(choice == 6) search_menu() ;
        else if(choice == 7) history.display() ;
        else if(choice == 8)
        {
            city.print() ;
            int start = read_number("Start area (0-7): ") ;
            city.BFS(start) ;
            city.DFS(start) ;
        }
        else if(choice == 9) undo_admin() ;
        else if(choice == 10) add_worker() ;
        else if(choice == 11) admin_stats() ;
        else if(choice == 12) complexity_info() ;
        else if(choice == 13)
        {
            cout << "AVL complaint IDs (inorder): " ;
            avl_inorder(avl_root) ;
            cout << "\nAVL height: " << avl_height(avl_root) << endl ;
        }
        else if(choice == 14 || choice == -1) return ;
        else cout << "Invalid choice.\n" ;
    }
}

void worker_menu(int user_index)
{
    while(true)
    {
        cout << "\n=== WORKER ===\n1. Assigned jobs\n2. Find route\n"
             << "3. Start work\n4. Mark resolved\n5. Logout\n" ;
        int choice = read_number("Choice: ") ;
        if(choice == 1) worker_jobs(user_index) ;
        else if(choice == 2) worker_route(user_index) ;
        else if(choice == 3) update_job(user_index , false) ;
        else if(choice == 4) update_job(user_index , true) ;
        else if(choice == 5 || choice == -1) return ;
        else cout << "Invalid choice.\n" ;
    }
}

void login()
{
    string name = read_text("Username: ") ;
    string password = read_text("Password: ") ;
    int index = find_user(name) ;
    if(index == -1 || users[index].password != password)
    {
        cout << "Incorrect username or password.\n" ;
        return ;
    }
    if(users[index].role == "Citizen") citizen_menu(index) ;
    else if(users[index].role == "Admin") admin_menu() ;
    else if(users[index].role == "Worker") worker_menu(index) ;
}

void setup()
{
    build_city() ;
    load_users(users , total_users) ;
    if(total_users == 0)
    {
        users[total_users++] = {"admin", "admin123", "Admin", 0} ;
        users[total_users++] = {"demo", "demo123", "Citizen", 4} ;
        users[total_users++] = {"worker1", "work123", "Worker", 0} ;
        users[total_users++] = {"worker2", "work123", "Worker", 3} ;
    }
    load_complaints(complaints , total_complaints) ;
    for(int i = 0 ; i < total_complaints ; i++)
    {
        if(complaints[i].id >= next_id)
            next_id = complaints[i].id + 1 ;
    }
    rebuild_indexes() ;
    save_all() ;
}

int main()
{
    setup() ;
    while(true)
    {
        cout << "\n========== FIXMYCITY ==========\n"
             << "1. Register as citizen\n2. Login\n3. Exit\n" ;
        int choice = read_number("Choice: ") ;
        if(choice == 1) register_citizen() ;
        else if(choice == 2) login() ;
        else if(choice == 3 || choice == -1) break ;
        else cout << "Invalid choice.\n" ;
    }
    delete_tree(root) ;
    avl_delete_tree(avl_root) ;
    cout << "Goodbye!\n" ;
    return 0 ;
}
