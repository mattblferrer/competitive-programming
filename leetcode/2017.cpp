class Solution {
public:
    long long gridGame(vector<vector<int>> &grid) {
        int n = grid[0].size();
        if (n == 1) return 0;

        vector<vector<long long>> pref(2, vector<long long>(n));
        pref[0][0] = grid[0][0];
        pref[1][0] = grid[1][0];
        for (int i = 0; i < 2; i++) {
            for (int j = 1; j < n; j++) pref[i][j] = pref[i][j - 1] + grid[i][j];
        }
        long long blue_opt = min(pref[0][n - 1] - pref[0][0], pref[1][n - 2]);
        for (int i = 1; i < n - 1; i++) {
            long long curr = max(pref[0][n - 1] - pref[0][i], pref[1][i - 1]);
            blue_opt = min(blue_opt, curr);
        }
        return blue_opt;
    }
};