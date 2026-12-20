// DSA Assignment 4 - Hashing, BST, Graph, Dijkstra, Topological Sort
// Roll No F24-0610 : RR=10, T=1, U=0
#include <iostream>
#include <string>
#include <ctime>
using namespace std;


const string STUDENT_NAME = "Muhammad Adeel Abdullah";
const string ROLL_NO      = "F24-0610";


const int RR = 10;
const int M = 11 + (RR % 5);          // hash table size = 11
const int START = RR % 7;             // 3
const int DEST = (RR + 3) % 7;        // 6

void banner() {
    time_t now = time(0);
    tm* lt = localtime(&now);
    char d[30], t[30];
    strftime(d, sizeof(d), "%d-%m-%Y", lt);
    strftime(t, sizeof(t), "%H:%M:%S", lt);
    cout << "========================================================\n"
         << "DATA STRUCTURES AND ALGORITHMS\n"
         << "ASSIGNMENT 4\n"
         << "Student Name : " << "Muhammad Adeel Abdullah" << "\n"
         << "Roll Number  : " << "F24-0610" << "\n"
         << "Date         : " << d << "\n"
         << "Time         : " << t << "\n"
         << "========================================================\n";
}

// ===================== PART 5: TOPOLOGICAL SORT =====================
const int C = 6;
const string COURSE[C] = {"Programming Fundamentals", "Object Oriented Programming", "Data Structures", "Algorithms", "Database Systems", "Software Engineering"};
int dep[C][C];
void showDeps() { for (int a = 0; a < C; a++) for (int b = 0; b < C; b++) if (dep[a][b]) cout << "  " << COURSE[a] << " -> " << COURSE[b] << "\n"; }
bool kahn() {
    int indeg[C] = {0}, q[C], h = 0, t = 0, processed = 0, order[C];
    for (int a = 0; a < C; a++) for (int b = 0; b < C; b++) if (dep[a][b]) indeg[b]++;
    cout << "  Indegrees: "; for (int i = 0; i < C; i++) cout << i << ":" << indeg[i] << " "; cout << "\n";
    cout << "  Initial zero-indegree vertices: ";
    for (int i = 0; i < C; i++) if (indeg[i] == 0) { q[t++] = i; cout << i << " "; } cout << "\n";
    while (h < t) {
        int u = q[h++]; order[processed++] = u;
        cout << "  Process " << u << " (" << COURSE[u] << ")\n";
        for (int b = 0; b < C; b++) if (dep[u][b]) { indeg[b]--; cout << "    indegree[" << b << "] -> " << indeg[b] << "\n"; if (indeg[b] == 0) q[t++] = b; }
    }
    cout << "  Processed " << processed << " of " << C << " vertices\n";
    if (processed < C) { cout << "  CYCLE DETECTED: processed < total, no valid topological ordering exists.\n"; return false; }
    cout << "  Valid topological order: "; for (int i = 0; i < C; i++) cout << COURSE[order[i]] << (i < C - 1 ? " -> " : ""); cout << "\n";
    return true;
}
void part5() {
    cout << "\n===== PART 5: TOPOLOGICAL SORT AND CYCLE DETECTION =====\n";
    for (int a = 0; a < C; a++) for (int b = 0; b < C; b++) dep[a][b] = 0;
    dep[0][1] = dep[0][2] = dep[1][2] = dep[2][3] = dep[2][4] = dep[1][5] = dep[4][5] = dep[3][5] = 1;
    cout << "Dependencies (A -> B : A before B):\n"; showDeps();
    cout << "\nKahn's algorithm on original graph:\n"; kahn();
    cout << "\nAdding reverse edge of existing dependency 0->1 : " << COURSE[1] << " -> " << COURSE[0] << " (creates a cycle)\n";
    dep[1][0] = 1;
    cout << "Kahn's algorithm again:\n";
    bool ok = kahn();
    cout << "Valid topological ordering exists? " << (ok ? "YES" : "NO") << "\n";
}


int main() {
    banner();
    part5();
    return 0;
}
