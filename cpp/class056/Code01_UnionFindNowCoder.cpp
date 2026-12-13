// ============================================================
// 第 056 集【必备】并查集-上  ·  Code01_UnionFindNowCoder
// 题目：并查集模版（牛客）
//   维护 1..n 的集合：op=1 查询 x、y 是否同集合（Yes/No），op=2 合并 x、y 所在集合。
// 题目链接：https://www.nowcoder.com/practice/e7ed657974934a30b2010046536a5372
// 原文件  ：src/class056/Code01_UnionFindNowCoder.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_UnionFindNowCoder.cpp -o Code01
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           union 是 C++ 关键字，方法名改为 union_，其余名字一律保留。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 并查集模版(牛客)
// 路径压缩 + 小挂大
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code01_UnionFindNowCoder {

    static const int MAXN = 1000001;

    inline static int father[MAXN];

    // 原变量名就叫 size：它只在类作用域里，不会被 std::size 抢走；
    // find 里另有一个同名局部变量 int size，同样按原样保留（Java 也是这么遮蔽的）
    inline static int size[MAXN];

    inline static int stack[MAXN];

    inline static int n;

    static void build() {
        for (int i = 0; i <= n; i++) {
            father[i] = i;
            size[i] = 1;
        }
    }

    // i号节点，往上一直找，找到代表节点返回！
    static int find(int i) {
        // 沿途收集了几个点
        int size = 0;
        while (i != father[i]) {
            stack[size++] = i;
            i = father[i];
        }
        // 沿途节点收集好了，i已经跳到代表节点了
        while (size > 0) {
            father[stack[--size]] = i;
        }
        return i;
    }

    static bool isSameSet(int x, int y) {
        return find(x) == find(y);
    }

    // 原方法名 union，C++ 里 union 是关键字，只能改名
    static void union_(int x, int y) {
        int fx = find(x);
        int fy = find(y);
        if (fx != fy) {
            // fx是集合的代表：拿大小
            // fy是集合的代表：拿大小
            if (size[fx] >= size[fy]) {
                size[fx] += size[fy];
                father[fy] = fx;
            } else {
                size[fy] += size[fx];
                father[fx] = fy;
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    // 原 java 用 StreamTokenizer，这里用关同步的 cin，等价且够快
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_UnionFindNowCoder;
    // 原 java 用 while (in.nextToken() != TT_EOF) 支持多组数据，这里对应 while (cin >> n)
    while (cin >> C::n) {
        C::build();
        int m;
        cin >> m;
        for (int i = 0; i < m; i++) {
            int op, x, y;
            cin >> op >> x >> y;
            if (op == 1) {
                cout << (C::isSameSet(x, y) ? "Yes" : "No") << '\n';
            } else {
                C::union_(x, y);
            }
        }
    }
    return 0;
}
#endif