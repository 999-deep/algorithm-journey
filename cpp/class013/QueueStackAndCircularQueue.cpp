// ============================================================
// 第 013 集【入门】队列和栈-链表、数组实现  ·  QueueStackAndCircularQueue
// 题目：队列和栈的链表实现、数组实现，以及设计循环队列
//   用语言自带的容器（Java 的 LinkedList / Stack）实现队列和栈；
//   再用「定长数组 + 下标」实现同样两个结构，常数更好；
//   最后是 LeetCode 622「设计循环队列」，数组 + 头尾指针 + size 计数。
// 题目链接：https://leetcode.cn/problems/design-circular-queue/
// 原文件  ：src/class013/QueueStackAndCircularQueue.java
// 编译    ：g++ -std=c++17 -O2 -Wall QueueStackAndCircularQueue.cpp -o QS
// ============================================================
// 【提交格式】原 java 里 MyCircularQueue 是外层类的内部类。
// 提交 LeetCode 时把这个内部类单独拿出来，类名就叫 MyCircularQueue
// （LeetCode 622 的 C++ 模板本来就是这个类名，不用改 Solution）。
// 本文件为了和 tests.cpp 一起 include，整体保留外层的
// QueueStackAndCircularQueue 结构，Queue1/Queue2/Stack1/Stack2/
// MyCircularQueue 都是它的嵌套 struct。
// ============================================================
// 【C++ 移植要点：Stack2 的字段改名】
// 原 java 的 Stack2 里有一个 int 字段 size，同时有一个 int size() 方法。
// Java 允许字段和方法同名，C++ 不允许同一个类作用域里既有数据成员又有
// 同名成员函数（'int Stack2::size' redeclared as different kind of symbol）。
// 这里保留公开方法名 size()，把内部计数字段改名 sz，其余逻辑一字未动。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct QueueStackAndCircularQueue {

    // ======================= 队列 =======================

    // 直接用java内部的实现
    // 其实内部就是双向链表，常数操作慢
    struct Queue1 {

        // java中的双向链表LinkedList
        // 单向链表就足够了
        // C++ 用 std::queue（底层是 deque）对应 Java LinkedList 的队列语义
        std::queue<int> queue;

        // 调用任何方法之前，先调用这个方法来判断队列内是否有东西
        bool isEmpty() {
            return queue.empty();
        }

        // 向队列中加入num，加到尾巴
        void offer(int num) {
            queue.push(num);
        }

        // 从队列拿，从头拿
        int poll() {
            int num = queue.front();
            queue.pop();
            return num;
        }

        // 返回队列头的元素但是不弹出
        int peek() {
            return queue.front();
        }

        // 返回目前队列里有几个数
        int size() {
            return (int)queue.size();
        }

    };

    // 实际刷题时更常见的写法，常数时间好
    // 如果可以确定加入操作的总次数不超过n，那么可以用
    // 一般笔试、面试都会有一个明确数据量，所以这是最常用的方式
    struct Queue2 {

        // 原 java 是 int[] queue = new int[n]，C++ 用 vector 一次开好 n 个
        vector<int> queue;
        int l;
        int r;

        // 加入操作的总次数上限是多少，一定要明确
        Queue2(int n) : queue(n), l(0), r(0) {}

        // 调用任何方法之前，先调用这个方法来判断队列内是否有东西
        bool isEmpty() {
            return l == r;
        }

        void offer(int num) {
            queue[r++] = num;
        }

        int poll() {
            return queue[l++];
        }
        // ?
        // l...r-1 r
        // [l..r)
        int head() {
            return queue[l];
        }

        int tail() {
            return queue[r - 1];
        }

        int size() {
            return r - l;
        }

    };

    // ======================= 栈 =======================

    // 直接用java内部的实现
    // 其实就是动态数组，不过常数时间并不好
    struct Stack1 {

        // Java 的 Stack 底层是动态数组，C++ 直接用 std::stack（底层 deque）
        std::stack<int> stack;

        // 调用任何方法之前，先调用这个方法来判断栈内是否有东西
        bool isEmpty() {
            return stack.empty();
        }

        void push(int num) {
            stack.push(num);
        }

        int pop() {
            int num = stack.top();
            stack.pop();
            return num;
        }

        int peek() {
            return stack.top();
        }

        int size() {
            return (int)stack.size();
        }

    };

    // 实际刷题时更常见的写法，常数时间好
    // 如果可以保证同时在栈里的元素个数不会超过n，那么可以用
    // 也就是发生弹出操作之后，空间可以复用
    // 一般笔试、面试都会有一个明确数据量，所以这是最常用的方式
    struct Stack2 {

        // 原 java 字段名叫 size，和同名方法 size() 在 C++ 里不能共存，
        // 字段改名 sz，方法名 size() 保持不变（见文件头说明）
        vector<int> stack;
        int sz;

        // 同时在栈里的元素个数不会超过n
        Stack2(int n) : stack(n), sz(0) {}

        // 调用任何方法之前，先调用这个方法来判断栈内是否有东西
        bool isEmpty() {
            return sz == 0;
        }

        void push(int num) {
            stack[sz++] = num;
        }

        int pop() {
            return stack[--sz];
        }

        int peek() {
            return stack[sz - 1];
        }

        int size() {
            return sz;
        }

    };

    // =================== 设计循环队列 ===================

    // 设计循环队列
    // 测试链接 : https://leetcode.cn/problems/design-circular-queue/
    struct MyCircularQueue {

        vector<int> queue;

        int l, r, size, limit;

        // 同时在队列里的数字个数，不要超过k
        MyCircularQueue(int k) : queue(k), l(0), r(0), size(0), limit(k) {}

        // 如果队列满了，什么也不做，返回false
        // 如果队列没满，加入value，返回true
        bool enQueue(int value) {
            if (isFull()) {
                return false;
            } else {
                queue[r] = value;
                // r++, 结束了，跳回0
                r = r == limit - 1 ? 0 : (r + 1);
                size++;
                return true;
            }
        }

        // 如果队列空了，什么也不做，返回false
        // 如果队列没空，弹出头部的数字，返回true
        bool deQueue() {
            if (isEmpty()) {
                return false;
            } else {
                // l++, 结束了，跳回0
                l = l == limit - 1 ? 0 : (l + 1);
                size--;
                return true;
            }
        }

        // 返回队列头部的数字（不弹出），如果没有数返回-1
        int Front() {
            if (isEmpty()) {
                return -1;
            } else {
                return queue[l];
            }
        }

        int Rear() {
            if (isEmpty()) {
                return -1;
            } else {
                int last = r == 0 ? (limit - 1) : (r - 1);
                return queue[last];
            }
        }

        bool isEmpty() {
            return size == 0;
        }

        bool isFull() {
            return size == limit;
        }

    };

};

