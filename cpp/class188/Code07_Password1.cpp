// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code07_Password1
// 题目：所有可能的密码串 · POJ 1780 Code
//   n 位密码，每位取值 [0,9]，共 10^n 种。构造最短字符串使所有密码都作为
//   连续子串出现，并要求字典序最小。多组数据，读到 0 结束。
//   1 <= n <= 6
// 题目链接：http://poj.org/problem?id=1780
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Password1.cpp -o Code07_1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code07_Password1 {

    static constexpr int MAXN = 1000002;

    inline static int n, k, m;
    inline static int cur[MAXN];
    inline static int path[MAXN];
    inline static int cntp;

    inline static int sta[MAXN][2];
    inline static int u, e;
    inline static int stacksize;

    static void push(int u, int e) {
        sta[stacksize][0] = u;
        sta[stacksize][1] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = sta[stacksize][0];
        e = sta[stacksize][1];
    }

    static void prepare(int len, int num) {
        n = len;
        k = num;
        m = 1;
        for (int i = 1; i <= n - 1; i++) {
            m *= k;
        }
        for (int i = 0; i < m; i++) {
            cur[i] = 0;
        }
        cntp = 0;
    }

    static void euler(int node, int edge) {
        stacksize = 0;
        push(node, edge);
        while (stacksize > 0) {
            pop();
            if (cur[u] < k) {
                int ne = cur[u]++;
                push(u, e);
                push((u * k + ne) % m, ne);
            } else {
                path[++cntp] = e;
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_Password1;
    int len;
    int num = 10;
    cin >> len;
    while (len != 0) {
        C::prepare(len, num);
        C::euler(0, -1);
        for (int i = 1; i <= C::n - 1; i++) {
            cout << "0";
        }
        for (int i = C::cntp - 1; i >= 1; i--) {
            cout << C::path[i];
        }
        cout << "\n";
        cin >> len;
    }
    return 0;
}
#endif