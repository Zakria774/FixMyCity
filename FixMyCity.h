#pragma once
#include <iostream>
#include <queue>
#include <stack>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std ;

struct Complaint
{
    int id;
    string citizen;
    int area;
    string type;
    int priority;
    string details;
    string status;
    string worker;
    int reports;
};

struct Node 
{
    Complaint data;
    Node* next;
    Node(const Complaint& c) : data(c), next(nullptr) {}
};

class FixMyCity 
{
    Node* head = nullptr;
    unordered_map<int, Node*> ids;
    queue<int> newReports;
    struct Change 
    {
        int id;
        string status;
        string worker;
    };
    stack<Change> history;
    vector<vector<pair<int, int>>> roads;
    int nextId = 1;
    int nextWorker = 0;

    void addNode(const Complaint& c);
    void addRoad(int a, int b, int km);
    void load();
    void save() const;
    void route(int destination) const;

public:
    FixMyCity();
    ~FixMyCity();
    FixMyCity(const FixMyCity&) = delete;
    FixMyCity& operator=(const FixMyCity&) = delete;

    static const vector<string>& areas();
    static const vector<string>& types();
    static const vector<string>& workers();

    int submit(const string& citizen, int area, const string& type,int priority, const std::string& details);
    void showAll(const string& citizen = "", const string& worker = "") const;
    void track(int id) const;
    void reviewNext();
    void showPriorities() const;
    void assignWorker();
    void resolve(int id, const string& worker);
    void workerRoute(int id, const string& worker) const;
    void undo();
};
