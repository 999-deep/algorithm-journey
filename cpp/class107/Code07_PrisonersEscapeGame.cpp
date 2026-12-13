// ============================================================
// 第 107 集【扩展】大厂面试中经常漫聊的有趣算法问题  ·  Code07_PrisonersEscapeGame
// 题目：囚徒生存问题（100 Prisoners Problem）
//   100 个犯人 0~99、100 个盒子 0~99，盒子里是犯人编号的一个随机置换；
//   每个犯人可单独进屋开 50 个盒子找自己的编号，全体都在 50 次内找到才活，
//   求存活概率最大的策略及其概率。最优策略是「沿置换环走」，
//   全活 ⟺ 随机置换的最大环长 ≤ 50，存活概率 = 1 - Σ_{r=51}^{100} 1/r ≈ 0.3118。
// 题目链接：无（源自论文，课上讨论题）
// 原文件  ：src/class107/Code07_PrisonersEscapeGame.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_PrisonersEscapeGame.cpp -o Code07
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
// 囚徒生存问题
// 有100个犯人被关在监狱，犯人编号0~99，监狱长准备了100个盒子，盒子编号0~99
// 这100个盒子排成一排，放在一个房间里面，盒子编号从左往右有序排列
// 最开始时，每个犯人的编号放在每个盒子里，两种编号一一对应，监狱长构思了一个处决犯人的计划
// 监狱长打开了很多盒子，并交换了盒子里犯人的编号
// 交换行为完全随机，但依然保持每个盒子都有一个犯人编号
// 监狱长规定，每个犯人单独进入房间，可以打开50个盒子，寻找自己的编号
// 该犯人全程无法和其他犯人进行任何交流，并且不能交换盒子中的编号，只能打开查看
// 寻找过程结束后把所有盒子关上，走出房间，然后下一个犯人再进入房间，重复上述过程
// 监狱长规定，每个犯人在尝试50次的过程中，都需要找到自己的编号
// 如果有任何一个犯人没有做到这一点，100个犯人全部处决
// 所有犯人在一起交谈的时机只能发生在游戏开始之前，游戏一旦开始直到最后一个人结束都无法交流
// 请尽量制定一个让所有犯人存活概率最大的策略
// 来自论文<The Cell Probe Complexity of Succinct Data Structures>
// 作者Anna Gal和Peter Bro Miltersen写于2007年
// 如今该题变成了流行题，还有大量科普视频
struct Code07_PrisonersEscapeGame {

    // 原 Java 用 Math.random()，这里换成可设种子的 mt19937（语义不变）
    inline static mt19937 rng{ 20261211u };

    static void seed(unsigned s) {
        rng.seed(s);
    }

    // 等价于 Java 的 (int) (Math.random() * bound)，bound > 0
    static int randInt(int bound) {
        return (int) (rng() % (unsigned) bound);
    }

    // 通过多次模拟实验得到的概率
    static double escape1(int people, int tryTimes, int testTimes) {
        int escape = 0;
        for (int i = 0; i < testTimes; i++) {
            vector<int> arr = generateRandomArray(people);
            if (maxCircle(arr) <= tryTimes) {
                escape++;
            }
        }
        return (double) escape / (double) testTimes;
    }

    // 求arr中最大环的长度
    static int maxCircle(vector<int>& arr) {
        int maxCircle = 1;
        for (int i = 0; i < (int) arr.size(); i++) {
            int curCircle = 1;
            while (i != arr[i]) {
                swap(arr, i, arr[i]);
                curCircle++;
            }
            maxCircle = max(maxCircle, curCircle);
        }
        return maxCircle;
    }

    // 生成随机arr
    // 原本每个位置的数都等概率出现在自己或者其他位置
    static vector<int> generateRandomArray(int len) {
        vector<int> arr(len);
        for (int i = 0; i < len; i++) {
            arr[i] = i;
        }
        for (int i = len - 1; i > 0; i--) {
            swap(arr, i, randInt(i + 1));
        }
        return arr;
    }

    static void swap(vector<int>& arr, int i, int j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }

    // 公式版
    // 一定要保证tryTimes大于等于people的一半，否则该函数失效
    // 导致死亡的情况数 : C(r,100) * (r-1)! * (100-r)!，r从51~100，累加起来
    // 死亡概率 : C(r,100) * (r-1)! * (100-r)! / 100!，r从51~100，累加起来
    // 化简后的死亡概率 : 1/r，r从51~100，累加起来
    static double escape2(int people, int tryTimes) {
        double a = 0;
        for (int r = tryTimes + 1; r <= people; r++) {
            a += (double) 1 / (double) r;
        }
        return (double) 1 - a;
    }

    static void runDemo() {
        int people = 100;
        // 一定要保证tryTimes大于等于people的一半
        int tryTimes = 50;
        int testTimes = 100000;
        cout << "参与游戏的人数 : " << people << '\n';
        cout << "每人的尝试次数 : " << tryTimes << '\n';
        cout << "模拟实验的次数 : " << testTimes << '\n';
        cout << "通过模拟实验得到的概率为 : " << escape1(people, tryTimes, testTimes) << '\n';
        cout << "通过公式计算得到的概率为 : " << escape2(people, tryTimes) << '\n';
    }
};

#ifndef NO_MAIN
int main() {
    Code07_PrisonersEscapeGame::runDemo();
    return 0;
}
#endif