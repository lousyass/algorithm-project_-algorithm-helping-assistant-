#include<bits/stdc++.h>
#include<windows.h>//header
using namespace std;

#define total 100000.0
#define RESET      "\x1b[0m"
#define RED        "\x1b[31m"
#define GREEN      "\x1b[32m"
#define YELLOW     "\x1b[33m"
#define BLUE       "\x1b[34m"
#define MAGENTA    "\x1b[35m" //colour code for ascii
#define CYAN       "\x1b[36m"
#define WHITE      "\x1b[37m"
#define BOLDWHITE  "\x1b[1;37m"
#define BOLDGREEN  "\x1b[1;32m"
#define BOLDRED    "\x1b[1;31m"

vector<int> v;//sorting ta store korar jonne

string a;
string b; // this is for the lcs, two strings name
string lcs = ""; // answer rakha r string 

vector<vector<int>> dp;//lcs er table store korar jonne

const int ROWS = 10;
const int COLS = 20;//for the grid boundary

char grid[ROWS][COLS];//grid string 2d

struct Node {
    int r, c;
};

int dr[] = {1, -1, 0, 0};//movement path for the algo
int dc[] = {0, 0, 1, -1};

void mainpage(){ // fixed spacing
    printf(BOLDWHITE "----------------------------------\n" RESET);
    printf(BOLDWHITE "|  " BOLDGREEN "ALGORITHM LEARNING ASSISTANT" BOLDWHITE "  |\n" RESET);
    printf(BOLDWHITE "----------------------------------\n" RESET);
    printf(BOLDWHITE "|                                |\n" RESET);
    printf(BOLDWHITE "|  1. SORTING       2. L.C.S     |\n" RESET);
    printf(BOLDWHITE "|  3. BFS           " RED "0. EXIT" BOLDWHITE "      |\n" RESET);
    printf(BOLDWHITE "|                                |\n" RESET);
    printf(BOLDWHITE "----------------------------------\n" RESET);
}

void exit_page2(){
    printf("\n--------------------------------\n");
    printf("| 1. RETURN TO MAIN PAGE       |\n"); 
    printf("| "RED"0. EXIT""                      "RESET"|\n");
    printf("--------------------------------\n");
}

void exit_page(){//spacing done
    printf("\n--------------------------------\n");
    printf("| 1. RETURN TO MAIN PAGE       |\n"); 
    printf("| "GREEN"2. INSTRUCTIONS"RESET"              |\n"); 
    printf("| "RED"0. EXIT""                      "RESET"|\n");
    printf("--------------------------------\n");
}

void lastpage(){
    printf(BOLDWHITE"\n--------------------------------\n"RESET);
    printf("|          "MAGENTA"THANK YOU"RESET"           |\n");    
    printf("|              "MAGENTA"XD"RESET"              |\n");
    printf(BOLDWHITE"--------------------------------\n"RESET);
}

void instruction_sort(){ // prints the instructions for sort

    printf("\n");
    printf(BOLDWHITE "--------------------------------------------\n" RESET);
    printf(BOLDWHITE "|             " BOLDGREEN "SORTING INSTRUCTIONS" BOLDWHITE "         |\n" RESET);
    printf(BOLDWHITE "--------------------------------------------\n" RESET);
    printf(BOLDWHITE "| 1. Repeatedly compares adjacent elements |\n" RESET);
    printf(BOLDWHITE "| 2. Swaps if they are in wrong order      |\n" RESET);
    printf(BOLDWHITE "| 3. Largest element moves to the end      |\n" RESET);
    printf(BOLDWHITE "| 4. Repeat until array is sorted          |\n" RESET);
    printf(BOLDWHITE "| 5. Time Complexity: O(n^2)               |\n" RESET);
    printf(BOLDWHITE "--------------------------------------------\n" RESET);
}

