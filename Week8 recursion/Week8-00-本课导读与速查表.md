# Week 8 导读：Recursion, Searching and Backtracking（递归、查找与回溯）

> **一周一句话**：**递归**是“函数自己调用自己”；**查找**是在一堆数据里找目标；**回溯**是“走不通就退回上一个路口，换条路再走”。

---

## 先看标记：这份笔记里的符号

| 标记 | 含义 | 怎么用 |
|---|---|---|
| ⭐ **重点** | 考试/作业常考，必须会 | 先理解，再背模板 |
| 🔥 **难点** | 第一次学最容易绕晕 | 慢读，跟着手算 |
| ⚠️ **易错** | 代码最容易写错的地方 | 写代码前扫一眼 |
| 💡 **比喻** | 帮助理解的日常例子 | 不用背，懂了就行 |
| 📝 **练习** | 自测题 | 遮住答案做一遍 |

---

## 这一课讲了什么（3 大主题）

| 序号 | 主题 | 一句话 |
|---|---|---|
| 1 | 递归 Recursion | 函数自己调用自己；必须有“出口”（base case） |
| 2 | 查找 Searching | 线性查找从头到尾找；二分查找每次砍掉一半 |
| 3 | 回溯 Backtracking | 递归地尝试所有路；走不通就退回上一步 |

具体包括 8 件事：

1. 递归的定义与递归定义（factorial 阶乘）
2. base case（递归出口）为什么必须有
3. 递归调用时计算机怎样用“栈”记住现场
4. 递归 vs 迭代（loop 循环）
5. 线性查找（迭代版 + 递归版）
6. 二分查找（必须有序；迭代版 + 递归版）
7. 两种查找算法的比较（O(n) vs O(log n)）
8. 回溯与洞穴寻路（版本 1 死循环 → 版本 2 加标记）

---

## 资料来源

| 文件 | 说明 |
|---|---|
| `原始资料/Section 8 - Recursion + searching + backtracking.pdf` | 12 页课程讲义（主要内容） |
| `原始资料/Section 8-Recursion search and backtracking-extension.pptx` | 7 页扩展幻灯片 |
| `原始资料/Week8-class note.doc` | 课堂笔记（提纲） |
| `原始资料/FactorialRecursion.cpp` | 阶乘递归代码 |
| `原始资料/LinearSearch.cpp` | 线性查找代码（迭代 + 递归） |
| `原始资料/BinarySearch.cpp` | 二分查找代码（递归） |
| `原始资料/CavesBacktrackingExample.cpp` | 洞穴回溯完整代码 |

图片放在 `images/`，来自扩展幻灯片与讲义第 7 页的洞穴图。

---

## 前置知识（忘了就先补）

这一课会用到前面几周的内容：

| 用到的知识 | 在哪里复习 |
|---|---|
| 数组、下标、按值/按引用传递 | [Week 6 指针与按引用传递](../Pointers%20and%20Call%20by%20Reference/Section6-1-内存地址与指针.md) |
| 类、对象、private/public、对象数组、`.` 与 `->` | [Week 7 类与对象（上）](../Classes,%20objects%20and%20pointers/Week7-01-类与对象-上.md) |

特别是洞穴程序里的：

```cpp
cave_class cave[500];        // 对象数组
cave[here].getnumdoors();    // cave[here] 是对象，用 .
```

如果这两行看着陌生，先回 Week 7 复习“对象数组”和“`.` 调用方法”。

---

## 代码运行效果速查

| 程序 | 输入 | 运行后会看到什么 | 详细位置 |
|---|---|---|---|
| `FactorialRecursion.cpp`（把注释的 base case 加回来后） | `3` | `The factorial of 3 is 6` | Week8-01-上 §八 |
| `FactorialRecursion.cpp`（文件原样，缺少 base case） | `5` | 不断递归，最后崩溃（栈溢出） | Week8-01-上 §五 |
| 讲义 PDF 版线性查找（数组 `846,109,...`） | `761` | `The id 761 is at index 3` | Week8-02 §四 |
| `LinearSearch.cpp` | `key = 27` | `The element 27 is found at 4 index of the given array.` | Week8-02 §六 |
| `LinearSearch.cpp` | `key = 99` | `The element 99 is not found.` | Week8-02 §六 |
| `BinarySearch.cpp` | `key = 44` | `Element 44 is found at index 9` | Week8-03-下 §三 |
| `BinarySearch.cpp` | `key = 30` | `Element is not present in array` | Week8-03-下 §三 |
| `CavesBacktrackingExample.cpp` | `4` → `1` | `4 -> 3 -> 0 -> 2 -> 1` + `A path was found from 4 to 1` | Week8-04-下 §四 |
| `CavesBacktrackingExample.cpp` | `2` → `4` | `2 -> 1 -> 4` + `There is no path from 2 to 4` | Week8-04-下 §五 |
| `CavesBacktrackingExample.cpp` | `0` → `1` | `0 -> 4 -> 3 -> 2 -> 1` + `A path was found from 0 to 1` | Week8-04-下 §六 |

