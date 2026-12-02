# 159.102 Quiz 2 原创模拟题（第2套）

> 仅包含原创模拟题与对应答案解析。

## 6. 原创模拟题与答案解析（题目 + 答案）

> **原创模拟题（Original Mock Questions）**  
> 以下题目依据 `quiz2/Preparing for Final Exam.pdf` 公布的题型、分值与 Week 5–11 课程内容原创编写，用于自测，**不是梅西官方试卷**，也不保证考试原题重复。  
> 建议：**闭卷、限时 180 分钟、手写代码（不运行）**，每题做完后立刻对照本题答案（答案紧跟在题目后面）。  
> 除题目另有说明外，假设程序已写 `#include <iostream>`、`#include <string>`、`#include <vector>`、`#include <list>`、`#include <fstream>` 和 `using namespace std;`。  
> 每题答案开头都有“**逐步解析（按考场顺序）**”，下面再按小问给出标准答案、思路和常见错误。

**总分 50 分**

| 题号 | 内容 | 分值 | 建议时间 |
|---|---|---:|---:|
| Q1 | MASSEY machine | 6 | 20 分钟 |
| Q2 | 指针、引用、栈 | 7 | 25 分钟 |
| Q3 | 递归、查找、回溯 | 6 | 20 分钟 |
| Q4 | 图形与 PPM | 6 | 20 分钟 |
| Q5 | 类 + `vector` 完整程序 | 15 | 50 分钟 |
| Q6 | 找 5 个错误 | 10 | 35 分钟 |
| — | 检查 | — | 10 分钟 |

---

### Q1（6 分）MASSEY machine

> 真实考试会在试卷上提供指令集；本题训练“看到指令就能跟踪”的熟练度。

**(a)（2 分）** 下面程序从地址 00 开始执行，所有寄存器初值为 0，内存地址 20 初值为 `0000`。写出程序结束后 **memory[20] 的值（十六进制）**，并用一句话说明这个程序在计算什么。

```text
地址   内容
00     1000
01     1301
02     7030
03     1105
04     1200
05     6212
06     6131
07     D10A
08     D005
09     0000
0A     4220
0B     E000
20     0000
```

**(b)（3 分）** 完成跟踪表：写出第一次执行 05、06 后 R1/R2 的值，以及之后每一轮循环回到 05 时 R1、执行 05 后 R2、执行 06 后 R1；并说明 07 在哪一轮跳转、跳到哪里。

**(c)（1 分）** 写出与这段机器码等价的 C++ 代码（用 `while` 循环）。

---

### Q1 答案与解析（MASSEY，6 分）

**逐步解析（按考场顺序）**

1. **拆指令**：00 `1000` → R0=0；01 `1301` → R3=1；02 `7030` → R3=-1（`70x0` 的第 3 位是寄存器号）；03 `1105` → R1=5；04 `1200` → R2=0。
2. **看循环**：05 `6212` 是 `R2 = R2 + R1`；06 `6131` 是 `R1 = R1 + R3`（即 R1 减 1）；07 `D10A` 若 R1==R0 跳到 0A；08 `D005` 无条件回 05。
3. **逐轮记 R1/R2**：第一轮 5/5，之后 4/9、3/12、2/14、1/15；R1 到 0 时跳 0A。
4. **收尾**：0A `4220` 把 R2=000F 存到 memory[20]；0B `E000` 停机。
5. **翻译 C++**：`while (i != 0) { sum += i; i--; }`，注意是“先加后减”。

#### (a) 标准答案（2 分）

`memory[20] = 0F`（十六进制），也就是十进制 **15**。  
这个程序计算 **5 + 4 + 3 + 2 + 1**（从 5 倒数到 1 的累加和）。

**思路**：

- `R1` 是计数器，从 5 开始，每次加 `R3`（`R3 = -1`），所以是 5、4、3、2、1、0。
- `R2` 是累加器，每轮加 `R1`。
- `R1` 到 0 时，`07 D10A` 跳转到 `0A`，把 `R2` 存到 `20`。

#### (b) 标准答案（3 分）

**前 5 条（初始化）**：

