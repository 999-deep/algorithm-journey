// ============================================================
// 第 035 集【必备】数据结构设计高频题  ·  Code07_AllO1
// 题目：全 O(1) 的数据结构
//   inc(key) / dec(key) / getMaxKey() / getMinKey() 都是 O(1)：
//   按出现次数把 key 串成双向链表，每个节点是一个"次数桶"，桶里放该次数的所有 key。
// 题目链接：https://leetcode.cn/problems/all-oone-data-structure/
// 原文件  ：src/class035/Code07_AllO1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_AllO1.cpp -o Code07
// 说明    ：提交 LeetCode 时把内层 AllOne 提到顶层，类名保留 AllOne（结构题按类名判题）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 全O(1)的数据结构
struct Code07_AllO1 {

    struct Bucket {
        unordered_set<string> set;
        int cnt;
        Bucket *last;
        Bucket *next;

        Bucket(const string &s, int c) : cnt(c), last(nullptr), next(nullptr) {
            set.insert(s);
        }
    };

    struct AllOne {

    private:
        // 把 pos 插到 cur 后面
        void insert(Bucket *cur, Bucket *pos) {
            cur->next->last = pos;
            pos->next = cur->next;
            cur->next = pos;
            pos->last = cur;
        }

        void remove(Bucket *cur) {
            cur->last->next = cur->next;
            cur->next->last = cur->last;
        }

    public:
        // 头尾哨兵，cnt 分别是 0 和 INT_MAX，永远不会被删
        Bucket *head;

        Bucket *tail;

        // key -> 它所在的次数桶
        unordered_map<string, Bucket *> map;

        AllOne() {
            head = new Bucket("", 0);
            tail = new Bucket("", INT_MAX);
            head->next = tail;
            tail->last = head;
        }

        AllOne(const AllOne &) = delete;
        AllOne &operator=(const AllOne &) = delete;

        // C++ 需要手动回收桶节点（Java 交给 GC）
        ~AllOne() {
            for (Bucket *p = head; p != nullptr;) {
                Bucket *nxt = p->next;
                delete p;
                p = nxt;
            }
        }

        void inc(string key) {
            auto it = map.find(key);
            if (it == map.end()) {
                if (head->next->cnt == 1) {
                    map[key] = head->next;
                    head->next->set.insert(key);
                } else {
                    Bucket *newBucket = new Bucket(key, 1);
                    map[key] = newBucket;
                    insert(head, newBucket);
                }
            } else {
                Bucket *bucket = it->second;
                if (bucket->next->cnt == bucket->cnt + 1) {
                    map[key] = bucket->next;
                    bucket->next->set.insert(key);
                } else {
                    Bucket *newBucket = new Bucket(key, bucket->cnt + 1);
                    map[key] = newBucket;
                    insert(bucket, newBucket);
                }
                bucket->set.erase(key);
                if (bucket->set.empty()) {
                    remove(bucket);
                    delete bucket;
                }
            }
        }

        void dec(string key) {
            Bucket *bucket = map[key];
            if (bucket->cnt == 1) {
                map.erase(key);
            } else {
                if (bucket->last->cnt == bucket->cnt - 1) {
                    map[key] = bucket->last;
                    bucket->last->set.insert(key);
                } else {
                    Bucket *newBucket = new Bucket(key, bucket->cnt - 1);
                    map[key] = newBucket;
                    insert(bucket->last, newBucket);
                }
            }
            bucket->set.erase(key);
            if (bucket->set.empty()) {
                remove(bucket);
                delete bucket;
            }
        }

        // 空结构时 tail->last 就是 head，head 的 set 里恰好存着 ""，
        // 所以这里和原版一样不会越界，返回空串
        string getMaxKey() {
            return *tail->last->set.begin();
        }

        string getMinKey() {
            return *head->next->set.begin();
        }
    };
};
#ifndef NO_MAIN
int main() {
    Code07_AllO1::AllOne ao;
    cout << "[" << ao.getMaxKey() << "]\n";   // 空结构返回空串
    ao.inc("a");
    ao.inc("b");
    ao.inc("b");
    ao.inc("c");
    ao.inc("c");
    ao.inc("c");
    cout << ao.getMaxKey() << '\n';   // c（次数 3）
    ao.inc("b");
    cout << ao.getMaxKey() << '\n';   // b 或 c（次数都是 3，同一桶里哈希序不定）
    ao.dec("a");                      // a 降到 0，被删除
    cout << ao.getMinKey() << '\n';   // b 或 c（都是 3 次，同一桶）
    ao.dec("b");                      // b 降到 2
    cout << ao.getMinKey() << '\n';   // b
    return 0;
}
#endif