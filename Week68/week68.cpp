#include <bits/stdc++.h>
using namespace std;

int n, t, f[51][51], b[51][51];
bool vis[51][51], defense[51][51];
int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
int cnt[] = {0, 1, 1, 2, 1, 2, 2, 3}; // 음식 종류 개수

struct Node {
    int r, c;
};

bool cmp(Node a, Node b_node) {
    int x = cnt[f[a.r][a.c]], y = cnt[f[b_node.r][b_node.c]];
    if (x != y) return x < y;
    if (b[a.r][a.c] != b[b_node.r][b_node.c]) return b[a.r][a.c] > b[b_node.r][b_node.c];
    if (a.r != b_node.r) return a.r < b_node.r;
    return a.c < b_node.c;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> n >> t;

    // 음식 입력 (비트마스킹)
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            char ch;
            cin >> ch;
            if (ch == 'T') f[i][j] = 1;
            if (ch == 'C') f[i][j] = 2;
            if (ch == 'M') f[i][j] = 4;
        }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) cin >> b[i][j];

    while (t--) {
        // 매일 초기화
        memset(vis, 0, sizeof(vis));
        memset(defense, 0, sizeof(defense));
        vector<Node> leaders;

        // 아침 + 점심
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                if (vis[i][j]) continue;

                queue<Node> q;
                q.push({i, j});
                vis[i][j] = true;

                Node leader = {i, j};
                int size = 0;

                // BFS로 동일 음식 그룹 탐색
                while (!q.empty()) {
                    Node p = q.front();
                    q.pop();
                    size++;

                    // 대표자 갱신
                    if (cmp(p, leader)) leader = p;

                    for (int d = 0; d < 4; d++) {
                        int r = p.r + dr[d];
                        int c = p.c + dc[d];

                        // 범위 및 방문 여부 확인
                        if (r < 0 || r >= n || c < 0 || c >= n) continue;
                        if (vis[r][c] || f[r][c] != f[i][j]) continue;

                        vis[r][c] = true;
                        q.push({r, c});
                    }
                }
                // 대표자에게 전달
                b[leader.r][leader.c] += size;
                leaders.push_back(leader);
            }
        // 대표자 전파 순서 정렬
        sort(leaders.begin(), leaders.end(), cmp);

        // 저녁 전파
        for (int i = 0; i < leaders.size(); i++) {
            int r = leaders[i].r, c = leaders[i].c;
            if (defense[r][c]) continue;

            int food = f[r][c];  // 음식
            int d = b[r][c] % 4; // 전파 방향
            int x = b[r][c] - 1; // 간절함
            b[r][c] = 1;

            while (x > 0) {
                r += dr[d];
                c += dc[d];

                // 범위 초과 또는 동일 음식 확인
                if (r < 0 || r >= n || c < 0 || c >= n) break;
                if (f[r][c] == food) continue;

                defense[r][c] = true;

                if (x > b[r][c]) {
                    // 강한 전파
                    x -= b[r][c] + 1;
                    b[r][c]++;
                    f[r][c] = food;
                } else {
                    // 약한 전파
                    b[r][c] += x;
                    f[r][c] |= food;
                    break;
                }
            }
        }

        int sum[8] = {0};
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) sum[f[i][j]] += b[i][j];

        // 지정된 순서대로 출력
        int order[] = {7, 3, 5, 6, 4, 2, 1};
        for (int i = 0; i < 7; i++)
            cout << sum[order[i]] << " ";
        cout << "\n";
    }
}