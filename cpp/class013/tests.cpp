// ============================================================
// 013【入门】队列和栈-链表、数组实现  ·  对拍与边界测试（单独存放）
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 说明：本集只有 1 个实现文件，用 NO_MAIN 屏蔽它的演示 main 后 include 进来。
// 思路：容器题的正确性靠「和标准容器逐操作对比」——队列对 std::deque，
//       栈对 std::vector，循环队列对一份「deque + 容量判断」的参考实现。
// ============================================================
#define NO_MAIN
#include "QueueStackAndCircularQueue.cpp"

#include <random>
#include <deque>

using QS = QueueStackAndCircularQueue;

static mt19937 rng(20261211);
static int checkCount = 0;

static void check(bool cond, const string& what) {
    checkCount++;
    if (!cond) {
        cout << "FAIL: " << what << endl;
        exit(1);
    }
}

// ---------------- 参考实现：只用 deque 的循环队列 ----------------
// 语义完全照 LeetCode 622：满则 enQueue 返回 false，空则 deQueue 返回 false，
// 空时 Front / Rear 返回 -1。
struct RefCircularQueue {
    deque<int> q;
    int cap;

    RefCircularQueue(int k) : cap(k) {}

    bool enQueue(int value) {
        if ((int)q.size() == cap) return false;
        q.push_back(value);
        return true;
    }

    bool deQueue() {
        if (q.empty()) return false;
        q.pop_front();
        return true;
    }

    int Front() { return q.empty() ? -1 : q.front(); }
    int Rear() { return q.empty() ? -1 : q.back(); }
    bool isEmpty() { return q.empty(); }
    bool isFull() { return (int)q.size() == cap; }
};

// ---------------- 1. Queue2：数组队列对拍 deque ----------------
static void testQueue2Random() {
    for (int round = 0; round < 5000; round++) {
        int n = 1 + (int)(rng() % 40);          // 加入总次数上限
        QS::Queue2 mine(n);
        deque<int> ref;
        int offered = 0;
        int ops = (int)(rng() % 60) + 1;
        for (int i = 0; i < ops; i++) {
            int op = (int)(rng() % 5);
            if (op == 0 && offered < n) {
                int v = (int)(rng() % 1000) - 500;
                mine.offer(v);
                ref.push_back(v);
                offered++;
            } else if (op == 1 && !ref.empty()) {
                check(mine.poll() == ref.front(), "Queue2::poll");
                ref.pop_front();
            } else if (!ref.empty()) {
                check(mine.head() == ref.front(), "Queue2::head");
                check(mine.tail() == ref.back(), "Queue2::tail");
            }
            check(mine.isEmpty() == ref.empty(), "Queue2::isEmpty");
            check(mine.size() == (int)ref.size(), "Queue2::size");
        }
    }
}

// ---------------- 2. Queue1：容器队列对拍 deque ----------------
static void testQueue1Random() {
    for (int round = 0; round < 5000; round++) {
        QS::Queue1 mine;
        deque<int> ref;
        int ops = (int)(rng() % 60) + 1;
        for (int i = 0; i < ops; i++) {
            int op = (int)(rng() % 4);
            if (op == 0) {
                int v = (int)(rng() % 1000) - 500;
                mine.offer(v);
                ref.push_back(v);
            } else if (op == 1 && !ref.empty()) {
                check(mine.poll() == ref.front(), "Queue1::poll");
                ref.pop_front();
            } else if (!ref.empty()) {
                check(mine.peek() == ref.front(), "Queue1::peek");
            }
            check(mine.isEmpty() == ref.empty(), "Queue1::isEmpty");
            check(mine.size() == (int)ref.size(), "Queue1::size");
        }
    }
}

