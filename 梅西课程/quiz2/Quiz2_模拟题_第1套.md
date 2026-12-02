# 159.102 Quiz 2 原创模拟题（第1套）

> 仅包含原创模拟题与对应答案解析。

## 5. 原创模拟题与答案解析（题目 + 答案）

> **原创模拟题（不是往年真题）**  
> 以下题目依据 `quiz2/Preparing for Final Exam.pdf` 公布的题型、分值与 Week 5–11 课程内容原创编写，用于自测，**不是梅西官方试卷**，也不保证考试原题重复。  
> 建议：闭卷、限时 **180 分钟**、手写代码（不运行），每题做完后立刻对照本题答案（答案紧跟在题目后面）。  
> 假设所有程序都已写 `#include <iostream>`、`#include <string>`、`#include <vector>`、`#include <list>`、`#include <fstream>` 和 `using namespace std;`（除非题目另有要求）。  
> 每题答案开头都有“**逐步解析（按考场顺序）**”，下面再按小问给出标准答案、思路和常见错误。

**总分 50 分**

| 题号 | 内容 | 分值 | 建议时间 |
|---|---|---:|---:|
| Q1 | MASSEY machine | 6 | 20 分钟 |
| Q2 | 指针、引用、栈 | 7 | 25 分钟 |
| Q3 | 递归、查找、回溯 | 6 | 22 分钟 |
| Q4 | 图形与 PPM | 6 | 22 分钟 |
| Q5 | 类 + `vector` 完整程序 | 15 | 50 分钟 |
| Q6 | 找 5 个错误 | 10 | 35 分钟 |
| — | 检查 | — | 6 分钟 |

---

### Q1（6 分）MASSEY machine

> 真实考试会在试卷上提供指令集；本题训练的是“看到指令就能跟踪”的熟练度。

**(a)（3 分）跟踪程序。** 假设所有寄存器初值为 0，内存 `[08]`、`[09]` 初值也都是 `0000`。执行：

```text
地址   内容
00     1106
01     1402
02     6314
03     4308
04     8301
05     4309
06     E000
```

写出执行结束后 `R3`、`memory[08]`、`memory[09]` 的值（十六进制），并简要说明每一步。

**(b)（2 分）写一段 MASSEY 程序**，计算：

```text
memory[0A] = memory[0B] - memory[0C]
```

从地址 `00` 开始，以 `E000` 结束。写出每条指令及其地址。

**(c)（1 分）解释** `1xYZ` 与 `3xYZ` 的区别，并说明它们分别对应 C++ 中的什么操作（提到 `&` 和 `*`）。

---

### Q1 答案与解析（MASSEY，6 分）

**逐步解析（按考场顺序）**

1. **先拆指令格式**：每条 4 位十六进制，第 1 位是 opcode。`1106` 是 `1xYZ`（立即数），`6314` 是 `6xyz`（加法），`8301` 是 `8xYZ`（右移），`4308` 是 `4xYZ`（存内存）。
2. **按地址逐条执行**：00 `1106` → R1=06；01 `1402` → R4=02；02 `6314` → R3=R1+R4=8；03 `4308` → memory[08]=8；04 `8301` → R3=8>>1=4；05 `4309` → memory[09]=4；06 `E000` 停机。
3. **注意“后面改了 R3”**：`4308` 存的是当时的 8；`8301` 之后 R3 变成 4，但 memory[08] 不会跟着变。
4. **统一写成 4 位十六进制**：R3=0004，memory[08]=0008，memory[09]=0004。
5. **(b) 写程序**：减法 = 取负 + 加法。先 `310B`、`320C` 读两个数，`7020` 取负，`6012` 相加，`400A` 存结果，`E000` 停。
6. **(c) 概念**：`1xYZ` 是立即数（值），`3xYZ` 是访存（地址里的值）；C++ 分别像 `x = 6` 和 `x = *p`。

#### (a) 跟踪（3 分）

先列寄存器/内存变化表（初值全 0）：

| 执行地址 | 指令 | 动作 | 执行后关键值 |
|---|---|---|---|
| 00 | `1106` | `R1 = 06` | R1 = 6 |
| 01 | `1402` | `R4 = 02` | R4 = 2 |
| 02 | `6314` | `R3 = R1 + R4` | R3 = 8 |
| 03 | `4308` | `memory[08] = R3` | [08] = 0008 |
| 04 | `8301` | `R3 = R3 >> 1` | R3 = 4 |
| 05 | `4309` | `memory[09] = R3` | [09] = 0004 |
| 06 | `E000` | 停机 | — |

