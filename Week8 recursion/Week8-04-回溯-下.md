# Week 8-4 回溯（下）：加上标记，真正学会“退回来”

> **一句话**：给每个走过的洞穴做记号；再遇到记号就知道“这条路试过了”，立刻退回上一层，换下一扇门。

---

## 一、版本 2 的改动

版本 1 的问题：没有记忆，会在环里无限绕。

版本 2 增加三样东西：

1. 每个洞穴多一个 `bool marked`；
2. 增加 `setmark()` 和 `getmark()` 方法；
3. 查找前先把所有标记清空。

### 修改后的类

```cpp
class cave_class {
private:
    int numdoors;      // 门的数量
    int door[25];      // 每扇门通向的洞穴
    bool marked;       // 这个洞穴来过了吗？

public:
    void loaddata(int n, int a, int b, int c, int d, int e);
    int getnumdoors() { return numdoors; }
    int getdoor(int i) { return door[i]; }
    void setmark(bool b) { marked = b; }
    bool getmark() { return marked; }
};
```

### 清除所有标记

```cpp
void removeallmarks() {
    int i;

    for (i = 0; i < cave_total; i++) {
        cave[i].setmark(false);
    }
}
```

每次开始新的查找前，都要调用它：

```cpp
loadalldata();
removeallmarks();       // 所有洞穴恢复成“没来过”
pathexists = findpath(first, last);
```

⚠️ **注意**：`loaddata()` 并不会初始化 `marked`。
`marked` 的初始值是“不确定”的，所以**必须**先调用 `removeallmarks()`，把它全部设成 `false`。

⚠️ **易错**：如果只查一次，忘记清除可能没事；但如果程序里查多次，第二次会发现所有洞穴都带着上次的标记，结果全部是“无路”。

---

## 二、版本 2 的核心代码

```cpp
bool findpath(int here, int last) {
    int cavenum, num, i;
    bool success, mark;

    // ① 先判断：是不是已经到目标了？
    if (here == last) {
        return true;
    }

    // ② 当前洞穴有几扇门？
    num = cave[here].getnumdoors();

    // ③ 这个洞穴来过了吗？
    mark = cave[here].getmark();
    if (mark == true) {
        return false;          // 来过，别再绕圈
    }

    // ④ 打印当前路径（调试用），并做记号
    cout << here << " -> ";   // DEBUG
    cave[here].setmark(true);

    // ⑤ 依次尝试每一扇门
    for (i = 0; i < num; i++) {
        cavenum = cave[here].getdoor(i);
        success = findpath(cavenum, last);

        if (success == true) {
            return true;       // 这条路能到，往上报告成功
        }
    }

    // ⑥ 所有门都试过了，还是不行
    return false;
}
```

### 和版本 1 的区别

| 版本 1 | 版本 2 |
|---|---|
| 没有 `marked` | 多了 `bool marked` |
| 进入洞穴直接探索 | 先检查是否来过 |
| 不标记 | 探索前先标记 |
| 有环会无限递归 | 有环也能停下来 |

⭐ **重点**：版本 2 的 `findpath` 仍然是递归。
“退回上一层、换下一扇门”这个动作，是由 `for` 循环和 `return false` 共同完成的。

---

## 三、为什么顺序很重要？

代码的顺序是：

```text
① here == last ?        → 成功
② 取 numdoors
③ marked ?              → 失败
④ 标记
⑤ 依次试门
⑥ 全失败 → false
```

### 为什么“判断目标”要在最前面？

因为**只要到了目标，就应该成功**，不管这个洞穴之前有没有被标记。

在这份代码里，目标洞穴通常不会被标记（因为一到目标就返回了），但按算法定义，第 1 步永远是“当前点是不是可行解”。
养成这个顺序，以后改代码（比如先标记再判断）也不容易出错。

### 为什么“标记”要在探索门之前？

如果先探索、后标记，那么在探索过程中又绕回自己时，自己还没有标记，仍然会无限递归。

正确做法：

