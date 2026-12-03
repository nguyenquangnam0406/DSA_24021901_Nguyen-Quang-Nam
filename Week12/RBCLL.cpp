#include <iostream>
#include <algorithm>
using namespace std;

// ===== [0] CODE:struct + con trỏ, tạo bằng new, giải phóng bằng delete =====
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

// ===== [1] KHỞI TẠO + CÂN BẰNG ĐỎ ĐEN KINH ĐIỂN =====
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
Node* fixIns(Node* h) {            
    upd(h);
    if (isRed(h)) return h;                                     
    Node *l = h->left, *r = h->right;
    if (isRed(l) && (isRed(l->left) || isRed(l->right))) {        
        if (isRed(r)) { l->red = r->red = false; h->red = true; return h; }   
        if (isRed(l->right)) h->left = rotL(l);               
        return rotR(h);                                         
    }
    if (isRed(r) && (isRed(r->left) || isRed(r->right))) {     
        if (isRed(l)) { l->red = r->red = false; h->red = true; return h; }
        if (isRed(r->left)) h->right = rotR(r);
        return rotL(h);
    }
    return h;
}

// ===== [2] CHÈN VÀO VỊ TRÍ i (0 <= i <= số nút) =====
Node* insert(Node* h, int i, int k) {
    if (!h) return new Node(k);                                  
    if (i <= S(h->left)) h->left  = insert(h->left, i, k);   
    else                 h->right = insert(h->right, i - S(h->left) - 1, k);
    return fixIns(h);                                          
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
Node* fixLeft(Node* h, bool& db) {            
    Node* s = h->right;
    if (isRed(s)) {                             
        h = rotL(h);                          
        h->left = fixLeft(h->left, db);   
        upd(h);
        return h;
    }
    if (!isRed(s->left) && !isRed(s->right)) {   
        s->red = true;
        if (h->red) { h->red = false; db = false; }  
        else db = true;                              
        upd(h);
        return h;
    }
    if (!isRed(s->right)) h->right = rotR(s);  
    h = rotL(h);                               
    h->left->red = false;                      
    h->right->red = false;                   
    db = false;
    return h;
}
Node* fixRight(Node* h, bool& db) {          
    Node* s = h->left;
    if (isRed(s)) {
        h = rotR(h);
        h->right = fixRight(h->right, db);
        upd(h);
        return h;
    }
    if (!isRed(s->left) && !isRed(s->right)) {
        s->red = true;
        if (h->red) { h->red = false; db = false; }
        else db = true;
        upd(h);
        return h;
    }
    if (!isRed(s->left)) h->left = rotL(s);    
    h = rotR(h);
    h->right->red = false;
    h->left->red = false;
    db = false;
    return h;
}
Node* erase(Node* h, int i, bool& db) {
    int ls = S(h->left);
    if (i < ls) {
        h->left = erase(h->left, i, db);
        if (db) return fixLeft(h, db);                          
    } else if (i > ls) {
        h->right = erase(h->right, i - ls - 1, db);
        if (db) return fixRight(h, db);
    } else if (!h->left || !h->right) {                         
        Node* c = h->left ? h->left : h->right;
        bool black = !h->red;
        delete h;
        db = false;
        if (black) { if (isRed(c)) c->red = false; else db = true; }   
        return c;                                               
    } else {                                                
        Node* s = h->right;
        while (s->left) s = s->left;
        h->key = s->key;
        h->right = erase(h->right, 0, db);             
        if (db) return fixRight(h, db);
    }
    upd(h);
    return h;
}
bool eraseAt(Node*& root, int i) {
    if (i < 0 || i >= S(root)) return false;
    bool db = false;
    root = erase(root, i, db);                                   
    if (root) root->red = false;                           
    return true;
}
bool popFront(Node*& root) { return eraseAt(root, 0); }
bool popBack (Node*& root) { return eraseAt(root, S(root) - 1); }  // rỗng thì -1 -> false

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
int height(Node* n) { return n ? 1 + max(height(n->left), height(n->right)) : 0; }   //kiểm tra độ cao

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
    cout << "cao = " << height(root) << "\n";             // <= 18 (không phải 1000)
    clear(root);
}