**答案**：

```text
R3 = 0004
memory[08] = 0008
memory[09] = 0004
```

**思路**：`6314` 的 opcode 是 6，格式 `6xyz`，所以是 `R3 = R1 + R4`，不是减法。`8301` 的 opcode 是 8，格式 `8xYZ`，YZ=01 表示右移 1 位。

**常见错误**：

- 把 `6314` 当成 `R3 = R1 - R4`（减法要用 `NEGATE` + 加法）。
- 把 `8301` 看成“跳到地址 01”或“移到寄存器 01”。
- 忘记 `4308` 会把 R3 写进内存，后面 `8301` 又改了 R3；`[08]` 保持 8，`[09]` 才是 4。
- 十六进制和十进制混写；答案要写 `0004`/`0008` 这样的 4 位十六进制。

#### (b) 写程序（2 分）

```text
00  310B      R1 = memory[0B]
01  320C      R2 = memory[0C]
02  7020      R2 = -R2          （取反加一，得到 -memory[0C]）
03  6012      R1 = R1 + R2      （memory[0B] - memory[0C]）
04  400A      memory[0A] = R1
05  E000      停机
```

**思路**：MASSEY 没有减法指令，减法 = 加上“相反数”。先用 `7020` 把 R2 变成 `-R2`，再 `6012` 相加。

**常见错误**：

- 写成 `6212`（`R2 = R1 + R2`）却忘了取反，结果变成加法。
- 用 `1xYZ` 直接加载内存值（`1` 是立即数，不是内存）。
- 目标地址写成 `0A` 但 `STORE` 写成 `400B`（存错位置）。

#### (c) `1xYZ` vs `3xYZ`（1 分）

- `1xYZ`：把**数值 YZ** 放进 Rx，例如 `1106` 让 `R1 = 6`。
- `3xYZ`：把**地址 YZ 里的内容**放进 Rx，例如 `310B` 让 `R1 = memory[0B]`。
- C++ 类比：`1xYZ` 像 `int a = 6;`；`3xYZ` 像 `int *p = &a; int b = *p;`。`&` 取地址，`*` 顺着地址取值。

**常见错误**：只说“一个是直接，一个是间接”，不解释“地址 vs 值”；或者把 `3xYZ` 说成“把 YZ 放进 Rx”。

---

### Q2（7 分）指针、引用与栈

**(a)（3 分）写出程序输出。**

```cpp
int a = 4, b = 9;
int *p = &a;
*p = *p + b;
b = *p;
cout << a << " " << b << endl;
```

**(b)（3 分）写一个函数**，把总分钟数转换成“小时 + 分钟”。要求：

- 函数名为 `split`；
- 总分钟数用**传值**参数传入；
- 小时和分钟用**引用参数**带回；
- 在 `main` 中调用 `split(135, h, m)`，使 `h == 2`、`m == 15`。

写出完整函数和调用代码。

**(c)（1 分）** 一个栈依次执行：

```text
push(5), push(8), pop(), push(2), push(7)
```

然后把栈中剩余元素全部 `pop` 并打印。写出打印顺序。

---

### Q2 答案与解析（指针、引用、栈，7 分）

**逐步解析（按考场顺序）**

1. **画变量表**：a=4，b=9，`p = &a`；`*p` 和 a 是同一个盒子。
2. **执行 `*p = *p + b`**：右边先算 4+9=13，再写回 a；此时 a=13，b=9。
3. **执行 `b = *p`**：把 a 的值 13 赋给 b；输出 `13 13`。
4. **(b) 函数**：`hours = total / 60`，`minutes = total % 60`；两个输出参数用 `int &`，调用 `split(135, h, m)` 不加 `&`。
5. **(c) 栈**：按 push/pop 画栈，pop 删除栈顶；最后栈底到顶是 5,2,7，弹出顺序 `7 2 5`。

#### (a) 输出（3 分）

```text
13 13
```

逐步：

1. `a = 4`，`b = 9`；
2. `p = &a`，所以 `*p` 就是 `a`；
3. `*p = *p + b` → `a = 4 + 9 = 13`；
4. `b = *p` → `b = 13`。

**常见错误**：

