#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int m, n;
vector<vector<int>> grid;
vector<vector<bool>> visited;

// DFS to calculate sum of fish in a connected water component
int dfs(int i, int j) {
    // Boundary check
    if (i < 0 || i >= m || j < 0 || j >= n) {
        return 0;
    }

    // Check if already visited or is land
    if (visited[i][j] || grid[i][j] == 0) {
        return 0;
    }

    // Mark as visited
    visited[i][j] = true;

    // Count fish in current cell
    int fishCount = grid[i][j];

    // Explore all 4 adjacent cells
    fishCount += dfs(i + 1, j);  // down
    fishCount += dfs(i - 1, j);  // up
    fishCount += dfs(i, j + 1);  // right
    fishCount += dfs(i, j - 1);  // left

    return fishCount;
}

int main() {
    // Read input
    cin >> m >> n;

    grid.resize(m, vector<int>(n));
    visited.resize(m, vector<bool>(n, false));

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }

    int maxFish = 0;

    // Try starting from each water cell
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] > 0 && !visited[i][j]) {
                // Found an unvisited water cell, explore the component
                int fishCount = dfs(i, j);
                maxFish = max(maxFish, fishCount);
            }
        }
    }

    cout << maxFish << endl;

    return 0;
}
