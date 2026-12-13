#include <bits/stdc++.h>
using namespace std;

int k, m;
int g[5][5];
queue<int> wall;

// (ci,cj) 중심 3x3을 시계방향 90도 회전 (0-indexed, 중심 1~3)
void rot(int a[5][5], int ci, int cj) {
    int t[3][3];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            t[i][j] = a[ci - 1 + i][cj - 1 + j];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            a[ci - 1 + i][cj - 1 + j] = t[2 - j][i];
}

// 3개 이상 연결된 조각을 찾아 0으로 지우고, 지운 개수 반환
int collect(int a[5][5]) {
    bool vis[5][5] = {};
    int total = 0;
    int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++) {

            if (vis[i][j] || a[i][j] == 0) continue;
            vector<pair<int,int>> cells;
            queue<pair<int,int>> q;

            q.push({i, j}); vis[i][j] = true;

            while (!q.empty()) {
                auto [x, y] = q.front(); q.pop();
                cells.push_back({x, y});
                for (int d = 0; d < 4; d++) {
                    int nx = x + dx[d], ny = y + dy[d];
                    if (nx < 0 || ny < 0 || nx >= 5 || ny >= 5) continue;
                    if (vis[nx][ny] || a[nx][ny] != a[i][j]) continue;
                    vis[nx][ny] = true;
                    q.push({nx, ny});
                }
            }
            if (cells.size() >= 3) {
                total += cells.size();
                for (auto [x, y] : cells) a[x][y] = 0;
            }
        }
    return total;
}

// 빈 칸 채우기: 열 작은 순, 같은 열이면 행 큰 순
void fill() {
    for (int j = 0; j < 5; j++)
        for (int i = 4; i >= 0; i--)
            if (g[i][j] == 0) { g[i][j] = wall.front(); wall.pop(); }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> k >> m;
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++) cin >> g[i][j];

        for (int i = 0; i < m; i++) {
            int x;
            cin >> x;
            wall.push(x);
        }
    vector<int> ans;
    for (int turn = 0; turn < k; turn++) {
        // 최대 가치 -> 최소 각도 -> 최소 열 -> 최소 행
        int best_val = 0, best_rot = -1, best_i = -1, best_j = -1;
        for (int r = 1; r <= 3; r++)              
            for (int cj = 1; cj <= 3; cj++)       
                for (int ci = 1; ci <= 3; ci++) { 


                    int a[5][5];

                    memcpy(a, g, sizeof g);

                    for (int t = 0; t < r; t++) rot(a, ci, cj);

                    int v = collect(a);

                    if (v > best_val) {

                        best_val = v;
                        best_rot = r;
                        best_i = ci;
                        best_j = cj;
                    }
                    }
        if (best_val == 0) break; // 어떤 회전으로도 유물 없음 → 즉시 종료

        for (int t = 0; t < best_rot; t++) rot(g, best_i, best_j);

        // 획득, 연쇄
        int sum = 0;
        while (true) {
            int v = collect(g);
            if (v == 0) break;
            sum += v;
            fill();
        }
        ans.push_back(sum);
    }

    for (int i = 0; i < (int)ans.size(); i++)
        cout << ans[i] << (i + 1 < (int)ans.size() ? " " : "\n");
    return 0;
}