- 以为 `b` 还是 9（忘了第 4 行重新赋值）。
- 把 `*p` 当成“p 的地址”；`p` 才是地址，`*p` 是值。
- 以为 `*p = *p + b` 改的是 b。

#### (b) `split` 函数（3 分）

```cpp
void split(int total, int &hours, int &minutes) {
    hours = total / 60;       // 整数除法，135 / 60 = 2
    minutes = total % 60;     // 余数，135 % 60 = 15
}

int main() {
    int h, m;
    split(135, h, m);
    cout << h << " " << m << endl;   // 2 15
    return 0;
}
```

**思路**：一个 `return` 只能返回一个值；要带回两个结果，用引用参数。`total` 只读，传值即可。

**常见错误**：

- 写成 `void split(int total, int hours, int minutes)` → 改的是副本，`h`/`m` 不变。
- 调用写 `split(135, &h, &m)` → 引用参数调用不加 `&`。
- 用 `total / 60.0` 得到 `2.25` 再赋给 `int`，或把 `%` 写成 `/`。
- 忘记 `hours`/`minutes` 是输出参数，函数里没赋值。

#### (c) 栈输出（1 分）

```text
7 2 5
```

过程：

| 操作 | 栈内容（底 → 顶） |
|---|---|
| `push(5)` | 5 |
| `push(8)` | 5, 8 |
| `pop()` | 5（8 被弹出） |
| `push(2)` | 5, 2 |
| `push(7)` | 5, 2, 7 |
| 全部 pop | 7, 2, 5 |

**常见错误**：把栈当成队列（FIFO），答 `5 2 7`；忘记 `pop()` 已经删掉了 8。

---

### Q3（6 分）递归、查找与回溯

> 真实考试 Q3 **不要求你设计全新的递归程序**；重点是读懂递归、数比较次数、解释回溯为什么不会死循环。

**(a)（2 分）** 写出 `factorial(4)` 的返回值，并画出/写出调用链（从 `factorial(4)` 到 base case，再回到结果）。函数如下：

```cpp
int factorial(int x) {
    if (x == 0) return 1;
    int result = x * factorial(x - 1);
    return result;
}
```

**(b)（3 分）** 有序数组：

```text
id = [12, 25, 31, 47, 52, 68, 79, 90]
```

要查找 `79`。

1. 用线性查找，从下标 0 开始，需要比较多少次？写出比较过的元素。
2. 用二分查找（`first = 0, last = 7`，`middle = (first + last) / 2`），需要比较多少次？写出每次的 `middle` 和对应的值。

**(c)（1 分）** 洞穴探险程序用递归 `findpath(here, last)` 找从 0 到 2 的路径。洞穴连接如下：

```text
0 号洞穴的门通向：4, 1
1 号洞穴的门通向：0
2 号洞穴：目标，没有门
3 号洞穴的门通向：0
4 号洞穴的门通向：3, 0
```

版本 1 没有 `marked`，程序从 0 出发会无限循环。写出它循环的路径，并说明版本 2 应该在哪一步检查/设置 `marked` 才能避免。

---

### Q3 答案与解析（递归、查找、回溯，6 分）

**逐步解析（按考场顺序）**

1. **递归展开**：`factorial(4) = 4 * factorial(3) = 4 * 3 * factorial(2) = ... = 4*3*2*1*factorial(0)`；base case `0! = 1`。
2. **回代**：0→1→1→2→6→24；调用链是 4→3→2→1→0，共 5 次调用。
3. **线性查找**：从 12 开始逐个比较，数到 79 是第 7 个元素，所以 7 次。
4. **二分查找**：每次写 `first/last/middle`；mid=3(47) → mid=5(68) → mid=6(79)，共 3 次。
5. **回溯**：按门顺序走 `0→4→3→0`，发现回到 0，说明缺 `marked`；修正是进入时检查、标记，再递归门。

#### (a) `factorial(4)`（2 分）

```text
factorial(4) = 4 * factorial(3)
             = 4 * 3 * factorial(2)
             = 4 * 3 * 2 * factorial(1)
             = 4 * 3 * 2 * 1 * factorial(0)
             = 4 * 3 * 2 * 1 * 1
             = 24
```

调用链（去程）：`4 → 3 → 2 → 1 → 0`；到 `0` 时 base case 返回 1，再逐层回代：`1 → 1 → 2 → 6 → 24`。

