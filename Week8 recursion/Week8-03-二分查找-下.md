# Week 8-3 查找（二）：二分查找（下）

> **一句话**：二分查找的递归版，就是把“在左半边/右半边继续找”写成“用新的 low/high 再调用自己一次”。

---

## 一、完整代码

`原始资料/BinarySearch.cpp` 的递归版：

```cpp
#include <iostream>
using namespace std;

int binarySearch(int *arr, int low, int high, int key) {
    // base case 1：范围空了，没找到
    if (low > high) {
        return -1;
    }

    int mid = low + (high - low) / 2;

    // base case 2：找到了
    if (arr[mid] == key) {
        return mid;
    }

    // 目标比中间大，去右半边找
    if (arr[mid] < key) {
        return binarySearch(arr, mid + 1, high, key);
    } else {
        // 目标比中间小，去左半边找
        return binarySearch(arr, low, mid - 1, key);
    }
}

int main() {
    int arr[] = {10, 14, 19, 26, 27, 31, 33, 35, 42, 44};
    int key = 44;

    int size = sizeof(arr) / sizeof(arr[0]);
    int result = binarySearch(arr, 0, size - 1, key);

    (result == -1)
        ? cout << "Element is not present in array" << endl
        : cout << "Element " << key << " is found at index " << result << endl;

    return 0;
}
```

> `sizeof(arr) / sizeof(arr[0])` 是在算数组元素个数：
> 整个数组的字节数 ÷ 一个元素的字节数。
> 注意：这只在 `main` 里“真正的数组”上有效；数组传进函数后会退化成指针，不能这样算（Week 8-2 讲过）。

---

## 二、逐行拆解

### 函数签名

```cpp
int binarySearch(int *arr, int low, int high, int key)
```

| 参数 | 含义 |
|---|---|
| `arr` | 要搜索的数组（传进来会变成指针） |
| `low` | 当前范围的左边界下标 |
| `high` | 当前范围的右边界下标 |
| `key` | 要找的目标值 |

返回值：找到就返回**下标**，找不到返回 **-1**。

### 第一个 base case

```cpp
if (low > high) {
    return -1;
}
```

范围已经空了（比如 `low = 5, high = 4`），说明找遍了也没有，返回 -1。

### 算中间

```cpp
int mid = low + (high - low) / 2;
```

取当前范围的中间下标。

### 第二个 base case

```cpp
if (arr[mid] == key) {
    return mid;
}
```

中间那个正好是目标，直接返回下标。

### 去右半边

```cpp
if (arr[mid] < key) {
    return binarySearch(arr, mid + 1, high, key);
}
```

中间值比目标**小**，说明目标在**右边**。
新范围是 `[mid + 1, high]`。

### 去左半边

```cpp
else {
    return binarySearch(arr, low, mid - 1, key);
}
```

中间值比目标**大**，说明目标在**左边**。
新范围是 `[low, mid - 1]`。

⭐ **重点**：递归调用时，**low 和 high 必须真的缩小**：
- 去右边：`mid + 1`
- 去左边：`mid - 1`

如果写成 `mid`，范围可能不变，就会无限递归。

---

## 三、手算：找 44

数组：

```text
下标:  0    1    2    3    4    5    6    7    8    9
值:   10   14   19   26   27   31   33   35   42   44
```

目标：**44**

### call 1

```text
low = 0, high = 9
mid = 0 + (9 - 0) / 2 = 4
arr[4] = 27
27 < 44 → 去右半边
```

新的调用：`binarySearch(arr, 5, 9, 44)`

### call 2

```text
low = 5, high = 9
mid = 5 + (9 - 5) / 2 = 7
arr[7] = 35
35 < 44 → 去右半边
```

新的调用：`binarySearch(arr, 8, 9, 44)`

### call 3

```text
low = 8, high = 9
mid = 8 + (9 - 8) / 2 = 8
arr[8] = 42
42 < 44 → 去右半边
```

新的调用：`binarySearch(arr, 9, 9, 44)`

### call 4

```text
low = 9, high = 9
mid = 9 + (9 - 9) / 2 = 9
arr[9] = 44
44 == 44 → 返回 9
```

### 返回过程

