
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

pair<int, vector<int>> zeroOneKnapsackGreedy(const vector<pair<int, int>>& items, int capacity) {
    int n = items.size();
    
    // Решение 1: по удельной стоимости
    vector<tuple<double, int, int, int>> itemsWithRatio;
    for (int i = 0; i < n; i++) {
        double ratio = static_cast<double>(items[i].second) / items[i].first;
        itemsWithRatio.push_back({ratio, items[i].first, items[i].second, i});
    }
    
    sort(itemsWithRatio.rbegin(), itemsWithRatio.rend());
    
    int totalValue1 = 0;
    int remainingCapacity = capacity;
    vector<int> selected1;
    
    for (const auto& [ratio, weight, value, idx] : itemsWithRatio) {
        if (weight <= remainingCapacity) {
            totalValue1 += value;
            remainingCapacity -= weight;
            selected1.push_back(idx);
        }
    }
    sort(selected1.begin(), selected1.end());
    
    // Решение 2: самый ценный предмет
    int maxValue = 0;
    int maxValueIdx = -1;
    for (int i = 0; i < n; i++) {
        if (items[i].second > maxValue && items[i].first <= capacity) {
            maxValue = items[i].second;
            maxValueIdx = i;
        }
    }
    
    int totalValue2 = maxValue;
    vector<int> selected2;
    if (maxValueIdx != -1) {
        selected2.push_back(maxValueIdx);
    }
    
    // Выбираем лучшее решение
    if (totalValue1 >= totalValue2) {
        return {totalValue1, selected1};
    } else {
        return {totalValue2, selected2};
    }
}

void analyzeKnapsack(const vector<pair<int, int>>& items, int capacity) {
    auto [maxValue, selected] = zeroOneKnapsackGreedy(items, capacity);
    
    cout << "=== Анализ решения 0-1 рюкзака ===" << endl;
    cout << "Вместимость рюкзака: " << capacity << endl;
    cout << "Предметы: ";
    for (const auto& item : items) {
        cout << "(" << item.first << ", " << item.second << ") ";
    }
    cout << endl;
    cout << "Максимальная стоимость: " << maxValue << endl;
    cout << "Выбранные предметы (индексы): ";
    for (int idx : selected) {
        cout << idx << " ";
    }
    cout << endl;
    cout << "Выбранные предметы (вес, стоимость): ";
    for (int idx : selected) {
        cout << "(" << items[idx].first << ", " << items[idx].second << ") ";
    }
    cout << endl;
    
    // Проверка ограничения веса
    int totalWeight = 0;
    for (int idx : selected) {
        totalWeight += items[idx].first;
    }
    cout << "Общий вес: " << totalWeight << " " << (totalWeight <= capacity ? "✓" : "✗") << endl;
    cout << "Коэффициент аппроксимации: ≤ 2 (гарантированно)" << endl;
}

int main() {
    vector<pair<int, int>> items = {{3, 12}, {2, 8}, {4, 20}, {5, 18}};
    int capacity = 7;
    
    analyzeKnapsack(items, capacity);
    
    return 0;
}