**常见错误**：

- 把 `factorial(0)` 写成 0（应该是 1）。
- 漏掉 base case，导致无限递归/栈溢出。
- 写成 `x * factorial(x)`（参数没减 1）。
- 只写结果 24，不写调用链，丢掉过程分。

#### (b) 比较次数（3 分）

**线性查找**：

```text
比较 12（第 1 次）→ 25（2）→ 31（3）→ 47（4）→ 52（5）→ 68（6）→ 79（7，找到）
```

共 **7 次**。

**二分查找**：

| 步骤 | first | last | middle | id[middle] | 比较结果 |
|---|---:|---:|---:|---:|---|
| 1 | 0 | 7 | 3 | 47 | 79 > 47，去右半 |
| 2 | 4 | 7 | 5 | 68 | 79 > 68，去右半 |
| 3 | 6 | 7 | 6 | 79 | 相等，找到 |

共 **3 次**。

**思路**：线性查找从第一个开始一个一个比；二分查找每次取 `(first+last)/2`，根据大小砍掉一半。注意 `middle` 是**下标**，不是值。

**常见错误**：

- 二分查找前没确认数组有序（本题已给有序）。
- `middle` 用 `(first+last)/2.0` 得到小数。
- 比较次数多数一次（把“最后判断 first > last”也算成比较）。
- 线性查找从 1 开始数下标，但比较次数仍是 7 次。

#### (c) 洞穴无限循环（1 分）

版本 1 的路径：

```text
0 → 4 → 3 → 0 → 4 → 3 → 0 → ...
```

原因：0 号洞穴的第一扇门通向 4，4 的第一扇门通向 3，3 的门又回到 0；程序没有“来过”的记录，于是一直重复。目标 2 根本不在这个连通分量里，所以永远到不了。

版本 2 的做法：

- 在 `findpath(here, last)` 的**开头**，先 `if (getmark(here)) return false;`；
- 否则 `setmark(here, true);`；
- 然后再遍历这扇门的所有出口，递归调用 `findpath(...)`；
- 这样第二次回到 0 时会发现 `marked` 为真，立刻返回 `false`，不再绕圈。

**常见错误**：

- 把 `setmark` 放在 for 循环之后 → 还没标记就递归，仍然死循环。
- 找到目标后才标记 → 对避免循环没有帮助。
- 把 `marked` 当成“找到路径”的标记，而不是“已访问”的标记。

---

### Q4（6 分）图形与 PPM

> 真实考试 Q4 **不要求你设计全新的图像**；更可能是给出图形/代码，让你补全、解释或改错。本题用课程里的国旗练习训练“边界 + 循环 + PPM 头”。

**(a)（3 分）** 用 `pixel_class picture[300][200];` 画意大利国旗：三条**竖**条，从左到右绿、白、红，宽度各 100 像素。颜色：

```text
绿 (0, 146, 70)
白 (255, 255, 255)
红 (206, 43, 55)
```

写出填充像素的循环代码（只写循环部分，不用写完整的 `main`）。

**(b)（1 分）** 写出这个 300×200 图像的 PPM（P3）文件头 4 行（文件名用 `Italy.ppm`）。

**(c)（1 分）** 为什么写文件时通常让 `y` 在外层、`x` 在内层？如果反过来会怎样？

**(d)（1 分）** `pixel_class::datatofile` 的参数为什么必须写成 `fstream & ppmfile`，而不能写成 `fstream ppmfile`？

---

### Q4 答案与解析（图形，6 分）

**逐步解析（按考场顺序）**

1. **定尺寸和分块**：300 宽三等分，x=0..99 绿、100..199 白、200..299 红；y=0..199。
2. **写循环**：y 外层、x 内层；每一段用 `picture[x][y].loaddata(R,G,B)`，颜色顺序 R、G、B。
3. **PPM 头**：`P3`、`# Italy.ppm`、`300 200`、`256`；第 3 行先宽后高，不能反。
4. **行优先**：PPM 一行一行写，所以 y 外 x 内；反过来会转置/错位。
5. **文件流**：`fstream` 不能复制，`datatofile` 必须用 `fstream &`。

#### (a) 画意大利国旗（3 分）