| 执行 | PC（下一条） | IR | R0 | R1 | R2 | R3 |
|---|---|---:|---:|---:|---:|---:|
| 00 | 01 | 1000 | 0000 | 0000 | 0000 | 0000 |
| 01 | 02 | 1301 | 0000 | 0000 | 0000 | 0001 |
| 02 | 03 | 7030 | 0000 | 0000 | 0000 | FFFF |
| 03 | 04 | 1105 | 0000 | 0005 | 0000 | FFFF |
| 04 | 05 | 1200 | 0000 | 0005 | 0000 | FFFF |

**第一轮**：

| 执行 | PC（下一条） | IR | R1 | R2 | 说明 |
|---|---|---:|---:|---:|---|
| 05 | 06 | 6212 | 0005 | 0005 | R2 = R2 + R1 |
| 06 | 07 | 6131 | 0004 | 0005 | R1 = R1 + (-1) |
| 07 | 08 | D10A | 0004 | 0005 | R1≠R0，不跳 |
| 08 | 05 | D005 | 0004 | 0005 | 无条件跳回 05 |

**之后每一轮**：

| 回到 05 时 R1 | 05 后 R2 | 06 后 R1 | 07 是否跳 |
|---:|---:|---:|---|
| 0004 | 0009 | 0003 | 否 |
| 0003 | 000C | 0002 | 否 |
| 0002 | 000E | 0001 | 否 |
| 0001 | 000F | 0000 | **是 → 0A** |

**最后**：

| 执行 | PC（下一条） | IR | 结果 |
|---|---|---:|---|
| 0A | 0B | 4220 | memory[20] = 000F |
| 0B | — | E000 | 停机 |

> 检查：R2 的值依次是 5、9、12、14、15；十六进制是 5、9、C、E、F。最后 `0F` 就是 15。  
> `09 0000` 是填充/对齐，程序永远不会执行到它：循环时 `08 D005` 无条件跳回 `05`，结束时 `07 D10A` 直接跳到 `0A`。

#### (c) 标准答案（1 分）

```cpp
int i = 5;
int sum = 0;
while (i != 0) {
    sum = sum + i;
    i = i - 1;
}
```

或者：

```cpp
int sum = 0;
for (int i = 5; i > 0; i--) {
    sum = sum + i;
}
```

#### 常见错误

- 把 `R3` 当成计数器（它只是常量 −1）。
- 把 `D10A` 理解成“R1 和 0 比”——虽然结果一样，但指令实际是“R1 和 **R0** 比”，而 R0 被设为 0。
- 把 `4220` 写成 `420B`，把结果存到 0B，和代码地址重叠；程序会继续执行数据。
- 忘记 `0xFFFF` 是 −1，把 `R3` 当成 65535 正数。
- 十六进制加法算错：`0x0C + 0x03 = 0x0F`，不是 15 进制。

---

### Q2（7 分）指针、引用与栈

**(a)（3 分）** 写出下面程序的输出，并解释 `p` 和 `r` 分别怎样影响 `a`、`b`。

```cpp
void change(int *p, int &r) {
    *p = *p + 5;
    r = r + 2;
}

int main() {
    int a = 3, b = 4;
    change(&a, b);
    cout << a << " " << b << endl;
}
```

**(b)（2 分）** 写一个函数 `swop`，用 **call by reference** 交换两个 `char`，并写出在 `main` 中调用它的代码（`c1='A'`, `c2='B'`，调用后输出 `BA`）。

**(c)（2 分）** 一个栈依次执行：

```text
push('A'), push('B'), pop(), push('C'), push('D'), pop()
```

然后把栈中剩余元素全部 `pop` 并打印。写出打印顺序，并说明每一步栈顶是什么。

---

### Q2 答案与解析（指针、引用、栈，7 分）

**逐步解析（按考场顺序）**

1. **识别参数**：`change(&a, b)` 的第一个参数是 `int *`，`p` 指向 a；第二个参数是 `int &`，`r` 是 b 的别名。
2. **执行第一条**：`*p = *p + 5` → a = 3 + 5 = 8；b 仍是 4。
3. **执行第二条**：`r = r + 2` → b = 4 + 2 = 6；输出 `8 6`。
4. **(b) 引用交换**：`char temp = x; x = y; y = temp;`；调用 `swop(c1, c2)`，不要写 `&c1`。
5. **(c) 栈**：push A、push B、pop 删 B；push C、push D、pop 删 D；剩下 A、C，弹出顺序 C、A。

