// ============================================================
// 第 090 集【必备】贪心经典题目专题2  ·  Code06_AbsoluteValueAddToArray
// 题目：加入差值绝对值直到长度固定
//   给定非负数组 arr，不断把「任意两数差的绝对值」中数组里没有的加入
//   （只加一份），直到长度不再变化，返回最终长度。
// 题目链接：来自真实大厂笔试，没有在线测试，对数器验证
// 原文件  ：src/class090/Code06_AbsoluteValueAddToArray.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_AbsoluteValueAddToArray.cpp -o Code06
// ============================================================
// 【原版修正】Java 用 int 存 max/gcd，本题没给数据范围，这里按原样保留 int，
//   并在 tests.cpp 里用不溢出的范围对拍。g++ 的 unordered_map 需要 <unordered_map>
//   （bits/stdc++.h 已包含）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_AbsoluteValueAddToArray {

    // 暴力方法
    // 为了验证
    static int len1(vector<int>& arr) {
        vector<int> list;
        unordered_set<int> set;
        for (int num : arr) {
            list.push_back(num);
            set.insert(num);
        }
        while (!finish(list, set))
            ;
        return (int)list.size();
    }

    static bool finish(vector<int>& list, unordered_set<int>& set) {
        int len = (int)list.size();
        for (int i = 0; i < len; i++) {
            for (int j = i + 1; j < len; j++) {
                int abs = std::abs(list[i] - list[j]);
                if (!set.count(abs)) {
                    list.push_back(abs);
                    set.insert(abs);
                }
            }
        }
        return len == (int)list.size();
    }

    // 正式方法
    // 时间复杂度O(n)
    static int len2(vector<int>& arr) {
        int max = 0;
        // 找到任意一个非0的值
        int gcd = 0;
        for (int num : arr) {
            max = std::max(max, num);
            if (num != 0) {
                gcd = num;
            }
        }
        if (gcd == 0) { // 数组中都是0
            return (int)arr.size();
        }
        // 不都是0
        // 0 7次
        // 5 5次
        unordered_map<int, int> cnts;
        for (int num : arr) {
            if (num != 0) {
                // 原版直接写 gcd = gcd(gcd, num)；C++ 里同名局部变量会遮蔽
                // 成员函数名，必须限定调用，否则编译不过。
                gcd = Code06_AbsoluteValueAddToArray::gcd(gcd, num);
            }
            cnts[num] = cnts[num] + 1;
        }
        int ans = max / gcd;
        int maxCnt = 0;
        for (auto& kv : cnts) {
            int key = kv.first;
            if (key != 0) {
                ans += kv.second - 1;
            }
            maxCnt = std::max(maxCnt, kv.second);
        }
        // 原版：cnts.getOrDefault(0, maxCnt > 1 ? 1 : 0)
        auto it = cnts.find(0);
        ans += (it != cnts.end()) ? it->second : (maxCnt > 1 ? 1 : 0);
        return ans;
    }

    // 原版方法名是 gcd；C++17 的 std::gcd 在 <numeric> 里，
    // 这里靠 struct 作用域隔离并显式限定调用，方法名保持不变。
    static int gcd(int m, int n) {
        return n == 0 ? m : gcd(n, m % n);
    }

    // 为了测试
    static vector<int> randomArray(int n, int v) {
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            ans[i] = rand() % v;
        }
        return ans;
    }

    // 为了测试
    static void selfTest() {
        int N = 50;
        int V = 100;
        int testTimes = 20000;
        cout << "测试开始" << "\n";
        for (int i = 0; i < testTimes; i++) {
            int n = rand() % N + 1;
            vector<int> nums = randomArray(n, V);
            int ans1 = len1(nums);
            int ans2 = len2(nums);
            if (ans1 != ans2) {
                cout << "出错了！" << "\n";
            }
        }
        cout << "测试结束" << "\n";
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    bool hasInput = false;
    while (cin >> n) {
        hasInput = true;
        vector<int> arr(n);
        for (int i = 0; i < n; i++) cin >> arr[i];
        cout << Code06_AbsoluteValueAddToArray::len2(arr) << "\n";
    }
    if (!hasInput) {   // 没有输入时还原原 Java main 的对数器
        Code06_AbsoluteValueAddToArray::selfTest();
    }
    return 0;
}
#endif