```cpp
int x, y;
for (y = 0; y < 200; y++) {
    for (x = 0; x < 100; x++) {
        picture[x][y].loaddata(0, 146, 70);       // 绿
    }
    for (x = 100; x < 200; x++) {
        picture[x][y].loaddata(255, 255, 255);    // 白
    }
    for (x = 200; x < 300; x++) {
        picture[x][y].loaddata(206, 43, 55);      // 红
    }
}
```

**思路**：宽度 300 三等分，每份 100；对每一行 y，依次填三段 x。外层 y、内层 x，保证一行一行写。

**常见错误**：

- 边界写成 `x <= 100`，导致绿色 101 像素、三块重叠。
- 把颜色顺序写反（意大利是绿白红，从左到右）。
- `picture[x][y]` 写成 `picture[y][x]`（数组第二维只有 200，x 到 299 会越界）。
- 忘记 `loaddata` 的三个参数顺序是 R、G、B。

#### (b) PPM 头（1 分）

```text
P3
# Italy.ppm
300 200
256
```

**注意**：第 4 行课程写 `256`（灰度级数），不是 `255`；第 3 行是“宽 高”，不是“高 宽”。

**常见错误**：写成 `P6`（二进制格式）；写 `255`；把宽高写反；忘记 `#`。

#### (c) 为什么 y 外 x 内（1 分）

PPM 要求按**行**存储：先写第 0 行从左到右的所有像素，再写第 1 行……外层固定 `y`（当前行），内层扫 `x`（这一行的列），正好一行一行输出。反过来（x 外、y 内）会先写所有行的第 0 列，再写第 1 列……图像会转置/错位。

**常见错误**：只说“习惯”或“这样比较快”，没有说到 PPM 的行优先顺序。

#### (d) 为什么 `fstream &`（1 分）

`fstream` 是文件流对象，代表一个打开的文件，**不能被复制**；按值传递既编译不过，也会变成操作一个副本，写不进原文件。用引用 `fstream &` 才能把同一个流对象传进函数，继续往同一个文件写。

**常见错误**：只说“引用比较快”；这里的关键是“流不能复制 + 要操作同一个文件”。

---

### Q5（15 分）类 + `vector` 完整程序

设计一个 `Movie` 类，保存：

- 片名 `title`（`string`，可能含空格）；
- 导演 `director`（`string`，可能含空格）；
- 上映年份 `year`（`int`）；
- 评分 `rating`（`double`，0–10）。

要求：

1. 所有数据成员 `private`；提供 `public` 的 `loaddata()`、`display()`、`getyear()`、`getrating()`。
2. `loaddata()` 从键盘读入一部电影；`display()` 输出格式：`片名 / 导演 / 年份 / 评分`。
3. `main` 中先读入电影数量 `n`，再用 `vector<Movie>` 保存 `n` 部电影。
4. 输出所有 **2015 年之后（`year > 2015`）** 的电影。
5. 计算并输出所有电影的平均评分；如果 `n == 0`，输出 `No movies.`，不要除以 0。
6. 写完整程序（包括 `#include`、类定义、成员函数定义、`main`）。

**评分点（15 分）**：类定义 4 分；成员函数 4 分；`vector` 与输入 3 分；筛选与平均 3 分；输出与边界 1 分。

---

### Q5 答案与解析（类 + `vector`，15 分）

**逐步解析（按考场顺序）**

1. **设计类**：Movie 四个 private 数据（title/director/year/rating）；public 方法 `loaddata()`、`display()`、`getyear()`、`getrating()`。
2. **读数量**：`cin >> n` 后要 `getchar()` 清掉换行，否则第一次 `getline(cin, title)` 会读到空行。
3. **读每部电影**：title/director 可能含空格，用 `getline`；year/rating 用 `cin >>`；最后再 `getchar()`。
4. **存 vector**：每读完一部，`movies.push_back(temp)`；不要用 `movies[i] = temp` 访问还不存在的元素。
5. **处理**：遍历判断 `year > 2015`；累加 rating；`movies.size() > 0` 时才做除法。
6. **检查**：类外定义有 `Movie::`；类定义末尾有 `;`；`#include <vector>` 和 `<string>` 都在；main 不直接访问 private 数据。

#### 完整参考程序

