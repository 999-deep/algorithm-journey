// ============================================================
// 第 026 集【必备】哈希表、有序表和比较器的用法  ·  Code02_TreeSetAndTreeMap
// 题目：有序表（TreeMap / TreeSet）与堆的用法演示
//   演示 floorKey / ceilingKey / firstKey / lastKey、TreeSet 的排序去重，
//   以及小根堆、用比较器定制大根堆。
// 题目链接：无（PPT 配套演示代码，不是算法题）
// 原文件  ：src/class026/Code02_TreeSetAndTreeMap.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_TreeSetAndTreeMap.cpp -o Code02
// 说明    ：纯演示，输出与 Java 版逐行一致，tests.cpp 会核对整段输出，
//          并对 floorKey/ceilingKey/堆序做随机对拍。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_TreeSetAndTreeMap {

    // TreeMap中，所有的key，<= key 且最近的key是什么；没有则返回 false
    static bool floorKey(const map<int, string>& treeMap, int key, int& ans) {
        auto it = treeMap.upper_bound(key);   // 第一个 > key 的位置
        if (it == treeMap.begin()) return false;
        ans = prev(it)->first;                // 它的前一个就是 <= key 中最大的
        return true;
    }

    // TreeMap中，所有的key，>= key 且最近的key是什么；没有则返回 false
    static bool ceilingKey(const map<int, string>& treeMap, int key, int& ans) {
        auto it = treeMap.lower_bound(key);   // 第一个 >= key 的位置
        if (it == treeMap.end()) return false;
        ans = it->first;
        return true;
    }

    // 对应 Java 的 (a, b) -> b - a 比较器：
    // Java 返回负数表示 o1 优先级更高；C++ 的 comp(a,b) 返回 true 表示 a 排在 b 后面，
    // 两者方向相反，所以把符号翻过来写成 a < b（即大根堆）
    struct DescComparator {
        bool operator()(int a, int b) const {
            return a < b;
        }
    };

    static void treeMapDemo(ostream& os) {
        os << boolalpha;
        // 底层红黑树
        map<int, string> treeMap;
        treeMap[5] = "这是5";
        treeMap[7] = "这是7";
        treeMap[1] = "这是1";
        treeMap[2] = "这是2";
        treeMap[3] = "这是3";
        treeMap[4] = "这是4";
        treeMap[8] = "这是8";

        os << (treeMap.count(1) > 0) << '\n';
        os << (treeMap.count(10) > 0) << '\n';
        os << treeMap.at(4) << '\n';
        treeMap[4] = "张三是4";
        os << treeMap.at(4) << '\n';

        treeMap.erase(4);
        os << (treeMap.find(4) == treeMap.end()) << '\n';

        os << treeMap.begin()->first << '\n';
        os << treeMap.rbegin()->first << '\n';
        // TreeMap中，所有的key，<= 4且最近的key是什么
        int ans = 0;
        floorKey(treeMap, 4, ans);
        os << ans << '\n';
        // TreeMap中，所有的key，>= 4且最近的key是什么
        ceilingKey(treeMap, 4, ans);
        os << ans << '\n';
    }

    static void treeSetAndHeapDemo(ostream& os) {
        set<int> set;
        set.insert(3);
        set.insert(3);
        set.insert(4);
        set.insert(4);
        os << "有序表大小 : " << set.size() << '\n';
        while (!set.empty()) {
            os << *set.begin() << '\n';
            set.erase(set.begin());
            // os << *set.rbegin() << '\n';
        }

        // 堆，默认小根堆、如果要大根堆，定制比较器！
        priority_queue<int, vector<int>, greater<int>> heap1;
        heap1.push(3);
        heap1.push(3);
        heap1.push(4);
        heap1.push(4);
        os << "堆大小 : " << heap1.size() << '\n';
        while (!heap1.empty()) {
            os << heap1.top() << '\n';
            heap1.pop();
        }

        // 定制的大根堆，用比较器！
        priority_queue<int, vector<int>, DescComparator> heap2;
        heap2.push(3);
        heap2.push(3);
        heap2.push(4);
        heap2.push(4);
        os << "堆大小 : " << heap2.size() << '\n';
        while (!heap2.empty()) {
            os << heap2.top() << '\n';
            heap2.pop();
        }
    }

    // 按 Java main 的打印顺序完整跑一遍
    static void demo(ostream& os) {
        treeMapDemo(os);
        os << "========" << '\n';
        treeSetAndHeapDemo(os);
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code02_TreeSetAndTreeMap::demo(cout);
    return 0;
}
#endif