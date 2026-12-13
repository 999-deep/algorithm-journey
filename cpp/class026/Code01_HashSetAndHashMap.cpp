// ============================================================
// 第 026 集【必备】哈希表、有序表和比较器的用法  ·  Code01_HashSetAndHashMap
// 题目：哈希表（HashSet / HashMap）用法演示
//   对比 Java 的 == 与 equals，演示哈希表的增删改查，
//   以及 key 是自定义对象（没重写 equals/hashCode）时的行为。
// 题目链接：无（PPT 配套演示代码，不是算法题）
// 原文件  ：src/class026/Code01_HashSetAndHashMap.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_HashSetAndHashMap.cpp -o Code01
// 说明    ：纯演示，输出与 Java 版逐行一致，tests.cpp 会核对整段输出。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_HashSetAndHashMap {

    // 原 Java 的内部类 Student，这里转成同名嵌套 struct
    struct Student {
        int age;
        string name;

        Student(int a, const string& b) {
            age = a;
            name = b;
        }
    };

    // 对应 Java 里的 String str1 = new String("Hello") / str2 = new String("Hello")
    static void stringEqualDemo(ostream& os) {
        os << boolalpha;
        string str1 = "Hello";
        string str2 = "Hello";
        // Java 的 == 比的是引用（内存地址），C++ 的 string == 比的是内容，
        // 所以这里取地址来还原 Java 的 == 语义
        const string* ref1 = &str1;
        const string* ref2 = &str2;
        // false，因为不同的内存地址
        os << (ref1 == ref2) << '\n';
        // true，因为它们的值是相同的
        os << (str1 == str2) << '\n';
    }

    static void hashSetDemo(ostream& os) {
        os << boolalpha;
        string str1 = "Hello";
        string str2 = "Hello";
        // String 等都有这个特征：按值算哈希、按值判等
        unordered_set<string> set;
        set.insert(str1);
        os << (set.count("Hello") > 0) << '\n';
        os << (set.count(str2) > 0) << '\n';
        set.insert(str2);
        os << set.size() << '\n';
        set.erase(str1);
        set.clear();
        os << set.empty() << '\n';
    }

    static void hashMapDemo(ostream& os) {
        os << boolalpha;
        string str1 = "Hello";
        string str2 = "Hello";
        unordered_map<string, string> map1;
        map1[str1] = "World";
        os << (map1.count("Hello") > 0) << '\n';
        os << (map1.count(str2) > 0) << '\n';
        os << map1.at(str2) << '\n';
        // Java 的 get 取不到返回 null；C++ 的 operator[] 会顺手插入，
        // 所以这里必须用 find 来模拟 null 的语义
        os << (map1.find("你好") == map1.end()) << '\n';
        map1.erase("Hello");
        os << map1.size() << '\n';
        map1.clear();
        os << map1.empty() << '\n';
    }

    // 一般在笔试中，未必需要申请哈希表
    static void hashMapVsArrayDemo(ostream& os) {
        unordered_map<int, int> map2;
        map2[56] = 7285;
        map2[34] = 3671263;
        map2[17] = 716311;
        map2[24] = 1263161;
        // 上面的map2行为，可以被如下数组的行为替代
        int arr[100] = {0};
        arr[56] = 7285;
        arr[34] = 3671263;
        arr[17] = 716311;
        arr[24] = 1263161;
        // 哈希表的增、删、改、查，都可以被数组替代，前提是key的范围是固定的、可控的
        // 这里只演示赋值行为，不读数组；C++ 下加这一句消除 -Wunused-but-set-variable 警告
        (void)arr;
        os << "在笔试场合中哈希表往往会被数组替代" << '\n';
    }

    static void studentAsKeyDemo(ostream& os) {
        os << boolalpha;
        Student s1(17, "张三");
        Student s2(17, "张三");
        // Java 的 Student 没重写 equals/hashCode，HashMap 按对象身份（地址）判等；
        // C++ 里用指向对象的指针当 key，语义完全一致
        unordered_map<const Student*, string> map3;
        map3[&s1] = "这是张三";
        os << (map3.count(&s1) > 0) << '\n';
        os << (map3.count(&s2) > 0) << '\n';
        map3[&s2] = "这是另一个张三";
        os << map3.size() << '\n';
        os << map3.at(&s1) << '\n';
        os << map3.at(&s2) << '\n';
    }

    // 按 Java main 的打印顺序完整跑一遍
    static void demo(ostream& os) {
        stringEqualDemo(os);
        hashSetDemo(os);
        os << "===========" << '\n';
        hashMapDemo(os);
        os << "===========" << '\n';
        hashMapVsArrayDemo(os);
        os << "===========" << '\n';
        studentAsKeyDemo(os);
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code01_HashSetAndHashMap::demo(cout);
    return 0;
}
#endif