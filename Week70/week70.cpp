#include <iostream>
using namespace std;

int r, c, k;
int a[101][101];
int n = 3, m = 3;   // n: 행 개수, m: 열 개수

// 모든 행에 대해 연산
void row_op() {
    int new_m = 0;
    for (int i = 1; i <= n; i++) {
        // 숫자별 개수 세기
        int cnt[101] = {};
        for (int j = 1; j <= m; j++) {
            cnt[a[i][j]]++;
            a[i][j] = 0;            // 센 다음 바로 지움
        }
        cnt[0] = 0;

        // 빈도 작은 순 , 숫자 작은 순으로 다시 채우기
        int len = 0;
        for (int f = 1; f <= 100; f++)
            for (int num = 1; num <= 100; num++)
                if (cnt[num] == f && len < 100) {
                    a[i][++len] = num;
                    a[i][++len] = f;
                }
        new_m = max(new_m, len);
    }
    m = new_m;
}

// 행과 열 뒤집기
void transpose() {
    for (int i = 1; i <= 100; i++)
        for (int j = i + 1; j <= 100; j++) swap(a[i][j], a[j][i]);
    swap(n, m);
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> r >> c >> k;
    for (int i = 1; i <= 3; i++)
        for (int j = 1; j <= 3; j++) cin >> a[i][j];

    for (int t = 0; t <= 100; t++) {
        if (a[r][c] == k) {
            cout << t;
            return 0;
        }
        if (n >= m) row_op();
        else {            // 열 연산 = 뒤집고 행 연산 후 다시 뒤집기
            transpose();
            row_op();
            transpose();
        }
    }
    cout << -1;
    return 0;
}