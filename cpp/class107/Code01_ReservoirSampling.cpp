// ============================================================
// 第 107 集【扩展】大厂面试中经常漫聊的有趣算法问题  ·  Code01_ReservoirSampling
// 题目：蓄水池采样（Reservoir Sampling）
//   有一个不停吐出 1、2、3… 号球的机器，袋子只能装下 size 个球；
//   每个球要么放进袋子、要么永远扔掉，要求吐出任意多个球之后，
//   所有吐过的球都等概率地出现在袋子里（每个球入选概率 = size / n）。
// 题目链接：无（课上讲的面试题，没有判题链接）
// 原文件  ：src/class107/Code01_ReservoirSampling.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_ReservoirSampling.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
// 蓄水池采样
// 假设有一个不停吐出球的机器，每次吐出1号球、2号球、3号球...
// 有一个袋子只能装下10个球，每次机器吐出的球，要么放入袋子，要么永远扔掉
// 如何做到机器吐出每一个球之后，所有吐出的球都等概率被放进袋子里
struct Code01_ReservoirSampling {

    // 原 Java 用 Math.random()，这里换成可设种子的 mt19937，
    // 语义不变（[0, bound) 上的均匀整数），但 tests.cpp 可以复现实验。
    inline static mt19937 rng{ 20261211u };

    static void seed(unsigned s) {
        rng.seed(s);
    }

    // 等价于 Java 的 (int) (Math.random() * bound)，bound > 0
    static int randInt(int bound) {
        return (int) (rng() % (unsigned) bound);
    }

    struct Pool {

        int size;

        vector<int> bag;   // Java 里是 public int[] bag;

        explicit Pool(int s) : size(s), bag(s, 0) {}

        // 是否要i号球
        // size/i的几率决定要
        // 剩下的几率决定不要
        bool pick(int i) {
            return randInt(i) < size;
        }

        // 袋子里0...size-1个位置
        // 哪个空间的球扔掉，让i号球进来
        int where() {
            return randInt(size);
        }

        void enter(int i) {
            if (i <= size) {
                bag[i - 1] = i;
            } else {
                if (pick(i)) {
                    bag[where()] = i;
                }
            }
        }

        vector<int>& getBag() {
            return bag;
        }
    };

    // 演示实验：41 个球、袋子容量 10，跑 10000 次，观察每个球被选中的频率
    static void runDemo() {
        cout << "测试开始" << '\n';
        int n = 41;            // 一共吐出多少球
        int m = 10;            // 袋子大小多少
        int testTimes = 10000; // 进行多少次实验
        vector<int> cnt(n + 1, 0);
        for (int k = 0; k < testTimes; k++) {
            Pool pool(m);
            for (int i = 1; i <= n; i++) {
                pool.enter(i);
            }
            vector<int>& bag = pool.getBag();
            for (int num : bag) {
                cnt[num]++;
            }
        }
        cout << "机器吐出到" + to_string(n) + "号球, " + "袋子大小为" + to_string(m) << '\n';
        cout << "每个球被选中的概率应该接近" << (double) m / n << '\n';
        cout << "一共测试" << testTimes << "次" << '\n';
        for (int i = 1; i <= n; i++) {
            cout << i << "被选中次数 : " << cnt[i] << ", 被选中概率 : "
                 << (double) cnt[i] / testTimes << '\n';
        }
        cout << "测试结束" << '\n';
    }
};

#ifndef NO_MAIN
int main() {
    Code01_ReservoirSampling::runDemo();
    return 0;
}
#endif