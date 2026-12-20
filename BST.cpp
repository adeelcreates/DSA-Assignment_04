// DSA Assignment 4 - Hashing, BST, Graph, Dijkstra, Topological Sort
// Roll No F24-0610 : RR=10, T=1, U=0
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// ====== EDIT THESE TWO LINES ======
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
         << "Student Name : " << "Muhammad Adeel Abdullah" << "\n"
         << "Roll Number  : " << "F24-0610" << "\n"
         << "Date         : " << d << "\n"
         << "Time         : " << t << "\n"
         << "========================================================\n";
}

// ===================== PART 2: BST =====================
struct BNode { int key; BNode *l, *r; };
BNode* bInsert(BNode* n, int k) {
    if (!n) return new BNode{k, 0, 0};
    if (k < n->key) n->l = bInsert(n->l, k); else if (k > n->key) n->r = bInsert(n->r, k);
    return n;
}
BNode* bMin(BNode* n) { while (n && n->l) n = n->l; return n; }
BNode* bMax(BNode* n) { while (n && n->r) n = n->r; return n; }
bool bSearch(BNode* n, int k, int& steps) { while (n) { steps++; if (k == n->key) return true; n = k < n->key ? n->l : n->r; } return false; }
BNode* bDelete(BNode* n, int k) {
    if (!n) return 0;
    if (k < n->key) n->l = bDelete(n->l, k);
    else if (k > n->key) n->r = bDelete(n->r, k);
    else {
        if (!n->l) { BNode* t = n->r; delete n; return t; }
        if (!n->r) { BNode* t = n->l; delete n; return t; }
        BNode* s = bMin(n->r);          // inorder successor
        n->key = s->key;
        n->r = bDelete(n->r, s->key);
    }
    return n;
}
int bHeight(BNode* n) { if (!n) return -1; int a = bHeight(n->l), b = bHeight(n->r); return (a > b ? a : b) + 1; }
void inorder(BNode* n) { if (n) { inorder(n->l); cout << n->key << " "; inorder(n->r); } }
void preorder(BNode* n) { if (n) { cout << n->key << " "; preorder(n->l); preorder(n->r); } }
void postorder(BNode* n) { if (n) { postorder(n->l); postorder(n->r); cout << n->key << " "; } }
void bShow(BNode* n, int depth, const string& tag) {   // sideways tree: right on top
    if (!n) return;
    bShow(n->r, depth + 1, "R");
    for (int i = 0; i < depth; i++) cout << "      ";
    cout << tag << ":" << n->key << "\n";
    bShow(n->l, depth + 1, "L");
}
void bFree(BNode* n) { if (n) { bFree(n->l); bFree(n->r); delete n; } }

void part2() {
    cout << "\n===== PART 2: BINARY SEARCH TREE =====\n";
    int keys[10];
    cout << "Generated keys: key_i = (" << RR << " + 13*i) mod 100\n";
    for (int i = 0; i < 10; i++) { keys[i] = (RR + 13 * i) % 100; cout << "  key_" << i << " = (" << RR << " + " << 13 * i << ") mod 100 = " << keys[i] << "\n"; }
    BNode* root = 0;
    cout << "\nInserting in order: "; for (int i = 0; i < 10; i++) { cout << keys[i] << " "; root = bInsert(root, keys[i]); } cout << "\n";
    cout << "\nBST structure (rotated 90 degrees; root at left, right subtree on top):\n"; bShow(root, 0, "ROOT");
    cout << "\nInorder   : "; inorder(root);
    cout << "\nPreorder  : "; preorder(root);
    cout << "\nPostorder : "; postorder(root);
    cout << "\n\nHeight (edges) = " << bHeight(root) << "\n";
    cout << "Smallest key = " << bMin(root)->key << ", Largest key = " << bMax(root)->key << "\n";
    int steps = 0; bool f = bSearch(root, keys[5], steps);
    cout << "Search key_5 = " << keys[5] << ": " << (f ? "FOUND" : "NOT FOUND") << " after " << steps << " node visit(s)\n";
    cout << "\nDeleting root key_0 = " << keys[0] << " (inorder successor = " << bMin(root->r)->key << ")\n";
    root = bDelete(root, keys[0]);
    cout << "Updated BST:\n"; bShow(root, 0, "ROOT");
    cout << "Inorder after deletion: "; inorder(root); cout << "\nNew height = " << bHeight(root) << "\n";
    bFree(root);
}


int main() {
    banner();
    part2();
    return 0;
}
