// ============================================================
// 第 038 集【必备】常见经典递归过程解析  ·  Code01_Subsequences
// 题目：字符串的全部子序列（去重）
//   给定字符串 str，返回它的全部子序列；子序列本身允许重复出现，
//   但本题要求结果集合里不能有重复的子序列。
// 题目链接：https://www.nowcoder.com/practice/92e6247998294f2c933906fdedbc6e6a
// 原文件  ：src/class038/Code01_Subsequences.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Subsequences.cpp -o Code01
// 提交牛客时把类名 Code01_Subsequences 改成 Solution，方法名保持不变。
// ============================================================
// 字符串的全部子序列
// 子序列本身是可以有重复的，只是这个题目要求去重
// 测试链接 : https://www.nowcoder.com/practice/92e6247998294f2c933906fdedbc6e6a
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（提交牛客时改名 Solution）
struct Code01_Subsequences {

    // 版本一：用 StringBuilder 拼路径，叶子处 toString 收进 set 去重
    // Java 的 StringBuilder 在 C++ 里对应 std::string：push_back 加、pop_back 删
    static vector<string> generatePermutation1(const string& str) {
        vector<char> s(str.begin(), str.end());
        set<string> st;
        string path;
        f1(s, 0, path, st);
        int m = (int) st.size();
        vector<string> ans;
        ans.reserve(m);
        for (const string& cur : st) {
            ans.push_back(cur);
        }
        return ans;
    }

    // s[i...]，之前决定的路径path，set收集结果时去重
    static void f1(const vector<char>& s, int i, string& path, set<string>& st) {
        if (i == (int) s.size()) {
            st.insert(path);
        } else {
            path.push_back(s[i]); // 加到路径中去
            f1(s, i + 1, path, st);
            path.pop_back(); // 从路径中移除
            f1(s, i + 1, path, st);
        }
    }

    // 版本二：预先开一个 char 数组当路径，用 size 记录当前填到哪，
    // 叶子处按 [0, size) 构造字符串，省掉反复 deleteCharAt 的搬移
    static vector<string> generatePermutation2(const string& str) {
        vector<char> s(str.begin(), str.end());
        set<string> st;
        // 原 Java 是 new char[s.length]；这里多开 1 字节，
        // 避免空串时 string(path, 0) 传空指针（C++ 里属于未定义行为）
        vector<char> path(s.size() + 1, '\0');
        f2(s, 0, path.data(), 0, st);
        int m = (int) st.size();
        vector<string> ans;
        ans.reserve(m);
        for (const string& cur : st) {
            ans.push_back(cur);
        }
        return ans;
    }

    // path[0, size) 是已经决定的路径
    static void f2(const vector<char>& s, int i, char* path, int size, set<string>& st) {
        if (i == (int) s.size()) {
            st.insert(string(path, size));
        } else {
            path[size] = s[i];
            f2(s, i + 1, path, size + 1, st);
            f2(s, i + 1, path, size, st);
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 没有 main（牛客接口题），这里给一个本地调试入口：
    // 输入一个字符串（可带双引号），输出不重复子序列的个数和每个子序列。
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string str;
    if (!(cin >> str)) {
        return 0;
    }
    // 牛客的样例输入是带双引号的，例如 "abc"
    if (str.size() >= 2 && str.front() == '"' && str.back() == '"') {
        str = str.substr(1, str.size() - 2);
    }
    vector<string> ans = Code01_Subsequences::generatePermutation1(str);
    cout << ans.size() << '\n';
    for (const string& s : ans) {
        cout << s << '\n';
    }
    return 0;
}
#endif