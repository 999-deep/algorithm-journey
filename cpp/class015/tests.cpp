// tests.cpp —— 第 015 集【入门】栈的入门题目-最小栈
// 对拍：MinStack1 / MinStack2 vs 暴力栈（getMin 全扫）
// 边界：MinStack2 撑满 MAXN 个元素
#define NO_MAIN
#include "GetMinStack.cpp"

#include <random>

using namespace std;

// 暴力栈：所有操作都是朴素的，getMin 直接扫一遍
struct BruteStack {
    vector<int> v;

    void push(int val) { v.push_back(val); }
    void pop() { v.pop_back(); }
    int top() { return v.back(); }
    int getMin() {
        int m = v[0];
        for (int x : v) m = min(m, x);
        return m;
    }
    bool empty() const { return v.empty(); }
};

static void check(bool ok, const string& what) {
    if (!ok) {
        cout << "FAIL: " << what << "\n";
        exit(1);
    }
}

// 随机对拍：随机 push/pop，随时比对 top/getMin
static void randomTest(int rounds, int maxVal) {
    mt19937 rng(20251211u + rounds);
    uniform_int_distribution<int> valDis(-maxVal, maxVal);
    uniform_int_distribution<int> opDis(0, 2);

    BruteStack brute;
    GetMinStack::MinStack1 s1;
    GetMinStack::MinStack2 s2;

    for (int step = 0; step < rounds; step++) {
        // 栈空时只能 push，避免 pop 空栈
        bool canPop = !brute.empty();
        int op = opDis(rng);
        if (!canPop) op = 0;

        if (op == 0) {
            int val = valDis(rng);
            brute.push(val);
            s1.push(val);
            s2.push(val);
        } else if (op == 1) {
            brute.pop();
            s1.pop();
            s2.pop();
        } else {
            check(s1.top() == brute.top(), "MinStack1 top mismatch");
            check(s2.top() == brute.top(), "MinStack2 top mismatch");
        }

        if (!brute.empty()) {
            int want = brute.getMin();
            check(s1.getMin() == want, "MinStack1 getMin mismatch");
            check(s2.getMin() == want, "MinStack2 getMin mismatch");
            check(s1.top() == brute.top(), "MinStack1 top mismatch (post)");
            check(s2.top() == brute.top(), "MinStack2 top mismatch (post)");
        }
    }
}

// 大边界：MinStack2 的 MAXN = 8001，正好塞满，再逐个弹空验证
static void boundaryTest() {
    const int N = GetMinStack::MinStack2::MAXN; // 8001
    GetMinStack::MinStack2 s;
    BruteStack brute;

    // 单调递减压栈，最小值 = 最后压入的值
    for (int i = 0; i < N; i++) {
        int val = N - i;
        s.push(val);
        brute.push(val);
        check(s.top() == val, "boundary top after push");
        check(s.getMin() == brute.getMin(), "boundary getMin after push");
    }
    check(s.getMin() == 1, "boundary min should be 1");

    // 逐个弹空，边弹边对拍
    for (int i = N - 1; i >= 1; i--) {
        s.pop();
        brute.pop();
        check(s.top() == brute.top(), "boundary top after pop");
        check(s.getMin() == brute.getMin(), "boundary getMin after pop");
    }
    s.pop();
    brute.pop();
    check(brute.empty(), "brute should be empty");

    // 弹空后重新压入，确认 size 复位正确
    s.push(-7);
    check(s.top() == -7, "top after refill");
    check(s.getMin() == -7, "getMin after refill");

    // 重复值 / 最小值被弹走的经典场景
    GetMinStack::MinStack1 s1;
    s1.push(0); s1.push(1); s1.push(0);
    check(s1.getMin() == 0, "dup min");
    s1.pop();
    check(s1.getMin() == 0, "dup min after pop");
    s1.pop();
    check(s1.getMin() == 0, "dup min after second pop");

    // INT_MIN / INT_MAX 两极值
    GetMinStack::MinStack1 s3;
    s3.push(INT_MAX);
    s3.push(INT_MIN);
    s3.push(0);
    check(s3.getMin() == INT_MIN, "extreme min");
    s3.pop();
    s3.pop();
    check(s3.getMin() == INT_MAX, "extreme min after pops");
}

int main() {
    for (int t = 0; t < 200; t++) {
        randomTest(500, 10);
        randomTest(500, 1000000);
    }
    boundaryTest();
    cout << "all pass\n";
    return 0;
}
