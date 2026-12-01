// #include <algorithm>
// #include <array>
// #include <queue>
// #include <vector>


// using namespace std;

// class Solution {
// public:
//     int maximumSaleItems(vector<vector<int>>& items, int budget) {
//         int n = (int)items.size();
//         long long remBudget = budget;

//         vector<int> factorCount(n + 1, 0);
//         for (const auto& item : items) {
//             if (item[0] <= n) {
//                 factorCount[item[0]]++;
//             }
//         }

//         vector<int> multiplesCount(n + 1, 0);
//         for (int f = 1; f <= n; ++f) {
//             if (factorCount[f] == 0) continue;
//             for (int mult = f; mult <= n; mult += f) {
//                 multiplesCount[f] += factorCount[mult];
//             }
//         }

//         // {score (cost_per_item * 2), cost, gain, batch_count}
//         using State = array<long long, 4>;
//         priority_queue<State, vector<State>, greater<State>> pq;

//         for (int i = 0; i < n; ++i) {
//             int f = items[i][0];
//             long long price = items[i][1];
//             if (price > remBudget) continue;

//             long long bonusSlots = multiplesCount[f] - 1;
//             if (bonusSlots > 0) {
//                 pq.push({price, price, 2, bonusSlots});
//             } else {
//                 pq.push({price * 2, price, 1, 0});
//             }
//         }

//         long long totalItems = 0;

//         while (!pq.empty() && remBudget > 0) {
//             auto [score, cost, gain, batch] = pq.top();
//             pq.pop();

//             if (cost > remBudget) continue;

//             if (gain == 2) {
//                 long long canBuy = min(batch, remBudget / cost);
//                 totalItems += canBuy * 2;
//                 remBudget -= canBuy * cost;

//                 if (canBuy == batch && remBudget >= cost) {
//                     pq.push({cost * 2, cost, 1, 0});
//                 }
//             } else {
//                 long long canBuy = remBudget / cost;
//                 totalItems += canBuy;
//                 remBudget -= canBuy * cost;
//             }
//         }

//         return (int)totalItems;
//     }
// };

#include <algorithm>
#include <array>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = (int)items.size();
        long long remBudget = budget;

        vector<int> factorCount(n + 1, 0);
        for (const auto& item : items) {
            if (item[0] <= n) {
                factorCount[item[0]]++;
            }
        }

        vector<int> multiplesCount(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            if (factorCount[f] == 0) continue;
            for (int mult = f; mult <= n; mult += f) {
                multiplesCount[f] += factorCount[mult];
            }
        }

        // {score (cost_per_item * 2), cost, gain, batch_count}
        using State = array<long long, 4>;
        priority_queue<State, vector<State>, greater<State>> pq;

        for (int i = 0; i < n; ++i) {
            int f = items[i][0];
            long long price = items[i][1];
            if (price > remBudget) continue;

            long long bonusSlots = multiplesCount[f] - 1;
            if (bonusSlots > 0) {
                pq.push(State{price, price, 2, bonusSlots});
            } else {
                pq.push(State{price * 2, price, 1, 0});
            }
        }

        long long totalItems = 0;

        while (!pq.empty() && remBudget > 0) {
            State top = pq.top();
            pq.pop();

            long long cost = top[1];
            long long gain = top[2];
            long long batch = top[3];

            if (cost > remBudget) continue;

            if (gain == 2) {
                long long canBuy = min(batch, remBudget / cost);
                totalItems += canBuy * 2;
                remBudget -= canBuy * cost;

                if (canBuy == batch && remBudget >= cost) {
                    pq.push(State{cost * 2, cost, 1, 0});
                }
            } else {
                long long canBuy = remBudget / cost;
                totalItems += canBuy;
                remBudget -= canBuy * cost;
            }
        }

        return (int)totalItems;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Solution sol;

    vector<vector<int>> ex1 = {{1, 6}, {2, 4}, {3, 5}};
    cout << "Example 1: " << sol.maximumSaleItems(ex1, 19) << "\n"; // Expected: 5

    vector<vector<int>> ex2 = {{2, 8}, {1, 10}, {6, 6}, {4, 12}, {5, 20}, {5, 17}};
    cout << "Example 2: " << sol.maximumSaleItems(ex2, 35) << "\n"; // Expected: 7

    int n;
    long long budget;
    if (cin >> n >> budget) {
        vector<vector<int>> items(n, vector<int>(2));
        for (int i = 0; i < n; ++i) {
            cin >> items[i][0] >> items[i][1];
        }
        cout << "Custom result: " << sol.maximumSaleItems(items, (int)budget) << "\n";
    }

    return 0;
}