// ------------------------------------------------------------
// 原 java 没有 main（这是 LeetCode 设计题 + 课堂演示代码）。
// 这里放一段最小的本地演示，方便单独运行看效果；
// tests.cpp 用 #define NO_MAIN 屏蔽它。
// ------------------------------------------------------------
#ifndef NO_MAIN
int main() {
    using QS = QueueStackAndCircularQueue;

    // 数组队列：加入 3 个，弹出 1 个，看头尾
    QS::Queue2 q2(10);
    q2.offer(1);
    q2.offer(2);
    q2.offer(3);
    cout << "Queue2 head=" << q2.head() << " tail=" << q2.tail()
         << " size=" << q2.size() << " poll=" << q2.poll()
         << " head=" << q2.head() << " size=" << q2.size() << endl;

    // 数组栈：压 3 个，弹 1 个，看栈顶
    QS::Stack2 s2(10);
    s2.push(1);
    s2.push(2);
    s2.push(3);
    cout << "Stack2 peek=" << s2.peek() << " size=" << s2.size()
         << " pop=" << s2.pop() << " peek=" << s2.peek()
         << " size=" << s2.size() << endl;

    // 循环队列 k=3：LeetCode 示例 1 的操作序列
    QS::MyCircularQueue cq(3);
    cout << "enQueue(1)=" << cq.enQueue(1) << endl;
    cout << "enQueue(2)=" << cq.enQueue(2) << endl;
    cout << "enQueue(3)=" << cq.enQueue(3) << endl;
    cout << "enQueue(4)=" << cq.enQueue(4) << endl;   // 满了，false
    cout << "Rear=" << cq.Rear() << endl;            // 3
    cout << "isFull=" << cq.isFull() << endl;        // true
    cout << "deQueue=" << cq.deQueue() << endl;      // true
    cout << "enQueue(4)=" << cq.enQueue(4) << endl;  // true
    cout << "Rear=" << cq.Rear() << endl;            // 4
    cout << "Front=" << cq.Front() << endl;          // 2
    return 0;
}
#endif