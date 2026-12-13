// ============================================================
// 第 039 集【必备】嵌套类问题的递归解题套路  ·  Code03_NumberOfAtoms
// 题目：含有嵌套的分子式求原子数量（Number of Atoms）
//   给定合法分子式（元素首字母大写、可跟小写、可带数字、可带嵌套括号），
//   按元素名升序输出「元素 + 数量（数量为 1 时省略）」。
// 题目链接：https://leetcode.cn/problems/number-of-atoms/
// 原文件  ：src/class039/Code03_NumberOfAtoms.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_NumberOfAtoms.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把类名改成 Solution。
//          原 java 的 TreeMap 在这里换成 std::map<string,int>：
//          两者都按 key 升序，元素名都是 ASCII，排序结果完全一致。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_NumberOfAtoms {

    inline static int where = 0;

    static string countOfAtoms(const string& str) {
        where = 0;
        map<string, int> mp = f(str, 0);
        string ans;
        for (const auto& kv : mp) {
            ans += kv.first;
            int cnt = kv.second;
            if (cnt > 1) {
                ans += to_string(cnt);
            }
        }
        return ans;
    }

    // s[i....]开始计算，遇到字符串终止 或者 遇到 ) 停止
    // 返回 : 自己负责的这一段的结果，有序表！
    // 返回之间，更新全局变量where，为了上游函数知道从哪继续！
    static map<string, int> f(const string& s, int i) {
        // ans是总表
        map<string, int> ans;
        // 之前收集到的名字，历史一部分
        string name;
        // 之前收集到的有序表，历史一部分
        // 原 java 里 pre 可以是 null，这里用指针表达「空」
        map<string, int> preStore;
        const map<string, int>* pre = nullptr;
        // 历史翻几倍
        int cnt = 0;
        while (i < (int)s.size() && s[i] != ')') {
            if ((s[i] >= 'A' && s[i] <= 'Z') || s[i] == '(') {
                fill(ans, name, pre, cnt);
                name.clear();
                pre = nullptr;
                cnt = 0;
                if (s[i] >= 'A' && s[i] <= 'Z') {
                    name.push_back(s[i++]);
                } else {
                    // 遇到 (
                    preStore = f(s, i + 1);
                    pre = &preStore;
                    i = where + 1;
                }
            } else if (s[i] >= 'a' && s[i] <= 'z') {
                name.push_back(s[i++]);
            } else {
                cnt = cnt * 10 + s[i++] - '0';
            }
        }
        fill(ans, name, pre, cnt);
        where = i;
        return ans;
    }

    // 结算「刚收集完的一个整体」：要么是一个元素名，要么是括号里的子表
    static void fill(map<string, int>& ans, const string& name, const map<string, int>* pre, int cnt) {
        if (!name.empty() || pre != nullptr) {
            cnt = cnt == 0 ? 1 : cnt;
            if (!name.empty()) {
                ans[name] += cnt;
            } else {
                for (const auto& kv : *pre) {
                    ans[kv.first] += kv.second * cnt;
                }
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 本地自测：读一行分子式，输出原子统计
    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        cout << Code03_NumberOfAtoms::countOfAtoms(line) << '\n';
    }
    return 0;
}
#endif