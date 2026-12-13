// ============================================================
// 第 009 集 tests.cpp —— 单双链表反转 对拍 / 边界检查
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe   ->   必须打印 all pass
// ============================================================
#define NO_MAIN
#include "ListReverse.cpp"

#include <random>

using namespace std;
using LR = ListReverse;
using Node = LR::ListNode;
using DNode = LR::DoubleListNode;

static mt19937 rng(20261211u);

// ---------- 工具：数组 -> 单链表（尾插，返回头） ----------
static Node* buildList(const vector<int>& v) {
    Node* head = nullptr;
    Node* tail = nullptr;
    for (int x : v) {
        Node* cur = new Node(x);
        if (!head) head = tail = cur;
        else { tail->next = cur; tail = cur; }
    }
    return head;
}

// 顺序读链表成数组，并顺手检查没有环（最多走 n+1 步）
static vector<int> toVector(Node* head, int expectLen) {
    vector<int> v;
    while (head) {
        v.push_back(head->val);
        head = head->next;
        if ((int)v.size() > expectLen + 1) {
            cout << "FAIL: list length overflow (possible cycle)\n";
            exit(1);
        }
    }
    return v;
}

static void freeList(Node* head) {
    while (head) {
        Node* nxt = head->next;
        delete head;
        head = nxt;
    }
}

// 独立实现：递归版反转，用来和迭代版交叉验证
static Node* reverseListRec(Node* head) {
    if (!head || !head->next) return head;
    Node* last = reverseListRec(head->next);
    head->next->next = head;
    head->next = nullptr;
    return last;
}

// ---------- 1. 按值传递 / 按引用传递语义（对齐原 main 的输出） ----------
static void testPassByValue() {
    int a = 10;
    LR::f(a);
    if (a != 10) { cout << "FAIL: f should not modify a, got " << a << "\n"; exit(1); }

    auto* b = new LR::Number(5);
    LR::g1(b);
    if (b == nullptr) { cout << "FAIL: g1 should not null the caller pointer\n"; exit(1); }
    if (b->val != 5) { cout << "FAIL: g1 changed val\n"; exit(1); }
    LR::g2(b);
    if (b->val != 6) { cout << "FAIL: g2 should set val=6, got " << b->val << "\n"; exit(1); }

    int c[4] = {1, 2, 3, 4};
    LR::g3(c);
    if (c[0] != 1) { cout << "FAIL: g3 should not modify array\n"; exit(1); }
    LR::g4(c);
    if (c[0] != 100) { cout << "FAIL: g4 should set c[0]=100, got " << c[0] << "\n"; exit(1); }
    delete b;
}

// ---------- 2. 单链表反转：小数据暴力对拍 ----------
static void testReverseListSmall() {
    // 边界：空链表、单节点，先单独确认
    if (LR::Solution::reverseList(nullptr) != nullptr) {
        cout << "FAIL: reverse(empty) should be null\n"; exit(1);
    }
    {
        Node* one = new Node(7);
        Node* r = LR::Solution::reverseList(one);
        if (r != one || r->val != 7 || r->next != nullptr) {
            cout << "FAIL: reverse(single node)\n"; exit(1);
        }
        delete one;
    }

    for (int iter = 0; iter < 2000; ++iter) {
        int n = (int)(rng() % 30);          // 0..29
        vector<int> v(n);
        for (int& x : v) x = (int)(rng() % 201) - 100;

        Node* head = buildList(v);
        Node* got = LR::Solution::reverseList(head);

        vector<int> want(v.rbegin(), v.rend());
        vector<int> gotVec = toVector(got, n);
        if (gotVec != want) {
            cout << "FAIL: reverseList mismatch, n=" << n << "\n";
            exit(1);
        }
        freeList(got);
    }
}

// ---------- 3. 单链表反转：迭代 vs 递归，最大长度 5000 ----------
static void testReverseListMax() {
    for (int n : {1, 2, 3, 100, 4999, 5000}) {
        vector<int> v(n);
        for (int& x : v) x = (int)(rng() % 2000000001) - 1000000000;

        Node* h1 = buildList(v);
        Node* h2 = buildList(v);   // 同一份数据建两条链

        Node* r1 = LR::Solution::reverseList(h1);
        Node* r2 = reverseListRec(h2);

        vector<int> v1 = toVector(r1, n);
        vector<int> v2 = toVector(r2, n);
        vector<int> want(v.rbegin(), v.rend());
        if (v1 != want || v2 != want) {
            cout << "FAIL: max-size reverse mismatch at n=" << n << "\n";
            exit(1);
        }
        // 反转后头节点必须没有 next 的“前驱残留”（尾节点 next 为空由 toVector 保证）
        if (n > 0 && r1->val != want[0]) {
            cout << "FAIL: head value wrong at n=" << n << "\n";
            exit(1);
        }
        freeList(r1);
        freeList(r2);
    }
}

