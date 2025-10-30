class Solution {
public:
    bool isMatch(string s, string p) {
        int n = s.size(), m = p.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, false));

        dp[0][0] = true;

        // Handle patterns like "a*", "a*b*", etc. for empty string
        for (int j = 1; j <= m; ++j)
            if (p[j - 1] == '*' && dp[0][j - 2])
                dp[0][j] = true;

        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) {
                if (p[j - 1] == '.' || p[j - 1] == s[i - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                }
                else if (p[j - 1] == '*') {
                    // Case 1: Treat '*' as 0 occurrence
                    dp[i][j] = dp[i][j - 2];
                    // Case 2: One or more occurrences
                    if (p[j - 2] == '.' || p[j - 2] == s[i - 1])
                        dp[i][j] = dp[i][j] || dp[i - 1][j];
                }
            }
        }
        return dp[n][m];
    }
};