// ---------------- 3. Stack1 / Stack2：对拍 vector ----------------
static void testStacksRandom() {
    for (int round = 0; round < 5000; round++) {
        int n = 1 + (int)(rng() % 40);
        QS::Stack2 mine2(n);
        QS::Stack1 mine1;
        vector<int> ref;
        int ops = (int)(rng() % 60) + 1;
        for (int i = 0; i < ops; i++) {
            int op = (int)(rng() % 4);
            // n 是「同时在栈里的元素个数上限」，压栈前先判容量
            if (op == 0 && (int)ref.size() < n) {
                int v = (int)(rng() % 1000) - 500;
                mine2.push(v);
                mine1.push(v);
                ref.push_back(v);
            } else if (op == 1 && !ref.empty()) {
                check(mine2.pop() == ref.back(), "Stack2::pop");
                check(mine1.pop() == ref.back(), "Stack1::pop");
                ref.pop_back();
            } else if (!ref.empty()) {
                check(mine2.peek() == ref.back(), "Stack2::peek");
                check(mine1.peek() == ref.back(), "Stack1::peek");
            }
            check(mine2.isEmpty() == ref.empty(), "Stack2::isEmpty");
            check(mine1.isEmpty() == ref.empty(), "Stack1::isEmpty");
            check(mine2.size() == (int)ref.size(), "Stack2::size");
            check(mine1.size() == (int)ref.size(), "Stack1::size");
        }
    }
}

// ---------------- 4. MyCircularQueue：小容量随机对拍 ----------------
static void testCircularSmall() {
    for (int k = 0; k <= 8; k++) {
        for (int round = 0; round < 300; round++) {
            QS::MyCircularQueue mine(k);
            RefCircularQueue ref(k);
            int ops = (int)(rng() % 80) + 1;
            for (int i = 0; i < ops; i++) {
                int op = (int)(rng() % 6);
                int v = (int)(rng() % 21) - 10;
                if (op == 0) {
                    check(mine.enQueue(v) == ref.enQueue(v), "Circular::enQueue");
                } else if (op == 1) {
                    check(mine.deQueue() == ref.deQueue(), "Circular::deQueue");
                } else if (op == 2) {
                    check(mine.Front() == ref.Front(), "Circular::Front");
                } else if (op == 3) {
                    check(mine.Rear() == ref.Rear(), "Circular::Rear");
                } else if (op == 4) {
                    check(mine.isEmpty() == ref.isEmpty(), "Circular::isEmpty");
                } else {
                    check(mine.isFull() == ref.isFull(), "Circular::isFull");
                }
            }
        }
    }
}

// ---------------- 5. MyCircularQueue：指定操作序列（LeetCode 示例） ----------------
static void testCircularSamples() {
    {
        QS::MyCircularQueue cq(3);
        check(cq.enQueue(1) == true, "sample enQueue1");
        check(cq.enQueue(2) == true, "sample enQueue2");
        check(cq.enQueue(3) == true, "sample enQueue3");
        check(cq.enQueue(4) == false, "sample enQueue4 full");
        check(cq.Rear() == 3, "sample Rear 3");
        check(cq.isFull() == true, "sample isFull");
        check(cq.deQueue() == true, "sample deQueue");
        check(cq.enQueue(4) == true, "sample enQueue4 again");
        check(cq.Rear() == 4, "sample Rear 4");
        check(cq.Front() == 2, "sample Front 2");
    }
    // 单容量：反复入队出队，绕环多圈
    {
        QS::MyCircularQueue cq(1);
        for (int i = 0; i < 100; i++) {
            check(cq.enQueue(i) == true, "k=1 enQueue");
            check(cq.enQueue(-i) == false, "k=1 enQueue full");
            check(cq.Front() == i && cq.Rear() == i, "k=1 Front/Rear");
            check(cq.isFull() == true && cq.isEmpty() == false, "k=1 full/empty");
            check(cq.deQueue() == true, "k=1 deQueue");
            check(cq.deQueue() == false, "k=1 deQueue empty");
            check(cq.Front() == -1 && cq.Rear() == -1, "k=1 Front/Rear empty");
        }
    }
}

