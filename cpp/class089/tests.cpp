// ============================================================
// 089【必备】贪心经典题目专题1  ·  对拍与边界测试（单独存放）
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 说明：本文件把 7 个题目文件都 include 进来（靠 NO_MAIN 屏蔽它们的 main），
//       所以每个实现文件只需要编译一次、测试也只写一份。
// ============================================================
#define NO_MAIN
#include "Code01_LargestNumber.cpp"
#include "Code02_TwoCityScheduling.cpp"
#include "Code03_MinimumNumberEatOranges.cpp"
#include "Code04_MeetingRoomsII.cpp"
#include "Code05_CourseScheduleIII.cpp"
#include "Code06_MinimumCostToConnectSticks1.cpp"
#include "Code06_MinimumCostToConnectSticks2.cpp"

#include <random>

static mt19937 rng(20251211u);

// ---------------- 暴力实现 ----------------

// Code01：全排列拼出字典序最小的串（和 way1 独立重写一份，避免只验证自己）
static string bruteSmallestConcat(vector<string> strs) {
    sort(strs.begin(), strs.end());
    string best;
    bool first = true;
    do {
        string s;
        for (const string& t : strs) s += t;
        if (first || s < best) {
            best = s;
            first = false;
        }
    } while (next_permutation(strs.begin(), strs.end()));
    return best;
}

// Code01：全排列拼出最大的整数（LeetCode 最大数）
static string bruteLargestNumber(vector<int> nums) {
    sort(nums.begin(), nums.end());
    string best;
    bool first = true;
    do {
        string s;
        for (int x : nums) s += to_string(x);
        if (first || s.size() > best.size() || (s.size() == best.size() && s > best)) {
            best = s;
            first = false;
        }
    } while (next_permutation(nums.begin(), nums.end()));
    if (best[0] == '0') return "0";
    return best;
}

// Code02：枚举哪 n/2 个人去 a 市
static int bruteTwoCity(const vector<vector<int>>& costs) {
    int n = (int)costs.size();
    int best = INT_MAX;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount((unsigned)mask) != n / 2) continue;
        int sum = 0;
        for (int i = 0; i < n; i++) {
            sum += (mask >> i & 1) ? costs[i][1] : costs[i][0];
        }
        best = min(best, sum);
    }
    return best;
}

// Code03：1..N 的线性 dp
static vector<int> bruteOranges(int N) {
    vector<int> dp(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        dp[i] = dp[i - 1] + 1;
        if (i % 2 == 0) dp[i] = min(dp[i], dp[i / 2] + 1);
        if (i % 3 == 0) dp[i] = min(dp[i], dp[i / 3] + 1);
    }
    return dp;
}

// Code04：每个会议开始时刻被多少个区间覆盖
static int bruteRooms(const vector<vector<int>>& v) {
    int ans = 0;
    for (int i = 0; i < (int)v.size(); i++) {
        int cnt = 0;
        for (int j = 0; j < (int)v.size(); j++) {
            if (v[j][0] <= v[i][0] && v[i][0] < v[j][1]) cnt++;
        }
        ans = max(ans, cnt);
    }
    return ans;
}

// Code05：枚举子集，按截止时间排序后检查是否都赶得上
static int bruteCourses(vector<vector<int>> cs) {
    int n = (int)cs.size();
    int best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        vector<vector<int>> pick;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) pick.push_back(cs[i]);
        }
        sort(pick.begin(), pick.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });
        long long time = 0;
        bool ok = true;
        for (const auto& c : pick) {
            time += c[0];
            if (time > c[1]) {
                ok = false;
                break;
            }
        }
        if (ok) best = max(best, (int)pick.size());
    }
    return best;
}

// Code06：multiset 版合并果子（和两个实现的数据结构都不同）
static long long bruteSticks(const vector<long long>& a) {
    multiset<long long> s(a.begin(), a.end());
    long long sum = 0;
    while (s.size() > 1) {
        auto it = s.begin();
        long long x = *it;
        s.erase(it);
        it = s.begin();
        long long y = *it;
        s.erase(it);
        sum += x + y;
        s.insert(x + y);
    }
    return sum;
}