void instruction_lcs(){ // prints the instructions for LCS

    printf("\n");
    printf(BOLDWHITE "--------------------------------------------\n" RESET);
    printf(BOLDWHITE "|             " BOLDGREEN "LCS INSTRUCTIONS" BOLDWHITE "             |\n" RESET);
    printf(BOLDWHITE "--------------------------------------------\n" RESET);
    printf(BOLDWHITE "| 1. Finds longest common sequence         |\n" RESET);
    printf(BOLDWHITE "| 2. Order matters, continuity not needed  |\n" RESET);
    printf(BOLDWHITE "| 3. Uses a 2D DP table                    |\n" RESET);
    printf(BOLDWHITE "| 4. Match -> diagonal +1                  |\n" RESET);
    printf(BOLDWHITE "| 5. No match -> max of top or left        |\n" RESET);
    printf(BOLDWHITE "| 6. Time Complexity: O(n x m)             |\n" RESET);
    printf(BOLDWHITE "--------------------------------------------\n" RESET);
}

void instruction_bfs(){
    printf("\n");
    printf(BOLDWHITE "-------------------------------------------\n" RESET);
    printf(BOLDWHITE "|            " BOLDGREEN "BFS INSTRUCTIONS" BOLDWHITE "             |\n" RESET);
    printf(BOLDWHITE "-------------------------------------------\n" RESET);
    printf(BOLDWHITE "| 1. Explores nodes level by level        |\n" RESET);
    printf(BOLDWHITE "| 2. Uses a queue (FIFO structure)        |\n" RESET);
    printf(BOLDWHITE "| 3. Finds shortest path in grid          |\n" RESET);
    printf(BOLDWHITE "| 4. Moves in 4 directions (U,D,L,R)      |\n" RESET);
    printf(BOLDWHITE "| 5. Avoids walls and visited cells       |\n" RESET);
    printf(BOLDWHITE "| 6. Backtracks to build final path       |\n" RESET);
    printf(BOLDWHITE "| 7. Time Complexity: O(V + E)            |\n" RESET);
    printf(BOLDWHITE "-------------------------------------------\n" RESET);
}

void sorting_ui_start(){
    printf("\n");
    printf(BOLDWHITE"------------------------------------------\n"RESET);
    printf(BOLDWHITE"|            "BOLDGREEN"SORTING ITERATIONS"RESET BOLDWHITE"          |\n"RESET);
    printf(BOLDWHITE"------------------------------------------\n"RESET);
}

void bfs_uni_start(){
    printf("\n");
    printf(BOLDWHITE"-------------------------------------------\n"RESET);
    printf(BOLDWHITE"|             "BOLDGREEN"BFS PATH FINDING"RESET BOLDWHITE"            |\n"RESET);
    printf(BOLDWHITE"-------------------------------------------"RESET);
}

void lcs_ui_start(){
    printf("\n");
    printf(BOLDWHITE"------------------------------------------\n"RESET);
    printf(BOLDWHITE"|           "BOLDGREEN"BUILDING LCS TABLE"RESET BOLDWHITE"           |\n"RESET);
    printf(BOLDWHITE"------------------------------------------\n"RESET);
}

void unvalid_ui(){
    printf("\n");
    printf(BOLDRED "------------------------------------------\n" RESET);
    printf(BOLDWHITE "|" BOLDRED "ENTER PROPER OPTION (1//2//3//0)" RESET BOLDWHITE "        |\n" RESET);
    printf(BOLDRED "------------------------------------------\n" RESET);

}

void back_tracking(){
    cout<<endl<<BLUE<<"BACK TRACKING : "<<RESET;
}

void final_lcs(){//lcs final answer
    cout<<endl;
    cout<<BOLDGREEN<<"LONGEST COMMON SUBSEQUENCE : "<<RESET<< CYAN<<lcs<<endl<<RESET;
    lcs.clear();
}

void print_index(int n) {//spacing is okay
    cout<<endl<< CYAN << "Index -> ";
    for (int i = 0; i < n; i++) {
        cout << setw(4) << i;
    }
    cout << RESET << endl;
}

void print_step(int step, int idx1 = -1, int idx2 = -1, bool final = false) {//indexing is okay
    cout << "Step " << setw(2) << step << ": ";

    for (int i = 0; i < v.size(); i++) {

        if (final) {
            cout << GREEN << setw(4) << v[i] << RESET;
        }
        else if (i == idx1 || i == idx2) {
            cout << RED << setw(4) << v[i] << RESET;
        }
        else {
            cout << setw(4) << v[i];
        }
    }
    cout << endl;
}

