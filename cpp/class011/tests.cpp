// ============================================================
// 第 011 集 tests.cpp —— 对拍 + 边界
//   AddTwoNumbers：链表两数相加（逆序存储），与 long long 加法、与字符串大数加法交叉验证
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "AddTwoNumbers.cpp"

using LL = long long;

// ---------- 工具 ----------
static AddTwoNumbers::ListNode* build(const vector<int>& d) {
    // d[0] 是个位（逆序存储）
    AddTwoNumbers::ListNode* head = nullptr;
    AddTwoNumbers::ListNode* tail = nullptr;
    for (int v : d) {
        if (!head) {
            head = tail = new AddTwoNumbers::ListNode(v);
        } else {
            tail->next = new AddTwoNumbers::ListNode(v);
            tail = tail->next;
        }
    }
    return head;
}

static vector<int> toVec(AddTwoNumbers::ListNode* h) {
    vector<int> r;
    for (; h; h = h->next) r.push_back(h->val);
    return r;
}

static void freeList(AddTwoNumbers::ListNode* h) {
    while (h) {
        AddTwoNumbers::ListNode* n = h->next;
        delete h;
        h = n;
    }
}

static vector<int> numToVec(LL x) {
    vector<int> r;
    if (x == 0) return {0};
    while (x > 0) {
        r.push_back((int)(x % 10));
        x /= 10;
    }
    return r;
}

// 独立实现：字符串大数加法，返回逆序数位
static vector<int> strAdd(const vector<int>& a, const vector<int>& b) {
    vector<int> r;
    int i = 0, j = 0, carry = 0;
    while (i < (int)a.size() || j < (int)b.size() || carry) {
        int s = carry + (i < (int)a.size() ? a[i] : 0) + (j < (int)b.size() ? b[j] : 0);
        r.push_back(s % 10);
        carry = s / 10;
        i++;
        j++;
    }
    return r;
}

static int checks = 0;

static void expectEq(const vector<int>& got, const vector<int>& want, const string& tag) {
    if (got != want) {
        cout << "FAIL " << tag << "\n got : ";
        for (int v : got) cout << v;
        cout << "\n want: ";
        for (int v : want) cout << v;
        cout << "\n";
        exit(1);
    }
    checks++;
}

static void runCase(const vector<int>& a, const vector<int>& b, const string& tag) {
    AddTwoNumbers::ListNode* h1 = build(a);
    AddTwoNumbers::ListNode* h2 = build(b);
    AddTwoNumbers::ListNode* ans = AddTwoNumbers::Solution::addTwoNumbers(h1, h2);
    expectEq(toVec(ans), strAdd(a, b), tag);
    freeList(h1);
    freeList(h2);
    freeList(ans);
}

int main() {
    mt19937_64 rng(20251211);

    // 1) 小数据对拍：与 long long 加法比对（0 ~ 1e6）
    for (int t = 0; t < 3000; t++) {
        LL a = (LL)(rng() % 1000000);
        LL b = (LL)(rng() % 1000000);
        if (t % 50 == 0) a = (t % 100 == 0) ? 0 : 1000000; // 掺几个端点
        runCase(numToVec(a), numToVec(b), "small a=" + to_string(a) + " b=" + to_string(b));
    }

    // 2) 定点用例
    runCase({0}, {0}, "0+0");
    runCase({0}, {5}, "0+5");
    runCase({5}, {5}, "5+5=10");
    runCase({9}, {9}, "9+9=18");
    runCase({9, 9, 9}, {1}, "999+1");         // 连续进位
    runCase({1}, {9, 9, 9}, "1+999");         // 长度不齐
    runCase({2, 4, 3}, {5, 6, 4}, "342+465=807");
    runCase({9, 9, 9, 9, 9, 9, 9}, {9, 9, 9, 9}, "长进位");

    // 3) 随机长数对拍：长度 1~100，与独立字符串加法交叉验证
    for (int t = 0; t < 2000; t++) {
        int n = 1 + (int)(rng() % 100);
        int m = 1 + (int)(rng() % 100);
        vector<int> a(n), b(m);
        for (int i = 0; i < n; i++) a[i] = (int)(rng() % 10);
        for (int i = 0; i < m; i++) b[i] = (int)(rng() % 10);
        if (n > 1 && a.back() == 0) a.back() = 1; // 遵循题面：高位不为 0
        if (m > 1 && b.back() == 0) b.back() = 1;
        runCase(a, b, "long n=" + to_string(n) + " m=" + to_string(m));
    }

    // 4) 最大边界：100 位全 9 + 1 → 1 后面 100 个 0（101 位）
    {
        vector<int> a(100, 9), b{1};
        runCase(a, b, "100x9 + 1");
        vector<int> want(101, 0);
        want[100] = 1;
        AddTwoNumbers::ListNode* h1 = build(a);
        AddTwoNumbers::ListNode* h2 = build(b);
        AddTwoNumbers::ListNode* ans = AddTwoNumbers::Solution::addTwoNumbers(h1, h2);
        expectEq(toVec(ans), want, "100x9+1 carry-out len=101");
        // 结果链表长度必须是 101，末位（最高位）必须是 1
        int len = 0;
        AddTwoNumbers::ListNode* last = nullptr;
        for (AddTwoNumbers::ListNode* p = ans; p; p = p->next) {
            len++;
            last = p;
        }
        if (len != 101 || last->val != 1) {
            cout << "FAIL carry chain len=" << len << "\n";
            exit(1);
        }
        checks++;
        freeList(h1);
        freeList(h2);
        freeList(ans);
    }

    // 5) 边界：100 位全 9 + 100 位全 9 → 198 后面 99 个... 即 2*999..9
    {
        vector<int> a(100, 9);
        runCase(a, a, "100x9 + 100x9");
    }

    // 6) 边界：一长一短（100 位 + 1 位），验证 h1/h2 提前走空
    {
        vector<int> a(100, 1), b{9};
        runCase(a, b, "100-digit + 1-digit");
        runCase(b, a, "1-digit + 100-digit");
    }

    cout << "all pass  (" << checks << " checks)\n";
    return 0;
}