#### (a) 标准答案（3 分）

输出：

```text
8 6
```

**思路**：

- `change(&a, b)`：第一个参数传 `a` 的地址，`p` 指向 `a`；第二个参数是引用，`r` 就是 `b` 的别名。
- `*p = *p + 5;`：`*p` 是 `a` 的值 3，加 5 得 8，写回 `a` → `a = 8`。
- `r = r + 2;`：`r` 就是 `b`，`b = 4 + 2 = 6`。
- 输出 `8 6`。

**关键步骤**：

| 语句 | p | r | a | b |
|---|---|---|---|---|
| 初始 | — | — | 3 | 4 |
| `change(&a, b)` | 指向 a | 引用 b | 3 | 4 |
| `*p = *p + 5` | 指向 a | 引用 b | 8 | 4 |
| `r = r + 2` | 指向 a | 引用 b | 8 | 6 |

#### (b) 标准答案（2 分）

```cpp
void swop(char &x, char &y) {
    char temp;
    temp = x;
    x = y;
    y = temp;
}

int main() {
    char c1 = 'A', c2 = 'B';
    swop(c1, c2);
    cout << c1 << c2 << endl;   // BA
}
```

**关键**：参数是 `char &`（引用），调用时直接写 `c1, c2`，不要写 `&c1`。

#### (c) 标准答案（2 分）

打印顺序：

```text
C, A
```

**逐步栈**：

| 操作 | 栈（底 → 顶） | 栈顶 |
|---|---|---|
| `push('A')` | A | A |
| `push('B')` | A, B | B |
| `pop()` | A | A |
| `push('C')` | A, C | C |
| `push('D')` | A, C, D | D |
| `pop()` | A, C | C |
| 全部弹出 | 先 C，后 A | — |

所以输出 `C, A`，最后栈空。

#### 常见错误

- (a) 以为 `r` 是传值副本，输出 `8 4`；或以为 `*p` 改的是 `p` 而不是 `a`。
- (b) 参数写成 `char *x`，却用 `swop(c1, c2)` 调用；或参数写成 `char &x`，却用 `swop(&c1, &c2)` 调用。
- (c) 输出 `A, C`（忘记 LIFO）；把被 `pop` 掉的 B、D 也算进去；以为 `pop()` 返回被删的值。

---

### Q3（6 分）递归、查找与回溯

**(a)（2 分）** 下面递归函数 `total(4)` 的返回值是多少？一共调用了多少次 `total`（包括 `total(0)`）？如果删掉 `if (n == 0)` 这一行，会发生什么？

```cpp
int total(int n) {
    if (n == 0) {
        return 0;
    }
    return n + total(n - 1);
}
```

**(b)（3 分）** 有序数组：

```text
a = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15]
```

分别用线性查找和二分查找（`middle = (first + last) / 2`，整数除法）查找：

1. `4`
2. `15`

写出每种情况下**比较了多少次**，并写出二分查找每次的 `middle` 和 `a[middle]`。

**(c)（1 分）** 洞穴回溯程序版本 1 没有 `marked`，从 0 出发可能走成 `0 → 4 → 3 → 0 → 4 → 3 → ...`。说明版本 2 需要增加哪三件事，才能避免无限循环。

---

### Q3 答案与解析（递归、查找、回溯，6 分）

**逐步解析（按考场顺序）**

1. **递归展开**：`total(4)=4+total(3)=4+3+total(2)=4+3+2+total(1)=...=4+3+2+1+0=10`；共 5 次调用（4、3、2、1、0）。
2. **线性查找**：查 4 依次比较 1、2、3、4，共 4 次；查 15 从 1 到 15，共 15 次。
3. **二分查找**：查 4：mid=7(8) → mid=3(4)，2 次；查 15：mid=7(8) → 11(12) → 13(14) → 14(15)，4 次。
4. **计数口径**：课程线性查找代码没有 `break`，严格按代码会扫完整个区间；题目只问“找到要几次”时通常按“找到就停”。
5. **回溯**：加 `bool marked`、`removeallmarks()`、`getmark/setmark()`；进入时先检查，再标记，然后递归门。

