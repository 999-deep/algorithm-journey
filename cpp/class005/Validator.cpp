// ============================================================
// 第 005 集【入门】对数器-验证的重要手段  ·  Validator
// 题目：对数器 —— 用随机数据把多份实现放在一起对拍
//   随机生成长度 [0, N) 、元素在 1~V 的数组，分别跑选择排序、
//   冒泡排序、插入排序，三份结果必须完全一致；不一致就说明
//   至少有一份实现写错了，把出错现场打出来再 debug。
// 题目链接：无（课程演示代码，非 OJ 题目）
// 原文件  ：src/class005/Validator.java
// 编译    ：g++ -std=c++17 -O2 -Wall Validator.cpp -o Validator
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Validator {

    // C++ 版补充：Java 的 Math.random() 全局可用，C++ 用 mt19937_64 代替。
    // 只在类内用，固定一个引擎，避免每次调用都重新播种。
    inline static mt19937_64 rng{ random_device{}() };

    // [0, n) 上等概率返回一个整数，相当于 (int)(Math.random() * n)
    static int randInt(int n) {
        if (n <= 0) {
            return 0;
        }
        return (int)(rng() % (unsigned long long)n);
    }

    // 为了验证
    // 得到一个随机数组，长度是n
    // 数组中每个数，都在1~v之间，随机得到
    static vector<int> randomArray(int n, int v) {
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            // Math.random() -> double -> [0,1)范围山的一个小数，0.37463473126、0.001231231，等概率！
            // Math.random() * v -> double -> [0,v)一个小数，依然等概率
            // (int)(Math.random() * v) -> int -> 0 1 2 3 ... v-1，等概率的！
            // (int) (Math.random() * v) + 1 -> int -> 1 2 3 .... v，等概率的！
            // C++ 版：randInt(v) 就是上面那个 (int)(Math.random() * v)
            arr[i] = randInt(v) + 1;
        }
        return arr;
    }

    // 为了验证
    static vector<int> copyArray(const vector<int>& arr) {
        int n = (int)arr.size();
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            ans[i] = arr[i];
        }
        return ans;
    }

    // 为了验证
    static bool sameArray(const vector<int>& arr1, const vector<int>& arr2) {
        int n = (int)arr1.size();
        // C++ 版补充：原 Java 只按 arr1 的长度比，长度不同会越界；
        // 这里先比长度，长度不一样直接判不等
        if ((int)arr2.size() != n) {
            return false;
        }
        for (int i = 0; i < n; i++) {
            if (arr1[i] != arr2[i]) {
                return false;
            }
        }
        return true;
    }

    // 数组中交换i和j位置的数
    static void swap(vector<int>& arr, int i, int j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }

    // 选择排序
    static void selectionSort(vector<int>& arr) {
        if (arr.size() < 2) {
            return;
        }
        for (int minIndex, i = 0; i < (int)arr.size() - 1; i++) {
            minIndex = i;
            for (int j = i + 1; j < (int)arr.size(); j++) {
                if (arr[j] < arr[minIndex]) {
                    minIndex = j;
                }
            }
            swap(arr, i, minIndex);
        }
    }

    // 冒泡排序
    static void bubbleSort(vector<int>& arr) {
        if (arr.size() < 2) {
            return;
        }
        for (int end = (int)arr.size() - 1; end > 0; end--) {
            for (int i = 0; i < end; i++) {
                if (arr[i] > arr[i + 1]) {
                    swap(arr, i, i + 1);
                }
            }
        }
    }

    // 插入排序
    static void insertionSort(vector<int>& arr) {
        if (arr.size() < 2) {
            return;
        }
        for (int i = 1; i < (int)arr.size(); i++) {
            for (int j = i - 1; j >= 0 && arr[j] > arr[j + 1]; j--) {
                swap(arr, j, j + 1);
            }
        }
    }

    // 为了验证：打印数组，出错了看现场用
    static void printArray(const vector<int>& arr) {
        cout << "[";
        for (int i = 0; i < (int)arr.size(); i++) {
            if (i) {
                cout << ",";
            }
            cout << arr[i];
        }
        cout << "]" << endl;
    }
};

#ifndef NO_MAIN
int main() {
    // 随机数组最大长度
    int N = 200;
    // 随机数组每个值，在1~V之间等概率随机
    int V = 1000;
    // testTimes : 测试次数
    int testTimes = 50000;
    cout << "测试开始" << endl;
    for (int i = 0; i < testTimes; i++) {
        // 随机得到一个长度，长度在[0~N-1]
        int n = Validator::randInt(N);
        // 得到随机数组
        vector<int> arr = Validator::randomArray(n, V);
        vector<int> arr1 = Validator::copyArray(arr);
        vector<int> arr2 = Validator::copyArray(arr);
        vector<int> arr3 = Validator::copyArray(arr);
        Validator::selectionSort(arr1);
        Validator::bubbleSort(arr2);
        Validator::insertionSort(arr3);
        if (!Validator::sameArray(arr1, arr2) || !Validator::sameArray(arr1, arr3)) {
            cout << "出错了!" << endl;
            // 当有错了
            // 打印是什么例子，出错的
            // 打印三个功能，各自排序成了什么样
            // 可能要把例子带入，每个方法，去debug！
            // C++ 版补充：原 Java 这几句只是注释，真出错时把现场打出来
            cout << "原始数组: ";
            Validator::printArray(arr);
            cout << "选择排序: ";
            Validator::printArray(arr1);
            cout << "冒泡排序: ";
            Validator::printArray(arr2);
            cout << "插入排序: ";
            Validator::printArray(arr3);
            return 1;
        }
    }
    cout << "测试结束" << endl;
    return 0;
}
#endif