// ---------------- 6. 最大数据边界 ----------------
static void testMaxBoundary() {
    // Queue2：加入总次数上限 100 万，全部塞满再全部弹出，顺序必须是 0..n-1
    {
        const int n = 1000000;
        QS::Queue2 q(n);
        for (int i = 0; i < n; i++) q.offer(i);
        check(q.size() == n, "Queue2 max size");
        check(q.head() == 0 && q.tail() == n - 1, "Queue2 max head/tail");
        for (int i = 0; i < n; i++) {
            check(q.poll() == i, "Queue2 max FIFO order");
        }
        check(q.isEmpty() && q.size() == 0, "Queue2 max drained");
    }
    // Queue2：边进边出，总加入次数 100 万，队列里同时最多约一半
    // 注意 Queue2 的数组大小必须按「加入总次数」开（l、r 只增不减），
    // 不能按「同时在队列里的个数」开，否则 r 会写穿数组
    {
        const int n = 1000000;
        QS::Queue2 q(n);
        int expect = 0;                // 下一个该弹出的值
        for (int i = 0; i < n; i++) {
            q.offer(i);
            if (i % 2 == 1) {
                check(q.poll() == expect, "Queue2 interleave poll");
                expect++;
            }
            check(q.size() == i + 1 - expect, "Queue2 interleave size");
            check(q.head() == expect && q.tail() == i, "Queue2 interleave head/tail");
        }
        for (; expect < n; expect++) {
            check(q.poll() == expect, "Queue2 drain poll");
        }
        check(q.isEmpty(), "Queue2 interleave drained");
    }
    // Stack2：同时在栈里的元素上限 100 万，压满再弹空
    {
        const int n = 1000000;
        QS::Stack2 s(n);
        for (int i = 0; i < n; i++) s.push(i);
        check(s.size() == n, "Stack2 max size");
        check(s.peek() == n - 1, "Stack2 max peek");
        for (int i = n - 1; i >= 0; i--) {
            check(s.pop() == i, "Stack2 max LIFO order");
        }
        check(s.isEmpty() && s.size() == 0, "Stack2 max drained");
    }
    // Stack2：压满、弹光、再压满，验证空间复用
    {
        const int n = 1000000;
        QS::Stack2 s(n);
        for (int round = 0; round < 3; round++) {
            for (int i = 0; i < n; i++) s.push(i + round);
            for (int i = n - 1; i >= 0; i--) check(s.pop() == i + round, "Stack2 reuse");
            check(s.isEmpty(), "Stack2 reuse empty");
        }
    }
    // MyCircularQueue：k = 1000，20 万次随机操作对拍参考实现
    {
        const int k = 1000;
        QS::MyCircularQueue mine(k);
        RefCircularQueue ref(k);
        for (int i = 0; i < 200000; i++) {
            int op = (int)(rng() % 6);
            int v = (int)(rng() % 2001) - 1000;
            if (op <= 1) {
                check(mine.enQueue(v) == ref.enQueue(v), "Circular max enQueue");
            } else if (op == 2) {
                check(mine.deQueue() == ref.deQueue(), "Circular max deQueue");
            } else if (op == 3) {
                check(mine.Front() == ref.Front(), "Circular max Front");
            } else if (op == 4) {
                check(mine.Rear() == ref.Rear(), "Circular max Rear");
            } else {
                check(mine.isFull() == ref.isFull(), "Circular max isFull");
            }
        }
    }
    // MyCircularQueue：k = 1000 绕环很多圈，队头队尾始终正确
    {
        const int k = 1000;
        QS::MyCircularQueue cq(k);
        for (int i = 0; i < k; i++) check(cq.enQueue(i), "Circular fill");
        check(cq.isFull() && cq.Front() == 0 && cq.Rear() == k - 1, "Circular fill check");
        for (int t = 0; t < 100000; t++) {
            check(cq.deQueue(), "Circular ring deQueue");
            check(cq.enQueue(t + k), "Circular ring enQueue");
            check(cq.Front() == t + 1, "Circular ring Front");
            check(cq.Rear() == t + k, "Circular ring Rear");
            check(cq.isFull(), "Circular ring full");
        }
    }
}

int main() {
    testQueue2Random();
    testQueue1Random();
    testStacksRandom();
    testCircularSmall();
    testCircularSamples();
    testMaxBoundary();
    cout << "all pass  (checks = " << checkCount << ")" << endl;
    return 0;
}