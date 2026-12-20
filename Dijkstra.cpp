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

// ---- Min-heap (array based) ----
struct HeapItem { double dist; int v; };
class MinHeap {
    HeapItem a[100]; int n;
    bool less(const HeapItem& x, const HeapItem& y) const { return x.dist < y.dist || (x.dist == y.dist && x.v < y.v); }
public:
    int ops; bool trace;
    MinHeap() : n(0), ops(0), trace(false) {}
    bool empty() const { return n == 0; }
    void display() const { cout << "      heap = ["; for (int i = 0; i < n; i++) cout << (i ? ", " : "") << "(" << a[i].dist << "," << a[i].v << ")"; cout << "]\n"; }
    void insert(double d, int v) {
        a[n] = HeapItem{d, v}; int i = n++;
        while (i > 0 && less(a[i], a[(i - 1) / 2])) { HeapItem t = a[i]; a[i] = a[(i - 1) / 2]; a[(i - 1) / 2] = t; i = (i - 1) / 2; }
        ops++; if (trace && ops <= 5) { cout << "    Heap op #" << ops << ": INSERT (dist=" << d << ", vertex=" << v << ")\n"; display(); }
    }
    HeapItem extractMin() {
        HeapItem top = a[0]; a[0] = a[--n]; int i = 0;
        while (true) {
            int l = 2 * i + 1, r = l + 1, s = i;
            if (l < n && less(a[l], a[s])) s = l;
            if (r < n && less(a[r], a[s])) s = r;
            if (s == i) break;
            HeapItem t = a[i]; a[i] = a[s]; a[s] = t; i = s;
        }
        ops++; if (trace && ops <= 5) { cout << "    Heap op #" << ops << ": EXTRACT-MIN returned (dist=" << top.dist << ", vertex=" << top.v << ")\n"; display(); }
        return top;
    }
};

void part4() {
    cout << "\n===== PART 4: DIJKSTRA WITH OWN MIN-HEAP =====\n";
    cout << "Start = " << START << " (" << LOC[START] << "), Destination = " << DEST << " (" << LOC[DEST] << ")\n\n";
    double dist[V]; int pred[V]; bool done[V];
    for (int i = 0; i < V; i++) { dist[i] = 1e9; pred[i] = -1; done[i] = false; }
    MinHeap h; h.trace = true;
    dist[START] = 0; h.insert(0, START);
    while (!h.empty()) {
        HeapItem it = h.extractMin();
        if (it.dist > dist[it.v]) { cout << "      (stale entry for vertex " << it.v << " ignored)\n"; continue; }
        done[it.v] = true;
        if (h.ops <= 5) cout << "      -> vertex " << it.v << " finalised, relaxing neighbours\n";
        for (Edge* e = adj[it.v]; e; e = e->next) {
            double nd = dist[it.v] + e->w;
            if (!done[e->to] && nd < dist[e->to]) { dist[e->to] = nd; pred[e->to] = it.v; h.insert(nd, e->to); }
        }
    }
    cout << "\nShortest distances from vertex " << START << ":\n";
    for (int i = 0; i < V; i++) cout << "  to " << i << " (" << LOC[i] << "): " << dist[i] << " km\n";
    int path[V], len = 0;
    for (int c = DEST; c != -1; c = pred[c]) path[len++] = c;
    cout << "\nShortest path to destination " << DEST << ": ";
    for (int i = len - 1; i >= 0; i--) cout << path[i] << " (" << LOC[path[i]] << ")" << (i ? " -> " : "");
    cout << "\nTotal distance = " << dist[DEST] << " km\n";
}


int main() {
    banner();
    buildGraph();
    part4();
    return 0;
}
