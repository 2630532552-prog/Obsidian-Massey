# 159.102 Quiz 2 最终全考点复习（一册版）

> **用途**：考前一天/考前一晚只看这一份。覆盖 Week 5–11 的考试范围、六道题的全部考点、模板、易错点和考场策略。  
> **依据**：`quiz2/Preparing for Final Exam.pdf` + Week5–11 讲义、课堂笔记、workshop、示例代码。  
> **说明**：这不是押题卷；它把“考试说明要求你会的内容”压缩成一册。真正上考场能否通过，取决于你能不能**独立写出 Q5/Q6 的代码**、**独立跟踪 Q1**、**独立数清 Q3 的比较次数**。这份资料的目标是：**看完后每个考点都有话可写、有模板可套**。

---

## 0. 考试说明与得分策略

### 0.1 官方信息

| 项目 | 内容 |
|---|---|
| 时间 | **2026 年 12 月 4 日（周五）14:30–17:30**，3 小时 |
| 形式 | **闭卷、线下监考、机房电脑**；没有互联网、没有外部软件、**没有 IDE** |
| 范围 | **Week 5 – Week 11**；Week 12 不考 |
| 总分 | **50 分**，占课程总评 **40%** |
| 及格 | 课程总评 **≥ 50%**（Quiz2 只是其中 40%） |
| 六题 | Q1 6；Q2 7；Q3 6；Q4 6；Q5 15；Q6 10 |
| 答题 | 下载 `159102-FinalExam-2026.pdf` 和 `159102-answer-sheet.txt`；答案写进 answer sheet；文件名改成 **[Massey ID]-[Full Name].txt**；最后上传 |
| 必带 | 学生证、笔；不用带笔记本电脑；草稿纸会发并收回；计算器允许但可能用不上 |

### 0.2 六题地图

| 题 | 分值 | 对应周 | 考什么 | 目标分 |
|---|---:|---|---|---:|
| Q1 | 6 | Week5 | MASSEY 机器码：读、跟踪、写 | 5 |
| Q2 | 7 | Week6 + Week10 栈 | 指针、引用、栈 | 6 |
| Q3 | 6 | Week8 | 递归、线性/二分查找、回溯 | 5 |
| Q4 | 6 | Week9 | 像素、RGB、PPM、命令行 | 5 |
| Q5 | 15 | Week7 + Week10 | 类设计 + vector + 完整程序 | 11 |
| Q6 | 10 | Week7 + Week11 | 类 + 链表，找 5 个错误 | 7 |
| — | 50 | — | — | **39 左右** |

> **通过策略**：Q1–Q4 共 25 分，尽量拿 20+；Q5 拿 10+；Q6 拿 6+。这样 Quiz2 约 36–40/50。课程总评还要看 A1/A2/A3/Quiz1，但 Quiz2 拿稳，通过概率就大很多。
>
> **不要**：Q1 死磕 20 分钟、Q5 只剩 10 分钟。Q5/Q6 共 25 分，是半张卷子。

### 0.3 180 分钟时间表

| 时间 | 做什么 |
|---|---|
| 0–5 | 通读全卷，确认题号/分值 |
| 5–25 | Q1 MASSEY |
| 25–50 | Q2 指针/引用/栈 |
| 50–70 | Q3 递归/查找/回溯 |
| 70–90 | Q4 图形 |
| 90–140 | **Q5 完整程序（必须 50 分钟）** |
| 140–175 | Q6 找错 |
| 175–180 | 检查 answer sheet 文件名、补空白、查分号 |

### 0.4 没有 IDE 意味着什么

- 不能编译、不能运行、不能自动补全。
- 代码要**手写**：分号、花括号、`#include`、`using namespace std;` 都要自己写。
- 平时练习要**在纸上/记事本里写**，不要依赖 VS Code。
- Q1 的 PC/IR/寄存器跟踪要**手画表**；Q3 的比较次数要**手画 middle 表**。

---

## 1. Q1：MASSEY 机器（6 分）

### 1.1 机器模型

| 部件 | 规则 |
|---|---|
| 寄存器 | 16 个：`R0`–`RF`，每个 16 位 |
| 内存 | 256 个单元：地址 `00`–`FF`，每个 16 位 |
| PC | 下一条指令地址；普通指令后 `PC++` |
| IR | 当前指令（16 位） |
| 指令 | 16 位 = 4 个十六进制数字；第 1 位 opcode，后 3 位操作数 |

**指令格式**：

```text
instruction = opcode (1 hex digit) + operands (3 hex digits)
```

### 1.2 13 条指令（必须看到就会拆）

