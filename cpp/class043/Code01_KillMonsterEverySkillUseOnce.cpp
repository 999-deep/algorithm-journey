// ============================================================
// 第 043 集【必备】根据数据量猜解法的技巧-天字第一号重要技巧
//   ·  Code01_KillMonsterEverySkillUseOnce
// 题目：最优的技能释放顺序（最少用几个技能杀死怪物）
//   n 个技能，第 i 个伤害 x[i]，当怪物剩余血量 <= y[i] 时该技能造成双倍伤害；
//   每个技能最多释放一次，怪物有 m 点血，问最少用几个技能能把它打到 <= 0。
// 题目链接：https://www.nowcoder.com/practice/d88ef50f8dab4850be8cd4b95514bbbd
// 原文件  ：src/class043/Code01_KillMonsterEverySkillUseOnce.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_KillMonsterEverySkillUseOnce.cpp -o Code01
// 说明    ：ACM 模式，main 里读 t 组数据。提交时把结构体名改成 Main
//           （原 java 注释也写了：提交以下的所有代码，并把主类名改成 "Main"）。
//           数据量 1 <= n <= 10，10! = 3628800，全排列暴力刚好卡进 10^7 常数指令量。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_KillMonsterEverySkillUseOnce {

    static const int MAXN = 11;

    // 类内静态数组用 inline static（C++17），不用类外再定义
    inline static int kill[MAXN];
    inline static int blood[MAXN];

    // kill[i]、blood[i]
    // n : 一共几个技能
    // i : 当前来到了第几号技能
    // r : 怪兽目前的剩余血量
    static int f(int n, int i, int r) {
        if (r <= 0) {
            // 之前的决策已经让怪兽挂了！返回使用了多少个节能
            return i;
        }
        // r > 0
        if (i == n) {
            // 无效，之前的决策无效
            return INT_MAX;
        }
        // 返回至少需要几个技能可以将怪兽杀死
        int ans = INT_MAX;
        for (int j = i; j < n; j++) {
            swap(i, j);
            ans = min(ans, f(n, i + 1, r - (r > blood[i] ? kill[i] : kill[i] * 2)));
            swap(i, j);
        }
        return ans;
    }

    // i号技能和j号技能，参数交换
    // j号技能要来到i位置，试一下
    static void swap(int i, int j) {
        int tmp = kill[i];
        kill[i] = kill[j];
        kill[j] = tmp;
        tmp = blood[i];
        blood[i] = blood[j];
        blood[j] = tmp;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 java 用 BufferedReader + StreamTokenizer，这里用关闭同步的 cin 等价
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    while (cin >> t) {
        for (int i = 0; i < t; i++) {
            int n, m;
            cin >> n >> m;
            for (int j = 0; j < n; j++) {
                cin >> Code01_KillMonsterEverySkillUseOnce::kill[j]
                    >> Code01_KillMonsterEverySkillUseOnce::blood[j];
            }
            int ans = Code01_KillMonsterEverySkillUseOnce::f(n, 0, m);
            cout << (ans == INT_MAX ? -1 : ans) << "\n";
        }
    }
    return 0;
}
#endif