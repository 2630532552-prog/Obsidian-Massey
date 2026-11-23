# Week 8-4 回溯（上）：走不通就退回来

> **一句话**：回溯就是**一条路一条路地试**；发现这条路走不通，就退回上一个路口，换一条路再试。

---

## 一、什么是回溯？

讲义的定义：

> Backtracking is the process of attempting to find a solution, realising that the current attempt will fail and then going back to a previous situation and trying a different solution.
> 回溯就是：尝试找一个解，发现当前这条路走不通，于是**退回之前的状态**，换一个解再试。

关键词：**退回（back）**。

💡 **比喻：走迷宫**

你走进一个迷宫：

1. 每到岔路口，选一扇门走进去；
2. 如果走到死胡同，就**原路退回**上一个岔路口；
3. 换另一扇门再试；
4. 为了防止在同一个地方绕圈，用粉笔在走过的路口画个记号。

这就是回溯。

> 讲义里也幽默地说：在洞穴里走的时候，“带一支粉笔”很重要。

![回溯的尝试与退回示意](images/slide-10-backtracking-tree.png)

> 从 S 出发，沿着 M1 走到底发现不行，就退回 S，再试 M2；M2 也不行，退回 S，再试 M3；最后 M3 → s3 找到可行解。
> 图中橙色是“走不通的终点”，绿色是“可行的终点”。

---

## 二、洞穴问题

### 问题描述

假设有一个洞穴系统：

- 每个洞穴有若干扇**单向门**（one-way door）；
- 每扇门通向另一个洞穴；
- 门只能从当前洞穴出去，不能从另一边回来（除非那边也有一扇门通向这里）。

我们要写一个程序：

> **判断从某个洞穴出发，能不能走到另一个洞穴。**

### 洞穴地图

![洞穴系统示意图](images/slide-11-cave-map.png)

根据讲义的数据：

| 洞穴 | 门的数量 | 门通向哪里 |
|---|---|---|
| 0 | 3 | 4、3、2 |
| 1 | 0 | 没有门（死胡同） |
| 2 | 1 | 1 |
| 3 | 2 | 0、2 |
| 4 | 1 | 3 |

### 几个问题

**问：从 4 能走到 1 吗？**

能。例如： 

```text
4 → 3 → 2 → 1
```

或者：

```text
4 → 3 → 0 → 2 → 1
```

**问：从 2 能走到 4 吗？**

不能。

```text
2 → 1
```

1 没有门，是死胡同，走不到 4。

⭐ **重点**：门是**单向**的。`4 → 3` 不代表 `3 → 4`。
看数据：洞穴 4 的门通向 3；洞穴 3 的门通向 0 和 2，**没有**通向 4 的门。

---

## 三、从需求到程序

课堂笔记用“用户故事”的方式描述需求。

> **User story（用户故事）**：从用户角度写的一句话需求。

### 用户故事

1. 作为玩家，我想**看地图**，这样我知道自己在玩哪张地图。
2. 作为玩家，我想**从当前位置找到去另一个地点的路**，这样我知道怎么走。

### 需求（requirements）

1. 加载地图——也就是加载整个洞穴系统；
2. 找到从一个洞穴到另一个洞穴的一条路径。

### 怎么实现？

1. **加载地图**
   - 需要一个 `cave_class`，保存每个洞穴的信息：
     - 有几扇门；
     - 每扇门通向哪个洞穴。
2. **找路径**
   - 用**回溯**。

---

## 四、洞穴的数据结构

```cpp
class cave_class {
private:
    int numdoors;      // 这个洞穴有几扇门
    int door[25];      // 每扇门通向的洞穴编号
                       // 最多假设 25 扇门

public:
    void loaddata(int n, int a, int b, int c, int d, int e);
    int getnumdoors() { return numdoors; }
    int getdoor(int i) { return door[i]; }
};
```

### 为什么用类？

这是 Week 7 的内容：

- `numdoors` 和 `door[]` 是**数据**，放在 `private`；
- `getnumdoors()`、`getdoor()` 是**方法**，放在 `public`；
- 外部只能通过方法读取，不能直接改数据。

💡 **比喻**：`cave_class` 是“每个洞穴的档案卡”，上面写着“这个洞有几扇门、每扇门通哪里”。