| 机器码 | 汇编 | 公式 | 说明 |
|---|---|---|---|
| `1xYZ` | `LOAD Rx, YZ` | `Rx = YZ` | 立即数，YZ 只有 8 位（00–FF） |
| `20xy` | `LOAD Rx, Ry` | `Rx = Ry` | 第 2 位固定是 0 |
| `3xYZ` | `LOAD Rx, [YZ]` | `Rx = M[YZ]` | 从内存读 |
| `4xYZ` | `STORE Rx, [YZ]` | `M[YZ] = Rx` | 写进内存 |
| `6xyz` | `Rx = Ry + Rz` | `Rx = (Ry + Rz) & 0xFFFF` | 16 位二补码加法 |
| `70x0` | `NEGATE Rx` | `Rx = (~Rx + 1) & 0xFFFF` | 取负；第 3 位才是 x |
| `8xYZ` | `SHIFT Rx RIGHT YZ` | `Rx = Rx >> YZ` | 右移 YZ 位 |
| `9xYZ` | `SHIFT Rx LEFT YZ` | `Rx = (Rx << YZ) & 0xFFFF` | 左移 YZ 位 |
| `Axyz` | `Rx = Ry AND Rz` | `Rx = Ry & Rz` | 按位与 |
| `Bxyz` | `Rx = Ry OR Rz` | `Rx = Ry \| Rz` | 按位或 |
| `Cxyz` | `Rx = Ry XOR Rz` | `Rx = Ry ^ Rz` | 按位异或 |
| `DxYZ` | `JUMP [YZ] IF Rx=R0` | `if (Rx == R0) PC = YZ; else PC++` | 只能判“等于” |
| `E000` | `HALT` | 停机 | 程序结束 |

**记忆分组**：

```text
1 立即数 | 2 寄存器复制 | 3 读内存 | 4 写内存
6 加 | 7 取负 | 8 右移 | 9 左移
A AND | B OR | C XOR | D 条件跳转 | E 停机
```

### 1.3 二补码与数制

```text
16 位有符号范围：-32768 .. 32767
16 位无符号范围：0 .. 65535

-x = (~x + 1) & 0xFFFF
0xFFFF = -1
0x8000 = -32768（符号位）
```

判断负数：

```text
x 是负数  ⇔  (x & 0x8000) != 0
x 非负    ⇔  (x & 0x8000) == 0
```

大于 8 位的常数：

```text
0x1234 = (0x12 << 8) + 0x34
LOAD R1, 12
SHIFT R1 LEFT 8
LOAD R2, 34
R1 = R1 + R2
```

### 1.4 算术模板

**加法**：

```text
00 3508   LOAD R5, [08]
01 3609   LOAD R6, [09]
02 6056   R0 = R5 + R6
03 400A   STORE R0, [0A]
04 E000   HALT
```

**减法（没有 SUB）**：

```text
x - y = x + (-y)
先 NEGATE 再 ADD
```

例：

```text
00 11FC   LOAD R1, FC      ; 252
01 1211   LOAD R2, 11      ; 17
02 7020   NEGATE R2        ; -17 = FFEF
03 6012   R0 = R1 + R2     ; 00EB
04 4007   STORE R0, [07]
05 E000   HALT
```

**乘法（没有 MUL）**：

```text
P = 0
while (b != 0) {
    if (b & 1) P = P + a;
    a = a << 1;
    b = b >> 1;
}
```

机器码模式：

```text
R3 = 0
loop:
  R4 = R2 AND R5        ; 取 b 最右位（R5=1）
  if (R4 == R0) skip
  R3 = R3 + R1
skip:
  R1 = R1 << 1
  R2 = R2 >> 1
  if (R2 == R0) end
  goto loop
end:
  HALT
```

### 1.5 条件与循环

**比较公式**（设 `d = x - y`，假设不溢出）：

| C++ 条件 | 机器判断 |
|---|---|
| `x == y` | `d == 0` |
| `x != y` | `d != 0` |
| `x >= y` | `(d & 0x8000) == 0` |
| `x < y` | `(d & 0x8000) != 0` |
| `x > y` | `d != 0` 且 `(d & 0x8000) == 0` |
| `x <= y` | `d == 0` 或 `(d & 0x8000) != 0` |

**IF-ELSE 结构**：

```text
算 d = x - y
mask = 0x8000
if ((d & mask) == 0) goto true_branch
false_branch:
  ...
  goto end
true_branch:
  ...
end:
```

> 无条件跳转：`D0YZ`（R0 和 R0 永远相等）。

**循环结构**：

```text
R0 = 0
R1 = 计数器 / 累加器
loop:
  ... 循环体 ...
  if (R1 == R0) goto end
  goto loop
end:
  HALT
```