void print_dp(int ci = -1, int cj = -1, bool isMatch = false) {
    int n = a.size();
    int m = b.size();

    
    cout << "\n   ";
    cout << "0 ";
    for (int j = 0; j < m; j++) { // side er string ta 
        cout << b[j] << " ";
    }
    cout << "\n";

    for (int i = 0; i <= n; i++) {

        if (i == 0) cout << "0 ";
        else cout << a[i-1] << " ";

        for (int j = 0; j <= m; j++) { // lomba string printing ta 

            cout << "|";

            if (i == ci && j == cj) {
                if (isMatch)
                    cout << GREEN << dp[i][j] << RESET;
                else
                    cout << YELLOW << dp[i][j] << RESET;
            }
            else {
                cout << dp[i][j];
            }
        }
        cout << "|\n";
    }
}

void printGrid() { // for printing the grid in bfs
    system("cls");
    bfs_uni_start();
    cout<<endl;

    for (int i = 0; i < ROWS; i++) {
        cout << "| ";
        for (int j = 0; j < COLS; j++) {

            if (grid[i][j] == 'S') cout << GREEN << grid[i][j] << RESET << " ";
            else if (grid[i][j] == 'E') cout << RED << grid[i][j] << RESET << " ";
            else if (grid[i][j] == '*') cout << CYAN << grid[i][j] << RESET << " ";
            else if (grid[i][j] == '.') cout << WHITE << grid[i][j] << RESET << " ";
            else cout << grid[i][j] << " ";
        }
        cout << "|\n";
    }
}

void lcs_input(){ // this is to take the input for the lcs strings
     

    cout<<BLUE<<"Enter first string: " << RESET;
    cin>>b;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');//ignores the newline

    cout << BLUE << "Enter second string: " << RESET;
    cin>>a;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');//ignores the newline
}

void sort_input(){ 
    cout<<BLUE<<"ENTER ARREY SIZE : "<<RESET;
    int n;
    cin>>n;
    cout<<BLUE<<"ENTER ARREY ELEMENTS : "<<RESET;
    for(int i =0;i<n;i++){
        int x;
        cin>>x;
        v.push_back(x);
    }
}

void bubble_sort() {
    int n = v.size();
    int step = 0;

    sorting_ui_start();

    print_index(n);
    print_step(step++); // Step 0 (initial)

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (v[j] > v[j + 1]) {
                swap(v[j], v[j + 1]);
                
                print_step(step++, j, j + 1);// sudhu swap hoile print korbe
                Sleep(300);
            }
        }
    }

    print_step(step++, -1, -1, true);// sorting final hoile all green print 
}

void lcs_table_build(){ //this kinda does all the work, it first makes the table per int and also print it with the same time 

    int n = a.size();
    int m = b.size();

    dp.assign(n+1, vector<int>(m+1, 0)); // setting the score to zero 
    lcs_ui_start();

    for (int i = 1; i <= n; i++) {

        for (int j = 1; j <= m; j++) {

            if (a[i-1] == b[j-1]) {
                dp[i][j] = dp[i-1][j-1] + 1;
            }
            else {
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
            }
        }

    system("cls");     //clears the color stuff
    lcs_ui_start();             // redraw header
    print_dp(i, m, false);      // show full row done
    Sleep(300);

    }
}

void get_lcs(){ // its main work is to back track and print the backtracking one, but not the answer

    lcs.clear();

    int i = a.size();
    int j = b.size();

    back_tracking();

    while (i > 0 && j > 0) {
        if (a[i-1] == b[j-1]) {
            lcs += a[i-1];
            cout<<a[i-1]<<" ";
            i--;
            j--;
        }
        else if (dp[i-1][j] > dp[i][j-1]) {
            i--;
        }
        else {
            j--;
        }
    }

    reverse(lcs.begin(), lcs.end());
    final_lcs();
}

void reset_grid(){ //before taking any input it clears the grid line
    for (int i = 0; i < ROWS; i++){
        for (int j = 0; j < COLS; j++){
            grid[i][j] = ' ';
        }
    }
}