```text
call 4 返回 9
call 3 返回 9
call 2 返回 9
call 1 返回 9
main 收到 9
```

### 运行效果

`BinarySearch.cpp` 里 `key = 44`，运行后输出：

```text
Element 44 is found at index 9
```

如果把 `key` 改成 `30`（数组里没有 30）：

```text
Element is not present in array
```

### 总结表

| 调用 | low | high | mid | `arr[mid]` | 比较 | 新范围 |
|---|---|---|---|---|---|---|
| 1 | 0 | 9 | 4 | 27 | 27 < 44 | `[5, 9]` |
| 2 | 5 | 9 | 7 | 35 | 35 < 44 | `[8, 9]` |
| 3 | 8 | 9 | 8 | 42 | 42 < 44 | `[9, 9]` |
| 4 | 9 | 9 | 9 | 44 | 相等 | 返回 9 |

---

## 四、手算：找 10

### call 1

```text
low = 0, high = 9
mid = 4
arr[4] = 27
27 > 10 → 去左半边
```

新范围：`[0, 3]`

### call 2

```text
low = 0, high = 3
mid = 0 + (3 - 0) / 2 = 1
arr[1] = 14
14 > 10 → 去左半边
```

新范围：`[0, 0]`

### call 3

```text
low = 0, high = 0
mid = 0
arr[0] = 10
10 == 10 → 返回 0
```

结果：**下标 0**。

---

## 五、手算：找 30（不存在）

数组里没有 30。

| 调用 | low | high | mid | `arr[mid]` | 比较 | 新范围 |
|---|---|---|---|---|---|---|
| 1 | 0 | 9 | 4 | 27 | 27 < 30 | `[5, 9]` |
| 2 | 5 | 9 | 7 | 35 | 35 > 30 | `[5, 6]` |
| 3 | 5 | 6 | 5 | 31 | 31 > 30 | `[5, 4]` |
| 4 | 5 | 4 | — | — | `low > high` | 返回 -1 |

⭐ **重点**：最后一步 `low = 5, high = 4`，范围为空，返回 -1。
这就是“没找到”的判断依据。

---

## 六、迭代版（作业挑战）

讲义留了一个挑战：

> Write a version of Binary Search without recursion.
> 写一个不用递归的二分查找。

### 参考代码

```cpp
int binarySearch(int arr[], int low, int high, int key) {
    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == key) {
            return mid;              // 找到了
        }

        if (arr[mid] < key) {
            low = mid + 1;           // 去右半边
        } else {
            high = mid - 1;          // 去左半边
        }
    }

    return -1;                       // 循环结束还没找到
}
```

### 运行效果

把上面的迭代版函数放进 `BinarySearch.cpp` 的 `main`，`key = 44` 时输出同样是：

```text
Element 44 is found at index 9
```

### 递归版 vs 迭代版

| 递归版 | 迭代版 |
|---|---|
| `if (low > high) return -1;` | `while (low <= high)`，循环结束后 `return -1` |
| 用新的 `low`/`high` 再调用自己 | 直接修改 `low`/`high`，进入下一轮循环 |
| 每次调用有栈开销 | 没有额外调用开销 |

⭐ **重点**：`while (low <= high)` 和递归版的 `if (low > high) return -1;` 是同一件事的两种写法。

---

## 七、复杂度：O(log n)

每比较一次，搜索范围**减半**：

```text
n → n/2 → n/4 → n/8 → ... → 1
```

要减多少次才能到 1？大约是 **log₂(n)** 次。

| 数据量 n | 最多比较次数（约） |
|---|---|
| 10 | 4 |
| 100 | 7 |
| 1,000 | 10 |
| 1,000,000 | 20 |

⭐ **重点**：二分查找的时间复杂度是 **O(log n)**。
数据量从 100 万增加到 200 万，最多也只用多比较 1 次。

### 和线性查找对比

| 数据量 n | 线性查找最坏 | 二分查找最坏 |
|---|---|---|
| 10 | 10 次 | 4 次 |
| 1,000 | 1,000 次 | 10 次 |
| 1,000,000 | 1,000,000 次 | 20 次 |

💡 **比喻**：
- 线性查找像“一页一页翻字典”；
- 二分查找像“每次翻到中间，扔掉一半字典”。

