// ============================================================
// 第 056 集【必备】并查集-上  ·  Code02_UnionFindLuogu
// 题目：并查集模版（洛谷 P3367）
//   z=1 合并 x、y 所在集合；z=2 查询是否同集合（Y/N）。
// 题目链接：https://www.luogu.com.cn/problem/P3367
// 原文件  ：src/class056/Code02_UnionFindLuogu.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_UnionFindLuogu.cpp -o Code02
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           union 是 C++ 关键字，方法名改为 union_。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 并查集模版(洛谷)
// 本实现用递归函数实现路径压缩，而且省掉了小挂大的优化，一般情况下可以省略
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code02_UnionFindLuogu {

    static const int MAXN = 200001;

    inline static int father[MAXN];

    inline static int n;

    static void build() {
        for (int i = 0; i <= n; i++) {
            father[i] = i;
        }
    }

    // 递归版路径压缩：一层层往上找，回溯时把沿途节点直接接到代表上
    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    static bool isSameSet(int x, int y) {
        return find(x) == find(y);
    }

    // 原方法名 union，C++ 里 union 是关键字，只能改名
    static void union_(int x, int y) {
        father[find(x)] = find(y);
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_UnionFindLuogu;
    while (cin >> C::n) {
        C::build();
        int m;
        cin >> m;
        for (int i = 0; i < m; i++) {
            int z, x, y;
            cin >> z >> x >> y;
            if (z == 1) {
                C::union_(x, y);
            } else {
                cout << (C::isSameSet(x, y) ? "Y" : "N") << '\n';
            }
        }
    }
    return 0;
}
#endif