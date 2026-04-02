#include <iostream>
#include <vector>
#include <queue>
#include <sstream>
#include <fstream>
#define int long long
using namespace std;

int n;
const int red = 0, black = 1;
struct node {
    int v;
    bool color;
    node *p, *left, *right;
} *NIL, *root;

void L_rotate(node* x) {
    node *y = x->right;
    x->right = y->left;
    if(y->left != NIL) y->left->p = x;
    y->p = x->p;
    if(x == root) root = y;
    else if(x == x->p->left) x->p->left = y;
    else x->p->right = y;
    y->left = x;
    x->p = y;
}

void R_rotate(node* x) {
    node *y = x->left;
    x->left = y->right;
    if(y->right != NIL) y->right->p = x;
    y->p = x->p;
    if(x == root) root = y;
    else if(x == x->p->left) x->p->left = y;
    else x->p->right = y;
    y->right = x;
    x->p = y;
}

void fix_insert(node* cur) {
    if(cur->p == NIL) return void(cur->color = black);
    if(cur->p->color == black) return;
    node* uncle = (cur->p->p->left == cur->p ? cur->p->p->right : cur->p->p->left);
    if(uncle->color == red) {
        uncle->color = cur->p->color = black;
        cur->p->p->color = red;
        fix_insert(cur->p->p);
        return;
    }
    if(cur->p == cur->p->p->left) {
        if(cur == cur->p->right) {
            cur = cur->p;
            L_rotate(cur);
        }
        cur->p->color = black;
        cur->p->p->color = red;
        R_rotate(cur->p->p);
    }
    else {
        if(cur == cur->p->left) {
            cur = cur->p;
            R_rotate(cur);
        }
        cur->p->color = black;
        cur->p->p->color = red;
        L_rotate(cur->p->p);
    }
    root->color = black;
}

void insert(node* cur, node* par, int x) {
    if(cur == NIL) {
        node* tmp = new node{x, red, par, NIL, NIL};
        if(par == NIL) root = tmp;
        else if(x < par->v) par->left = tmp;
        else par->right = tmp;
        fix_insert(tmp);
        return;
    }
    if(x < cur->v) insert(cur->left, cur, x);
    else insert(cur->right, cur, x);
}

void fix_erase(node* cur) {
    if(cur == root || cur->color == red) return void(cur->color = black);
    if(cur == cur->p->left) {
        node* bro = cur->p->right;
        if(bro->color == red) {
            bro->color = black;
            cur->p->color = red;
            L_rotate(cur->p);
            return fix_erase(cur);
        }
        if(bro->right->color == red) {
            bro->color = cur->p->color;
            bro->right->color = cur->p->color = black;
            L_rotate(cur->p);
            return;
        }
        if(bro->left->color == black) {
            if(bro != NIL) bro->color = red;
            return fix_erase(cur->p);
        }
        if(bro->left->color == red) {
            bro->left->color = black;
            if(bro != NIL) bro->color = red;
            R_rotate(bro);
            return fix_erase(cur);
        }
    }
    else {
        node* bro = cur->p->left;
        if(bro->color == red) {
            bro->color = black;
            cur->p->color = red;
            R_rotate(cur->p);
            return fix_erase(cur);
        }
        if(bro->left->color == red) {
            bro->color = cur->p->color;
            bro->left->color = cur->p->color = black;
            R_rotate(cur->p);
            return;
        }
        if(bro->right->color == black) {
            if(bro != NIL) bro->color = red;
            return fix_erase(cur->p);
        }
        if(bro->right->color == red) {
            bro->right->color = black;
            if(bro != NIL) bro->color = red;
            L_rotate(bro);
            return fix_erase(cur);
        }
    }
}

void erase(node* cur, int x) {
    if(cur == NIL) return;
    if(cur->v == x) {
        node *del, *replace;
        if((cur->left != NIL) + (cur->right != NIL) < 2) {
            node* tmp = (cur->left == NIL ? cur->right : cur->left);
            if(cur == root) {
                root = tmp;
                tmp->p = NIL;
            }
            else if(cur == cur->p->left) {
                cur->p->left = tmp;
                tmp->p = cur->p;
            }
            else {
                cur->p->right = tmp;
                tmp->p = cur->p;
            }
            del = cur;
            replace = tmp;
        }
        else {
            node* tmp = cur->right;
            while(tmp->left != NIL) tmp = tmp->left;
            cur->v = tmp->v;
            if(tmp == tmp->p->left) tmp->p->left = tmp->right;
            else tmp->p->right = tmp->right;
            tmp->right->p = tmp->p;
            del = tmp;
            replace = tmp->right;
        }
        if(del->color == black) {
            if(replace->color == red) replace->color = black;
            else fix_erase(replace);
        }
        return;
    }
    if(x < cur->v) erase(cur->left, x);
    else erase(cur->right, x);
}

void bfs(ofstream& cout) {
    if(root == NIL) return;
    queue<node*> q;
    q.push(root);
    while(q.size()) {
        node *cur = q.front(); q.pop();
        cout << "Node: " << cur->v
             << ", Parent: " << (cur == root ? "nil" : to_string(cur->p->v))
             << ", Left: " << (cur->left == NIL ? "nil" : to_string(cur->left->v))
             << ", Right: " << (cur->right == NIL ? "nil" : to_string(cur->right->v))
             << ", Color: " << (cur->color == red ? "Red" : "Black") << '\n';
        if(cur->left != NIL) q.push(cur->left);
        if(cur->right != NIL) q.push(cur->right);
    }
}

signed main() {
    ifstream cin("input.txt");
    ofstream cout("output.txt");
    NIL = new node;
    *NIL = {0, black, NIL, NIL, NIL};
    root = NIL;
    cin >> n;
    for(int i = 0; i < n; i++) {
        int op, x;
        string s;
        cin >> op >> x;
        getline(cin, s);
        getline(cin, s);
        stringstream ss(s);
        if(op == 1) {
            ss >> x;
            cout << "Insert: " << x;
            insert(root, NIL, x);
            while(ss >> x) {
                cout << ", " << x;
                insert(root, NIL, x);
            }
            cout << '\n';
        }
        else {
            ss >> x;
            cout << "Delete: " << x;
            erase(root, x);
            while(ss >> x) {
                cout << ", " << x;
                erase(root, x);
            }
            cout << '\n';
        }
        bfs(cout);
        if(i < n - 1) cout << '\n';
    }
    return 0;
}