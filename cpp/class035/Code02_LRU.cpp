// ============================================================
// 第 035 集【必备】数据结构设计高频题  ·  Code02_LRU
// 题目：LRU 缓存
//   设计 get(key) / put(key,value) 都为 O(1) 的缓存，容量满时淘汰最久未使用的 key。
//   命中返回 value，未命中返回 -1。
// 题目链接：https://leetcode.cn/problems/lru-cache/
// 原文件  ：src/class035/Code02_LRU.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_LRU.cpp -o Code02
// 说明    ：提交 LeetCode 时把内层 LRUCache 提到顶层，类名保留 LRUCache（结构题按类名判题）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 实现LRU结构
// 保留原 Java 类名（Java 里 LRUCache / DoubleNode / DoubleList 都是 Code02_LRU 的内部类）
struct Code02_LRU {

    struct DoubleNode {
        int key;
        int val;
        DoubleNode *last;
        DoubleNode *next;

        DoubleNode(int k, int v) : key(k), val(v), last(nullptr), next(nullptr) {}
    };

    struct DoubleList {
    private:
        DoubleNode *head;
        DoubleNode *tail;

    public:
        DoubleList() : head(nullptr), tail(nullptr) {}

        void addNode(DoubleNode *newNode) {
            if (newNode == nullptr) {
                return;
            }
            if (head == nullptr) {
                head = newNode;
                tail = newNode;
            } else {
                tail->next = newNode;
                newNode->last = tail;
                tail = newNode;
            }
        }

        void moveNodeToTail(DoubleNode *node) {
            if (tail == node) {
                return;
            }
            if (head == node) {
                head = node->next;
                head->last = nullptr;
            } else {
                node->last->next = node->next;
                node->next->last = node->last;
            }
            node->last = tail;
            node->next = nullptr;
            tail->next = node;
            tail = node;
        }

        DoubleNode *removeHead() {
            if (head == nullptr) {
                return nullptr;
            }
            DoubleNode *ans = head;
            if (head == tail) {
                head = nullptr;
                tail = nullptr;
            } else {
                head = ans->next;
                ans->next = nullptr;
                head->last = nullptr;
            }
            return ans;
        }

        // C++ 需要手动回收节点（Java 交给 GC）
        ~DoubleList() {
            DoubleNode *p = head;
            while (p != nullptr) {
                DoubleNode *nxt = p->next;
                delete p;
                p = nxt;
            }
        }

        DoubleList(const DoubleList &) = delete;
        DoubleList &operator=(const DoubleList &) = delete;
    };

    struct LRUCache {
        unordered_map<int, DoubleNode *> keyNodeMap;

        DoubleList nodeList;

        const int capacity;

        LRUCache(int cap) : capacity(cap) {}

        // 禁止拷贝，避免节点被二次释放
        LRUCache(const LRUCache &) = delete;
        LRUCache &operator=(const LRUCache &) = delete;

        int get(int key) {
            auto it = keyNodeMap.find(key);
            if (it != keyNodeMap.end()) {
                DoubleNode *ans = it->second;
                nodeList.moveNodeToTail(ans);
                return ans->val;
            }
            return -1;
        }

        void put(int key, int value) {
            auto it = keyNodeMap.find(key);
            if (it != keyNodeMap.end()) {
                DoubleNode *node = it->second;
                node->val = value;
                nodeList.moveNodeToTail(node);
            } else {
                if ((int) keyNodeMap.size() == capacity) {
                    DoubleNode *old = nodeList.removeHead();
                    keyNodeMap.erase(old->key);
                    // 原版靠 GC，这里必须显式 delete
                    delete old;
                }
                DoubleNode *newNode = new DoubleNode(key, value);
                keyNodeMap.emplace(key, newNode);
                nodeList.addNode(newNode);
            }
        }
    };
};
#ifndef NO_MAIN
// LeetCode 示例：capacity = 2
// put(1,1) put(2,2) get(1)=1 put(3,3) get(2)=-1 put(4,4) get(1)=-1 get(3)=3 get(4)=4
int main() {
    Code02_LRU::LRUCache cache(2);
    cache.put(1, 1);
    cache.put(2, 2);
    cout << cache.get(1) << '\n';   // 1
    cache.put(3, 3);                // 淘汰最久未使用的 2
    cout << cache.get(2) << '\n';   // -1
    cache.put(4, 4);                // 淘汰 1
    cout << cache.get(1) << '\n';   // -1
    cout << cache.get(3) << '\n';   // 3
    cout << cache.get(4) << '\n';   // 4
    return 0;
}
#endif