> 洞穴程序的两个输入分别是“起点洞穴”和“终点洞穴”，程序会先问第一个，再问第二个。
>
> 本页及后面各章的“运行效果”，都已用 `clang++` 实际编译运行核对过（`FactorialRecursion.cpp` 的崩溃除外，那是故意演示没有 base case 的版本）。

---

## 推荐阅读顺序

| 顺序 | 文件 | 内容 | 大约 |
|---|---|---|---|
| 1 | [Week8-01-递归-上](Week8-01-递归-上.md) | 递归是什么、阶乘、base case、调用栈 | 25 分钟 |
| 2 | [Week8-01-递归-下](Week8-01-递归-下.md) | 递归 vs 迭代、何时用、栈溢出、整数溢出 | 20 分钟 |
| 3 | [Week8-02-查找-线性查找](Week8-02-查找-线性查找.md) | 线性查找的迭代版与递归版 | 20 分钟 |
| 4 | [Week8-03-二分查找-上](Week8-03-二分查找-上.md) | 二分查找原理、mid、手算过程 | 25 分钟 |
| 5 | [Week8-03-二分查找-下](Week8-03-二分查找-下.md) | 完整代码、逐行拆解、复杂度、易错点 | 25 分钟 |
| 6 | [Week8-04-回溯-上](Week8-04-回溯-上.md) | 回溯是什么、洞穴问题、版本 1 的死循环 | 25 分钟 |
| 7 | [Week8-04-回溯-下](Week8-04-回溯-下.md) | 加标记的版本 2、完整走一遍、真实应用 | 30 分钟 |
| 8 | [Week8-05-练习与答案](Week8-05-练习与答案.md) | 手算 + 找错 + 简答，附详细答案 | 40 分钟 |

> 时间不够的复习法：先看本页的 6 张速查表 → 再做 `Week8-05` 的题 → 哪题不会再回头看对应章节。

---

## 速查表 1：递归的万能模板

```cpp
返回类型 函数名(参数) {
    if (最简单的情况) {
        return 直接答案;          // ① base case：递归的出口
    }

    return 用 函数名(更小的问题) 组合出答案;   // ② 递归调用
}
```

两条铁律：

1. ⭐ **必须有 base case**，否则会一直调用自己，直到栈溢出。
2. ⭐ **每次递归调用都必须更接近 base case**，否则永远到不了出口。

💡 **比喻**：递归像下楼。
- base case = 一楼。走到一楼就停。
- 递归调用 = 下一层楼。
- 如果楼梯没有尽头（没有一楼），你就会一直走下去，直到累垮（栈溢出）。

---

## 速查表 2：阶乘 factorial

### 定义

```text
n! = n × (n-1) × (n-2) × ... × 2 × 1
n! = n × (n-1)!          ← 递归定义
0! = 1                   ← base case
```

### 例子

```text
5! = 5 × 4 × 3 × 2 × 1 = 120
5! = 5 × 4! = 5 × 24 = 120
```

### 递归代码

```cpp
int factorial(int x) {
    if (x == 0) {
        return 1;                 // base case
    }
    int result = x * factorial(x - 1);
    return result;
}
```

### 手算 3!

```text
factorial(3)
= 3 * factorial(2)
= 3 * (2 * factorial(1))
= 3 * (2 * (1 * factorial(0)))
= 3 * (2 * (1 * 1))
= 3 * (2 * 1)
= 3 * 2
= 6
```

> 先一路“递”下去，再一路“归”回来。这就是“递归”两个字的来历。

---

## 速查表 3：线性查找 vs 二分查找

| 对比项 | 线性查找 Linear Search | 二分查找 Binary Search |
|---|---|---|
| 怎么找 | 从第一个开始，一个一个看 | 看中间，每次扔掉一半 |
| 数据要排序吗 | ❌ 不需要 | ✅ 必须有序 |
| 时间复杂度 | O(n) | O(log n) |
| 速度 | 数据多时慢 | 数据多时非常快 |
| 代码难度 | 简单 | 较复杂（递归） |
| 适合 | 数据少、数据乱、经常插入删除 | 数据多、已排序、查询多 |

⭐ **一句话选择**：数据没排序或经常变 → 线性查找；数据已排序且很大 → 二分查找。

---

## 速查表 4：二分查找的核心 5 步

```text
low = 0;                 // 最左边下标
high = size - 1;         // 最右边下标

while (low <= high) {
    mid = low + (high - low) / 2;

    if (arr[mid] == key)      return mid;       // 找到了
    else if (arr[mid] < key)  low = mid + 1;    // 目标在右半边
    else                      high = mid - 1;   // 目标在左半边
}
return -1;                                      // 没找到
```

⭐ **记忆口诀**：
- **目标比中间大 → 往右找**（`low = mid + 1`）
- **目标比中间小 → 往左找**（`high = mid - 1`）
- **low > high → 找不到了**

⚠️ `mid` 两边的 `+1` / `-1` 不能省，否则区间不会缩小，会死循环。

---

## 速查表 5：回溯 Backtracking

### 三步算法