// ---------- 4. 双链表反转：双向一致性 + 头尾边界 ----------
static void testReverseDoubleList() {
    // 空链表
    if (LR::reverseDoubleList(nullptr) != nullptr) {
        cout << "FAIL: reverseDouble(empty) should be null\n"; exit(1);
    }
    // 单节点
    {
        auto* one = new DNode(42);
        DNode* r = LR::reverseDoubleList(one);
        if (r != one || r->value != 42 || r->next != nullptr || r->last != nullptr) {
            cout << "FAIL: reverseDouble(single node)\n"; exit(1);
        }
        delete one;
    }

    for (int iter = 0; iter < 1000; ++iter) {
        int n = 1 + (int)(rng() % 40);
        vector<int> v(n);
        for (int& x : v) x = (int)(rng() % 201) - 100;

        // 建双链表
        DNode* head = nullptr;
        DNode* tail = nullptr;
        for (int x : v) {
            auto* cur = new DNode(x);
            if (!head) head = tail = cur;
            else {
                tail->next = cur;
                cur->last = tail;
                tail = cur;
            }
        }

        DNode* r = LR::reverseDoubleList(head);

        // 正向读：必须是 v 的逆序，并且 last 链要能原路走回去
        vector<int> fwd;
        DNode* p = r;
        DNode* prev = nullptr;
        while (p) {
            if (p->last != prev) {
                cout << "FAIL: double list last-pointer broken (forward)\n"; exit(1);
            }
            fwd.push_back(p->value);
            prev = p;
            p = p->next;
        }
        vector<int> want(v.rbegin(), v.rend());
        if (fwd != want) { cout << "FAIL: reverseDoubleList forward mismatch\n"; exit(1); }
        if (r->last != nullptr) { cout << "FAIL: new head's last should be null\n"; exit(1); }

        // 反向读：从尾走 last，必须回到 v 的原顺序，且 next 链一致
        vector<int> bwd;
        DNode* q = prev;
        DNode* nxt = nullptr;
        while (q) {
            if (q->next != nxt) {
                cout << "FAIL: double list next-pointer broken (backward)\n"; exit(1);
            }
            bwd.push_back(q->value);
            nxt = q;
            q = q->last;
        }
        if (bwd != v) { cout << "FAIL: reverseDoubleList backward mismatch\n"; exit(1); }

        // 释放（沿 next）
        p = r;
        while (p) { DNode* t = p->next; delete p; p = t; }
    }

    // 最大长度 5000 的双链表（LeetCode 单链表上限，双链表取同量级）
    {
        int n = 5000;
        vector<int> v(n);
        for (int& x : v) x = (int)(rng() % 1000);
        DNode* head = nullptr;
        DNode* tail = nullptr;
        for (int x : v) {
            auto* cur = new DNode(x);
            if (!head) head = tail = cur;
            else { tail->next = cur; cur->last = tail; tail = cur; }
        }
        DNode* r = LR::reverseDoubleList(head);
        vector<int> fwd;
        DNode* p = r;
        DNode* prev = nullptr;
        while (p) {
            if (p->last != prev) { cout << "FAIL: max double list last broken\n"; exit(1); }
            fwd.push_back(p->value);
            prev = p;
            p = p->next;
        }
        vector<int> want(v.rbegin(), v.rend());
        if (fwd != want) { cout << "FAIL: max double list reverse mismatch\n"; exit(1); }
        p = r;
        while (p) { DNode* t = p->next; delete p; p = t; }
    }
}

// ---------- 5. 原 main 的五条输出断言（值传递演示结果可复现） ----------
static void testMainOutput() {
    // 用 ostringstream 截获一份同样的调用序列，确认输出是 10 5 6 1 100
    int a = 10;
    LR::f(a);
    auto* b = new LR::Number(5);
    LR::g1(b);
    int v1 = b->val;
    LR::g2(b);
    int v2 = b->val;
    int c[4] = {1, 2, 3, 4};
    LR::g3(c);
    int v3 = c[0];
    LR::g4(c);
    int v4 = c[0];
    delete b;

    if (!(a == 10 && v1 == 5 && v2 == 6 && v3 == 1 && v4 == 100)) {
        cout << "FAIL: main demo outputs " << a << ' ' << v1 << ' ' << v2
             << ' ' << v3 << ' ' << v4 << " (want 10 5 6 1 100)\n";
        exit(1);
    }
}

int main() {
    testPassByValue();
    testReverseListSmall();
    testReverseListMax();
    testReverseDoubleList();
    testMainOutput();

    cout << "all pass\n";
    return 0;
}