#### (a) 标准答案（2 分）

`total(4) = 10`。  
调用次数：**5 次**（`total(4)`、`total(3)`、`total(2)`、`total(1)`、`total(0)`）。

**展开**：

```text
total(4) = 4 + total(3)
         = 4 + (3 + total(2))
         = 4 + (3 + (2 + total(1)))
         = 4 + (3 + (2 + (1 + total(0))))
         = 4 + 3 + 2 + 1 + 0
         = 10
```

如果删掉 `if (n == 0) return 0;`，就没有 base case：`total(0)` 会调用 `total(-1)`，再调用 `total(-2)`……无限递归，最终 **stack overflow**（或程序崩溃）。

#### (b) 标准答案（3 分）

数组下标 0–14，值 1–15。

**查找 4**：

- 线性查找：比较 `1, 2, 3, 4` → **4 次**。
- 二分查找：
  - `first=0, last=14, middle=7` → `a[7]=8`，`4 < 8` → 左半；
  - `first=0, last=6, middle=3` → `a[3]=4`，相等 → 找到。
  - **2 次**。

**查找 15**：

- 线性查找：从 1 到 15 → **15 次**。
- 二分查找：
  - `middle=7` → `a[7]=8`，`15 > 8` → 右半；
  - `middle=11` → `a[11]=12`，`15 > 12` → 右半；
  - `middle=13` → `a[13]=14`，`15 > 14` → 右半；
  - `middle=14` → `a[14]=15`，相等 → 找到。
  - **4 次**。

**对比**：

| 查找值 | 线性 | 二分 |
|---|---:|---:|
| 4 | 4 | 2 |
| 15 | 15 | 4 |

> **关于线性查找的计数口径**：上面按“找到就停”的常规算法计数（找到 4 就停，4 次）。课程 Section 8 的 `linearsearch` 代码**没有 `break`**，严格按那段代码会扫完整个区间（15 次）。考试如果只问“找到目标要比较几次”，通常按“找到就停”；如果题目明确说“按下面这段代码”，就按代码的实际行为数。两种口径都要知道。

#### (c) 标准答案（1 分）

版本 2 需要：

1. **加标记字段/方法**：在 `cave_class` 里加 `bool marked;`，并提供 `getmark()` / `setmark(bool)`。
2. **开始时清空标记**：`removeallmarks()` 把所有洞穴设为 `false`。
3. **进入时检查并设置**：`findpath` 里如果 `marked == true` 就 `return false`；否则在尝试门之前 `setmark(true)`。

这样每个洞穴最多访问一次，不会 `0 → 4 → 3 → 0 → ...` 绕圈。

#### 常见错误

- (a) 只算到 `total(1)`，忘记 `total(0)`，答 4 次。
- (a) 说“删掉 base case 会返回 0”或“会编译错”——实际是运行时无限递归/栈溢出。
- (b) 二分查找不写 middle 序列，直接写“4 次”；或把 `middle` 算成 `(first+last)/2.0`。
- (b) 线性查找从 0 开始数，少数/多数一次。
- (c) 只加 `marked` 但忘记在 `findpath` 里**检查**；或忘记开始时清空；或把 `setmark` 放在循环之后（仍然可能绕圈）。

---

### Q4（6 分）图形与 PPM

**(a)（2 分）** 要生成一张 **400 像素宽、200 像素高**、文件名为 `stripe.ppm` 的 P3 图像。写出 PPM 文件头的前 4 行，并回答：这张图有多少个像素、多少个 RGB 数值、原始 RGB 数据大约多少字节？

**(b)（3 分）** 图像数组是 `pixel_class picture[400][200];`。写一段代码：先把整张图涂成蓝色 `(0,0,255)`，再把 `y = 80` 到 `y = 119`（包含 80 和 119）的整行涂成白色 `(255,255,255)`。只写循环部分，不用写完整 `main`。

**(c)（1 分）** 写 PPM 文件时，为什么通常让 `y` 在外层、`x` 在内层？如果反过来会怎样？

