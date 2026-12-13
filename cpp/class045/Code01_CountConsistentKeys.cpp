// ============================================================
// 第 045 集【必备】前缀树的相关题目  ·  Code01_CountConsistentKeys
// 题目：牛牛和他的朋友们约定了一套接头密匙系统
//   密匙 b 与 a 一致 ⇔ len(b) <= len(a) 且对每个 1 <= i < len(b)，
//   有 b[i]-b[i-1] == a[i]-a[i-1]。给 m 个 b、n 个 a，返回每个 b 的答案。
// 题目链接：https://www.nowcoder.com/practice/c552d3b4dfda49ccb883a6371d9a6932
// 原文件  ：src/class045/Code01_CountConsistentKeys.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CountConsistentKeys.cpp -o Code01
// 说明    ：牛客「核心代码模式」，原 java 没有 main。提交时把外层类名改成
//           Solution（牛客只要方法体，struct 外壳去掉即可）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_CountConsistentKeys {

    static vector<int> countConsistentKeys(const vector<vector<int>>& b,
                                           const vector<vector<int>>& a) {
        build();
        string builder;
        // [3,6,50,10] -> "3#44#-40#"
        for (const vector<int>& nums : a) {
            builder.clear();                       // 原 java: builder.setLength(0)
            for (int i = 1; i < (int)nums.size(); i++) {
                builder += to_string(nums[i] - nums[i - 1]);
                builder += '#';
            }
            insert(builder);
        }
        vector<int> ans(b.size());
        for (int i = 0; i < (int)b.size(); i++) {
            builder.clear();
            const vector<int>& nums = b[i];
            for (int j = 1; j < (int)nums.size(); j++) {
                builder += to_string(nums[j] - nums[j - 1]);
                builder += '#';
            }
            ans[i] = count(builder);
        }
        clear();
        return ans;
    }

    // 如果将来增加了数据量，就改大这个值
    static const int MAXN = 2000001;

    inline static int tree[MAXN][12];
    inline static int pass[MAXN];
    inline static int cnt;

    static void build() {
        cnt = 1;
    }

    // '0' ~ '9' 10个 0~9
    // '#' 10
    // '-' 11
    static int path(char cha) {
        if (cha == '#') {
            return 10;
        } else if (cha == '-') {
            return 11;
        } else {
            return cha - '0';
        }
    }

    static void insert(const string& word) {
        int cur = 1;
        pass[cur]++;
        for (int i = 0, p; i < (int)word.size(); i++) {
            p = path(word[i]);
            if (tree[cur][p] == 0) {
                tree[cur][p] = ++cnt;
            }
            cur = tree[cur][p];
            pass[cur]++;
        }
    }

    static int count(const string& pre) {
        int cur = 1;
        for (int i = 0, p; i < (int)pre.size(); i++) {
            p = path(pre[i]);
            if (tree[cur][p] == 0) {
                return 0;
            }
            cur = tree[cur][p];
        }
        return pass[cur];
    }

    static void clear() {
        for (int i = 1; i <= cnt; i++) {
            // 原 java: Arrays.fill(tree[i], 0)
            memset(tree[i], 0, sizeof(tree[i]));
            pass[i] = 0;
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 演示：a 里插入 {"3#44#-40#", "2#2#"}，再查 b 的差分串能匹配多少个前缀
    vector<vector<int>> b = {{3, 6, 50, 10}, {1, 2}, {9}};
    vector<vector<int>> a = {{3, 6, 50, 10}, {0, 2, 4}};
    vector<int> ans = Code01_CountConsistentKeys::countConsistentKeys(b, a);
    for (int i = 0; i < (int)ans.size(); i++) {
        cout << ans[i] << (i + 1 == (int)ans.size() ? '\n' : ' ');
    }
    return 0;
}
#endif