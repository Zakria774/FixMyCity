// FixMyCity GUI (Windows). All logic still comes from main.cpp and your headers.
// Build: g++ gui.cpp -o FixMyCity.exe -mwindows -lcomctl32 -static
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include <sstream>
#include <vector>

#define main console_main      // keep main.cpp unchanged, skip its console main
#include "main.cpp"
#undef main

struct Field { const char *label ; char kind ; const char *options ; int base ; } ;
struct Act { const char *name ; vector<Field> fields ; void (*run)() ; } ;

const char *AREAS = "City Hall|Market|University|Hospital|Residential|Bus Stop|Industrial|Park" ;
int me = -1 ;
HWND win , table , output , title ;
HFONT font ;
vector<HWND> buttons , form , inputs ;
vector<Act> acts ;
int current = 0 ;

HWND make(const char *cls , const char *text , DWORD style , int x , int y , int w , int h , int id = 0)
{
    HWND c = CreateWindowExA(0 , cls , text , WS_CHILD | WS_VISIBLE | style , x , y , w , h ,
                             win , (HMENU)(INT_PTR)id , GetModuleHandle(NULL) , NULL) ;
    SendMessage(c , WM_SETFONT , (WPARAM)font , TRUE) ;
    return c ;
}

void show(string text)
{
    string out ;
    for(char ch : text)
    {
        if(ch == '\n') out += '\r' ;
        out += ch ;
    }
    SetWindowTextA(output , out.c_str()) ;
}

void refresh()
{
    ListView_DeleteAllItems(table) ;
    if(me == -1) return ;
    int row = 0 ;
    for(int i = 0 ; i < total_complaints ; i++)
    {
        Complaint c = complaints[i] ;
        if(users[me].role == "Citizen" && c.citizen != users[me].name) continue ;
        if(users[me].role == "Worker" && c.worker != users[me].name) continue ;
        string cells[] = {to_string(c.id) , c.citizen , c.category , area_name(c.area) ,
                          to_string(c.severity) , c.status , c.worker , to_string(c.reports) , c.description} ;
        LVITEMA item = {} ;
        item.mask = LVIF_TEXT ;
        item.iItem = row ;
        item.pszText = (LPSTR)cells[0].c_str() ;
        SendMessageA(table , LVM_INSERTITEMA , 0 , (LPARAM)&item) ;
        for(int k = 1 ; k < 9 ; k++)
        {
            item.iSubItem = k ;
            item.pszText = (LPSTR)cells[k].c_str() ;
            SendMessageA(table , LVM_SETITEMTEXTA , row , (LPARAM)&item) ;
        }
        row++ ;
    }
}

// Turns the form into the lines your functions expect from cin
string typed()
{
    string all ;
    for(size_t i = 0 ; i < inputs.size() ; i++)
    {
        Field f = acts[current].fields[i] ;
        if(f.kind == 'C')
            all += to_string((int)SendMessage(inputs[i] , CB_GETCURSEL , 0 , 0) + f.base) ;
        else
        {
            char buf[200] ;
            GetWindowTextA(inputs[i] , buf , 200) ;
            string s = buf ;
            if(f.kind == 'N' && s == "") s = "0" ;
            all += s ;
        }
        all += '\n' ;
    }
    return all ;
}

// Run the selected action with cin and cout redirected to the window
void execute()
{
    istringstream in(typed()) ;
    ostringstream out ;
    streambuf *old_in = cin.rdbuf(in.rdbuf()) ;
    streambuf *old_out = cout.rdbuf(out.rdbuf()) ;
    cin.clear() ;
    int before = me ;
    acts[current].run() ;
    cin.rdbuf(old_in) ;
    cout.rdbuf(old_out) ;
    // drop the console prompts, keep the results
    string text = out.str() ;
    const char *prompts[] = {"Choose username: " , "Choose password: " , "Worker username: " , "Worker password: " ,
        "Worker location (0-7): " , "Choose category: " , "Area (0-7): " , "Severity (1-5): " ,
        "Describe the problem: " , "Complaint ID: " , "Assigned complaint ID: " , "New severity (1-5): " ,
        "Choose sorting algorithm: " , "1. Road  2. Water  3. Garbage  4. Streetlight  5. Other\n" ,
        "1. Bubble Sort  2. Selection Sort  3. Insertion Sort\n" , "4. Merge Sort   5. Quick Sort\n"} ;
    for(const char *p : prompts)
    {
        size_t at ;
        while((at = text.find(p)) != string::npos) text.erase(at , string(p).size()) ;
    }
    for(int i = 0 ; i < 8 ; i++)
    {
        string line = to_string(i) + ". " + area_name(i) + "\n" ;
        size_t at = text.find(line) ;
        if(at != string::npos) text.erase(at , line.size()) ;
    }
    if(me == before)
    {
        show(text) ;
        refresh() ;
    }
}