### 全局的洞穴数组

```cpp
int cave_total;              // 洞穴总数
cave_class cave[500];        // 最多假设 500 个洞穴
```

`cave[0]` 是 0 号洞穴这个**对象**，`cave[1]` 是 1 号洞穴……

调用方法：

```cpp
cave[here].getnumdoors()
```

读作：“取 `cave` 数组里下标为 `here` 的那个洞穴对象，调用它的 `getnumdoors()` 方法。”

⚠️ **易错**：`cave[here]` 是一个对象，不是指针，所以用 `.`，不是 `->`。

### 加载数据

```cpp
void loadalldata() {
    // -1 表示“没有门”
    cave[0].loaddata(3, 4, 3, 2, -1, -1);
    cave[1].loaddata(0, -1, -1, -1, -1, -1);
    cave[2].loaddata(1, 1, -1, -1, -1, -1);
    cave[3].loaddata(2, 0, 2, -1, -1, -1);
    cave[4].loaddata(1, 3, -1, -1, -1, -1);
    cave_total = 5;
}
```

以 `cave[0].loaddata(3, 4, 3, 2, -1, -1);` 为例：

| 参数 | 值 | 含义 |
|---|---|---|
| `n` | 3 | 有 3 扇门 |
| `a` | 4 | 第 0 扇门通向洞穴 4 |
| `b` | 3 | 第 1 扇门通向洞穴 3 |
| `c` | 2 | 第 2 扇门通向洞穴 2 |
| `d` | -1 | 没有第 3 扇门 |
| `e` | -1 | 没有第 4 扇门 |

⭐ **重点**：`-1` 只是“占位”，表示“这扇门不存在”。
真正有用的门数由第一个参数 `numdoors` 决定。

### loaddata 的实现

```cpp
void cave_class::loaddata(int n, int a, int b, int c, int d, int e) {
    // WARNING - does not work for more than 5 doors
    numdoors = n;
    door[0] = a;
    door[1] = b;
    door[2] = c;
    door[3] = d;
    door[4] = e;
}
```

⚠️ **注意**：这个方法最多只能加载 5 扇门，虽然 `door` 数组开了 25 个位置。
如果要支持更多门，需要改成循环或传数组。

---

## 五、版本 1：先写一个“会走”的程序

### 核心函数 findpath

```cpp
bool findpath(int here, int last) {
    int cavenum, num, i;
    bool success;

    // ① 如果当前洞穴就是目标，成功
    if (here == last) {
        return true;
    }

    // ② 看看当前洞穴有几扇门
    num = cave[here].getnumdoors();

    cout << here << " -> ";   // DEBUG：打印当前路径

    // ③ 依次尝试每一扇门
    for (i = 0; i < num; i++) {
        cavenum = cave[here].getdoor(i);

        // 从这扇门通向的洞穴继续找
        success = findpath(cavenum, last);

        // 如果那条路能走到目标，立刻报告成功
        if (success == true) {
            return true;
        }
    }

    // ④ 所有门都试过了，还是不行
    return false;
}
```

### 逐行理解

| 代码                                   | 意思                |
| ------------------------------------ | ----------------- |
| `if (here == last) return true;`     | base case：已经到了目标  |
| `num = cave[here].getnumdoors();`    | 当前洞穴有几扇门          |
| `for (i = 0; i < num; i++)`          | 一扇一扇地试            |
| `cavenum = cave[here].getdoor(i);`   | 第 i 扇门通向哪个洞穴      |
| `success = findpath(cavenum, last);` | 从那个洞穴继续找（递归）      |
| `if (success == true) return true;`  | 那条路能到，就一路把“成功”传回去 |
| `return false;`                      | 所有门都不行，报告失败       |

### 在 main 里调用

```cpp
int main() {
    int first, last;
    bool pathexists;

    loadalldata();

    cout << "Enter the number of the first cave: ";
    cin >> first;
    cout << "Enter the number of the last cave: ";
    cin >> last;

    pathexists = findpath(first, last);

    if (pathexists == true) {
        cout << "A path was found from " << first;
        cout << " to " << last << "\n\n";
    } else {
        cout << "There is no path from " << first;
        cout << " to " << last << "\n\n";
    }
}
```

---

## 六、版本 1 的问题：无限循环