### 1.6 跟踪题写法

| 执行地址 | 指令 | 动作 | 执行后关键值 |
|---|---|---|---|
| 00 | `...` | `R1 = ...` | R1 = ... |
| 01 | `...` | `...` | ... |

步骤：

1. 从 PC=00 开始，`IR = M[PC]`。
2. 拆 opcode/操作数。
3. 普通指令 `PC++`；`D` 指令看 `Rx == R0`。
4. 更新寄存器/内存；注意 16 位截断。
5. 遇到 `E000` 停；答案写 4 位十六进制。

**小例子**：

```text
00 1106   R1 = 6
01 1402   R4 = 2
02 6314   R3 = R1 + R4 = 8
03 4308   M[08] = 8
04 8301   R3 = R3 >> 1 = 4
05 4309   M[09] = 4
06 E000
```

结果：R3=0004，M[08]=0008，M[09]=0004。

### 1.7 优化、汇编、编译器

| 概念 | 规则 |
|---|---|
| 优化 | 删除冗余指令，程序更小更快 |
| 典型冗余 | `STORE R1,[65]` 后马上 `LOAD R1,[65]`，LOAD 可删 |
| 汇编 | 1 条汇编 ↔ 1 条机器指令 |
| 汇编器 | 汇编 → 机器码 |
| 编译器 | 高级语言 → 机器码 + 优化 |
| 机器码特点 | 可改自己的指令；数据/指令都是二进制 |

### 1.8 Q1 易错清单

- `1xYZ` 立即数 vs `3xYZ` 访存。
- `20xy` 第 2 位固定 0。
- **`7030` 才是 R3 取负**，`7300` 不是。
- `DxYZ` 和 **R0** 比，不是和 0 比。
- `9008` 是左移 8 **位**。
- 数据不要放在 PC 会执行到的地址。
- 末尾要有 `E000`。
- 16 位会截断：`0xFFFF + 1 = 0x0000`。

---

## 2. Q2：指针、引用、栈（7 分）

### 2.1 三个符号

```text
&x       取地址
*p       解引用（取地址里的值）
p->m     指针调用成员，等价于 (*p).m
```

核心恒等式：

```text
*(&x) == x
p == &x  ⇒  *p == x
```

### 2.2 声明陷阱

```cpp
int *p1, *p2;   // p1、p2 都是指针
int* p1, p2;    // p1 是指针，p2 是普通 int
```

`p = &x;` 之后 `*p` 就是 x；`*p = 12;` 等价于 `x = 12`。

`NULL` 指针不能解引用：

```cpp
int *p = NULL;
// *p  // 错
if (p == NULL) { /* 处理 */ }
```

### 2.3 三种传参（必考）

| 方式 | 函数参数 | 调用 | 能否改 main |
|---|---|---|---|
| 传值 | `void f(int x)` | `f(a)` | 不能（副本） |
| 传指针 | `void f(int *p)` | `f(&a)` | 能（`*p` 改） |
| 传引用 | `void f(int &r)` | `f(a)` | 能（`r` 是别名） |

**swap 三版**：

```cpp
// 1) 传值：不工作
void swop(int x, int y) { int t=x; x=y; y=t; }

// 2) 传指针：工作
void swop(int *p1, int *p2) { int t=*p1; *p1=*p2; *p2=t; }
// 调用 swop(&a, &b);

// 3) 传引用：工作
void swop(int &x, int &y) { int t=x; x=y; y=t; }
// 调用 swop(a, b);
```

引用本质也是指针，只是语法隐藏了 `*` 和 `&`。

### 2.4 指针与类、new/delete

```cpp
date_class d;
date_class *p = &d;
p->setdate(1, 1, 2018);   // 对象指针用 ->
d.displaydate();
```

```cpp
date_class *p = new date_class;  // 动态分配
p->setdate(14, 7, 1789);
delete p;                        // 释放
```

- 对象用 `.`；对象指针用 `->`。
- `new` 配 `delete`；`new[]` 配 `delete[]`。
- `new` 后不 `delete` = 内存泄漏。
- 传对象会复制整个对象；传指针只复制地址，通常更快。

### 2.5 栈（LIFO）

| 方法 | 作用 | 注意 |
|---|---|---|
| `push(x)` | 压栈 | 新元素成为 top |
| `pop()` | 删除栈顶 | **不返回**值 |
| `top()` | 读栈顶 | **不删除** |
| `empty()` | 是否为空 | `while (!s.empty())` |
| `size()` | 个数 | |

**倒序输出**：

```cpp
while (!s.empty()) {
    cout << s.top() << ", ";
    s.pop();
}
```

