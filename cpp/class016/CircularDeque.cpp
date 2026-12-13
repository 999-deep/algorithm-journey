// ============================================================
// 第 016 集【入门】双端队列-双链表和固定数组实现  ·  CircularDeque
// 题目：设计循环双端队列（Design Circular Deque）
//   实现 MyCircularDeque(k)：容量为 k，支持 insertFront / insertLast /
//   deleteFront / deleteLast / getFront / getRear / isEmpty / isFull。
//   队列满时插入返回 false，队列空时删除返回 false，空时取头尾返回 -1。
// 题目链接：https://leetcode.cn/problems/design-circular-deque/
// 原文件  ：src/class016/CircularDeque.java
// 编译    ：g++ -std=c++17 -O2 -Wall CircularDeque.cpp -o CircularDeque
// 说明    ：LeetCode 模式，本文件没有 main。提交时把 MyCircularDeque1
//           （或 MyCircularDeque2）从 CircularDeque 里拿出来、改成类名
//           Solution 即可（原 java 注释：提交时把类名、构造方法改成 MyCircularDeque）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct CircularDeque {

    // 提交时把类名、构造方法改成 : MyCircularDeque
    // 其实内部就是双向链表
    // 常数操作慢，但是leetcode数据量太小了，所以看不出劣势
    struct MyCircularDeque1 {

        deque<int> deque;   // 对应 Java 的 Deque<Integer> deque = new LinkedList<>()
        int size;
        int limit;

        MyCircularDeque1(int k) {
            size = 0;
            limit = k;
        }

        bool insertFront(int value) {
            if (isFull()) {
                return false;
            } else {
                deque.push_front(value);   // offerFirst
                size++;
                return true;
            }
        }

        bool insertLast(int value) {
            if (isFull()) {
                return false;
            } else {
                deque.push_back(value);    // offerLast
                size++;
                return true;
            }
        }

        bool deleteFront() {
            if (isEmpty()) {
                return false;
            } else {
                size--;
                deque.pop_front();         // pollFirst
                return true;
            }
        }

        bool deleteLast() {
            if (isEmpty()) {
                return false;
            } else {
                size--;
                deque.pop_back();          // pollLast
                return true;
            }
        }

        int getFront() {
            if (isEmpty()) {
                return -1;
            } else {
                return deque.front();      // peekFirst
            }
        }

        int getRear() {
            if (isEmpty()) {
                return -1;
            } else {
                return deque.back();       // peekLast
            }
        }

        bool isEmpty() {
            return size == 0;
        }

        bool isFull() {
            return size == limit;
        }

    };

    // 提交时把类名、构造方法改成 : MyCircularDeque
    // 自己用数组实现，常数操作快，但是leetcode数据量太小了，看不出优势
    struct MyCircularDeque2 {

        vector<int> deque;
        int l, r, size, limit;

        MyCircularDeque2(int k) {
            deque.assign(k, 0);            // Java: new int[k]，元素默认 0
            l = r = size = 0;
            limit = k;
        }

        bool insertFront(int value) {
            if (isFull()) {
                return false;
            } else {
                if (isEmpty()) {
                    l = r = 0;
                    deque[0] = value;
                } else {
                    l = l == 0 ? (limit - 1) : (l - 1);
                    deque[l] = value;
                }
                size++;
                return true;
            }
        }

        bool insertLast(int value) {
            if (isFull()) {
                return false;
            } else {
                if (isEmpty()) {
                    l = r = 0;
                    deque[0] = value;
                } else {
                    r = r == limit - 1 ? 0 : (r + 1);
                    deque[r] = value;
                }
                size++;
                return true;
            }
        }

        bool deleteFront() {
            if (isEmpty()) {
                return false;
            } else {
                l = (l == limit - 1) ? 0 : (l + 1);
                size--;
                return true;
            }
        }

        bool deleteLast() {
            if (isEmpty()) {
                return false;
            } else {
                r = r == 0 ? (limit - 1) : (r - 1);
                size--;
                return true;
            }
        }

        int getFront() {
            if (isEmpty()) {
                return -1;
            } else {
                return deque[l];
            }
        }

        int getRear() {
            if (isEmpty()) {
                return -1;
            } else {
                return deque[r];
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