---

## 八、线性查找 vs 二分查找：怎么选？

讲义的原话：

> Advantages of Linear Search: easy to program, data does not have to be sorted.
> Advantages of Binary Search: complicated recursive program, data has to be sorted, faster than Linear.

| 对比项 | 线性查找 | 二分查找 |
|---|---|---|
| 前提 | 无 | 必须有序 |
| 最坏时间 | O(n) | O(log n) |
| 代码难度 | 简单 | 较复杂 |
| 数据插入/删除 | 方便 | 维护有序很麻烦 |
| 适合 | 数据少、乱序、经常变动 | 数据多、已排序、查询多 |

### 一个重要但容易被忽略的点

讲义说二分查找“总是更快”，但严格来说要看情况：

1. **数据没排序**：二分查找用不了，除非先排序。
   排序本身要花时间（O(n log n)）。如果只查一次，可能还不如线性查找。
2. **数据很小**：比如只有 5 个元素，线性查找可能更快，因为二分查找的代码和调用开销更大。
3. **数据经常插入/删除**：每次插入都要保持有序，成本很高。
   这种情况下，线性查找反而更合适。

⭐ **重点**：选择算法不只看“谁更快”，还要看**数据是否有序、数据会不会经常变、要查多少次**。

讲义还有一句话很值得记住：

> Experienced programmers will always give high marks to “easy to program” because there is less chance of making a mistake.
> 有经验的程序员会看重“容易写对”，因为不容易出错。

---

## 九、常见错误

### 1. ⚠️ 数据没排序

二分查找的前提是有序。没排序时，结果不可靠。

### 2. ⚠️ 区间没有缩小

```cpp
if (arr[mid] < key) {
    low = mid;        // ❌ 可能永远停在同一个 mid
}
```

正确：

```cpp
low = mid + 1;
```

### 3. ⚠️ 左右方向搞反

```cpp
if (arr[mid] < key) {
    high = mid - 1;   // ❌ 目标更大，应该往右
}
```

### 4. ⚠️ 循环条件写错

```cpp
while (low < high)     // ❌ 会漏掉 low == high 的最后一个元素
while (low <= high)    // ✅
```

### 5. ⚠️ 递归 base case 写错

```cpp
if (low >= high) return -1;   // ❌ low == high 时还有一个元素没检查
if (low > high) return -1;    // ✅
```

### 6. ⚠️ `mid` 算错

```cpp
int mid = high / 2;                    // ❌ 没考虑 low
int mid = low + (high - low) / 2;      // ✅
```

### 7. ⚠️ 以为 `mid` 一定是精确的中间

整数除法会向下取整。8 个元素时，`mid` 是 3，不是 4。

### 8. ⚠️ 有重复元素时以为返回第一个

二分查找找到的是“**某一个**匹配”，不保证是第一个或最后一个。
如果要找第一个匹配，需要额外处理。

### 9. 🔥 `(low + high) / 2` 的溢出问题（进阶）

当 `low` 和 `high` 都非常大时，`low + high` 可能超过 `int` 的最大值，变成负数。
`low + (high - low) / 2` 可以避免这个问题。
初学阶段知道有这回事即可。

---

## 十、自测

1. 递归版二分查找的两个 base case 分别是什么？
2. 找 44 的过程中，`mid` 依次是多少？
3. 找 30 时，最后为什么返回 -1？
4. 把递归版改成迭代版，循环条件是什么？
5. 二分查找的时间复杂度是多少？为什么？
6. 数据经常插入、删除时，为什么可能不适合二分查找？
7. 如果 `low = 5, high = 6`，`mid` 是多少？

### 答案

1. `low > high` 返回 -1；`arr[mid] == key` 返回 mid。
2. 4 → 7 → 8 → 9。
3. 最后 `low = 5, high = 4`，范围为空，说明找遍了也没有。
4. `while (low <= high)`。
5. O(log n)；每次比较把范围缩小一半。
6. 因为每次插入/删除后都要重新保持有序，维护成本高。
7. `5 + (6 - 5) / 2 = 5`。

---

## 下一步

继续看：[Week8-04-回溯-上](Week8-04-回溯-上.md)