假设输入：

```text
first = 0
last = 1
```

`findpath(0, 1)` 会发生什么？

```text
findpath(0)
  → 第 0 扇门通向 4
    → findpath(4)
      → 第 0 扇门通向 3
        → findpath(3)
          → 第 0 扇门通向 0
            → findpath(0)   ← 又回到 0 了！
              → 第 0 扇门通向 4
                → findpath(4)
                  → ...
```

路径变成：

```text
0 → 4 → 3 → 0 → 4 → 3 → 0 → 4 → 3 → ...
```

永远出不来。

### 运行效果（版本 1，输入 0 和 1）

```text
Enter the number of the first cave: 0
Enter the number of the last cave: 1

0 -> 4 -> 3 -> 0 -> 4 -> 3 -> ...（一直重复，直到栈溢出/崩溃）
```

程序不会输出 “A path was found”，而是**卡在无限递归里**。
输入 4 和 1 也会出现类似情况：`4 -> 3 -> 0 -> 4 -> 3 -> 0 -> ...`

⚠️ **易错**：这就是“环”（cycle）。
洞穴 0、3、4 之间形成了一个圈，程序没有记忆，会一直在圈里转。

### 为什么版本 1 有时也能“碰巧”找到路？

因为 `for` 循环是按门的顺序试的。
如果目标恰好在“绕圈之前”被访问到，程序可能成功返回。
但只要有环，就**不能保证**程序会停；有些输入会无限递归，最后栈溢出。

⭐ **重点**：一个正确的寻路算法，必须能**记住哪些洞穴已经走过**。

---

## 七、解决办法预告

我们需要给每个洞穴加一个“**标记**”：

```text
bool marked;   // 这个洞穴我来过吗？
```

规则：

1. 进入一个洞穴，先看它有没有被标记；
2. 如果标记过，说明来过了，直接返回失败，不要重复走；
3. 如果没标记，给它做上标记，然后再探索它的门。

这样，`0 → 4 → 3 → 0` 时，第二次到 0 会发现“0 已经来过了”，立刻返回，不会无限绕圈。

这就是**版本 2** 要做的修改，下一节详细讲。

💡 **比喻**：在迷宫的路口用粉笔画记号。
走过的路口画了记号，下次再看到记号，就知道“这条路我试过了”，不用再走一遍。

---

## 八、这一节的重点与难点

### ⭐ 重点

1. 回溯 = 尝试 → 失败 → 退回 → 换一条路。
2. 洞穴问题的数据：每个洞穴有 `numdoors` 和 `door[]`。
3. `findpath(here, last)` 的三个部分：
   - 到了目标 → `true`；
   - 依次试每扇门；
   - 都不行 → `false`。
4. 版本 1 的问题：有环时会无限递归。

### 🔥 难点

1. **递归如何“退回”**：`findpath` 返回 `false` 后，上一层会继续 `for` 循环，试下一扇门。
2. **单向门**：`4 → 3` 不代表 `3 → 4`。
3. **`cave[here]` 是对象**，用 `.` 调用方法。

### ⚠️ 易错

1. 忘记 `if (here == last) return true;`，永远找不到目标。
2. 把 `getdoor(i)` 写成 `getdoor[here]`。
3. 以为 `-1` 是一扇真实的门。
4. 忘记版本 1 有环的问题。

---

## 九、自测

1. 用自己的话解释什么是回溯。
2. 洞穴 3 有几扇门？分别通向哪里？
3. 从 2 能走到 4 吗？为什么？
4. `findpath` 的 base case 是什么？
5. 版本 1 为什么会无限循环？举出一条循环路径。
6. 解决无限循环的思路是什么？

### 答案

1. 一条路一条路地试，走不通就退回上一个路口，换一条路再试。
2. 2 扇门，分别通向 0 和 2。
3. 不能。2 只能到 1，而 1 没有门，是死胡同。
4. `here == last` 时返回 `true`。
5. 因为没有记录走过的洞穴，会在环里绕：`0 → 4 → 3 → 0 → 4 → ...`。
6. 给每个洞穴加一个 `marked` 标记，走过就标记，再遇到标记过的洞穴就返回失败。

---

## 下一步

继续看：[Week8-04-回溯-下](Week8-04-回溯-下.md)