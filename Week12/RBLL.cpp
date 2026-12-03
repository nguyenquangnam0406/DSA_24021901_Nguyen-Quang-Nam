#include <iostream>
#include <algorithm>
using namespace std;

// ===== [0] CODE A GỐC: struct + con trỏ, tạo bằng new, giải phóng bằng delete =====
struct Node {
    int key;
    Node *left = nullptr, *right = nullptr;
    bool red = true;    
    int sz = 1;       
    Node(int k) : key(k) {}
};

void clear(Node*& n) {  
    if (!n) return;
    clear(n->left); clear(n->right);
    delete n; n = nullptr;
}

// ===== [1] KHỞI TẠO + CÂN BẰNG 2-3 ĐỎ ĐEN (LLRB) =====
bool isRed(Node* n) { return n && n->red; }
int  S(Node* n)     { return n ? n->sz : 0; }
void upd(Node* n)   { n->sz = 1 + S(n->left) + S(n->right); }

Node* rotL(Node* h) {           
    Node* x = h->right;
    h->right = x->left; x->left = h;
    x->red = h->red; h->red = true;  
    upd(h); upd(x);           
    return x;              
}
Node* rotR(Node* h) {     
    Node* x = h->left;
    h->left = x->right; x->right = h;
    x->red = h->red; h->red = true;
    upd(h); upd(x);
    return x;
}
void flip(Node* h) {        
    h->red = !h->red; h->left->red = !h->left->red; h->right->red = !h->right->red;
}
Node* fix(Node* h) {                 // gọi trên đường quay lui sau mỗi insert/erase
    if (isRed(h->right) && !isRed(h->left))     h = rotL(h);   
    if (isRed(h->left) && isRed(h->left->left)) h = rotR(h);   
    if (isRed(h->left) && isRed(h->right))      flip(h);     
    upd(h);
    return h;
}

// ===== [2] CHÈN VÀO VỊ TRÍ i (0 <= i <= số nút) =====
Node* insert(Node* h, int i, int k) {
    if (!h) return new Node(k);
    if (i <= S(h->left)) h->left  = insert(h->left, i, k);
    else                 h->right = insert(h->right, i - S(h->left) - 1, k);
    return fix(h);
}
bool insertAt(Node*& root, int i, int k) {
    if (i < 0 || i > S(root)) return false;
    root = insert(root, i, k);
    root->red = false;
    return true;
}
bool pushFront(Node*& root, int k) { return insertAt(root, 0, k); }
bool pushBack (Node*& root, int k) { return insertAt(root, S(root), k); }

// ===== [3] XÓA Ở VỊ TRÍ i (0 <= i < số nút) =====
Node* moveRedLeft(Node* h) {
    flip(h);
    if (isRed(h->right->left)) { h->right = rotR(h->right); h = rotL(h); flip(h); }
    return h;
}
Node* moveRedRight(Node* h) {
    flip(h);
    if (isRed(h->left->left)) { h = rotR(h); flip(h); }
    return h;
}
Node* erase(Node* h, int i) {
    if (i < S(h->left)) {
        if (!isRed(h->left) && !isRed(h->left->left)) h = moveRedLeft(h);
        h->left = erase(h->left, i);
    } else {
        if (isRed(h->left)) h = rotR(h);
        int ls = S(h->left);
        if (i == ls && !h->right) { delete h; return nullptr; }
        if (!isRed(h->right) && !isRed(h->right->left)) h = moveRedRight(h);
        ls = S(h->left);
        if (i == ls) {
            Node* s = h->right;
            while (s->left) s = s->left;
            h->key = s->key;
            h->right = erase(h->right, 0);
        } else h->right = erase(h->right, i - ls - 1);
    }
    return fix(h);
}
bool eraseAt(Node*& root, int i) {
    if (i < 0 || i >= S(root)) return false;
    if (!isRed(root->left) && !isRed(root->right)) root->red = true;
    root = erase(root, i);
    if (root) root->red = false;
    return true;
}
bool popFront(Node*& root) { return eraseAt(root, 0); }
bool popBack (Node*& root) { return eraseAt(root, S(root) - 1); }

// ===== [4] TRUY CẬP PHẦN TỬ VỊ TRÍ i =====
Node* at(Node* n, int i) {
    if (i < 0 || i >= S(n)) return nullptr;
    while (true) {
        int ls = S(n->left);
        if (i < ls)      n = n->left;
        else if (i > ls) { i -= ls + 1; n = n->right; }
        else return n;
    }
}

// ===== [5] DUYỆT XUÔI / NGƯỢC =====
void printForward(Node* n) {
    if (!n) return;
    printForward(n->left); cout << n->key << " "; printForward(n->right);
}
void printBackward(Node* n) {
    if (!n) return;
    printBackward(n->right); cout << n->key << " "; printBackward(n->left);
}
int height(Node* n) { return n ? 1 + max(height(n->left), height(n->right)) : 0; }   // chỉ để kiểm tra độ cao

int main() {
    Node* root = nullptr;                                 // [0] cây rỗng
    for (int x : {5, 3, 8, 1, 4}) pushBack(root, x);
    printForward(root);  cout << "\n";                    // 5 3 8 1 4
    pushFront(root, 9);                                   // 9 5 3 8 1 4
    insertAt(root, 2, 7);                                 // 9 5 7 3 8 1 4
    printForward(root);  cout << "\n";                    // 9 5 7 3 8 1 4
    printBackward(root); cout << "\n";                    // 4 1 8 3 7 5 9
    popFront(root);                                       // 5 7 3 8 1 4
    popBack(root);                                        // 5 7 3 8 1
    eraseAt(root, 2);                                     // 5 7 8 1
    printForward(root);  cout << "\n";                    // 5 7 8 1
    cout << at(root, 1)->key << "\n";                     // 7

    clear(root);
    for (int i = 1; i <= 1000; i++) pushBack(root, i);    // BST thường sẽ thành đường thẳng
    cout << "cao = " << height(root) << "\n";             // <= 2*log2(1001), cỡ 20 (không phải 1000)
    clear(root);
}
