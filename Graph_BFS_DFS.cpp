// DSA Assignment 4 - Hashing, BST, Graph, Dijkstra, Topological Sort
// Roll No F24-0610 : RR=10, T=1, U=0
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const string STUDENT_NAME = "Muhammad Adeel Abdullah";
const string ROLL_NO      = "F24-0610";
// ==================================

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
         << "Student Name : " << "Muhammad Adeel Abdullah"<< "\n"
         << "Roll Number  : " << "F24-0610" << "\n"
         << "Date         : " << d << "\n"
         << "Time         : " << t << "\n"
         << "========================================================\n";
}

// ===================== PART 3/4: GRAPH =====================
const int V = 7;
const string LOC[V] = {"Hattar Industrial Estate", "University of Haripur", "DHQ Hospital Haripur", "Haripur Bus Stand",
                       "Haripur Railway Station", "Main Bazaar Haripur", "Motorway Interchange Haripur"};
struct Edge { int to; double w; Edge* next; };
Edge* adj[V];
int edgeCount = 0;
bool edgeExists(int a, int b) { for (Edge* e = adj[a]; e; e = e->next) if (e->to == b) return true; return false; }
void addDirected(int a, int b, double w) {   // keep list sorted alphabetically by neighbour name
    Edge* n = new Edge{b, w, 0};
    if (!adj[a] || LOC[b] < LOC[adj[a]->to]) { n->next = adj[a]; adj[a] = n; return; }
    Edge* c = adj[a];
    while (c->next && LOC[c->next->to] < LOC[b]) c = c->next;
    n->next = c->next; c->next = n;
}
void addRoad(int a, int b, double w) {
    if (a == b || edgeExists(a, b)) { cout << "Rejected edge " << a << "-" << b << "\n"; return; }
    addDirected(a, b, w); addDirected(b, a, w); edgeCount++;
}
void buildGraph() {
    for (int i = 0; i < V; i++) adj[i] = 0;
    edgeCount = 0;
    addRoad(0, 3, 15.2); addRoad(0, 6, 8.4);
    addRoad(1, 2, 4.6);  addRoad(1, 5, 5.1); addRoad(1, 6, 11.3);
    addRoad(2, 3, 2.8);  addRoad(2, 5, 2.1);
    addRoad(3, 4, 3.3);  addRoad(3, 5, 1.6);
    addRoad(4, 5, 3.9);  addRoad(5, 6, 9.7);
}
void showGraph() {
    cout << "Vertices:\n"; for (int i = 0; i < V; i++) cout << "  " << i << " : " << LOC[i] << "\n";
    cout << "\nAdjacency list (neighbours in alphabetical order, weights in km):\n";
    for (int i = 0; i < V; i++) {
        cout << "  " << i << " (" << LOC[i] << ") -> ";
        for (Edge* e = adj[i]; e; e = e->next) cout << "[" << e->to << ", " << e->w << " km] ";
        cout << "\n";
    }
    cout << "Total undirected roads: " << edgeCount << "\n";
}
void bfs(int s) {
    bool seen[V] = {false}; int q[V], h = 0, t = 0;
    q[t++] = s; seen[s] = true;
    cout << "BFS order: ";
    while (h < t) { int u = q[h++]; cout << u << " (" << LOC[u] << ")" << "  ";
        for (Edge* e = adj[u]; e; e = e->next) if (!seen[e->to]) { seen[e->to] = true; q[t++] = e->to; } }
    cout << "\n";
}
void dfsRec(int u, bool* seen) {
    seen[u] = true; cout << u << " (" << LOC[u] << ")  ";
    for (Edge* e = adj[u]; e; e = e->next) if (!seen[e->to]) dfsRec(e->to, seen);
}
void dfs(int s) { bool seen[V] = {false}; cout << "DFS order: "; dfsRec(s, seen); cout << "\n"; }

void part3() {
    cout << "\n===== PART 3: GRAPH, BFS AND DFS =====\n";
    cout << "Start vertex = " << RR << " mod 7 = " << START << " (" << LOC[START] << ")\n\n";
    showGraph(); cout << "\n"; bfs(START); dfs(START);
}


int main() {
    banner();
    buildGraph();
    part3();
    return 0;
}