```cpp
cave[here].setmark(true);   // 先做记号
for (...) { ... }           // 再探索
```

💡 **比喻**：进迷宫岔路口，先画记号，再往里走。
如果走进去才想起来画，可能已经在里面绕回来了。

---

## 四、完整走一遍：从 4 到 1

使用讲义的数据：

```text
cave[0]: 门 → 4, 3, 2
cave[1]: 没有门
cave[2]: 门 → 1
cave[3]: 门 → 0, 2
cave[4]: 门 → 3
```

调用：

```cpp
findpath(4, 1);
```

### 详细过程

```text
findpath(4, 1)
  4 != 1
  4 没标记 → 标记 4
  4 的门：3
  → findpath(3, 1)

    findpath(3, 1)
      3 != 1
      3 没标记 → 标记 3
      3 的门：0, 2
      → 先试门 0：findpath(0, 1)

        findpath(0, 1)
          0 != 1
          0 没标记 → 标记 0
          0 的门：4, 3, 2
          → 先试门 4：findpath(4, 1)

            findpath(4, 1)
              4 != 1
              4 已标记 → 返回 false

          → 再试门 3：findpath(3, 1)

            findpath(3, 1)
              3 != 1
              3 已标记 → 返回 false

          → 再试门 2：findpath(2, 1)

            findpath(2, 1)
              2 != 1
              2 没标记 → 标记 2
              2 的门：1
              → findpath(1, 1)

                findpath(1, 1)
                  1 == 1 → 返回 true

              2 收到 true → 返回 true

          0 收到 true → 返回 true

      3 收到 true → 返回 true

  4 收到 true → 返回 true

main 收到 true
```

### 实际走过的路径

```text
4 → 3 → 0 → 2 → 1
```

### 调试输出

代码里有：

```cpp
cout << here << " -> ";   // DEBUG cout
```

它会在每次“真正进入一个没标记的洞穴”时打印。

所以输出大致是：

```text
4 -> 3 -> 0 -> 2 -> 1
```

最后的 `1` 是 `main` 里的另一句调试输出：

```cpp
cout << last << endl;   // DEBUG cout
```

⚠️ **注意**：`findpath(1, 1)` 在打印之前就返回了，所以 `1` 不是 `findpath` 打印的。

### 运行效果

完整运行（输入 4 和 1）：

```text
Enter the number of the first cave: 4
Enter the number of the last cave: 1

4 -> 3 -> 0 -> 2 -> 1
A path was found from 4 to 1
```

### 另一条路径

讲义说 4 到 1 也可以走：

```text
4 → 3 → 2 → 1
```

为什么程序没走这条？
因为洞穴 3 的门顺序是 **0、2**，程序先试 0，而 0 又能走到 2，所以先找到了 `4 → 3 → 0 → 2 → 1`。
如果先把门 2 排在前面，就会走 `4 → 3 → 2 → 1`。

⭐ **重点**：程序找到的是“**一条**路”，不一定是唯一的路，也不一定是最短的路。

---

## 五、走一遍“失败”的情况：从 2 到 4

```text
findpath(2, 4)
  2 != 4
  2 没标记 → 标记 2
  2 的门：1
  → findpath(1, 4)

    findpath(1, 4)
      1 != 4
      1 没标记 → 标记 1
      1 没有门，for 循环一次也不执行
      返回 false

  2 收到 false，没有其他门了
  返回 false

main 输出：There is no path from 2 to 4
```

### 运行效果（输入 2 和 4）

```text
Enter the number of the first cave: 2
Enter the number of the last cave: 4

2 -> 1 -> 4
There is no path from 2 to 4
```

> ⚠️ 注意：最后的 `4` 是 `main` 里的 `cout << last << endl;` 打印的**目标编号**，不是 `findpath` 走到的一步。
> 实际只走到 1，然后失败，所以输出才会说 “There is no path”。

⭐ **重点**：失败时，`false` 会一层一层往上传递，直到最外层。
这和成功时 `true` 一层层往上传递是对称的。

---