输入 `A,B,C` → 输出 `C,B,A`。

**十进制转二进制**：

```cpp
while (num > 0) {
    digits.push(num % 2);
    num = num / 2;
}
while (!digits.empty()) {
    cout << digits.top();
    digits.pop();
}
```

**自己用数组实现栈**：

```cpp
class stack_class {
private:
    int total;       // 个数，也是下一个空位
    int items[1000];
public:
    void push(int x);
    void pop();
    int top();
    bool empty();
};

void stack_class::push(int x) { items[total] = x; total++; }
void stack_class::pop() { total--; }
int stack_class::top() { return items[total - 1]; }
bool stack_class::empty() { return total == 0; }
```

> 局部对象要把 `total` 初始化为 0；全局对象会自动为 0。

### 2.6 Q2 易错

- `int* p1, p2;` 只有 p1 是指针。
- `ptr = 3;` 错。
- 解引用 `NULL`/野指针。
- 引用参数调用不要写 `&a`；指针参数要写 `&a`。
- 栈当队列，输出顺序反了。
- `pop()` 以为会返回值。
- `top()` 后忘记 `pop()`，死循环。

---

## 3. Q3：递归、查找、回溯（6 分）

### 3.1 递归三件套

```text
base case（什么时候停）
recursive case（把问题变小）
参数必须向 base case 靠近
```

**factorial**：

```cpp
int factorial(int x) {
    if (x == 0) return 1;          // base
    return x * factorial(x - 1);   // recursive
}
```

`factorial(3)`：`3 → 2 → 1 → 0`，回代 `1 → 1 → 2 → 6`。

> 没有 base case → 无限递归 → **stack overflow**。阶乘增长快，`int` 会溢出；考试重点答“溢出，结果错误”。

### 3.2 线性查找

```cpp
int linearsearch(int first, int last, int search) {
    int index = -1;
    for (int i = first; i <= last; i++) {
        if (search == id[i]) index = i;   // 课程代码没有 break
    }
    return index;
}
```

- 数据不必排序。
- 最坏 O(N)。
- 课程代码没有 `break`：重复值返回最后一个；严格按代码会扫完整个区间。
- 题目只问“找到要几次”时，通常按“找到就停”计数。

### 3.3 二分查找

**前提：数据必须已排序。**

```cpp
int binarysearch(int first, int last, int search) {
    if (first > last) return -1;        // base：找不到
    int middle = (first + last) / 2;
    if (search == id[middle]) return middle;
    if (search > id[middle])
        return binarysearch(middle + 1, last, search);
    return binarysearch(first, middle - 1, search);
}
```

- `middle` 是**下标**，整数除法向下取整。
- O(log N)；最坏比较约 `⌊log₂N⌋ + 1`。
- 数比较次数：画 `first/last/middle` 表，每次 `==` 算一次。

**例子**：`1..8` 查 `6`：

| 步骤 | first | last | middle | 值 | 结果 |
|---|---:|---:|---:|---:|---|
| 1 | 0 | 7 | 3 | 4 | 6 > 4 → 右半 |
| 2 | 4 | 7 | 5 | 6 | 找到 |

线性 6 次（找到就停）；二分 2 次。

### 3.4 回溯（Backtracking）

```text
findpath(here, last):
    if here == last: return true
    if marked[here]: return false
    marked[here] = true
    for each door c:
        if findpath(c, last): return true
    return false
```

三件事：

1. `cave_class` 加 `bool marked` + `getmark/setmark`。
2. 开始 `removeallmarks()`。
3. 进入时先检查，再标记，然后递归门。

> `setmark` 放在循环之后 = 还没标记就递归，仍会绕圈。

### 3.5 Q3 易错

- 忘记 base case，或 `x==1` / `x==0` 写错。
- 二分用于未排序数组。
- `middle` 用浮点。
- 只数循环轮数，不数每次 `==`。
- 回溯只加 `marked` 不检查，或忘记清空。

---

## 4. Q4：图形、PPM 与命令行（6 分）

### 4.1 像素与 RGB

```text
像素数 = width × height
每像素 3 字节（R,G,B 各 1 字节，0–255）
图像字节数 = width × height × 3
```

- 坐标：x 向右，y **向下**。
- 黑 `(0,0,0)`，白 `(255,255,255)`，红 `(255,0,0)`，绿 `(0,255,0)`，蓝 `(0,0,255)`，青 `(0,255,255)`，黄 `(255,255,0)`，紫 `(153,51,255)`，橙 `(255,153,0)`。

### 4.2 PPM（P3）格式

```text
P3
# image.ppm
500 250
256
255 153 0  255 153 0  ...
```

