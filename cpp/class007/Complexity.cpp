// ============================================================
// 007【入门】时间复杂度和空间复杂度  ·  Complexity
// 题目：复杂度的课堂演示代码（无 OJ 题目）
//   用一个循环写出冒泡排序（仍是 O(N^2)）、ArrayList 的增改查、
//   以及调和级数 O(N log N) 与等差数列 O(N^2) 的实测耗时对比
// 题目链接：（无，配套 PPT《算法讲解007》的课堂演示）
// 原文件  ：src/class007/Complexity.java
// 编译    ：g++ -std=c++17 -O2 -Wall Complexity.cpp -o Complexity
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Complexity {

    // 计时用的累加器（移植新增，原 java 没有）
    // 原版两个计时循环的循环体是空的，-O2 下 GCC 会把 `cnt++` 这类循环直接算成
    // N(N+1)/2 这样的闭式公式，循环根本不会执行，计时全是 0 毫秒，对比就失去意义。
    // 这里每轮真写一次 volatile，编译器无法折叠，循环必须老老实实跑完。
    inline static volatile long long sink = 0;

    // 只用一个循环完成冒泡排序
    // 但这是时间复杂度O(N^2)的！
    static void bubbleSort(vector<int>& arr) {
        // 原版还有 arr == null 的判断；C++ 的 vector 是引用，不存在 null，这里只判长度
        if (arr.size() < 2) {
            return;
        }
        int n = (int)arr.size();
        int end = n - 1, i = 0;
        while (end > 0) {
            if (arr[i] > arr[i + 1]) {
                swap(arr, i, i + 1);
            }
            if (i < end - 1) {
                i++;
            } else {
                end--;
                i = 0;
            }
        }
    }

    static void swap(vector<int>& arr, int i, int j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }

    // 随机生成长度为n
    // 值在0~v-1之间
    // 且任意相邻两数不相等的数组
    static vector<int> randomAdjacentDifferent(int n, int v, mt19937& rng) {
        vector<int> arr1((size_t)n);
        if (n == 0) {
            return arr1;
        }
        // v < 2 时“相邻两数不相等”不可能满足，原版的 do-while 会死循环；
        // 这里直接返回全 0 数组（原版有缺陷，改成有意义的退化结果）
        if (v < 2) {
            return arr1;
        }
        arr1[0] = (int)(rng() % (unsigned)v);
        for (int i = 1; i < n; i++) {
            do {
                arr1[i] = (int)(rng() % (unsigned)v);
            } while (arr1[i] == arr1[i - 1]);
        }
        return arr1;
    }

    // java中的动态数组是ArrayList
    // 各个语言中的动态数组的初始大小和实际扩容因子可能会变化，但是均摊都是O(1)
    // 课上用2作为扩容因子只是举例而已
    // 返回最终数组，main 里打印下标 1 的值（Java: arr2.get(1)）
    static vector<int> arrayListDemo() {
        vector<int> arr2;
        arr2.push_back(5); // 0
        arr2.push_back(4); // 1
        arr2.push_back(9); // 2
        arr2[1] = 6;       // arr[1]由4改成了6   （Java 是 arr2.set(1, 6)）
        return arr2;
    }

    // Java 的 System.currentTimeMillis()；这里只要间隔，用 steady_clock 更稳，
    // 不会被系统时间校准影响
    static long long nowMs() {
        return (long long)chrono::duration_cast<chrono::milliseconds>(
                   chrono::steady_clock::now().time_since_epoch())
            .count();
    }

    // 这两个嵌套for循环的流程，时间复杂度为O(N * logN)
    // 1/1 + 1/2 + 1/3 + 1/4 + 1/5 + ... + 1/n，也叫"调和级数"，收敛于O(logN)
    // 所以如果一个流程的表达式 : n/1 + n/2 + n/3 + ... + n/n
    // 那么这个流程时间复杂度O(N * logN)
    // 返回内层循环执行的次数（= 调和级数的整数和 sum_{i=1..N} N/i）
    static long long divLoops(int N) {
        long long cnt = 0;
        for (int i = 1; i <= N; i++) {
            for (int j = i; j <= N; j += i) {
                sink = sink + 1; // 写 volatile，防止循环被折叠成公式
                cnt++;
            }
        }
        return cnt;
    }

    // 这两个嵌套for循环的流程，时间复杂度为O(N^2)
    // 很明显等差数列
    // 返回内层循环执行的次数（= N + (N-1) + ... + 1 = N(N+1)/2）
    static long long squareLoops(int N) {
        long long cnt = 0;
        for (int i = 1; i <= N; i++) {
            for (int j = i; j <= N; j++) {
                sink = sink + 1; // 写 volatile，防止循环被折叠成公式
                cnt++;
            }
        }
        return cnt;
    }
};

#ifndef NO_MAIN
int main() {
    mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());

    // 随机生成长度为n
    // 值在0~v-1之间
    // 且任意相邻两数不相等的数组
    int n = 10;
    int v = 4;
    vector<int> arr1 = Complexity::randomAdjacentDifferent(n, v, rng);
    for (int num : arr1) {
        cout << num << " ";
    }
    cout << "\n";
    cout << "=========\n";

    // java中的动态数组是ArrayList
    // 各个语言中的动态数组的初始大小和实际扩容因子可能会变化，但是均摊都是O(1)
    // 课上用2作为扩容因子只是举例而已
    vector<int> arr2 = Complexity::arrayListDemo();
    cout << arr2[1] << "\n";
    cout << "=========\n";

    vector<int> arr = {64, 31, 78, 0, 5, 7, 103};
    Complexity::bubbleSort(arr);
    for (int num : arr) {
        cout << num << " ";
    }
    cout << "\n";
    cout << "=========\n";

    // 原版这里 N = 200000。C++ 里循环体必须真写内存才不会被优化掉，
    // 而 N = 200000 的 O(N^2) 要 2 * 10^10 次真实写入，得跑几十秒，没法课堂演示。
    // 所以两段计时统一降到 N = 20000（关键是对比仍用同一个 N），
    // 同时把内层实际执行次数打出来，量级差一眼就能看见。
    int N = 20000;
    long long start;
    long long end;
    cout << "测试开始\n";
    start = Complexity::nowMs();
    long long divCnt = Complexity::divLoops(N);
    end = Complexity::nowMs();
    cout << "测试结束，运行时间 : " << (end - start) << " 毫秒\n";
    cout << "内层执行次数（N log N 量级） : " << divCnt << "\n";

    cout << "测试开始\n";
    start = Complexity::nowMs();
    long long squareCnt = Complexity::squareLoops(N);
    end = Complexity::nowMs();
    cout << "测试结束，运行时间 : " << (end - start) << " 毫秒\n";
    cout << "内层执行次数（N^2 量级） : " << squareCnt << "\n";

    // 移植新增：打印累加器，防止编译器把循环当死代码删掉
    cout << "累加器（防止循环被优化掉） : " << (long long)Complexity::sink << "\n";
    return 0;
}
#endif