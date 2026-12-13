// ============================================================
// class016 测试：设计循环双端队列
//   #define NO_MAIN 后 include 本集所有 cpp；
//   1) 随机操作对拍：MyCircularDeque1（std::deque）/ MyCircularDeque2（环形数组）
//      对照一份独立实现 Ref（vector 头插/头删，O(k)，写法完全不同）
//   2) 每一步都核对返回值，并检查 size/l/r 不变量
//   3) 全量排空比对内容，正反向都验
//   4) 大边界：k = 1000、5×10^5 次随机操作，值覆盖 INT_MIN/INT_MAX
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "CircularDeque.cpp"

#include <cassert>
#include <random>

// 独立的参考实现：不用 deque、不用环形数组，直接用 vector 的头部插入/删除
struct RefDeque {
    vector<int> v;
    int limit;
    RefDeque(int k) : limit(k) {}
    bool insertFront(int value) {
        if ((int)v.size() == limit) return false;
        v.insert(v.begin(), value);
        return true;
    }
    bool insertLast(int value) {
        if ((int)v.size() == limit) return false;
        v.push_back(value);
        return true;
    }
    bool deleteFront() {
        if (v.empty()) return false;
        v.erase(v.begin());
        return true;
    }
    bool deleteLast() {
        if (v.empty()) return false;
        v.pop_back();
        return true;
    }
    int getFront() { return v.empty() ? -1 : v.front(); }
    int getRear() { return v.empty() ? -1 : v.back(); }
    bool isEmpty() { return v.empty(); }
    bool isFull() { return (int)v.size() == limit; }
};

static mt19937_64 rng(20261211);

static int randInt() {
    static const int cand[] = {0, 1, -1, 2, -2, 7, 100, -100,
                               INT_MAX, INT_MIN, 123456789, -987654321};
    if (rng() % 3 == 0) return cand[rng() % 12];
    return (int)(rng() % 2001) - 1000;
}

// 一次完整对拍：k 为容量，ops 为操作数
static void oneCase(int k, int ops, bool checkInvariant) {
    CircularDeque::MyCircularDeque1 a(k);
    CircularDeque::MyCircularDeque2 b(k);
    RefDeque c(k);

    for (int i = 0; i < ops; i++) {
        int op = (int)(rng() % 8);
        int val = randInt();
        if (op == 0) {
            bool x = a.insertFront(val), y = b.insertFront(val), z = c.insertFront(val);
            assert(x == y && y == z);
        } else if (op == 1) {
            bool x = a.insertLast(val), y = b.insertLast(val), z = c.insertLast(val);
            assert(x == y && y == z);
        } else if (op == 2) {
            bool x = a.deleteFront(), y = b.deleteFront(), z = c.deleteFront();
            assert(x == y && y == z);
        } else if (op == 3) {
            bool x = a.deleteLast(), y = b.deleteLast(), z = c.deleteLast();
            assert(x == y && y == z);
        } else if (op == 4) {
            int x = a.getFront(), y = b.getFront(), z = c.getFront();
            assert(x == y && y == z);
            if (z != -1) assert(x == z);
        } else if (op == 5) {
            int x = a.getRear(), y = b.getRear(), z = c.getRear();
            assert(x == y && y == z);
        } else if (op == 6) {
            bool x = a.isEmpty(), y = b.isEmpty(), z = c.isEmpty();
            assert(x == y && y == z);
        } else {
            bool x = a.isFull(), y = b.isFull(), z = c.isFull();
            assert(x == y && y == z);
        }
        if (checkInvariant) {
            // 环形数组版本的下标不变量
            assert(b.size >= 0 && b.size <= b.limit);
            assert(b.l == b.r || (b.l >= 0 && b.l < b.limit));
            assert(b.r >= 0 && b.r < b.limit);
            assert(b.deque.size() == (size_t)k);
            assert((a.size == 0) == (c.v.size() == 0));
            assert(a.size == (int)c.v.size());
            assert(b.size == a.size);
        }
    }

    // 排空比对：从头取到尾
    vector<int> va, vb, vc;
    while (!a.isEmpty()) {
        va.push_back(a.getFront());
        vb.push_back(b.getFront());
        vc.push_back(c.getFront());
        assert(a.deleteFront() && b.deleteFront() && c.deleteFront());
    }
    assert(va == vb && vb == vc);
    assert(a.getFront() == -1 && b.getFront() == -1 && a.getRear() == -1 && b.getRear() == -1);

    // 再往回塞，从尾取到头
    for (int i = 0; i < k; i++) {
        int v = (int)(rng() % 1000) - 500;
        assert(a.insertLast(v) && b.insertLast(v) && c.insertLast(v));
    }
    assert(a.isFull() && b.isFull() && c.isFull());
    assert(!a.insertFront(1) && !b.insertFront(1) && !c.insertFront(1));
    vector<int> wa, wb, wc;
    while (!a.isEmpty()) {
        wa.push_back(a.getRear());
        wb.push_back(b.getRear());
        wc.push_back(c.getRear());
        assert(a.deleteLast() && b.deleteLast() && c.deleteLast());
    }
    assert(wa == wb && wb == wc);
    assert(wa.size() == (size_t)k);
}

int main() {
    // 1. 手工边界：容量 1
    {
        CircularDeque::MyCircularDeque2 d(1);
        assert(d.isEmpty() && !d.isFull());
        assert(d.getFront() == -1 && d.getRear() == -1);
        assert(!d.deleteFront() && !d.deleteLast());
        assert(d.insertFront(5));
        assert(d.isFull() && !d.isEmpty());
        assert(d.getFront() == 5 && d.getRear() == 5);
        assert(!d.insertFront(6) && !d.insertLast(6));
        assert(d.deleteLast());
        assert(d.isEmpty() && d.getRear() == -1);
        assert(d.insertLast(9));
        assert(d.getFront() == 9 && d.getRear() == 9);
        assert(d.deleteFront() && d.isEmpty());
    }
    // LeetCode 官方样例
    {
        CircularDeque::MyCircularDeque2 d(3);
        assert(d.insertLast(1));
        assert(d.insertLast(2));
        assert(d.insertFront(3));
        assert(d.insertFront(4) == false);  // 满
        assert(d.getRear() == 2);
        assert(d.isFull());
        assert(d.deleteLast());
        assert(d.insertFront(4));
        assert(d.getFront() == 4);
    }

    // 2. 小容量随机对拍
    for (int k = 1; k <= 8; k++) {
        oneCase(k, 3000, true);
    }
    // 3. 中等容量随机对拍
    for (int t = 0; t < 20; t++) {
        oneCase(1 + (int)(rng() % 60), 5000, true);
    }
    // 4. 大边界：k = 1000，5×10^5 次操作
    oneCase(1000, 500000, true);

    cout << "all pass\n";
    return 0;
}