| 行 | 内容 |
|---|---|
| 1 | `P3` |
| 2 | `# 文件名` |
| 3 | **宽 高**（先 x 后 y） |
| 4 | `256`（0–255 共 256 级） |
| 之后 | 每个像素 `R G B`，一行一行写 |

**写文件模板**：

```cpp
myfile << "P3\n";
myfile << "# " << filename << endl;
myfile << W << " " << H << endl;
myfile << 256 << endl;
for (int y = 0; y < H; y++) {
    for (int x = 0; x < W; x++) {
        picture[x][y].datatofile(myfile);
    }
    myfile << endl;
}
myfile.close();
```

### 4.3 pixel_class

```cpp
class pixel_class {
private:
    int red, green, blue;
public:
    void loaddata(int v1, int v2, int v3);
    void datatofile(fstream &ppmfile);
};

void pixel_class::loaddata(int v1, int v2, int v3) {
    red = v1; green = v2; blue = v3;
}

void pixel_class::datatofile(fstream &ppmfile) {
    ppmfile << red << " " << green << " " << blue << "  ";
}
```

- `picture[x][y]`：x 横向，y 纵向。
- `datatofile` 必须 `fstream &`（文件流不能复制）。
- y 外层、x 内层，每行 `endl`；反过来图像会转置。

### 4.4 画图套路

**铺底色**：

```cpp
for (y = 0; y < H; y++)
    for (x = 0; x < W; x++)
        picture[x][y].loaddata(0, 0, 255);
```

**竖线**（x 固定）：

```cpp
for (y = 0; y < H; y++)
    picture[50][y].loaddata(255, 255, 255);
```

**横线**（y 固定）：

```cpp
for (x = 0; x < W; x++)
    picture[x][10].loaddata(255, 255, 255);
```

**国旗范围**：

| 国旗 | 尺寸 | 比例 | 范围 |
|---|---|---|---|
| 爱尔兰 | 500×250 | y:x = 1:2 | 绿 x=0..166；白 167..332；橙 333..499 |
| 瑞典 | 480×300 | y:x = 5:8 | 蓝底；竖黄条 x=150..210；横黄条 y=120..180 |

> 爱尔兰橙色 PDF 写 `255,130,0`，示例代码写 `255,136,62`；题目给哪个用哪个。

### 4.5 命令行

| 命令 | 作用 |
|---|---|
| `cd folder` | 进入文件夹 |
| `cd..` | 返回上一级 |
| `dir`（Windows）/ `ls`（Mac） | 列文件 |
| `prog1` | 运行当前目录程序 |
| `system("dir")` | C++ 执行系统命令（`<cstdlib>`） |
| `system("cls")` / `system("clear")` | 清屏 |
| `dir > myfile.txt` | 输出重定向 |

> 命令行知识属于课程内容，但 159.102 不要求你必须使用。

### 4.6 Q4 易错

- PPM 第 3 行写成“高 宽”。
- `picture[x][y]` 越界。
- 忘记每行 `endl`。
- `datatofile(fstream ppmfile)` 漏 `&`。
- 颜色顺序写成 BGR。
- 把 `256` 当像素最大值（像素最大 255）。
- 先画条纹再铺底色，条纹被覆盖。

---

## 5. Q5：类 + vector 完整程序（15 分）

### 5.1 类的最小骨架

```cpp
class Item {
private:
    string name;
    int qty;
    double price;
public:
    void loaddata();
    void display();
    string getname() { return name; }
    double getprice() { return price; }
    int getqty() { return qty; }
};
```

规则：

```text
数据 private
方法 public
需要读 → get
需要写 → set
类外定义 → Item::method
类定义末尾 → };
```

### 5.2 对象、数组、指针

| 用法 | 写法 | 访问 |
|---|---|---|
| 对象 | `Item x;` | `x.display()` |
| 对象数组 | `Item a[10];` | `a[i].display()` |
| 对象指针 | `Item *p = &x;` | `p->display()` |
| 动态对象 | `p = new Item;` | `p->display()` |
| 动态数组 | `p = new Item[10];` | `p[i].display()` |

`p->m` 等价于 `(*p).m`；对象用 `.`，指针用 `->`。

### 5.3 类的组合与可移植性

```cpp
class session_class {
private:
    string day;
    int hour;
public:
    bool sametime(session_class other);
};

class course_class {
private:
    int code;
    session_class session;   // 组合
public:
    bool sametime(course_class other);
};
```

- 内层对象的 public 方法可以被外层类的方法调用：`session.sametime(...)`。
- 内层 private 数据不能直接访问；要通过 public 方法。
- **可移植性**：public 接口不变，改 private 数据/实现不影响使用这个类的程序。