```text
第 1 步：如果当前位置就是目标 → 返回成功
第 2 步：如果所有路都试完了 → 返回失败
第 3 步：否则退回上一个位置，换一条路，重复第 1、2 步
```

### 洞穴寻路的核心代码

```cpp
bool findpath(int here, int last) {
    if (here == last) return true;          // 到了
    if (cave[here].getmark()) return false; // 来过了，别再绕

    cave[here].setmark(true);               // 做记号

    for (int i = 0; i < cave[here].getnumdoors(); i++) {
        int next = cave[here].getdoor(i);
        if (findpath(next, last)) return true;   // 这条路能到
    }

    return false;                            // 所有门都试过了，失败
}
```

⭐ **三个关键点**：
1. 先判断“是不是目标”。
2. 再判断“是不是来过”；来过就返回失败。
3. 探索所有门之前，先给自己做标记。

⚠️ 如果忘记做标记，就会 `0 → 4 → 3 → 0 → 4 → 3 → ...` 无限绕圈。

---

## 速查表 6：复杂度 O(n) 与 O(log n)

| 数据量 n | 线性查找最多看几个 | 二分查找最多看几个 |
|---|---|---|
| 10 | 10 | 4 |
| 100 | 100 | 7 |
| 1,000 | 1,000 | 10 |
| 1,000,000 | 1,000,000 | 20 |

💡 **比喻**：
- 线性查找 = 从字典第一页开始一页一页翻。
- 二分查找 = 每次翻到中间，看目标在前面还是后面，扔掉一半。

⭐ **重点**：二分查找快，是因为每一步都把问题缩小一半；`log₂(1,000,000) ≈ 20`。

---

## 最容易错的 12 个点

### 1. ⚠️ 递归没有 base case

```cpp
int factorial(int n) {
    return n * factorial(n - 1);   // ❌ 永远停不下来
}
```

结果：**栈溢出 stack overflow**。

### 2. ⚠️ base case 永远到不了

```cpp
factorial(n - 2);   // 如果 n 是奇数，永远到不了 0
```

### 3. ⚠️ 递归方向写反

```cpp
factorial(n + 1);   // ❌ 越走越远
```

### 4. ⚠️ 忘记 return

递归函数里算出结果却没有 `return`，上层收到的是垃圾值。

### 5. ⚠️ 阶乘太大，int 装不下

阶乘增长极快。讲义说这个程序最大能算到 16，但这个数字和 `int` 的位数有关：
常见 32 位 `int` 下，**12! 是最后一个能装下的**，13! 就溢出了。
考试若考讲义原文，按讲义记 16；实际写代码请先看 `int` 的范围。

### 6. ⚠️ 线性查找的循环边界搞混

```cpp
for (int i = 0; i < size; i++)    // i 从 0 到 size-1
for (int i = first; i <= last; i++) // first/last 都是下标
```

`size` 是元素个数；`last` 是最后一个元素的下标。两者差 1。

### 7. ⚠️ 二分查找前没排序

数据没排序，二分查找的结果没有意义。这是**前提条件**，不是可选项。

### 8. ⚠️ 二分查找的区间没有缩小

```cpp
low = mid;      // ❌ 可能永远停在同一个 mid
high = mid;     // ❌ 同上
```

正确写法是 `low = mid + 1` 或 `high = mid - 1`。

### 9. ⚠️ 二分查找左右方向搞反

```cpp
if (arr[mid] < key) high = mid - 1;   // ❌ 目标更大，应该往右
```

### 10. ⚠️ 回溯忘记做标记

会陷入环：`0 → 4 → 3 → 0 → 4 → ...`，永远出不来。

### 11. ⚠️ 回溯先查标记、后查目标

如果目标已经被标记过，先查标记会直接返回 `false`，错过答案。
**先判断 `here == last`，再判断 `marked`。**

### 12. ⚠️ 多次查找忘记清除标记

第一次查找后所有洞穴都带着标记，第二次查找会全部返回“无路”。
每次查找前要调用 `removeallmarks()`。

---

## 30 秒自测

1. 递归函数必须有的两个东西是什么？
2. `factorial(0)` 等于多少？为什么？
3. 递归和迭代，哪一个通常更快？为什么？
4. 线性查找需要数据有序吗？二分查找呢？
5. 二分查找中 `mid` 是怎么算的？
6. 二分查找什么时候返回 `-1`？
7. 回溯里 `marked` 的作用是什么？
8. 为什么回溯代码里“判断目标”要写在“判断标记”前面？

### 答案

1. base case（递归出口）和向 base case 靠近的递归调用。
2. 1；这是阶乘的 base case，也是数学定义。
3. 迭代通常更快；递归每次调用都有函数调用开销，还可能栈溢出。
4. 线性查找不需要；二分查找必须有序。
5. `mid = low + (high - low) / 2`（整数除法，向下取整）。
6. `low > high`，说明搜索区间已经空了。
7. 记录“这个洞穴来过了”，防止在环里无限绕圈。
8. 因为目标可能之前已经被标记过；先查标记会误判为失败。

---

## 下一步

先看：[Week8-01-递归-上](Week8-01-递归-上.md)