int main() {
    int fail = 0;

    // ---------- Code01 way1/way2：字典序最小拼接 ----------
    {
        int f = 0;
        for (int t = 0; t < 300 && !f; t++) {
            int n = (int)(rng() % 6) + 1;
            vector<string> strs(n);
            for (int i = 0; i < n; i++) {
                int len = (int)(rng() % 4) + 1;
                string s;
                for (int j = 0; j < len; j++) s += (char)('a' + rng() % 3);
                strs[i] = s;
            }
            string e1 = bruteSmallestConcat(strs);
            string g1 = Code01_LargestNumber::way1(strs);
            string g2 = Code01_LargestNumber::way2(strs);
            if (g1 != e1 || g2 != e1) {
                cout << "Code01 way FAIL t=" << t << " way1=" << g1
                     << " way2=" << g2 << " expect=" << e1 << "\n";
                f++;
            }
        }
        // largestNumber：随机小数据对拍
        for (int t = 0; t < 300 && !f; t++) {
            int n = (int)(rng() % 5) + 1;
            vector<int> nums(n);
            for (int i = 0; i < n; i++) nums[i] = (int)(rng() % 1000);
            string e = bruteLargestNumber(nums);
            string g = Code01_LargestNumber::largestNumber(nums);
            if (g != e) {
                cout << "Code01 largest FAIL t=" << t << " got=" << g
                     << " expect=" << e << "\n";
                f++;
            }
        }
        // 固定样例
        auto checkLargest = [&](vector<int> nums, const string& e, const char* tag) {
            string g = Code01_LargestNumber::largestNumber(nums);
            if (g != e) {
                cout << "Code01 largest " << tag << " FAIL got=" << g
                     << " expect=" << e << "\n";
                f++;
            }
        };
        checkLargest({10, 2}, "210", "sample1");
        checkLargest({3, 30, 34, 5, 9}, "9534330", "sample2");
        checkLargest({0, 0}, "0", "allZero");
        checkLargest({1}, "1", "single");
        // 大边界：100 个 999999999，结果必须是它重复 100 次
        {
            vector<int> big(100, 999999999);
            string e;
            for (int i = 0; i < 100; i++) e += "999999999";
            string g = Code01_LargestNumber::largestNumber(big);
            if (g != e) {
                cout << "Code01 largest 100x999999999 FAIL len=" << g.size() << "\n";
                f++;
            }
            vector<int> big0(100, 0);
            if (Code01_LargestNumber::largestNumber(big0) != "0") {
                cout << "Code01 largest 100x0 FAIL\n";
                f++;
            }
        }
        if (f) fail += f; else cout << "Code01 largestNumber OK（含 100 个 9 位数边界）\n";
    }

    // ---------- Code02 两地调度 ----------
    {
        int f = 0;
        for (int t = 0; t < 400 && !f; t++) {
            int n = ((int)(rng() % 5) + 1) * 2;  // 2,4,6,8,10
            vector<vector<int>> costs(n, vector<int>(2));
            for (int i = 0; i < n; i++) {
                costs[i][0] = (int)(rng() % 1000);
                costs[i][1] = (int)(rng() % 1000);
            }
            int e = bruteTwoCity(costs);
            int g = Code02_TwoCityScheduling::twoCitySchedCost(costs);
            if (g != e) {
                cout << "Code02 FAIL t=" << t << " got=" << g << " expect=" << e << "\n";
                f++;
            }
        }
        vector<vector<int>> s = {{10, 20}, {30, 200}, {400, 50}, {30, 20}};
        if (Code02_TwoCityScheduling::twoCitySchedCost(s) != 110) {
            cout << "Code02 sample FAIL\n";
            f++;
        }
        // 大边界：n=200，全 0 费用，答案必须是 0
        {
            vector<vector<int>> z(200, vector<int>(2, 0));
            if (Code02_TwoCityScheduling::twoCitySchedCost(z) != 0) {
                cout << "Code02 200x0 FAIL\n";
                f++;
            }
        }
        if (f) fail += f; else cout << "Code02 twoCityScheduling OK\n";
    }

    // ---------- Code03 吃橘子 ----------
    {
        int f = 0;
        const int N = 300000;
        vector<int> bd = bruteOranges(N);
        for (int i = 0; i <= N && !f; i++) {
            int g = Code03_MinimumNumberEatOranges::minDays(i);
            if (g != bd[i]) {
                cout << "Code03 FAIL n=" << i << " got=" << g << " expect=" << bd[i] << "\n";
                f++;
            }
        }
        if (Code03_MinimumNumberEatOranges::minDays(10) != 4) {
            cout << "Code03 sample n=10 FAIL\n";
            f++;
        }
        if (Code03_MinimumNumberEatOranges::minDays(6) != 3) {
            cout << "Code03 sample n=6 FAIL\n";
            f++;
        }
        // 最大数据边界 n=2e9：只能给上下界（每天最多吃掉 2/3，至少 log3 天）
        {
            int g = Code03_MinimumNumberEatOranges::minDays(2000000000);
            if (g < 19 || g > 45) {
                cout << "Code03 2e9 边界异常 ans=" << g << "\n";
                f++;
            }
            int g2 = Code03_MinimumNumberEatOranges::minDays(1999999999);
            if (g2 < 19 || g2 > 45) {
                cout << "Code03 2e9-1 边界异常 ans=" << g2 << "\n";
                f++;
            }
            cout << "  [info] minDays(2e9) = " << g << "，minDays(2e9-1) = " << g2 << "\n";
        }
        if (f) fail += f; else cout << "Code03 minimumNumberEatOranges OK（0..300000 全对拍 + 2e9 边界）\n";
    }

    // ---------- Code04 会议室 II ----------
    {
        int f = 0;
        for (int t = 0; t < 500 && !f; t++) {
            int n = (int)(rng() % 7) + 1;
            vector<vector<int>> v(n, vector<int>(2));
            for (int i = 0; i < n; i++) {
                int s = (int)(rng() % 20);
                v[i][0] = s;
                v[i][1] = s + (int)(rng() % 9) + 1;  // start < end
            }
            int e = bruteRooms(v);
            int g = Code04_MeetingRoomsII::minMeetingRooms(v);
            if (g != e) {
                cout << "Code04 FAIL t=" << t << " got=" << g << " expect=" << e << "\n";
                f++;
            }
        }
        {
            vector<vector<int>> s = {{0, 30}, {5, 10}, {15, 20}};
            if (Code04_MeetingRoomsII::minMeetingRooms(s) != 2) {
                cout << "Code04 sample FAIL\n";
                f++;
            }
        }
        // 大边界 1：10000 个完全重合 -> 10000 间
        {
            vector<vector<int>> v(10000, vector<int>(2));
            for (int i = 0; i < 10000; i++) { v[i][0] = 0; v[i][1] = 1000000; }
            if (Code04_MeetingRoomsII::minMeetingRooms(v) != 10000) {
                cout << "Code04 10000 重合 FAIL\n";
                f++;
            }
        }
        // 大边界 2：10000 个首尾相接 [i*10, i*10+5] -> 1 间（end<=start 可复用）
        {
            vector<vector<int>> v(10000, vector<int>(2));
            for (int i = 0; i < 10000; i++) { v[i][0] = i * 10; v[i][1] = i * 10 + 5; }
            if (Code04_MeetingRoomsII::minMeetingRooms(v) != 1) {
                cout << "Code04 10000 不重叠 FAIL\n";
                f++;
            }
        }
        if (f) fail += f; else cout << "Code04 meetingRoomsII OK（含 1e4 重合/不重合边界）\n";
    }

    // ---------- Code05 课程表 III ----------
    {
        int f = 0;
        for (int t = 0; t < 300 && !f; t++) {
            int n = (int)(rng() % 10) + 1;
            vector<vector<int>> cs(n, vector<int>(2));
            for (int i = 0; i < n; i++) {
                cs[i][0] = (int)(rng() % 10) + 1;
                cs[i][1] = (int)(rng() % 25) + 1;
            }
            int e = bruteCourses(cs);
            int g = Code05_CourseScheduleIII::scheduleCourse(cs);
            if (g != e) {
                cout << "Code05 FAIL t=" << t << " got=" << g << " expect=" << e << "\n";
                f++;
            }
        }
        {
            vector<vector<int>> s = {{100, 200}, {200, 1300}, {1000, 1250}, {2000, 3200}};
            if (Code05_CourseScheduleIII::scheduleCourse(s) != 3) {
                cout << "Code05 sample FAIL\n";
                f++;
            }
        }
        // 大边界 1：10000 门 [1, i+1]，全部能修完
        {
            vector<vector<int>> cs(10000, vector<int>(2));
            for (int i = 0; i < 10000; i++) { cs[i][0] = 1; cs[i][1] = i + 1; }
            if (Code05_CourseScheduleIII::scheduleCourse(cs) != 10000) {
                cout << "Code05 全可选 FAIL\n";
                f++;
            }
        }
        // 大边界 2：10000 门 [100, 1]，一门都选不了
        {
            vector<vector<int>> cs(10000, vector<int>(2));
            for (int i = 0; i < 10000; i++) { cs[i][0] = 100; cs[i][1] = 1; }
            if (Code05_CourseScheduleIII::scheduleCourse(cs) != 0) {
                cout << "Code05 全不可选 FAIL\n";
                f++;
            }
        }
        // 大边界 3：10000 门 [2, 10000]，最多 5000 门
        {
            vector<vector<int>> cs(10000, vector<int>(2));
            for (int i = 0; i < 10000; i++) { cs[i][0] = 2; cs[i][1] = 10000; }
            if (Code05_CourseScheduleIII::scheduleCourse(cs) != 5000) {
                cout << "Code05 5000 门 FAIL\n";
                f++;
            }
        }
        if (f) fail += f; else cout << "Code05 courseScheduleIII OK（含 1e4 边界）\n";
    }

    // ---------- Code06 连接棒材 ----------
    {
        int f = 0;
        // 小数据：两个实现 + multiset 三方对拍
        for (int t = 0; t < 500 && !f; t++) {
            int n = (int)(rng() % 8) + 1;
            vector<int> a(n);
            vector<long long> al(n);
            for (int i = 0; i < n; i++) {
                a[i] = (int)(rng() % 50) + 1;
                al[i] = a[i];
            }
            long long e = bruteSticks(al);
            int g1 = Code06_MinimumCostToConnectSticks1::connectSticks(a);
            Code06_MinimumCostToConnectSticks2::n = n;
            for (int i = 0; i < n; i++) Code06_MinimumCostToConnectSticks2::nums[i] = a[i];
            long long g2 = Code06_MinimumCostToConnectSticks2::minCost();
            if (g1 != e || g2 != e) {
                cout << "Code06 FAIL t=" << t << " g1=" << g1 << " g2=" << g2
                     << " expect=" << e << "\n";
                f++;
            }
        }
        // 固定样例
        {
            vector<int> a = {2, 4, 3};
            if (Code06_MinimumCostToConnectSticks1::connectSticks(a) != 14) {
                cout << "Code06 sample1 FAIL\n";
                f++;
            }
            vector<int> b = {1, 8, 3, 5};
            if (Code06_MinimumCostToConnectSticks1::connectSticks(b) != 30) {
                cout << "Code06 sample2 FAIL\n";
                f++;
            }
            // 单根棍子：不用连接，费用 0
            vector<int> c = {7};
            if (Code06_MinimumCostToConnectSticks1::connectSticks(c) != 0) {
                cout << "Code06 单根 FAIL\n";
                f++;
            }
        }
        // 大边界 1：LeetCode 极限 10000 根，全 10000 -> 答案仍在 int 内
        {
            vector<int> a(10000, 10000);
            vector<long long> al(10000, 10000);
            long long e = bruteSticks(al);
            int g = Code06_MinimumCostToConnectSticks1::connectSticks(a);
            if (g != e) {
                cout << "Code06_1 1e4 FAIL got=" << g << " expect=" << e << "\n";
                f++;
            }
            if (e > INT_MAX) {
                cout << "Code06_1 前提不成立：答案 " << e << " 超过 int\n";
                f++;
            }
            cout << "  [info] 1e4 根 10000 的合并费用 = " << e << "\n";
        }
        // 大边界 2：P1090 极限 10000 根，全 20000 -> 答案 > int，必须用 long long
        {
            vector<long long> al(10000, 20000);
            long long e = bruteSticks(al);
            Code06_MinimumCostToConnectSticks2::n = 10000;
            for (int i = 0; i < 10000; i++) Code06_MinimumCostToConnectSticks2::nums[i] = 20000;
            long long g = Code06_MinimumCostToConnectSticks2::minCost();
            if (g != e) {
                cout << "Code06_2 1e4 FAIL got=" << g << " expect=" << e << "\n";
                f++;
            }
            if (e <= INT_MAX) {
                cout << "Code06_2 溢出说明不成立：答案 " << e << " 没有超过 int\n";
                f++;
            }
            cout << "  [info] 1e4 根 20000 的合并费用 = " << e << "（> INT_MAX，原 int 版会溢出）\n";
        }
        if (f) fail += f; else cout << "Code06 connectSticks OK（含 1e4 根 / 超 int 答案边界）\n";
    }

    if (fail) {
        cout << "FAILED: " << fail << "\n";
        return 1;
    }
    cout << "all pass\n";
    return 0;
}