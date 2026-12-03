#include <iostream>
using namespace std;
// [1] KHỞI TẠO + CÂN BẰNG (cây 2-3 kiểu "lá giữ dữ liệu").
struct Node {
    int v = 0, k = 0, sz = 1; 
    Node* c[4];               
};

void upd(Node* n) { n->sz = 0; for (int j = 0; j < n->k; j++) n->sz += n->c[j]->sz; }

// Gắn con x vào vị trí p của n. Nếu n thành 4 con thì TÁCH 2-2, trả về nửa phải (cho cha gắn tiếp).
Node* add(Node* n, int p, Node* x) {
    for (int j = n->k++; j > p; j--) n->c[j] = n->c[j - 1];
    n->c[p] = x;
    Node* r = nullptr;
    if (n->k == 4) { r = new Node; r->k = 2; r->c[0] = n->c[2]; r->c[1] = n->c[3]; n->k = 2; upd(r); }
    upd(n);
    return r;
}

// Chèn v để nó có chỉ số i (0..size) trong cây con n. Đi xuống theo sz, tới cha của lá thì gắn lá mới;
// nếu tràn thì tách và đẩy nửa phải lên trên.
Node* ins(Node* n, int i, int v) {
    int j = 0;
    while (j < n->k - 1 && i > n->c[j]->sz) i -= n->c[j++]->sz;
    if (!n->c[0]->k) return add(n, j + i, new Node{v});     // con là lá: i chỉ có thể là 0 (trước lá) hoặc 1 (sau lá)
    Node* r = ins(n->c[j], i, v);
    if (!r) { upd(n); return nullptr; }
    return add(n, j + 1, r);
}

void insert(Node*& root, int i, int v) {                    // giữ kiểu Node*& của code A
    if (!root) { root = new Node; add(root, 0, new Node{v}); return; }   // khởi tạo gốc
    if (Node* r = ins(root, i, v)) { Node* t = new Node; add(t, 0, root); add(t, 1, r); root = t; } // gốc tách => cao thêm 1 tầng
}

// Con thứ j của n bị thiếu (còn 1 con). Lấy anh em kề nó (cặp a,a+1), gom con của 2 nút lại (3 hoặc 4 con):
// 3 con => GỘP thành 1 nút (cha mất 1 con); 4 con => CHIA 2-2 (mượn con từ anh em).
void fix(Node* n, int j) {
    int a = j ? j - 1 : 0;
    Node *l = n->c[a], *r = n->c[a + 1], *t[4]; int m = 0;
    for (int x = 0; x < l->k; x++) t[m++] = l->c[x];
    for (int x = 0; x < r->k; x++) t[m++] = r->c[x];
    l->k = m == 3 ? 3 : 2;
    for (int x = 0; x < l->k; x++) l->c[x] = t[x];
    upd(l);
    if (m == 3) { delete r; n->k--; for (int x = a + 1; x < n->k; x++) n->c[x] = n->c[x + 1]; }
    else { r->k = 2; r->c[0] = t[2]; r->c[1] = t[3]; upd(r); }
}

// Xóa phần tử có chỉ số i: đi xuống theo sz, bỏ lá, rồi trên đường quay lên sửa nút nào bị thiếu con.
void del(Node* n, int i) {
    int j = 0;
    while (i >= n->c[j]->sz) i -= n->c[j++]->sz;
    if (!n->c[0]->k) { delete n->c[j]; for (n->k--; j < n->k; j++) n->c[j] = n->c[j + 1]; }
    else { del(n->c[j], i); if (n->c[j]->k < 2) fix(n, j); }
    upd(n);
}

void erase(Node*& root, int i) {
    del(root, i);
    if (!root->k) { delete root; root = nullptr; }                                   // hết phần tử
    else if (root->k == 1 && root->c[0]->k) { Node* t = root; root = t->c[0]; delete t; } // gốc còn 1 con => thấp đi 1 tầng
}

int size(Node* r) { return r ? r->sz : 0; }

// [2] chèn đầu: chỉ số 0 => luôn đi nhánh trái nhất.
void pushFront(Node*& r, int v) { insert(r, 0, v); }
// [3] chèn cuối: chỉ số = size => luôn đi nhánh phải nhất.
void pushBack(Node*& r, int v) { insert(r, size(r), v); }
// [4] chèn vị trí i: insert(r, i, v), mọi trường hợp đều dùng chung 1 hàm, tự cân bằng bằng tách nút.
// [5] xóa đầu:
void popFront(Node*& r) { erase(r, 0); }
// [6] xóa cuối:
void popBack(Node*& r) { erase(r, size(r) - 1); }
// [7] xóa vị trí i: erase(r, i), tự cân bằng bằng gộp/chia nút.

// [8] truy cập phần tử i: trừ dần sz của các con đứng trước để chọn nhánh, tới lá thì lấy v.
int get(Node* n, int i) {
    while (n->k) { int j = 0; while (i >= n->c[j]->sz) i -= n->c[j++]->sz; n = n->c[j]; }
    return n->v;
}

// [9] duyệt xuôi (rev=0): các con từ trái sang phải. [10] duyệt ngược (rev=1): từ phải sang trái.
void walk(Node* n, bool rev) {
    if (!n) return;
    if (!n->k) { cout << n->v << " "; return; }
    for (int x = 0; x < n->k; x++) walk(n->c[rev ? n->k - 1 - x : x], rev);
}

int main() {
    Node* root = nullptr;
    for (int x : {5, 3, 8, 1, 4}) pushBack(root, x);   // [1] khởi tạo (A: insert(root, x) trên BST thường)
    walk(root, 0); cout << "\n";                        // 5 3 8 1 4
    pushFront(root, 9);  walk(root, 0); cout << "\n";   // [2] 9 5 3 8 1 4
    pushBack(root, 6);   walk(root, 0); cout << "\n";   // [3] 9 5 3 8 1 4 6
    insert(root, 3, 7);  walk(root, 0); cout << "\n";   // [4] 9 5 3 7 8 1 4 6
    cout << get(root, 3) << "\n";                       // [8] 7
    walk(root, 1); cout << "\n";                        // [10] 6 4 1 8 7 3 5 9
    popFront(root);      walk(root, 0); cout << "\n";   // [5] 5 3 7 8 1 4 6
    popBack(root);       walk(root, 0); cout << "\n";   // [6] 5 3 7 8 1 4
    erase(root, 2);      walk(root, 0); cout << "\n";   // [7] 5 3 8 1 4
}
