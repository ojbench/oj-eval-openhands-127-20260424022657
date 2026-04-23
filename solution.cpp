#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;
    
    vector<long long> a(n + 2);
    a[0] = 1;  // dummy card at the beginning
    a[n + 1] = 1;  // dummy card at the end
    
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    
    // dp[l][r] = max value from burning cards in interval [l, r]
    // assuming cards l-1 and r+1 are still there as boundaries
    vector<vector<long long>> dp(n + 2, vector<long long>(n + 2, 0));
    
    // len is the length of the interval
    for (int len = 1; len <= n; len++) {
        for (int l = 1; l + len - 1 <= n; l++) {
            int r = l + len - 1;
            
            // Try burning each card k as the last card in [l, r]
            for (int k = l; k <= r; k++) {
                long long value = 0;
                
                // Value from burning card k as the last one
                value = a[l - 1] * a[k] * a[r + 1];
                
                // Add values from burning [l, k-1] and [k+1, r]
                if (k > l) {
                    value += dp[l][k - 1];
                }
                if (k < r) {
                    value += dp[k + 1][r];
                }
                
                dp[l][r] = max(dp[l][r], value);
            }
        }
    }
    
    cout << dp[1][n] << endl;
    
    return 0;
}