## 六、再走一遍：从 0 到 1

```text
findpath(0, 1)
  标记 0
  门：4, 3, 2
  → 4：标记 4，门 3
    → 3：标记 3，门 0, 2
      → 0：已标记，false
      → 2：标记 2，门 1
        → 1：到达目标，true
```

路径：

```text
0 → 4 → 3 → 2 → 1
```

调试输出：

```text
0 -> 4 -> 3 -> 2 -> 1
```

### 运行效果（输入 0 和 1）

```text
Enter the number of the first cave: 0
Enter the number of the last cave: 1

0 -> 4 -> 3 -> 2 -> 1
A path was found from 0 to 1
```

---

## 七、为什么标记不用取消？（重要理解）

版本 2 的标记一旦设成 `true`，在整个查找过程中**不会改回 `false`**。

这和很多人想象中的“回溯”不太一样：

- 典型的回溯：走一条路 → 失败 → **退回时取消标记** → 换另一条路；
- 这里的做法：标记 = “**这个洞穴我已经探索过了**”，探索过就不用再探索。

对于“**是否存在一条路**”这个问题，这两种做法都能得到正确答案。
因为如果一个洞穴已经从某个方向探索过，并且没有找到目标，那么从其他方向再到达它，也不会有新的结果。

### 但如果你要“所有路径”，就必须取消标记

例如，你想列出 4 到 1 的**所有**路径，需要做两处改动：

1. **不能一找到就 `return true`**：要把当前路径记录下来，然后继续试完其他门；
2. **退回时取消标记**，让其他路径可以再次经过这个洞穴。

```cpp
// 所有门都试完之后（无论成功还是失败）
cave[here].setmark(false);   // 取消标记，允许别的路径再经过
```

⚠️ **注意**：这样做会探索更多组合，程序可能变慢很多；如果图里有环，还要靠“当前路径标记”来避免重复走同一个点。

### 这份代码能找到最短路吗？

**不能。**

它找到的是“按门顺序深度优先”碰到的第一条路，不保证最短。
要找最短路径，需要其他算法（比如广度优先搜索 BFS），那是 159.201 的内容。

⭐ **重点**：
- “找一条路” → 当前算法够用；
- “找所有路” → 退回时要取消标记；
- “找最短路” → 需要别的算法。

---

## 八、回溯为什么天然适合递归？

讲义说：

> Backtracking is an example where recursion is the natural way to approach the problem. It is possible to write a non-recursive program to do backtracking but it would be extremely difficult.
> 回溯是“递归最自然”的例子。当然可以写非递归版本，但那会非常困难。

为什么？

- 每进入一个洞穴，就是一次递归调用；
- 每退回一个洞穴，就是一次函数返回；
- 函数调用栈自动帮你保存“我从哪个洞穴来、还有哪扇门没试”。

如果不用递归，你要自己用一个栈来模拟这些信息，代码会复杂很多。

💡 **比喻**：递归的调用栈就是你的“记忆”。你不需要自己拿纸记“我从哪来”，函数返回时自动就回去了。

---

## 九、真实世界里的回溯

讲义举了很多例子：

| 场景 | 要解决的问题 |
|---|---|
| GPS 导航 | 两栋建筑之间的（最短）路径 |
| 送奶路线 | 在新西兰各个城镇之间走最有效率的路线 |
| 铺设光纤/下水道 | 连接校园建筑的最便宜方案 |
| 大学排课 | 数学、物理、编程课的时间不冲突 |

### 排课的例子

假设先给 Maths、Physics、Programming 排了时间，发现学生会在某个时间冲突。

回溯的做法：

1. 把 Maths 和 Programming 从课表里拿掉；
2. 换一个时间再放回去；
3. 再检查冲突；
4. 如果还冲突，继续退回来换。

这就是“走不通就退回来换一条路”。

⭐ **重点**：洞穴只是“简化版”的问题。真实的路径规划、排课、布线，本质上都是同一类“尝试 + 退回”的问题。
更高级的算法在 **159.201** 学。

