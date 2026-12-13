// ============================================================
// 第 026 集【必备】哈希表、有序表和比较器的用法  ·  Code03_Comparator
// 题目：比较器（Comparator）的用法演示
//   用比较器定制排序优先级：Arrays.sort 的三种写法、TreeSet 的去重规则，
//   以及 String 的字典序 compareTo。
// 题目链接：无（PPT 配套演示代码，不是算法题）
// 原文件  ：src/class026/Code03_Comparator.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Comparator.cpp -o Code03
// 说明    ：纯演示，输出与 Java 版逐行一致，tests.cpp 会核对整段输出，
//          并对三种比较器的排序结果做随机对拍。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_Comparator {

    struct Employee {
        int company;
        int age;

        Employee(int c, int a) {
            company = c;
            age = a;
        }
    };

    struct EmployeeComparator {
        // 任何比较器都默认
        // 如果返回负数认为o1的优先级更高
        // 如果返回正数认为o2的优先级更高
        // 任何比较器都是这样，所以利用这个设定，可以定制优先级怎么确定，也就是怎么比较
        // 不再有大小的概念，就是优先级的概念
        int compare(const Employee& o1, const Employee& o2) const {
            return o1.age - o2.age;
        }

        // C++ 的 sort/set 要的是「小于」谓词：compare 返回负数 <=> o1 排在前面
        bool operator()(const Employee& o1, const Employee& o2) const {
            return compare(o1, o2) < 0;
        }
    };

    // 只按年龄比，TreeSet 会按年龄去重
    struct AgeComparator {
        bool operator()(const Employee* a, const Employee* b) const {
            return a->age < b->age;
        }
    };

    // 如果不想去重，就需要增加更多的比较
    // 比如对象的内存地址、或者如果对象有数组下标之类的独特信息
    // 对应 Java 里 a.toString().compareTo(b.toString())：
    // Java 默认 toString 带 identityHashCode，等于「对象身份」，C++ 用对象地址模拟
    struct FullComparator {
        bool operator()(const Employee* a, const Employee* b) const {
            if (a->company != b->company) return a->company < b->company;
            if (a->age != b->age) return a->age < b->age;
            return less<const Employee*>()(a, b);
        }
    };

    // Java String.compareTo：逐字符比，返回第一个不同字符的差值；前缀相同则返回长度差
    static int javaCompareTo(const string& a, const string& b) {
        size_t i = 0;
        size_t n = min(a.size(), b.size());
        while (i < n && a[i] == b[i]) i++;
        if (i < n) {
            return (int)(unsigned char)a[i] - (int)(unsigned char)b[i];
        }
        return (int)a.size() - (int)b.size();
    }

    static void demo(ostream& os) {
        Employee s1(2, 27);
        Employee s2(1, 60);
        Employee s3(4, 19);
        Employee s4(3, 23);
        Employee s5(1, 35);
        Employee s6(3, 55);
        vector<Employee*> arr = {&s1, &s2, &s3, &s4, &s5, &s6};

        sort(arr.begin(), arr.end(), [](const Employee* a, const Employee* b) {
            return EmployeeComparator().compare(*a, *b) < 0;
        });
        for (const Employee* e : arr) {
            os << e->company << " , " << e->age << '\n';
        }

        os << "=====" << '\n';

        sort(arr.begin(), arr.end(), [](const Employee* a, const Employee* b) {
            return b->age - a->age < 0;
        });
        for (const Employee* e : arr) {
            os << e->company << " , " << e->age << '\n';
        }

        os << "=====" << '\n';
        // 所有员工，先按照谁的公司编号小，谁在前；如果公司编号一样，谁年龄小谁在前
        sort(arr.begin(), arr.end(), [](const Employee* a, const Employee* b) {
            return a->company != b->company ? (a->company - b->company < 0)
                                            : (a->age - b->age < 0);
        });
        for (const Employee* e : arr) {
            os << e->company << " , " << e->age << '\n';
        }

        // 会去重
        set<const Employee*, AgeComparator> treeSet1;
        for (Employee* e : arr) {
            treeSet1.insert(e);
        }
        os << treeSet1.size() << '\n';

        // 会去重
        Employee extra1(2, 27);
        treeSet1.insert(&extra1);
        os << treeSet1.size() << '\n';

        os << "===" << '\n';

        // 如果不想去重，就需要增加更多的比较
        // 比如对象的内存地址、或者如果对象有数组下标之类的独特信息
        set<const Employee*, FullComparator> treeSet2;
        for (Employee* e : arr) {
            treeSet2.insert(e);
        }
        os << treeSet2.size() << '\n';

        // 不会去重
        Employee extra2(2, 27);
        treeSet2.insert(&extra2);
        os << treeSet2.size() << '\n';

        os << "===" << '\n';

        // PriorityQueue不会去重，不再展示了

        // 字典序
        string str1 = "abcde";
        string str2 = "ks";
        os << javaCompareTo(str1, str2) << '\n';
        os << javaCompareTo(str2, str1) << '\n';
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code03_Comparator::demo(cout);
    return 0;
}
#endif