void select(int n)
{
    current = n ;
    for(HWND h : form) DestroyWindow(h) ;
    form.clear() ;
    inputs.clear() ;
    int x = 190 ;
    for(Field f : acts[n].fields)
    {
        form.push_back(make("STATIC" , f.label , 0 , x , 45 , 150 , 18)) ;
        HWND c ;
        if(f.kind == 'C')
        {
            c = make("COMBOBOX" , "" , CBS_DROPDOWNLIST | WS_TABSTOP | WS_VSCROLL , x , 65 , 150 , 220) ;
            stringstream ss(f.options) ;
            string o ;
            while(getline(ss , o , '|')) SendMessageA(c , CB_ADDSTRING , 0 , (LPARAM)o.c_str()) ;
            SendMessage(c , CB_SETCURSEL , 0 , 0) ;
        }
        else
        {
            DWORD extra = f.kind == 'P' ? ES_PASSWORD : f.kind == 'N' ? ES_NUMBER : 0 ;
            c = make("EDIT" , "" , WS_BORDER | WS_TABSTOP | ES_AUTOHSCROLL | extra , x , 65 , 150 , 24) ;
            SendMessage(c , EM_SETLIMITTEXT , 150 , 0) ;
        }
        form.push_back(c) ;
        inputs.push_back(c) ;
        x += 160 ;
    }
    if(!inputs.empty())
    {
        form.push_back(make("BUTTON" , acts[n].name , BS_DEFPUSHBUTTON | WS_TABSTOP , x , 64 , 140 , 27 , IDOK)) ;
        SetFocus(inputs[0]) ;
        show("") ;
    }
    else execute() ;
}

void build_screen() ;

void do_login()
{
    string name = read_text("") , password = read_text("") ;
    int i = find_user(name) ;
    if(i == -1 || users[i].password != password)
    {
        cout << "Incorrect username or password.\n" ;
        return ;
    }
    me = i ;
    PostMessage(win , WM_APP , 0 , 0) ;   // rebuild the screen after this returns
}

void graph_view()
{
    int start = read_number("") ;
    city.print() ;
    city.BFS(start) ;
    city.DFS(start) ;
}

void build_screen()
{
    for(HWND h : buttons) DestroyWindow(h) ;
    buttons.clear() ;
    Field id = {"Complaint ID" , 'N' , "" , 0} , user = {"Username" , 'T' , "" , 0} ,
          pass = {"Password" , 'P' , "" , 0} , area = {"Area" , 'C' , AREAS , 0} ,
          sev = {"Severity" , 'C' , "1|2|3|4|5" , 1} ;
    string role = me == -1 ? "" : users[me].role ;
    if(role == "")
        acts = { {"Login" , {user , pass} , do_login} ,
                 {"Register" , {user , pass} , register_citizen} } ;
    else if(role == "Citizen")
        acts = { {"Submit complaint" , {{"Category" , 'C' , "Road|Water|Garbage|Streetlight|Other" , 1} , area , sev ,
                    {"Description" , 'T' , "" , 0}} , []{ submit_complaint(me) ; }} ,
                 {"My complaints" , {} , []{ my_complaints(me) ; }} ,
                 {"Track complaint" , {id} , []{ track_complaint(me) ; }} ,
                 {"Notifications" , {} , []{ notifications(me) ; }} } ;
    else if(role == "Admin")
        acts = { {"View complaints" , {} , view_all} , {"Review next" , {} , review_next} ,
                 {"Assign job" , {} , assign_next} , {"Change severity" , {id , sev} , change_priority} ,
                 {"Sort by priority" , {{"Algorithm" , 'C' , "Bubble|Selection|Insertion|Merge|Quick" , 1}} , show_sorted} ,
                 {"Search" , {id} , search_menu} , {"Resolved history" , {} , []{ history.display() ; }} ,
                 {"City graph" , {{"Start area" , 'C' , AREAS , 0}} , graph_view} ,
                 {"Undo last change" , {} , undo_admin} ,
                 {"Add worker" , {user , pass , area} , add_worker} , {"Dashboard" , {} , admin_stats} ,
                 {"Time complexity" , {} , complexity_info} ,
                 {"AVL inorder" , {} , []{ avl_inorder(avl_root) ; cout << "\nAVL height: " << avl_height(avl_root) ; }} } ;
    else
        acts = { {"Assigned jobs" , {} , []{ worker_jobs(me) ; }} ,
                 {"Find route" , {id} , []{ worker_route(me) ; }} ,
                 {"Start work" , {id} , []{ update_job(me , false) ; }} ,
                 {"Mark resolved" , {id} , []{ update_job(me , true) ; }} } ;

    int y = 45 ;
    for(size_t i = 0 ; i < acts.size() ; i++ , y += 34)
        buttons.push_back(make("BUTTON" , acts[i].name , WS_TABSTOP , 10 , y , 165 , 30 , 100 + i)) ;
    if(me != -1)
        buttons.push_back(make("BUTTON" , "Logout" , WS_TABSTOP , 10 , y + 10 , 165 , 30 , 99)) ;
    string head = me == -1 ? "FixMyCity" : "FixMyCity  -  " + users[me].name + " (" + role + ")" ;
    SetWindowTextA(title , head.c_str()) ;
    ShowWindow(table , me == -1 ? SW_HIDE : SW_SHOW) ;
    select(0) ;
    refresh() ;
}

