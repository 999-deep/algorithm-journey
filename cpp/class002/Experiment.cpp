// ============================================================
// 第 002 集【入门】从社会实验到入门提醒  ·  Experiment
// 题目：社会财富分布实验（PPT 演示代码，非 OJ 题目）
//   一开始有 100 个人，每人 100 元。每一轮：
//   每个人都必须拿出 1 元给除自己以外的其他人（给谁完全随机）；
//   本轮钱数为 0 的人可以不给，但仍可以接收。
//   很多很多轮之后，问这 100 人的社会财富分布很均匀吗？用基尼系数衡量。
// 题目链接：无（原 java 就是 main 演示程序，没有测试链接）
// 原文件  ：src/class002/Experiment.java
// 编译    ：g++ -std=c++17 -O2 -Wall Experiment.cpp -o Experiment
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Experiment {

    // 原 main 里写死的规模
    static const int DEFAULT_N = 100;
    static const int DEFAULT_T = 1000000;

    // 原 java 用 Math.random()。C++ 这里换成可复现的 mt19937_64：
    // 一是让 tests.cpp 能固定种子做对拍，二是同一份代码跑两次结果一致。
    inline static mt19937_64 rng{20221231ULL};

    static void setSeed(unsigned long long s) { rng.seed(s); }

    // [0, n-1] 等概率随机，对应原注释里的 (int)(Math.random() * n)
    static int randInt(int n) {
        return (int)(rng() % (unsigned long long)n);
    }

    // 完全按照说的来实验（不打印版本，方便测试直接拿到结果数组）
    static vector<double> runExperiment(int n, int t) {
        return runExperimentFrom(vector<double>(n, 100.0), t);
    }

    // 从任意初始财富出发跑 t 轮：规则与 experiment 完全一致，
    // 只是把「每人 100 元」这一步提出来，方便测试注入「有人已经没钱」的初始状态
    static vector<double> runExperimentFrom(vector<double> wealth, int t) {
        int n = (int)wealth.size();
        vector<char> hasMoney(n, 0);
        for (int i = 0; i < t; i++) {
            // 每轮先快照：本轮开始时手里有钱的人，才必须给
            fill(hasMoney.begin(), hasMoney.end(), 0);
            for (int j = 0; j < n; j++) {
                if (wealth[j] > 0) {
                    hasMoney[j] = 1;
                }
            }
            for (int j = 0; j < n; j++) {
                if (hasMoney[j]) {
                    int other = j;
                    do {
                        // (int) (Math.random() * n);
                        // int : 0 ~ n-1，等概率随机
                        other = randInt(n);
                    } while (other == j);
                    wealth[j]--;
                    wealth[other]++;
                }
            }
        }
        return wealth;
    }

    // 完全按照说的来实验
    static void experiment(int n, int t) {
        vector<double> wealth = runExperiment(n, t);
        sort(wealth.begin(), wealth.end());
        cout << "列出每个人的财富(贫穷到富有) : " << "\n";
        for (int i = 0; i < n; i++) {
            cout << (int)wealth[i] << " ";
            if (i % 10 == 9) {
                cout << "\n";
            }
        }
        cout << "\n";
        // Java 的 double 拼接是「最短往返表示」，C++ 默认只留 6 位有效数字，
        // 这里用 15 位有效数字贴近 Java 的输出精度
        ostringstream oss;
        oss << setprecision(15) << calculateGini(wealth);
        cout << "这个社会的基尼系数为 : " << oss.str() << "\n";
    }

    // 计算基尼系数
    // 看代码就可以轻易知道怎么算的
    static double calculateGini(const vector<double>& wealth) {
        double sumOfAbsoluteDifferences = 0;
        double sumOfWealth = 0;
        int n = (int)wealth.size();
        for (int i = 0; i < n; i++) {
            sumOfWealth += wealth[i];
            for (int j = 0; j < n; j++) {
                sumOfAbsoluteDifferences += fabs(wealth[i] - wealth[j]);
            }
        }
        return sumOfAbsoluteDifferences / (2 * n * sumOfWealth);
    }
};

#ifndef NO_MAIN
int main() {
    cout << "一个社会的基尼系数是一个在0~1之间的小数" << "\n";
    cout << "基尼系数为0代表所有人的财富完全一样" << "\n";
    cout << "基尼系数为1代表有1个人掌握了全社会的财富" << "\n";
    cout << "基尼系数越小，代表社会财富分布越均衡；越大则代表财富分布越不均衡" << "\n";
    cout << "在2022年，世界各国的平均基尼系数为0.44" << "\n";
    cout << "目前普遍认为，当基尼系数到达 0.5 时" << "\n";
    cout << "就意味着社会贫富差距非常大，分布非常不均匀" << "\n";
    cout << "社会可能会因此陷入危机，比如大量的犯罪或者经历社会动荡" << "\n";
    cout << "测试开始" << "\n";
    int n = 100;
    int t = 1000000;
    cout << "人数 : " << n << "\n";
    cout << "轮数 : " << t << "\n";
    Experiment::experiment(n, t);
    cout << "测试结束" << "\n";
    return 0;
}
#endif
