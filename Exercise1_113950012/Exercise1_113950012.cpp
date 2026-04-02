#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <fstream>
#define int long long
using namespace std;

int n, m;
int table[15][15];

bool inrange(int x, int y) {
    return x > 0 && y > 0 && x <= n && y <= m;
}
void insert(int v) {
    table[n][m] = v;
    int x = n, y = m, nx, ny;
    while(1) {
        int mx = v;
        if(inrange(x-1, y) && table[x-1][y] > mx) {
            mx = table[x-1][y];
            nx = x-1;
            ny = y;
        }
        if(inrange(x, y-1) && table[x][y-1] > mx) {
            mx = table[x][y-1];
            nx = x;
            ny = y-1;
        }
        if(mx == v) return;
        swap(table[x][y], table[nx][ny]);
        x = nx, y = ny;
    }
}

int pop() {
    int res = table[1][1];
    table[1][1] = 1e18;
    int x = 1, y = 1, nx, ny;
    while(1) {
        int mn = table[x][y];
        if(inrange(x+1, y) && table[x+1][y] < mn) {
            mn = table[x+1][y];
            nx = x+1;
            ny = y;
        }
        if(inrange(x, y+1) && table[x][y+1] < mn) {
            mn = table[x][y+1];
            nx = x;
            ny = y+1;
        }
        if(mn == table[x][y]) return res;
        swap(table[x][y], table[nx][ny]);
        x = nx, y = ny;
    }
    return res;
}

signed main() {
    ifstream cin("input.txt");
    ofstream cout("output.txt");
    int t;
    cin >> t;
    while(t--) {
        int q;
        cin >> q;
        vector<int> v;
        string s;
        getline(cin, s);
        if(q == 1) {
            getline(cin, s);
            stringstream ss(s);
            int x;
            while(ss >> x) v.push_back(x);
        }
        n = m = 0;
        while(getline(cin, s)) {
            if(s.size() == 0 || s == "\r") break;
            stringstream ss(s);
            int j = 0;
            for(; ss >> s; j++) table[n + 1][j + 1] = (s == "x" ? 1e18 : stoll(s));
            n++;
            m = j;
        }
        if(q == 1) {
            cout << "Insert";
            for(int x : v) {
                cout << ' ' << x;
                insert(x);
            }
            cout << '\n';
        }
        else {
            int x = pop();
            cout << "Extract-min " << x << '\n';
        }    
        for(int i = 1; i <= n; i++) {
            for(int j = 1; j <= m; j++) {
                cout << (table[i][j] == 1e18 ? "x" : to_string(table[i][j])) << " \n"[j == m];
            }
        }
        if(t) cout << '\n';
    }
    return 0;
}