bool valid(int r, int c) {
    return r >= 0 && r < ROWS && c >= 0 && c < COLS && grid[r][c] != '#';
}
//counts the bfs
void bfs(Node start, Node end) {

    queue<Node> q;
    map<pair<int,int>, pair<int,int>> parent;
    bool visited[ROWS][COLS] = {false};

    q.push(start);
    visited[start.r][start.c] = true;

    while (!q.empty()) {
        Node cur = q.front();
        q.pop();

        if (grid[cur.r][cur.c] != 'S' && grid[cur.r][cur.c] != 'E')
            grid[cur.r][cur.c] = '.';

        printGrid();
        Sleep(80);

        if (cur.r == end.r && cur.c == end.c) break;

        for (int i = 0; i < 4; i++) {
            int nr = cur.r + dr[i];
            int nc = cur.c + dc[i];

            if (valid(nr, nc) && !visited[nr][nc]) {
                visited[nr][nc] = true;
                q.push({nr, nc});
                parent[{nr,nc}] = {cur.r, cur.c};
            }
        }
    }

    pair<int,int> cur = {end.r, end.c};

    while (cur != make_pair(start.r, start.c)) {
        if (grid[cur.first][cur.second] != 'E')
            grid[cur.first][cur.second] = '*';

        cur = parent[cur];
        printGrid();
        Sleep(80);
    }
    printf(BOLDWHITE"-------------------------------------------"RESET);
}
//bfs input er vetore input tarpore input theke print ar calculate
void bfs_input() {

    reset_grid();

    int sr, sc, er, ec;

    cout << BLUE << "Enter Start [row<"<<RED"10]"<<BLUE<<"[col"<<RED<<"<20]: " << RESET;
    cin >> sr >> sc;

    cout << BLUE << "Enter End [row<"<<RED"10]"<<BLUE<<"[col"<<RED<<"<20]: " << RESET;
    cin >> er >> ec;

    Node start = {sr, sc};
    Node end = {er, ec};

    grid[sr][sc] = 'S'; // marking the start and ending point
    grid[er][ec] = 'E';

    int n;
    cout << BLUE << "Number of walls: " << RESET;
    cin >> n;

    cout << BLUE << "Enter wall positions: " << RESET;

    for (int i = 0; i < n; i++) {
        int r, c;
        cout<<"|";
        cin >> r >> c;
        //cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if ((r != sr || c != sc) && (r != er || c != ec)){
            grid[r][c] = '#';
        }
    }
    cout<<"|";

    printGrid();
    Sleep(500);

    bfs(start, end);
}

bool unvalid(int n){
    if(n<0 || n >3){
        return true;
    } else{
        return false;
    }
}
//main function er kaaj 
int main(){ 

    while(1){
        mainpage();

        int n;
        cin>>n;

        if(unvalid(n)){
            system("cls");
            unvalid_ui();
            continue;
        }
        else if(n==0){
            break;
        }
        else if(n==1){
            v.clear();
            sort_input();
            bubble_sort();
            cout<<endl;
            exit_page();
            int t;
            cin>>t;
            if(t==1){
                system("cls");
                continue;
            }
            else if(t==2){
                instruction_sort();
                exit_page2();
                int x;
                cin>>x;
                if(x==1){
                    system("cls");
                    continue;
                }
                else if(x==2){
                    break;
                }
            }
            else if(t==0){
                break;
            }
        }
        else if(n==2){
            lcs_input();
            lcs_table_build();
            get_lcs();
            cout<<endl;
            exit_page();
            int t;
            cin>>t;
            if(t==1){
                system("cls");
                continue;
            }
            else if(t==2){
                instruction_lcs();
                exit_page2();
                int x;
                cin>>x;
                if(x==1){
                    system("cls");
                    continue;
                }
                else if(x==2){
                    break;
                }
            }
            else if(t==0){
                break;
            }
        }
        else if(n==3){
            bfs_input();
            cout<<endl;
            exit_page();
            int t;
            cin>>t;
            if(t==1){
                system("cls");
                continue;
            }
            else if(t==2){
                instruction_bfs();
                exit_page2();
                int x;
                cin>>x;
                if(x==1){
                    system("cls");
                    continue;
                }
                else if(x==2){
                    break;
                }
            }
            else if(t==0){
                break;
            }
        }
    }
    lastpage();
    return 0;
}