---

### Q4 答案与解析（图形，6 分）

**逐步解析（按考场顺序）**

1. **写 header**：`P3`、`# stripe.ppm`、`400 200`、`256`；第 3 行先宽后高。
2. **算数据量**：400×200=80,000 像素；每个 3 个 RGB 值 → 240,000 个数值；原始 3 字节/像素 → 240,000 字节 ≈ 234 KB。
3. **铺蓝底**：y 从 0 到 199，x 从 0 到 399，全部 `loaddata(0,0,255)`。
4. **画白条**：y=80 到 119，写 `for (y=80; y<120; y++)`；x 整行 0..399。
5. **解释行序**：PPM 按行写，所以 y 外层、x 内层；反过来会按列写，图像转置。

#### (a) 标准答案（2 分）

```text
P3
# stripe.ppm
400 200
256
```

- 像素数：`400 × 200 = 80,000`。
- RGB 数值个数：`80,000 × 3 = 240,000`。
- 原始 RGB 字节数：`80,000 × 3 = 240,000` 字节 ≈ **234 KB**（ASCII 文本还要加空格/换行，实际文件更大）。

#### (b) 标准答案（3 分）

```cpp
// 先铺蓝色底
for (y = 0; y < 200; y++) {
    for (x = 0; x < 400; x++) {
        picture[x][y].loaddata(0, 0, 255);
    }
}

// 再画白色横条：y = 80 .. 119
for (y = 80; y < 120; y++) {
    for (x = 0; x < 400; x++) {
        picture[x][y].loaddata(255, 255, 255);
    }
}
```

> `y < 120` 才能包含 `y = 119`；如果写 `y < 119`，最后一行是 118，少了 119。

#### (c) 标准答案（1 分）

PPM 的 RGB 数据是**按行**写的：先写第一行从左到右的所有像素，再写第二行……  
所以 `y` 外层、`x` 内层，每次内层循环写完一整行，然后 `endl`。  
如果反过来（`x` 外层、`y` 内层），就会按“列”写，文件里的像素顺序变成一列一列，图像会**转置/错位**。

#### 常见错误

- (a) 第 3 行写成 `200 400`（高宽颠倒）。
- (a) 把 `256` 当成“最大像素值”（像素最大 255）。
- (b) `picture[200][400]`（数组维度反了）。
- (b) 白色横条写 `y <= 119` 或 `y < 119`，边界不对。
- (b) 先画白条再铺蓝底，白条被蓝色覆盖。
- (c) 只说“习惯”，没说出“PPM 按行存储”。

---

### Q5（15 分）类 + `vector` 完整程序

设计一个 `Book` 类，保存：

- 书名 `title`（`string`，可能含空格）；
- 价格 `price`（`double`）；
- 页数 `pages`（`int`）。

要求：

1. 所有数据成员 `private`；提供 `public` 的 `loaddata()`、`display()`、`gettitle()`、`getprice()`、`getpages()`。
2. `loaddata()` 从键盘读入一本书；如果书名为 `END`，表示输入结束。
3. `display()` 输出格式：`书名 / $价格 / 页数 pages`。
4. `main` 中用 `vector<Book>` 保存所有书；循环读入直到书名为 `END`。
5. 输出所有书的资料；计算并输出平均价格。
6. 统计并输出页数 **大于 300** 的书有多少本。
7. 如果一本书都没有，输出 `No books.`，并且不要除以 0。
8. 写**完整程序**（包括 `#include`、类定义、成员函数定义、`main`）。

**评分点（15 分）**：类定义 4 分；成员函数 4 分；`vector` 与输入 3 分；遍历/平均/统计 3 分；完整性与边界 1 分。

---

### Q5 答案与解析（类 + vector，15 分）

**逐步解析（按考场顺序）**

1. **设计类**：Book 三个 private 数据（title/price/pages）；public 方法 `loaddata()`、`display()`、`gettitle()`、`getprice()`、`getpages()`。
2. **读一本书**：先 `getline(cin, title)`；若 title 是 `END` 就什么都不读；否则 `cin >> price >> pages`，再 `getchar()` 清换行。
3. **主循环**：先 `temp.loaddata()`，然后 `while (temp.gettitle() != "END") { books.push_back(temp); temp.loaddata(); }`。
4. **处理**：遍历 `books`，`display()`、累加 price、统计 `pages > 300`。
5. **边界**：`n = books.size()`；`n > 0` 才求平均，否则输出 `No books.`。
6. **检查**：`Book::`、`#include <vector>/<string>/<cstdio>`、类末尾分号、private 访问。