### 5.4 vector

```cpp
#include <vector>
vector<int> v;
v.push_back(2);
v.push_back(4);
v.push_back(6);
cout << v.size();   // 3
cout << v[0];       // 2
v.pop_back();       // 删除 6
```

| 方法 | 作用 |
|---|---|
| `push_back(x)` | 尾部加入 |
| `pop_back()` | 删除最后一个 |
| `size()` | 元素个数 |
| `v[i]` | 下标访问（元素必须已存在） |
| `empty()` | 是否为空 |

**初始化陷阱**：

```cpp
vector<int> a(5);      // 5 个 0
vector<int> b{5};      // 1 个 5
vector<int> c(5, 12);  // 5 个 12
```

**array vs vector**：

| | array | vector |
|---|---|---|
| 大小 | 固定 | 动态 |
| 速度 | 快 | 慢一些 |
| 用法 | 简单 | 稍复杂 |
| 元素类型 | 一种 | 一种 |
| 直接访问 | `a[i]` | `v[i]` |

### 5.5 C 字符串 vs C++ `string`

**C 字符串**：

```cpp
char str[60];          // 最多 59 个字符 + '\0'
str[0] = 'H';
str[1] = 'i';
str[2] = '\0';
```

规则：

```text
以 '\0' 结尾
长度 ≤ N-1
不能 str = "Hello";
不能 if (str1 == str2)   // 比较地址，不是内容
char * 参数通常表示 C 字符串
```

遍历长度：

```cpp
int i = 0;
while (ptr[i] != '\0') i++;
```

**C++ string**：

```cpp
string s = "Hello";
cout << s.length();    // 5
s.push_back('!');      // "Hello!"
const char *p = s.c_str();
```

`open` 需要 C 字符串：

```cpp
#include <fstream>
fstream file;
string filename = "data.txt";
file.open(filename.c_str(), fstream::out);
```

### 5.6 输入：`cin >>` 与 `getline`

| 写法 | 行为 |
|---|---|
| `cin >> x;` | 读数字/单词，遇空白停止；回车留在缓冲区 |
| `getline(cin, s);` | 读一整行（可含空格） |
| `getchar();` | 读走一个字符（常用来清回车） |

```cpp
cin >> num;
getchar();          // 清掉回车
getline(cin, name); // 正确读名字
```

### 5.7 完整程序模板（背结构）

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <cstdio>
using namespace std;

class Item {
private:
    string name;
    double price;
    int qty;
public:
    void loaddata();
    void display();
    string getname() { return name; }
    double getprice() { return price; }
    int getqty() { return qty; }
};

void Item::loaddata() {
    cout << "Name: ";
    getline(cin, name);
    if (name == "END") return;
    cout << "Price: ";
    cin >> price;
    cout << "Qty: ";
    cin >> qty;
    getchar();
}

void Item::display() {
    cout << name << " / " << price << " / " << qty << endl;
}

int main() {
    vector<Item> items;
    Item temp;
    int i, count = 0;
    double total = 0;

    temp.loaddata();
    while (temp.getname() != "END") {
        items.push_back(temp);
        temp.loaddata();
    }

    int n = items.size();
    for (i = 0; i < n; i++) {
        items[i].display();
        total += items[i].getprice();
        if (items[i].getqty() > 300) count++;
    }

    if (n > 0) cout << "Average: " << total / n << endl;
    else cout << "No items." << endl;

    cout << "Count: " << count << endl;
    return 0;
}
```

### 5.8 Q5 评分点与易错

| 评分点 | 分值 | 检查 |
|---|---:|---|
| 类定义 | 4 | 数据 private、方法 public、类型正确 |
| 成员函数 | 4 | `loaddata`/`display`/getter、`Item::` |
| vector + 输入 | 3 | `#include <vector>`、`push_back`、循环 |
| 处理/输出 | 3 | 遍历、筛选、平均、条件 |
| 完整性/边界 | 1 | `n>0`、`return 0`、分号 |

易错：

- `cin >> n` 后直接 `getline` → 第一个名字空行。
- `v[i]` 在 `push_back` 之前用。
- `for (i=0; i<=v.size(); i++)` 越界。
- 平均不判断 `n==0`。
- 类外定义漏 `Item::`。
- main 直接访问 private。
- 类定义末尾漏 `;`。

---

## 6. Q6：链表找 5 个错误（10 分）

### 6.1 Node 与 listpointer

```cpp
class Node {
private:
    int value;
    Node *next;
public:
    void loaddata(int v, Node *p);
    int getvalue() { return value; }
    Node *getnext() { return next; }
    void setnext(Node *p) { next = p; }
};

Node *listpointer = NULL;
```

