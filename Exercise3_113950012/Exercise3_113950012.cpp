#include<iostream>
#include<fstream>
#include<vector>
#define int long long
using namespace std;

signed main() {
    ifstream cin("input.txt");
    ofstream cout("output.txt");
    
    int t;
    cin >> t;
    while(t--) {
        int n, m, p;
        cin >> n >> m >> p;
        vector<vector<int>> a(n + 5, vector<int>(m + 5));
        for(int i = 1; i <= n; i++) {
            for(int j = 1; j <= m; j++) {
                cin >> a[i][j];
            }
        }
        vector<vector<int>> dp(m + 5, vector<int>(m * n + 5, -1e18));
        dp[0][0] = 0;
        for(int i = 1; i <= m; i++) {
            for(int d = 1; d <= n * m; d++) {
                for(int j = 1; j <= n; j++) {
                    if(d - j < 0) continue;
                    dp[i][d] = max(dp[i][d], dp[i - 1][d - j] + a[j][i]);
                }
            }
        }
        while(p--) {
            int q;
            cin >> q;
            cout << dp[m][q] << '\n';
        }
    }
    return 0;
}