#### 标准答案（完整程序）

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <cstdio>     // for getchar
using namespace std;

class Book {
private:
    string title;
    double price;
    int pages;
public:
    void loaddata();
    void display();
    string gettitle() { return title; }
    double getprice() { return price; }
    int getpages() { return pages; }
};

void Book::loaddata() {
    cout << "Enter title (END to stop): ";
    getline(cin, title);
    if (title != "END") {
        cout << "Enter price: ";
        cin >> price;
        cout << "Enter pages: ";
        cin >> pages;
        getchar();   // 清掉回车，供下一次 getline 使用
    }
}

void Book::display() {
    cout << title << " / $" << price << " / " << pages << " pages" << endl;
}

int main() {
    vector<Book> books;
    Book temp;
    int i, count = 0;
    double total = 0.0;

    // 1. 读入，直到 END
    temp.loaddata();
    while (temp.gettitle() != "END") {
        books.push_back(temp);
        temp.loaddata();
    }

    // 2. 显示、累加、统计
    int n = books.size();
    for (i = 0; i < n; i++) {
        books[i].display();
        total = total + books[i].getprice();
        if (books[i].getpages() > 300) {
            count++;
        }
    }

    // 3. 平均与边界
    if (n > 0) {
        cout << "Average price: " << total / n << endl;
    } else {
        cout << "No books." << endl;
    }
    cout << "Books over 300 pages: " << count << endl;

    return 0;
}
```

#### 评分点对照（15 分）

| 评分点 | 分值 | 本答案对应 |
|---|---:|---|
| 类定义 | 4 | `class Book`，三个 private 数据，public 方法 |
| 成员函数 | 4 | `loaddata` 读三项、`display` 格式、三个 getter |
| vector 与输入 | 3 | `#include <vector>`、`vector<Book>`、`push_back`、END 循环 |
| 遍历/平均/统计 | 3 | `for` 遍历、`total/n`、`pages > 300` 计数 |
| 完整性与边界 | 1 | `n > 0` 判断、`return 0`、头文件齐全 |

#### 思路与关键步骤

1. **类**：数据 private，方法 public；getter 用一行写在类里。
2. **loaddata**：`getline` 读书名（可能含空格）；`cin >>` 读价格/页数；`getchar()` 清回车。
3. **main**：先读第一本，再 `while (title != "END")`；每读一本就 `push_back`，再读下一本。
4. **统计**：遍历 `books`，累加价格、统计页数 > 300。
5. **边界**：`n == 0` 时输出 `No books.`，避免 `total / 0`。

#### 常见错误（按扣分点）

- **类数据 public**（扣类定义分）。
- `getline` 前没有 `getchar()`，下一本书名读到空行（扣成员函数/输入分）。
- 平均时没有判断 `n > 0`，书为空时除以 0（扣边界分）。
- `vector` 写成 `Book books[100];`（题目要求 vector，扣 vector 分）。
- `v[i]` 在 `push_back` 之前使用，或循环条件用 `i <= n` 越界。
- 方法定义漏 `Book::`，编译错。
- `while (!cin.eof())` 导致最后一条重复读入。
- 只写类，不写 `main`（题目要求完整程序）。

---

### Q6（10 分）找出 5 个错误

下面程序应该读入 **3 个整数**，用**前插法**建立链表，然后显示。程序中有 **5 个错误**（编译错误或逻辑错误），每个错误 2 分。

