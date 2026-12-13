// ============================================================
// 第 056 集【必备】并查集-上  ·  Code04_SimilarStringGroups
// 题目：相似字符串组（LeetCode 839）
//   交换 X 中两个不同位置的字母能得到 Y，则 X 与 Y 相似（自身相等也算）。
//   给定互为字母异位词的字符串列表，返回相似关系形成的组数。
// 题目链接：https://leetcode.cn/problems/similar-string-groups/
// 原文件  ：src/class056/Code04_SimilarStringGroups.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_SimilarStringGroups.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           union 是 C++ 关键字，方法名改为 union_。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 相似字符串组
// 如果交换字符串 X 中的两个不同位置的字母，使得它和字符串 Y 相等
// 那么称 X 和 Y 两个字符串相似
// 如果这两个字符串本身是相等的，那它们也是相似的
// 例如，"tars" 和 "rats" 是相似的 (交换 0 与 2 的位置)；
// "rats" 和 "arts" 也是相似的，但是 "star" 不与 "tars"，"rats"，或 "arts" 相似
// 总之，它们通过相似性形成了两个关联组：{"tars", "rats", "arts"} 和 {"star"}
// 注意，"tars" 和 "arts" 是在同一组中，即使它们并不相似
// 形式上，对每个组而言，要确定一个单词在组中，只需要这个词和该组中至少一个单词相似。
// 给你一个字符串列表 strs列表中的每个字符串都是 strs 中其它所有字符串的一个字母异位词。
// 返回 strs 中有多少字符串组
// 测试链接 : https://leetcode.cn/problems/similar-string-groups/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code04_SimilarStringGroups {

    static const int MAXN = 301;

    inline static int father[MAXN];

    inline static int sets;

    static void build(int n) {
        for (int i = 0; i < n; i++) {
            father[i] = i;
        }
        sets = n;
    }

    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    // 原方法名 union，C++ 里 union 是关键字，只能改名
    static void union_(int x, int y) {
        int fx = find(x);
        int fy = find(y);
        if (fx != fy) {
            father[fx] = fy;
            sets--;
        }
    }

    static int numSimilarGroups(vector<string>& strs) {
        int n = (int)strs.size();
        int m = (int)strs[0].size();
        build(n);
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (find(i) != find(j)) {
                    int diff = 0;
                    for (int k = 0; k < m && diff < 3; k++) {
                        // 原 java 是 strs[i].charAt(k)，C++ 直接下标
                        if (strs[i][k] != strs[j][k]) {
                            diff++;
                        }
                    }
                    if (diff == 0 || diff == 2) {
                        union_(i, j);
                    }
                }
            }
        }
        return sets;
    }

};