```cpp
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Movie {
private:
    string title;
    string director;
    int year;
    double rating;
public:
    void loaddata();
    void display();
    int getyear() { return year; }
    double getrating() { return rating; }
};

void Movie::loaddata() {
    cout << "Title: ";
    getline(cin, title);
    cout << "Director: ";
    getline(cin, director);
    cout << "Year: ";
    cin >> year;
    cout << "Rating: ";
    cin >> rating;
    getchar();              // 吃掉 rating 后面的换行，供下一部电影的 getline
}

void Movie::display() {
    cout << title << " / " << director << " / "
         << year << " / " << rating << endl;
}

int main() {
    int n, i;
    double total = 0.0;
    vector<Movie> movies;
    Movie temp;

    cout << "How many movies? ";
    cin >> n;
    getchar();              // 吃掉 n 后面的换行，否则第一部片名读到空行

    for (i = 0; i < n; i++) {
        temp.loaddata();
        movies.push_back(temp);
    }

    cout << "Movies after 2015:" << endl;
    for (i = 0; i < (int)movies.size(); i++) {
        if (movies[i].getyear() > 2015) {
            movies[i].display();
        }
    }

    for (i = 0; i < (int)movies.size(); i++) {
        total = total + movies[i].getrating();
    }

    if (movies.size() > 0) {
        cout << "Average rating: " << total / movies.size() << endl;
    } else {
        cout << "No movies." << endl;
    }

    return 0;
}
```

#### 逐段解释

1. **类定义**：数据全 `private`，方法全 `public`；短 getter 写在类内，长方法在类外用 `Movie::` 定义。
2. **`loaddata`**：片名/导演可能含空格，必须 `getline`；年份/评分是数字，用 `cin >>`；数字读完用 `getchar()` 清掉行尾换行。
3. **`main` 输入数量**：`cin >> n` 后也要 `getchar()`，否则第一次 `getline(cin, title)` 会读到空行。
4. **`vector`**：`push_back(temp)` 把一部电影加到末尾；`movies.size()` 是当前数量。
5. **筛选**：`getyear() > 2015`；注意是“之后”，不包含 2015。
6. **平均**：先累加 `rating`，再除以 `size()`；`n == 0` 时不能除，输出 `No movies.`。

#### 示例运行

```text
How many movies? 3
Title: Inception
Director: Christopher Nolan
Year: 2010
Rating: 8.8
Title: Dune
Director: Denis Villeneuve
Year: 2021
Rating: 8.0
Title: Arrival
Director: Denis Villeneuve
Year: 2016
Rating: 7.9
Movies after 2015:
Dune / Denis Villeneuve / 2021 / 8
Arrival / Denis Villeneuve / 2016 / 7.9
Average rating: 8.23333
```

（`8.0` 默认可能显示成 `8`，不影响正确性；如果题目要求两位小数，再用 `fixed << setprecision(2)`。）

#### 评分点拆解（15 分）

| 评分点 | 分值 | 你要做到 |
|---|---:|---|
| 类定义：4 个 private 数据 + 4 个 public 方法 | 4 | 分号、类型、访问权限都对 |
| `loaddata` / `display` / getter 实现 | 4 | `Movie::`、`getline`、`getchar`、输出格式 |
| `vector<Movie>` + 输入循环 | 3 | 声明、`push_back`、读 n 部 |
| 筛选 `year > 2015` + 平均分 | 3 | 条件、累加、除以数量 |
| 边界 `n == 0` + 输出 | 1 | 不除零，输出 `No movies.` |

#### 常见错误

- `cin >> n;` 后直接 `getline` → 第一部片名是空行。
- `vector<Movie> movies; movies[0] = temp;` → 下标 0 还不存在，运行时错误；要 `push_back`。
- `for (i = 0; i <= movies.size(); i++)` → 越界；`size()` 是数量，不是最大下标。
- `total / n` 但 `n` 是 0 → 除零。
- 类外定义写 `void loaddata()`，漏 `Movie::`。
- `main` 里写 `movies[i].title` → private 访问错误；用 `display()`/getter。
- 类定义末尾漏 `;`。
- 忘记 `#include <vector>` 或 `#include <string>`。

---

### Q6（10 分）找出 5 个错误

下面程序应该读入 **3 名球员** 并显示他们。程序中有 **5 个错误**（编译错误或逻辑错误），每个错误 2 分。