```text
listpointer → [10|next] → [20|next] → [30|NULL]
```

规则：

```text
每个节点 = 数据 + next
listpointer 指向第一个节点
最后节点 next = NULL
空链表：listpointer == NULL
```

### 6.2 四个操作

**前插**：

```cpp
temp = new Node;
temp->loaddata(v, listpointer);
listpointer = temp;
```

输出倒序。

**后插**：

```cpp
temp = new Node;
temp->loaddata(v, NULL);
lastnode->setnext(temp);
lastnode = temp;
```

输出同序。

**删除**：

```cpp
temp2 = temp->getnext();
previous->setnext(temp2);
delete temp;
```

删除头节点：

```cpp
listpointer = temp2;
delete temp;
```

**遍历**：

```cpp
current = listpointer;
while (current != NULL) {
    cout << current->getvalue() << ", ";
    current = current->getnext();
}
```

> **绝对不要 `current++`**：链表节点不连续。

### 6.3 完整程序骨架（前插）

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
};

void Node::loaddata(int v, Node *p) {
    value = v;
    next = p;
}

Node *listpointer = NULL;

void displaylist() {
    Node *current = listpointer;
    while (current != NULL) {
        cout << current->getvalue() << ", ";
        current = current->getnext();
    }
    cout << endl;
}

int main() {
    Node *temp;
    int values[3] = {10, 20, 30};

    for (int i = 0; i < 3; i++) {
        temp = new Node;
        temp->loaddata(values[i], listpointer);
        listpointer = temp;
    }
    displaylist();
    return 0;
}
```

输出：`30, 20, 10,`

### 6.4 STL `list`

```cpp
#include <list>
list<int> l;
l.push_back(10);
l.push_front(5);