LRESULT CALLBACK proc(HWND h , UINT msg , WPARAM wp , LPARAM lp)
{
    if(msg == WM_COMMAND && HIWORD(wp) == BN_CLICKED)
    {
        int id = LOWORD(wp) ;
        if(id == IDOK && !inputs.empty()) execute() ;
        else if(id == 99) { me = -1 ; build_screen() ; }
        else if(id >= 100) select(id - 100) ;
    }
    else if(msg == WM_APP) build_screen() ;
    else if(msg == WM_NOTIFY && ((NMHDR*)lp)->code == NM_CLICK && ((NMHDR*)lp)->hwndFrom == table)
    {
        // clicking a row copies its ID into the form
        int row = ((NMITEMACTIVATE*)lp)->iItem ;
        if(row < 0) return 0 ;
        char buf[20] = "" ;
        LVITEMA item = {} ;
        item.pszText = buf ;
        item.cchTextMax = 20 ;
        SendMessageA(table , LVM_GETITEMTEXTA , row , (LPARAM)&item) ;
        for(size_t i = 0 ; i < inputs.size() ; i++)
            if(string(acts[current].fields[i].label) == "Complaint ID") SetWindowTextA(inputs[i] , buf) ;
    }
    else if(msg == WM_DESTROY) PostQuitMessage(0) ;
    else return DefWindowProcA(h , msg , wp , lp) ;
    return 0 ;
}

int WINAPI WinMain(HINSTANCE inst , HINSTANCE , LPSTR , int)
{
    INITCOMMONCONTROLSEX icc = {sizeof(icc) , ICC_LISTVIEW_CLASSES} ;
    InitCommonControlsEx(&icc) ;
    WNDCLASSA wc = {} ;
    wc.lpfnWndProc = proc ;
    wc.hInstance = inst ;
    wc.lpszClassName = "FixMyCity" ;
    wc.hCursor = LoadCursor(NULL , IDC_ARROW) ;
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1) ;
    RegisterClassA(&wc) ;
    win = CreateWindowA("FixMyCity" , "FixMyCity" , WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX ,
                        CW_USEDEFAULT , CW_USEDEFAULT , 1020 , 610 , NULL , NULL , inst , NULL) ;
    font = CreateFontA(-15 , 0 , 0 , 0 , FW_NORMAL , 0 , 0 , 0 , 0 , 0 , 0 , 0 , 0 , "Segoe UI") ;
    title = make("STATIC" , "" , 0 , 10 , 12 , 600 , 22) ;
    table = make(WC_LISTVIEWA , "" , WS_BORDER | LVS_REPORT | LVS_SINGLESEL , 190 , 105 , 805 , 230) ;
    ListView_SetExtendedListViewStyle(table , LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES) ;
    const char *cols[] = {"ID" , "Citizen" , "Category" , "Area" , "Severity" , "Status" , "Worker" , "Reports" , "Description"} ;
    int widths[] = {50 , 80 , 85 , 90 , 60 , 80 , 80 , 60 , 215} ;
    for(int i = 0 ; i < 9 ; i++)
    {
        LVCOLUMNA col = {} ;
        col.mask = LVCF_TEXT | LVCF_WIDTH ;
        col.cx = widths[i] ;
        col.pszText = (LPSTR)cols[i] ;
        SendMessageA(table , LVM_INSERTCOLUMNA , i , (LPARAM)&col) ;
    }
    output = make("EDIT" , "" , WS_BORDER | ES_MULTILINE | ES_READONLY | WS_VSCROLL , 190 , 345 , 805 , 215) ;
    setup() ;
    build_screen() ;
    ShowWindow(win , SW_SHOW) ;
    MSG m ;
    while(GetMessage(&m , NULL , 0 , 0) > 0)
    {
        if(!IsDialogMessage(win , &m))
        {
            TranslateMessage(&m) ;
            DispatchMessage(&m) ;
        }
    }
    return 0 ;
}