```cpp
#include <iostream>
using namespace std;

class Node {
private:
    int value;
    Node *next;
public:
    void loaddata(int v, Node *p);
    int getvalue() { return value; }
    Node *getnext() { return next; }
    void setnext(Node *p) { next = p; }
}

int main() {
    Node *temp;
    Node *listpointer = NULL;
    int number, i;
    for (i = 0; i <= 3; i++) {
        cout << "Enter a value ";
        cin >> number;
        temp = new Node;
        temp->loaddata(number, listpointer);
        listpointer = temp;
    }
    displaylist(listpointer);
}

void displaylist(Node *listpointer) {
    Node *current;
    current = listpointer;
    while (current != NULL) {
        cout << current->value << ", ";
        current++;
    }
    cout << endl;
}

void Node::loaddata(int v, Node *p) {
    value = v;
    next = p;
}
```

对每个错误写出：

1. 出错的那一行/语句；
2. 为什么错（编译错还是逻辑错）；
3. 改正后的代码。

> 注意：`new` 之后没有 `delete` 是内存泄漏，但**不是**本题要的 5 个错误之一；`displaylist` 按值传指针是正常的。

---

### Q6 答案与解析（找 5 个错误，10 分）

**逐步解析（按考场顺序）**

1. **语法扫**：`class Node { ... }` 末尾少了 `;`，应为 `};`。
2. **函数声明扫**：`displaylist` 在 main 后面定义，main 调用前没有原型；应在 main 前加 `void displaylist(Node *listpointer);`。
3. **循环扫**：题目要 3 个整数，`i <= 3` 会跑 4 次，应改 `i < 3`。
4. **权限扫**：`current->value` 访问 private 成员；应改成 `current->getvalue()`。
5. **指针扫**：`current++` 只是地址加一个 Node 的大小，不是走到 next；应改 `current = current->getnext();`。
6. **答题格式**：每个错误写“哪一行 + 编译/逻辑错 + 为什么 + 改正”；`new` 没 `delete` 是改进项，不要占 5 个名额。

#### 标准答案

| # | 出错位置 | 错误类型 | 原因 | 改正 |
|---|---|---|---|---|
| 1 | `class Node { ... }` 的结尾 | 编译错 | 类定义末尾必须是 `};`，这里少了分号 | 改成 `};` |
| 2 | `displaylist(listpointer);` 之前没有声明 | 编译错 | C++ 要求函数先声明/定义后使用；`displaylist` 定义在 `main` 后面 | 在 `main` 前加 `void displaylist(Node *listpointer);` |
| 3 | `for (i = 0; i <= 3; i++)` | 逻辑错 | `i <= 3` 会执行 4 次（0,1,2,3），题目要求 3 个 | 改成 `for (i = 0; i < 3; i++)` |
| 4 | `cout << current->value` | 编译错 | `value` 是 `Node` 的 private 成员，`displaylist` 不是成员函数，不能直接访问 | 改成 `cout << current->getvalue()` |
| 5 | `current++;` | 逻辑错 | `current++` 让指针按 `sizeof(Node)` 移动，不是走到 `next` 节点；会读到垃圾内存/崩溃 | 改成 `current = current->getnext();` |

**改正后的关键片段**：

```cpp
class Node {
    ...
};   // 错误 1

void displaylist(Node *listpointer);   // 错误 2

int main() {
    ...
    for (i = 0; i < 3; i++) {          // 错误 3
        ...
    }
}

void displaylist(Node *listpointer) {
    ...
    while (current != NULL) {
        cout << current->getvalue() << ", ";   // 错误 4
        current = current->getnext();          // 错误 5
    }
}
```

#### 思路

按“五连扫”：

1. **语法**：类末尾 `};`、函数声明。
2. **循环**：`<= 3` 多跑一次；遍历更新语句。
3. **访问权限**：`value` 是 private。
4. **指针**：`current++` 不是 `next`。
5. **输入/内存**：本题输入没有 `getline`，不涉及 `getchar`；`new` 没 `delete` 是改进项，不是 5 个错误之一。

#### 常见错误

- 把 `displaylist` 按值传指针当成错误——传指针副本是正常的，函数仍能遍历。
- 把“没有 `delete`”当成 5 个之一——题目明确说不是；写了也不扣分，但会占用一个错误名额。
- 只写“`current++` 错了”，不写正确代码。
- 把 `value` 改成 public 而不是用 `getvalue()`；虽然能编译，但违反课程“数据 private”的规范。
- 多数/少数错误：题目说 5 个，就写 5 个最确定的。

---
