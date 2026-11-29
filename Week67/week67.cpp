#include <iostream>
#include <unordered_map>
#include <string>
using namespace std;

int k, m;
string s;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> s >> k >> m;

    unordered_map<long long, int> cnt;

    long long pattern = 0;
    long long mask = (1LL << k) - 1;

    for (int i = 0; i < s.size(); i++) {
        // 새로운 비트 추가 및 최근 k자리 유지
        pattern = ((pattern << 1) | (s[i] - '0')) & mask;

        // k자리 패턴이 완성되면 등장 횟수 증가
        if (i >= k - 1) {
            if (++cnt[pattern] >= m) {
                cout << 1;
                return 0;
            }
        }
    }

    cout << 0;
    
    return 0;
}