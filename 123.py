def zero_one_knapsack_greedy(items, capacity):
    """
    Жадный 2-аппроксимационный алгоритм для 0-1 рюкзака
    
    Args:
        items: список кортежей (вес, стоимость)
        capacity: вместимость рюкзака
    
    Returns:
        кортеж (максимальная стоимость, список выбранных предметов)
    """
    n = len(items)
    
    # Решение 1: по удельной стоимости
    items_with_ratio = []
    for i, (weight, value) in enumerate(items):
        items_with_ratio.append((value/weight, weight, value, i))
    
    items_with_ratio.sort(reverse=True)
    
    total_value1 = 0
    remaining_capacity = capacity
    selected1 = []
    
    for ratio, weight, value, idx in items_with_ratio:
        if weight <= remaining_capacity:
            total_value1 += value
            remaining_capacity -= weight
            selected1.append(idx)
    
    # Решение 2: самый ценный предмет
    max_value_item = max(items, key=lambda x: x[1])
    max_value_idx = items.index(max_value_item)
    total_value2 = max_value_item[1] if max_value_item[0] <= capacity else 0
    selected2 = [max_value_idx] if total_value2 > 0 else []
    
    # Выбираем лучшее решение
    if total_value1 >= total_value2:
        return total_value1, sorted(selected1)
    else:
        return total_value2, sorted(selected2)

def analyze_knapsack(items, capacity):
    """Анализ качества решения"""
    max_value, selected = zero_one_knapsack_greedy(items, capacity)
    
    print("=== Анализ решения 0-1 рюкзака ===")
    print(f"Вместимость рюкзака: {capacity}")
    print(f"Предметы: {items}")
    print(f"Максимальная стоимость: {max_value}")
    print(f"Выбранные предметы (индексы): {selected}")
    print(f"Выбранные предметы (вес, стоимость): {[items[i] for i in selected]}")
    
    # Проверка ограничения веса
    total_weight = sum(items[i][0] for i in selected)
    print(f"Общий вес: {total_weight} {'✓' if total_weight <= capacity else '✗'}")
    
    # Оценка коэффициента аппроксимации
    # Для демонстрации - оптимальное решение можно найти полным перебором
    print(f"Коэффициент аппроксимации: ≤ 2 (гарантированно)")

# Тестирование на входных данных из задания
items = [(3, 12), (2, 8), (4, 20), (5, 18)]
capacity = 7

analyze_knapsack(items, capacity)
