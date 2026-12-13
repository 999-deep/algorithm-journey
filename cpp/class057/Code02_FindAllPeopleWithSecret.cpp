// ============================================================
// 第 057 集【必备】并查集-下  ·  Code02_FindAllPeopleWithSecret
// 题目：找出知晓秘密的所有专家（LeetCode 2092）
//   n 个专家，meetings[i] = [x, y, time] 表示两人某时刻开会；
//   专家 0 在时刻 0 把秘密告诉 firstPerson，同刻可瞬时传播，
//   求最终所有知道秘密的人。
// 题目链接：https://leetcode.cn/problems/find-all-people-with-secret/
// 原文件  ：src/class057/Code02_FindAllPeopleWithSecret.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_FindAllPeopleWithSecret.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           union 是 C++ 关键字，方法名改为 union_。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 找出知晓秘密的所有专家
// 给你一个整数 n ，表示有 n 个专家从 0 到 n - 1 编号
// 另外给你一个下标从 0 开始的二维整数数组 meetings
// 其中 meetings[i] = [xi, yi, timei] 表示专家 xi 和专家 yi 在时间 timei 要开一场会
// 一个专家可以同时参加 多场会议 。最后，给你一个整数 firstPerson
// 专家 0 有一个 秘密 ，最初，他在时间 0 将这个秘密分享给了专家 firstPerson
// 接着，这个秘密会在每次有知晓这个秘密的专家参加会议时进行传播
// 更正式的表达是，每次会议，如果专家 xi 在时间 timei 时知晓这个秘密
// 那么他将会与专家 yi 分享这个秘密，反之亦然。秘密共享是 瞬时发生 的
// 也就是说，在同一时间，一个专家不光可以接收到秘密，还能在其他会议上与其他专家分享
// 在所有会议都结束之后，返回所有知晓这个秘密的专家列表
// 你可以按 任何顺序 返回答案
// 链接测试 : https://leetcode.cn/problems/find-all-people-with-secret/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code02_FindAllPeopleWithSecret {

    static const int MAXN = 100001;

    inline static int father[MAXN];

    // 集合的标签信息 : 设置集合的一些属性
    // 属性在哪？secret[代表元素] 代表集合的属性
    inline static bool secret[MAXN];

    static void build(int n, int first) {
        for (int i = 0; i < n; i++) {
            father[i] = i;
            secret[i] = false;
        }
        father[first] = 0;
        secret[0] = true;
    }

    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    static void union_(int x, int y) {
        int fx = find(x);
        int fy = find(y);
        if (fx != fy) {
            father[fx] = fy;
            secret[fy] |= secret[fx];
        }
    }

    // 会议排序 : m * log m
    // 处理过程 : O(m)
    // 收集答案 : O(n)
    static vector<int> findAllPeople(int n, vector<array<int, 3>>& meetings, int first) {
        build(n, first);
        // {0 : 专家   1 : 专家编号   2 : 时刻}
        sort(meetings.begin(), meetings.end(),
             [](const array<int, 3>& a, const array<int, 3>& b) { return a[2] < b[2]; });
        int m = (int)meetings.size();
        for (int l = 0, r; l < m;) {
            r = l;
            while (r + 1 < m && meetings[l][2] == meetings[r + 1][2]) {
                r++;
            }
            // l....r这些会议，一定是一个时刻
            for (int i = l; i <= r; i++) {
                union_(meetings[i][0], meetings[i][1]);
            }
            // 有小的撤销行为，但这不是可撤销并查集
            // 只是每一批没有知道秘密的专家重新建立集合而已
            for (int i = l, a, b; i <= r; i++) {
                a = meetings[i][0];
                b = meetings[i][1];
                if (!secret[find(a)]) {
                    father[a] = a;
                }
                if (!secret[find(b)]) {
                    father[b] = b;
                }
            }
            l = r + 1;
        }
        vector<int> ans;
        for (int i = 0; i < n; i++) {
            if (secret[find(i)]) {
                ans.push_back(i);
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式：本文件没有输入输出，测试见 tests.cpp
    return 0;
}
#endif