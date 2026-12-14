#include <vector>
#include <algorithm>
using namespace std;

class Solution {
private:
    int countDirection(vector<vector<int>>& grid, bool reverseRows) {
        int m = grid.size();
        int n = grid[0].size();

        vector<int> dp(n, 0);
        vector<int> curr(n, 0);

        int ans = 0;

        for (int step = 0; step < m; step++) {
            int i = reverseRows ? step : m - 1 - step;

            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    int left = (j > 0) ? dp[j - 1] : 0;
                    int mid = dp[j];
                    int right = (j < n - 1) ? dp[j + 1] : 0;

                    curr[j] = 1 + min(left, min(mid, right));
                    ans += curr[j] - 1;
                } else {
                    curr[j] = 0;
                }
            }

            dp.swap(curr);
        }

        return ans;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        int normal = countDirection(grid, false);
        int inverted = countDirection(grid, true);

        return normal + inverted;
    }
};