```cpp
#include <iostream>
#include <string>
#include <list>
using namespace std;

class player_class {
private:
    string name;
    int scores;
public:
    void loaddata();
    void display();
};

void loaddata() {
    cout << "Name: ";
    getline(cin, name);
    cout << "Score: ";
    cin >> scores;
    getchar();
}

void player_class::display() {
    cout << name << " " << score << endl;
}

void displaylist(list<player_class> l) {
    list<player_class>::iterator ptr;
    for (ptr = l.begin(); ptr <= l.end(); ptr++) {
        ptr.display();
    }
}

int main() {
    list<player_class> l;
    player_class temp;
    int i;
    for (i = 0; i <= 3; i++) {
        temp.loaddata();
        l.push_back(temp);
    }
    displaylist(l);
    return 0;
}
```

对每个错误写出：

1. 出错的那一行/语句；
2. 为什么错（编译错还是逻辑错）；
3. 改正后的代码。

> 注意：`displaylist` 按值传 `list` 效率不高，但**不是**题目要的 5 个错误之一；不要把它当成错误来凑数。

---

### Q6 答案与解析（找错，10 分）

**逐步解析（按考场顺序）**

1. **语法扫**：类外定义 `loaddata` 没写 `player_class::`，会被当成普通全局函数，也不能访问 private 数据。
2. **变量名扫**：`cout << name << " " << score` 里的 `score` 应为 `scores`。
3. **迭代器扫**：`ptr <= l.end()` 应改成 `ptr != l.end()`；`ptr.display()` 应改成 `ptr->display()`。
4. **循环边界扫**：题目要 3 名球员，`i <= 3` 会跑 4 次，应改成 `i < 3`。
5. **答题格式**：每个错误写“哪一行 + 编译错/逻辑错 + 为什么 + 改正”，不要拿“按值传 list 效率低”来凑数。

5 个错误如下（每个 2 分：指出 1 分，改正 1 分；说明原因也建议写，保险）。

| # | 出错语句 | 错误类型 | 为什么错 | 改正 |
|---|---|---|---|---|
| 1 | `void loaddata() {` | 编译错 | 这是类外定义，没写 `player_class::`，编译器不认为它是成员函数；而且它访问 private 的 `name`/`scores` 会失败 | `void player_class::loaddata() {` |
| 2 | `cout << name << " " << score << endl;` | 编译错 | 成员变量叫 `scores`，`score` 未定义 | `cout << name << " " << scores << endl;` |
| 3 | `for (ptr = l.begin(); ptr <= l.end(); ptr++)` | 编译错/逻辑错 | `end()` 是“最后一个元素的下一个位置”，不能解引用；`list` 迭代器也不支持 `<=`，应该用 `!=` | `for (ptr = l.begin(); ptr != l.end(); ptr++)` |
| 4 | `ptr.display();` | 编译错 | `ptr` 是迭代器，行为像指针，要用 `->` 调用成员函数 | `ptr->display();` |
| 5 | `for (i = 0; i <= 3; i++)` | 逻辑错 | 题目要求 3 名球员，`i <= 3` 会循环 4 次（0、1、2、3） | `for (i = 0; i < 3; i++)` |

**每个错误的“为什么”可以这样写**：

1. **缺 `类名::`**：类内只是声明；类外定义必须让编译器知道它属于哪个类。`void loaddata()` 会被当成一个普通全局函数，不能访问 `player_class` 的 private 成员。
2. **拼写**：`score` 与 `scores` 是两个不同的名字；编译器找不到 `score`。
3. **`end()` 的语义**：`end()` 指向尾后，循环条件应是 `ptr != l.end()`；`<=` 还会试图访问尾后位置，未定义行为。STL `list` 迭代器只支持 `==`/`!=`，不支持 `<`/`<=`。
4. **`.` vs `->`**：`ptr` 不是对象，是迭代器（类似指针）；`ptr->display()` 等价于 `(*ptr).display()`。
5. **循环边界**：`i = 0, 1, 2, 3` 共 4 次；要 3 次应写 `i < 3`。

**常见错误（你答题时）**：

- 把 `displaylist(list<player_class> l)` 按值传参当成错误 → 它效率低，但不是题目要的 5 个错误；写进去可能浪费名额。
- 把 `using namespace std;`、没写 `return 0` 当成错误 → 不是。
- 把 `ptr++` 改成 `ptr += 1` → 对 `list` 迭代器不合法，越改越错。
- 只写“错了”，不写“为什么”和“怎么改” → 只能拿一半分。
- 多数或少数错误 → 题目说 5 个，就写 5 个；多写通常不额外得分，还可能把对的改错。

---