---

## 十、常见错误

### 1. ⚠️ 忘记调用 `removeallmarks()`

第二次查找时，所有洞穴还带着上次的标记，结果全错。

### 2. ⚠️ 先探索门，后标记

```cpp
for (...) { findpath(...); }
cave[here].setmark(true);   // ❌ 太晚了
```

这样在探索过程中绕回自己时，自己还没标记，仍然会无限递归。

### 3. ⚠️ 先查标记，后查目标

```cpp
if (cave[here].getmark()) return false;
if (here == last) return true;        // ❌ 顺序反了
```

按算法定义，应该先判断“是不是目标”。
在这份代码里目标通常不会被标记，但保持正确顺序是好习惯；某些变体下顺序反了会误判。

### 4. ⚠️ 忘记写 `return true`

```cpp
if (here == last) {
    cout << "found";      // ❌ 没有 return
}
```

函数会继续往下走，可能返回 `false`。

### 5. ⚠️ 把 `-1` 当成真实的门

`-1` 只是占位，表示“没有这扇门”。
真正的门数由 `numdoors` 决定，`for` 循环只跑到 `numdoors - 1`。

### 6. ⚠️ 以为找到的是最短路

当前算法只保证“找到一条路”，不保证最短。

### 7. ⚠️ 图太大导致栈溢出

递归深度等于路径长度。如果图有几十万个节点，可能栈溢出。
真实工程中会用迭代 + 显式栈，或改用 BFS。

### 8. ⚠️ 标记放在全局，多个查找互相污染

本课只有一个 `cave` 数组，问题不大。
但如果程序支持多个地图/多次查询，要确保每次查询前重置标记。

---

## 十一、自测

1. 版本 2 比版本 1 多了什么？
2. `removeallmarks()` 的作用是什么？
3. 从 4 到 1，版本 2 实际走出的路径是什么？调试输出是什么？
4. 从 2 到 4，为什么返回 false？
5. 为什么标记要在探索门之前做？
6. 这份代码能找到最短路吗？为什么？
7. 如果要找“所有路径”，代码要怎么改？

### 答案

1. 每个洞穴多了 `bool marked`，以及 `setmark()`、`getmark()`；查找前要清除标记。
2. 把所有洞穴的 `marked` 设回 `false`，保证每次查找从干净状态开始。
3. 路径是 `4 → 3 → 0 → 2 → 1`；调试输出 `4 -> 3 -> 0 -> 2 -> 1`。
4. 2 只能到 1，1 没有门，是死胡同；所有门试完都失败，所以返回 false。
5. 防止在探索过程中绕回自己时，自己还没有标记，导致无限递归。
6. 不能。它按门顺序深度优先，找到第一条就返回，不比较路径长短。
7. 在 `return false` 之前加 `cave[here].setmark(false);`，退回时取消标记，让其他路径可以再次经过。

---

## 十二、Week 8 总结

```text
递归
├── 函数自己调用自己
├── 必须有 base case
├── 每次调用要更接近 base case
├── 用栈保存每一层的现场
└── 递归 vs 迭代：简单循环用迭代，树形/未知次数用递归

查找
├── 线性查找：一个一个看，O(n)，不需要排序
└── 二分查找：每次扔掉一半，O(log n)，必须排序
    ├── low, high, mid 都是下标
    ├── mid = low + (high - low) / 2
    ├── 目标小 → high = mid - 1
    ├── 目标大 → low = mid + 1
    └── low > high → 没找到

回溯
├── 尝试 → 失败 → 退回 → 换一条路
├── 洞穴问题：cave_class + findpath
├── 版本 1：无标记 → 有环会无限递归
└── 版本 2：marked 标记 → 防止绕圈
    ├── 先判断目标
    ├── 再判断标记
    ├── 探索前先标记
    └── 找一条路够用；找所有路要取消标记；找最短路要用 BFS
```

---

## 下一步

做练习巩固：[Week8-05-练习与答案](Week8-05-练习与答案.md)