list<int>::iterator ptr;
for (ptr = l.begin(); ptr != l.end(); ptr++) {
    cout << *ptr << ", ";
}
```

| 方法 | 作用 |
|---|---|
| `push_back` / `push_front` | 尾/头加入 |
| `pop_back` / `pop_front` | 尾/头删除 |
| `size()` | 个数 |
| `begin()` | 第一个元素 |
| `end()` | 最后一个元素**之后** |

迭代器规则：

```text
ptr++       下一个节点
ptr != end()  循环条件，不用 <=
*ptr        当前值
ptr->m      调用成员
```

### 6.5 找错“五连扫”

1. **语法**：类末尾 `};`、函数声明、分号。
2. **权限**：main 直接访问 `node->value`（private）→ 用 `getvalue()`。
3. **循环**：`i <= 3` 多跑一次；遍历是否 `current = current->getnext()`。
4. **指针**：`listpointer` 是否 `NULL`；新节点 `next` 是否设置；`->` vs `.`；`new/delete`。
5. **输入**：`cin >>` 后 `getline` 是否 `getchar()`。

### 6.6 Q6 答题格式

```text
第 X 行：____
错误类型：编译错 / 逻辑错
原因：____
改正：____
```

> 题目说 5 个就写 5 个最确定的；不要拿“按值传 list 效率低”凑数。

### 6.7 Q6 易错

- `current++` 遍历链表。
- `listpointer` 未初始化。
- 新节点 `next` 未设置，最后不是 `NULL`。
- 删除后继续用已 `delete` 的指针。
- 删除头节点忘记改 `listpointer`。
- 迭代器用 `<= end()`。
- `ptr.display()` 应为 `ptr->display()`。

---

## 7. 一页纸终极速记

### 考试数字

```text
12月4日（周五）14:30–17:30；3小时；闭卷；机房；无 IDE/网络
50分，40%；六题 6/7/6/6/15/10；课程总评 ≥50% 及格
Week5–11；Q3 不设计新递归；Q4 不设计新图
```

### MASSEY

```text
1 立即数 | 2 寄存器复制 | 3 读内存 | 4 写内存
6 加 | 7 取负 | 8 右移 | 9 左移
A AND | B OR | C XOR | D 若Rx=R0跳 | E 停
没有减/乘：减=取负+加；乘=移位相加
D 和 R0 比；永远跳 D0YZ；9008=左移8位
0xFFFF=-1；0x8000 符号位
```

### 指针/栈

```text
&x 取地址；*p 解引用；p->m=(*p).m
传值=副本；传指针/引用=能改 main
栈 LIFO；top 不删；pop 不返回
```

### 递归/查找/回溯

```text
递归必须有 base case；没有→stack overflow
线性 O(N) 不必排序；二分 O(logN) 必须排序
middle=(first+last)/2；first>last 找不到
回溯：marked + 开始清空 + 进入检查/设置
```

### PPM

```text
P3 / # 文件 / 宽 高 / 256
RGB 0–255；3 字节/像素
picture[x][y]；y 外层 x 内层；每行 endl
datatofile(fstream &)
```

### 类/vector/链表

```text
类：数据 private，方法 public；类外 Item::
vector：push_back/pop_back/size/v[i]
链表：node=value+next；listpointer；最后 next=NULL
前插：new→next=listpointer→listpointer=new
遍历：current=current->getnext()，不是 current++
```

### 最后 10 条

```text
1xYZ vs 3xYZ | D 和 R0 比 | 9008 是 8 位
int* p1,p2 | top 不删 | current++
二分要排序 | PPM 宽高 | getchar 清回车 | 平均防 0
```

---

## 8. 考前一晚 2 小时安排

| 时间 | 做什么 |
|---|---|
| 0:00–0:30 | 第 1 节 Q1 指令表 + 加减乘/IF/循环模板 |
| 0:30–0:55 | 第 2 节 Q2 三种传参 + 栈输出 |
| 0:55–1:15 | 第 3 节 Q3 递归/二分/回溯 |
| 1:15–1:35 | 第 4 节 Q4 PPM header + 双层循环 |
| 1:35–1:55 | 第 5/6 节 Q5/Q6：手写类+vector、链表前插/遍历 |
| 1:55–2:00 | 第 7 节一页纸速记 |

> 如果只有 30 分钟：只看 **Q5 模板、Q6 五连扫、第 7 节**。这三块是最大得分点。

---

## 9. 考前自测清单（能不看资料做到就打勾）

- [ ] 看到 `1106`/`3508`/`6314`/`8301`/`4308` 能立刻说出含义
- [ ] 会写 MASSEY 加法、减法、乘法骨架
- [ ] 会用 `0x8000` 判断 `x >= y`
- [ ] 会跟踪 PC/IR/寄存器/内存
- [ ] 会写三种 swap 并说出哪个能改 main
- [ ] 会用 `->` 调用对象指针
- [ ] 会写栈的 push/pop/top/empty，并能预测输出顺序
- [ ] 会写 factorial 递归并说出 base case
- [ ] 会数线性/二分比较次数（画 middle 表）
- [ ] 会解释回溯为什么需要 `marked`
- [ ] 会写 PPM 四行 header
- [ ] 会写 `picture[x][y]` 双层循环
- [ ] 会解释 `fstream &`
- [ ] 会从零写一个类（private 数据 + public 方法 + getter）
- [ ] 会用 `vector<类>` + `push_back` + 遍历
- [ ] 会处理 `getline`/`cin >>` 的换行
- [ ] 会写 Q5 完整程序（类 + vector + 平均 + 边界）
- [ ] 会写链表节点、前插、后插、删除、遍历
- [ ] 能说出 Q6 五类错误
- [ ] 知道 answer sheet 文件命名和上传

---

## 10. 资料中的小注意点

| 项目 | 说明 |
|---|---|
| Week5 Example 4 的 R3 | PDF 说明文字写 “R3=-1”，trace 写 `01`；实际 19-18=1，按 trace |
| Week5 AND 行 | `Massey Machine week5.docx` 里 AND 行的 C++ 等价写成 `Rx = Ry + Rz`；正确是 `Rx = Ry & Rz`，以 PDF 为准 |
| Week5 slides 1..10 循环 | 代码先加、后 `i++`、再判 `i==10`，实际加 1..9；含 10 要把上限设 11 |
| 线性查找 | 课程代码没有 `break`；严格按代码扫完整个区间，按“找到就停”则 index+1 |
| 爱尔兰橙 | PDF `255,130,0`，示例代码 `255,136,62`；题目给哪个用哪个 |
| PPM maxval | 课程写 `256`；标准 PPM 常用 255；考试按课程 `256` |
| `stack.cpp` | 同时有 `stack_class mystack;` 和 `stack<string> mystack;`，直接编译重复定义；用哪种注释另一种 |
| `FactorialRecursion.cpp` | base case 被注释掉，是课堂练习；正确版见 3.1 |
| `LinkedList.cpp` | `insertAfter`/`removeNode` 边界未处理完整；考试按讲义四步法并补 first/last |

---

> **最后一句**：这份册子覆盖了考试说明里的全部题目类型和 Week5–11 的核心考点。上考场先拿 Q1–Q4 的基础分，再把 50 分钟留给 Q5，最后用五连扫做 Q6。不要空题；不会的也把公式、类骨架、链表步骤写上去，拿过程分。