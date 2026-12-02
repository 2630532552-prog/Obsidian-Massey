# 159.102 Week 5–11 计算机编程：公式与用法总结

> **范围**：Week 5 MASSEY machine；Week 6 Pointers and Call by Reference；Week 7 Classes, Objects and Pointers；Week 8 Recursion, Searching and Backtracking；Week 9 Graphics and Command Prompt；Week 10 Data Structures, Vectors and Stacks；Week 11 Linked Lists。  
> **依据**：Week5–11 的 PDF 讲义、课堂笔记（`.docx`）、扩展课件（`.pptx`）、workshop 与 programming practice。  
> **文件说明**：本文件覆盖 Week 5–11；原 Week5–7 版已扩展并重命名为 `Week5-11_公式与用法总结.md`。  
> **说明**：本文把课程里“需要记住的公式/规则”和“可以直接照着写的用法模板”分开整理；公式用伪代码/数学写法，代码用课程指定的 **C++**。考试若给具体数值或代码，以题目为准。

---

## 0. 一页速查

| 主题 | 核心公式/规则 | 一句话 |
|---|---|---|
| MASSEY 指令格式 | 16 位 = 4 个十六进制数字；第 1 位 opcode，后 3 位操作数 | 看到 4 位十六进制就要能拆 |
| 立即数 vs 访存 | `1xYZ`：Rx = YZ；`3xYZ`：Rx = M[YZ] | `1` 是数，`3` 是地址 |
| 二补码取负 | `-x = (~x + 1) & 0xFFFF` | `0xFFFF = -1` |
| 减法 | `x - y = x + (-y)` | 先 `NEGATE` 再 `ADD` |
| 乘法 | 移位相加：`if (b&1) P+=a; a<<=1; b>>=1;` | 没有乘法指令 |
| 比较 | `x>=y` ⇔ `(x-y)&0x8000 == 0` | 看符号位 |
| 跳转 | `DxYZ`：若 `Rx==R0` 则 `PC=YZ` | 只能判“等于” |
| 指针 | `&x` 取地址；`*p` 取地址里的值 | `*(&x) == x` |
| 三种传参 | 传值=副本；传指针/引用=能改 main | 引用底层也是指针 |
| 类 | 数据 private，方法 public | get/set 保数据私有 |
| 对象指针 | `p->m` ≡ `(*p).m` | 对象用 `.`，指针用 `->` |
| 动态对象 | `p = new T; ...; delete p;` | `new` 配 `delete` |
| C 字符串 | `char s[N]`，以 `'\0'` 结尾，最多 N−1 个字符 | `c_str()` 取指针 |
| 数组指针 | `p+i == &arr[i]`；`*(p+i) == arr[i]` | 数组连续，`p++` 有效 |
| 递归 | `n! = n·(n−1)!`，`0! = 1`；必须有 base case | 没有 base case → stack overflow |
| 线性查找 | 最坏 O(N)；数据不必排序 | 逐个比较，课程代码不 break |
| 二分查找 | O(log N)；`middle=(first+last)/2` | 数据必须已排序 |
| 回溯 | 走不通就退回；用 `marked` 防死循环 | 标记 + 检查 + 开始时清空 |
| PPM | `P3` / `# 文件` / `宽 高` / `256`；每像素 3 字节 | y 外层、x 内层、每行 `endl` |
| vector / stack | vector 动态数组；stack 后进先出 | `push_back`；`push/pop/top` |
| Big-O | 忽略常数，看增长最快的项 | O(1) < O(log N) < O(N) < O(N log N) < O(N²) |
| 链表 | node = value + next；`current=current->getnext()` | 最后节点 `next = NULL` |

---

## 1. Week 5：MASSEY 机器

### 1.1 机器模型

| 部件 | 规则 |
|---|---|
| 寄存器 | 16 个：`R0`–`RF`，每个 16 位 |
| 内存 | 256 个单元：地址 `00`–`FF`，每个 16 位 |
| PC | 下一条指令的地址；每执行一条指令通常 `PC = PC + 1` |
| IR | 当前执行的指令（16 位） |
| 指令 | 16 位 = 4 个十六进制数字；第 1 位 opcode，后 3 位操作数 |

**指令格式公式**：

```text
instruction = opcode (1 hex digit) + operands (3 hex digits)
```

例：`1213` = opcode `1`，x=`2`，YZ=`13` → `R2 = 0x13`。

### 1.2 13 条指令的公式表

记 `M[a]` 为内存地址 `a` 的内容；所有算术都在 16 位内，溢出截断。

| 机器码 | 汇编 | 公式 | 说明 |
|---|---|---|---|
| `1xYZ` | `LOAD Rx, YZ` | `Rx = YZ` | 立即数，`YZ` 只有 8 位（00–FF） |
| `20xy` | `LOAD Rx, Ry` | `Rx = Ry` | 注意第 2 位固定是 `0` |
| `3xYZ` | `LOAD Rx, [YZ]` | `Rx = M[YZ]` | 从内存读 |
| `4xYZ` | `STORE Rx, [YZ]` | `M[YZ] = Rx` | 写进内存 |
| `6xyz` | `Rx = Ry + Rz` | `Rx = (Ry + Rz) & 0xFFFF` | 16 位二补码加法 |
| `70x0` | `NEGATE Rx` | `Rx = (~Rx + 1) & 0xFFFF` | 取负；`70x0` 的第 3 位是 x |
| `8xYZ` | `SHIFT Rx RIGHT YZ` | `Rx = Rx >> YZ` | 右移 YZ 位 |
| `9xYZ` | `SHIFT Rx LEFT YZ` | `Rx = (Rx << YZ) & 0xFFFF` | 左移 YZ 位 |
| `Axyz` | `Rx = Ry AND Rz` | `Rx = Ry & Rz` | 按位与 |
| `Bxyz` | `Rx = Ry OR Rz` | `Rx = Ry \| Rz` | 按位或 |
| `Cxyz` | `Rx = Ry XOR Rz` | `Rx = Ry ^ Rz` | 按位异或 |
| `DxYZ` | `JUMP [YZ] IF Rx=R0` | `if (Rx == R0) PC = YZ; else PC = PC + 1;` | 只能判“等于” |
| `E000` | `HALT` | 停机 | 程序结束 |

**记忆分组**：

```text
1 立即数 | 2 寄存器复制 | 3 读内存 | 4 写内存
6 加 | 7 取负 | 8 右移 | 9 左移
A AND | B OR | C XOR | D 条件跳转 | E 停机
```

### 1.3 二补码与数制公式

**16 位二补码范围**：

```text
有符号：-32768 .. 32767
无符号：0 .. 65535
```

**取负公式**：

```text
-x = (~x + 1) & 0xFFFF
```

例子：

| 十进制 | 16 位十六进制 |
|---:|---|
| 0 | `0000` |
| 1 | `0001` |
| -1 | `FFFF` |
| 10 | `000A` |
| 15 | `000F` |
| 255 | `00FF` |
| -17 | `FFEF` |
| -32768 | `8000` |

**判断负数**：

```text
x 是负数  ⇔  (x & 0x8000) != 0
x 非负    ⇔  (x & 0x8000) == 0
```

**大于 8 位的常数怎么装入**：`1xYZ` 只能装 0–255；要装 `0x1234`：

```text
LOAD R1, 12        ; R1 = 0x0012
SHIFT R1 LEFT 8    ; R1 = 0x1200
LOAD R2, 34        ; R2 = 0x0034
R1 = R1 + R2       ; R1 = 0x1234
```

### 1.4 算术公式与写法

#### 1.4.1 加法

```text
M[result] = M[a] + M[b]
```

MASSEY：

```text
00 3508   LOAD R5, [08]    ; R5 = M[08]
01 3609   LOAD R6, [09]    ; R6 = M[09]
02 6056   R0 = R5 + R6     ; R0 = R5 + R6
03 400A   STORE R0, [0A]   ; M[0A] = R0
04 E000   HALT
```

#### 1.4.2 减法

公式：

```text
x - y = x + (-y)
```

MASSEY：

```text
00 11FC   LOAD R1, FC      ; R1 = 252
01 1211   LOAD R2, 11      ; R2 = 17
02 7020   NEGATE R2        ; R2 = -17 = FFEF
03 6012   R0 = R1 + R2     ; R0 = 00FC + FFEF = 100EB → 00EB
04 4007   STORE R0, [07]   ; M[07] = 00EB = 235
05 E000   HALT
```

> 易错：`-17` 在 16 位里是 `FFEF`，不是 `00EF`。

#### 1.4.3 乘法：移位相加

MASSEY 没有乘法指令。公式：

```text
P = 0
while (b != 0) {
    if (b & 1) P = P + a;
    a = a << 1;
    b = b >> 1;
}
```

课程机器码（3 × 5）：

```text
00 1000   LOAD R0, 0
01 1501   LOAD R5, 1       ; 取最右位的掩码
02 1103   LOAD R1, 3       ; a = 3
03 1205   LOAD R2, 5       ; b = 5
04 1300   LOAD R3, 0       ; P = 0
05 A425   R4 = R2 AND R5   ; R4 = b 的最右位
06 D408   JUMP [08] IF R4=R0  ; 最右位是 0 → 跳过加法
07 6331   R3 = R3 + R1     ; P += a
08 9101   SHIFT R1 LEFT 1  ; a <<= 1
09 8201   SHIFT R2 RIGHT 1 ; b >>= 1
0A D20C   JUMP [0C] IF R2=R0  ; b 到 0 → 结束
0B D005   JUMP [05] IF R0=R0  ; 否则回到 05
0C E000   HALT
```

执行 3×5：

| 轮次 | b | b&1 | P | a |
|---|---:|---:|---:|---:|
| 1 | 5 (101) | 1 | 3 | 6 |
| 2 | 2 (010) | 0 | 3 | 12 |
| 3 | 1 (001) | 1 | 15 | 24 |

### 1.5 条件判断公式

MASSEY 只能做“Rx 与 R0 相等”的跳转。因此先把条件变成“某个差值是否为 0 / 是否为负”。

设 `d = x - y`。以下判断假设差值不超出 16 位有符号范围（课程例子都很小，不会溢出）。

| C++ 条件 | 等价的机器判断 |
|---|---|
| `x == y` | `d == 0` |
| `x != y` | `d != 0` |
| `x >= y` | `(d & 0x8000) == 0`（非负） |
| `x < y` | `(d & 0x8000) != 0`（负数） |
| `x > y` | `d != 0` 且 `(d & 0x8000) == 0` |
| `x <= y` | `d == 0` 或 `(d & 0x8000) != 0` |

**IF-ELSE 模板**（课程 Example 4 的思路）：

```cpp
if (x >= y) {
    result = 2;
} else {
    result = 1;
}
```

机器级步骤：

1. 算 `d = x - y`（`NEGATE` + `ADD`）。
2. 用 `0x8000` 掩码取符号位。
3. 若符号位为 0（非负）→ 跳到 true 分支。
4. false 分支执行完，用无条件跳转跳过 true 分支。
5. true 分支执行完，继续。

课程代码：

```text
00 1113   LOAD R1, 13      ; x = 19
01 1212   LOAD R2, 12      ; y = 18
02 7020   NEGATE R2        ; R2 = -18
03 6312   R3 = R1 + R2     ; R3 = 1
04 1480   LOAD R4, 80      ; R4 = 0x0080
05 9408   SHIFT R4 LEFT 8  ; R4 = 0x8000
06 A534   R5 = R3 AND R4   ; R5 = 0（非负）
07 1000   LOAD R0, 00      ; R0 = 0
08 D50B   JUMP [0B] IF R5=R0  ; 非负 → true
09 1101   LOAD R1, 01      ; false 分支
0A D00C   JUMP [0C] IF R0=R0  ; 跳过 true
0B 1102   LOAD R1, 02      ; true 分支
0C 410E   STORE R1, [0E]
0D E000   HALT
0E 0000
```

> **注意**：课程 PDF 这页说明文字写“R3 = -1”，但同页 trace 写 `R3 = 01`；实际 `19 - 18 = 1`，以 trace 和实际计算为准。

**无条件跳转**：

```text
D0YZ   ; 比较 R0 和 R0，永远相等 → 永远跳到 YZ
```

### 1.6 循环公式

**通用 while 结构**：

```text
     ; while (condition) { body }
test:
     ; 计算 condition
     ; 若 condition 为假，跳到 end
body:
     ; 循环体
     ; 无条件跳回 test
end:
```

**计数型循环（相等判断）**：

以 `i = 1; while (i != limit) { sum += i; i++; }` 为例：

```text
R0 = limit
R1 = 0        ; sum
R2 = 1        ; i
R3 = 1        ; 常数 1

loop:
  R1 = R1 + R2
  R2 = R2 + R3
  if (R2 == R0) goto end
  goto loop

end:
  STORE R1, [result]
  HALT
```

> **易错（课程 slides 的 1+2+…+10 例子）**：那段代码先加、再 `i++`、再判断 `i==10`，所以实际加的是 **1..9**，不是 1..10。若要含 10，把 `R0` 设为 11，或把“判断”放在“加”之前。考试跟踪时按代码实际执行，不要按标题猜。

**条件型循环（课程 C++ 写 `x < 10`）**：

课程 Example 5 用 `10 - x` 的符号位判断。严格说，`10 - x >= 0` 等价于 `x <= 10`；因为本例 x 只取 0、3、6、9、12，边界 10 不会出现，所以不影响结果：

```text
R2 = x
NEGATE R2          ; R2 = -x
R2 = R2 + RE       ; RE = 10 → R2 = 10 - x
R3 = R2 AND RD     ; RD = 0x8000，取符号位
if (R3 == 0)       ; 10-x 非负 ⇔ x <= 10
```

> 注意边界：若要严格实现 `x < 10`，判断应改成 `10 - x > 0`（即同时要求差值非零），不能只用“符号位为 0”。写循环时先明确是 `<` 还是 `<=`。

### 1.7 优化、汇编与编译器

| 概念 | 公式/规则 |
|---|---|
| 优化（optimisation） | 删除冗余指令，使程序更小、更快 |
| 典型冗余 | `STORE R1,[65]` 后马上 `LOAD R1,[65]`；R1 已经是同一个值，`LOAD` 可删 |
| 汇编（assembler code） | 1 条汇编 ↔ 1 条机器指令 |
| 汇编器（assembler） | 汇编 → 机器码 |
| 编译器（compiler） | 高级语言 → 机器码，再做优化 |

**机器码能改指令**：因为指令和数据都是二进制，程序可以 `STORE` 一条新指令到代码区，覆盖原来的指令（课程 Example 3）。高级语言通常做不到。

### 1.8 MASSEY 易错清单

- `1xYZ` 是立即数，`3xYZ` 是访存；不要把 `1` 和 `3` 混。
- `20xy` 的第 2 位固定是 0；`20A7` 是 `RA = R7`。
- `70x0` 的第 3 位才是寄存器；`7030` 是 `R3 = -R3`，`7300` 不是。
- `DxYZ` 是和 **R0** 比，不是和 0 比；通常先把 `R0` 设为 0。
- `9008` 是左移 **8 位**，不是 8 个十六进制位；8 位 = 2 个十六进制数字。
- 数据不要放在 PC 会执行到的地址；放在代码区后面，用 `LOAD`/`STORE` 访问。
- 程序末尾要有 `E000`。
- 十六进制和十进制不要混：`0x1B` 是 27，不是 1B 十进制。
- 16 位运算会截断：`0xFFFF + 1 = 0x0000`。

---

## 2. Week 6：指针与引用

### 2.1 地址与指针公式

| 写法 | 含义 | 公式/等价 |
|---|---|---|
| `&x` | x 的地址 | `&x` 是“取地址” |
| `*p` | p 指向的值 | `*p` 是“解引用” |
| `int *p;` | 声明 p 为指向 int 的指针 | p 只能存 `int` 的地址 |
| `p = &x;` | p 指向 x | `*p` 就是 x |
| `*p = 12;` | 间接写 | 等价于 `x = 12`（当 `p == &x`） |
| `*(&x)` | 先取地址再解引用 | `*(&x) == x` |
| `p->m` | p 指向对象的成员 | `p->m == (*p).m` |

**核心恒等式**：

```text
*(&x) == x
p == &x  ⇒  *p == x
p->m     ==  (*p).m
```

**声明陷阱**：

```cpp
int *p1, *p2;   // p1、p2 都是指针
int* p1, p2;    // p1 是指针，p2 是普通 int
```

**NULL**：

```cpp
int *p = NULL;   // p 不指向任何东西
// *p            // 错：不能解引用 NULL
if (p == NULL) { /* 处理 */ }
```

### 2.2 三种参数传递

| 方式 | 函数参数 | 调用 | 能否改 main 的变量 | 关键 |
|---|---|---|---|---|
| Call by value | `void f(int x)` | `f(a)` | 不能 | 函数内是副本 |
| Call by value + pointer | `void f(int *p)` | `f(&a)` | 能 | 通过 `*p` 改 |
| Call by reference | `void f(int &r)` | `f(a)` | 能 | `r` 是别名 |

**公式化理解**：

```text
传值：  x = a 的副本       → 改 x 不影响 a
传指针：p = &a             → *p 就是 a
传引用：r 就是 a           → 改 r 就是改 a
```

### 2.3 swap 的三个版本

**版本 1：传值（不工作）**

```cpp
void swop(int x, int y) {
    int temp = x;
    x = y;
    y = temp;
}
// 调用 swop(a, b);  → a、b 不变
```

**版本 2：传指针（工作）**

```cpp
void swop(int *p1, int *p2) {
    int temp = *p1;
    *p1 = *p2;
    *p2 = temp;
}
// 调用 swop(&a, &b); → a、b 交换
```

**版本 3：传引用（工作）**

```cpp
void swop(int &x, int &y) {
    int temp = x;
    x = y;
    y = temp;
}
// 调用 swop(a, b); → a、b 交换
```

> 引用版本调用时**不要**写 `&a`；指针版本调用时**要**写 `&a`。

### 2.4 指针与函数返回多个结果

`return` 只能返回一个值；要返回多个结果，用指针/引用参数带回：

```cpp
void div(int a, int b, int *q, int *r) {
    *q = a / b;    // 商
    *r = a % b;    // 余数
}
// 调用：div(a, b, &q, &r);
```

```cpp
void div(int a, int b, int &q, int &r) {
    q = a / b;
    r = a % b;
}
// 调用：div(a, b, q, r);
```

### 2.5 Week 6 常见错误

- `ptr = 3;` —— 不能把普通整数当地址；应先 `ptr = &x;` 或 `new`。
- 解引用未初始化/`NULL` 的指针。
- `int* p1, p2;` 以为两个都是指针。
- 用引用参数却写 `f(&a)`；用指针参数却写 `f(a)`。
- 传值 swap 以为能交换。
- 指针类型不匹配：`int*` 不能直接指向 `float`。

---

## 3. Week 7：类、对象与指针

### 3.1 类定义公式

```cpp
class ClassName {
private:
    // 数据成员（默认 private，但课程要求显式写）
    type data1;
    type data2;

public:
    // 方法声明
    returnType method1(params);
    returnType method2(params);

    // 很短的 get/set 可以一行写完
    type getData1() { return data1; }
    void setData1(type v) { data1 = v; }
};
```

**类外定义方法**：

```cpp
returnType ClassName::method1(params) {
    // 实现
}
```

**课程约定**：

```text
所有数据 private
所有方法 public
需要读数据 → get 方法
需要写数据 → set 方法
```

**例子**：

```cpp
class date_class {
private:
    int day, month, year;
public:
    void setdate(int d, int m, int y);
    int getday() { return day; }
    int getmonth() { return month; }
    int getyear() { return year; }
    void displaydate();
};

void date_class::setdate(int d, int m, int y) {
    day = d;
    month = m;
    year = y;
}
```

### 3.2 对象、对象数组、对象指针

| 用法 | 写法 | 访问成员 |
|---|---|---|
| 对象 | `date_class d;` | `d.setdate(...)` |
| 对象数组 | `date_class dates[10];` | `dates[i].setdate(...)` |
| 对象指针（指向已有对象） | `date_class *p = &d;` | `p->setdate(...)` |
| 动态对象 | `p = new date_class;` | `p->setdate(...)` |
| 动态对象数组 | `p = new date_class[10];` | `p[i].setdate(...)` |

**公式**：

```text
对象：      obj.member
对象指针：  ptr->member   ≡  (*ptr).member
数组元素：  arr[i].member
```

**指向对象数组的指针**（Week7 扩展课件）：

```cpp
date_class dates[3];
date_class *p = dates;     // 等价于 &dates[0]
p->displaydate();          // 第 1 个元素
p++;                       // 指向 dates[1]
p->displaydate();          // 第 2 个元素
```

公式：

```text
p + i == &dates[i]
*(p + i) == dates[i]
p++     移动到下一个元素（按 sizeof(date_class) 前进）
```

> 数组元素在内存里连续，所以 `p++` 有效；这是“指针算术”，和普通变量指针一样。  
> 传对象作为参数会复制整个对象；传对象指针只复制一个地址，通常更快（Section 7 的“用指针参数加速程序”）。

### 3.3 `new` / `delete`

| 操作 | 写法 | 说明 |
|---|---|---|
| 分配一个对象 | `p = new date_class;` | 返回地址，必须用指针接 |
| 释放一个对象 | `delete p;` | 配对使用 |
| 分配数组 | `p = new date_class[10];` | 返回首元素地址 |
| 释放数组 | `delete[] p;` | `new[]` 必须配 `delete[]` |

**普通变量 vs 动态分配**：

```text
普通变量：int x;                 内存自动分配/释放
动态对象：date_class *p = new ...; 程序员负责 delete
```

**内存泄漏**：`new` 之后不 `delete`，对象一直占着内存。

### 3.4 类的组合与可移植性

**组合**：一个类里可以有另一个类的对象。

```cpp
class session_class {
private:
    string day;
    int hour;
    string room;
public:
    bool sametime(session_class other);
};

class course_class {
private:
    int code;
    session_class session;   // course 里有一个 session
public:
    bool sametime(course_class other);
};
```

访问规则：

```text
在 course_class 的方法里，可以调用 session 的 public 方法：
    session.sametime(other.session)

在 main 里不能直接访问 course.session（它是 private）；
要通过 course_class 的 public 方法（例如 getcode()、sametime()）。
```

**可移植性（portability）**：

```text
public 接口不变  ⇒  改 private 数据/实现，不影响使用这个类的程序
```

例如把 `int code` 改成 `string code`，只要 `getcode()` 等 public 方法的签名不变，main 不用改。

### 3.5 C 字符串 vs C++ `string`

**C 字符串**：

```cpp
char str[60];          // 最多 59 个字符 + '\0'
str[0] = 'H';
str[1] = 'i';
str[2] = '\0';         // 结束标志
```

规则：

```text
C 字符串 = char 数组，以 '\0' 结尾
长度 ≤ N-1（要留一个位置给 '\0'）
不能 str = "Hello";        // 数组不能整体赋值
不能 if (str1 == str2)     // 比较的是地址，不是内容
```

函数参数：

```cpp
void function(char *ptr);   // 通常表示“C 字符串”
```

遍历公式：

```cpp
int i = 0;
while (ptr[i] != '\0') {
    i++;
}
// i 就是长度
```

**C++ `string`**：

```cpp
string s = "Hello";
cout << s.length();    // 5
s.push_back('!');      // "Hello!"
const char *p = s.c_str();  // 取内部 C 字符串的指针
```

**转换用法**：

```cpp
#include <fstream>
fstream file;
string filename = "data.txt";
file.open(filename.c_str(), fstream::out);
```

> `open` 需要 C 字符串参数，所以用 `c_str()` 把 C++ string 转成 `const char*`。

### 3.6 输入：`cin >>` 与 `getline`

| 写法 | 行为 |
|---|---|
| `cin >> x;` | 读一个“单词”/数字，遇到空白停止；回车留在缓冲区 |
| `getline(cin, s);` | 读一整行（可含空格），读到回车 |
| `getchar();` | 从缓冲区读走一个字符（常用来清掉回车） |

**混用公式**：

```cpp
cin >> num;       // 数字后，回车还在缓冲区
getchar();        // 清掉回车
getline(cin, name); // 下一行才能正确读到名字
```

### 3.7 Week 7 常见错误

- 类定义末尾漏 `;`：`class X { ... };`
- main 直接访问 private 数据；应通过 get/set。
- 对象用 `->`、指针用 `.`（反了）。
- `fish.[3].setone(57)` —— 正确是 `fish[3].setone(57)`。
- `a.setpear(...)` 但 `a` 是对象指针；应 `a->setpear(...)`。
- `b` 没有 `new` 就 `b->...`；应先 `b = new fruit_class;`。
- 参数类型不匹配：`setpear(string)` 不能传 `27`（int）。
- `new` 后没有 `delete`；`new[]` 没有 `delete[]`；多个对象要分别 `delete a; delete b;`，不能写 `delete a, b;`。
- `getline` 前没有 `getchar()`，读到空行。
- 把 C 字符串当 C++ string 用：`str = "Hello"`、`str1 == str2`。
- 方法定义漏 `ClassName::`。

---

## 4. Week 8：递归、查找与回溯

### 4.1 递归公式与模板

**一句话**：递归 = 函数在定义里调用自己；必须有 **base case（基例）**，否则会无限递归。

**基本公式**：

```text
n! = n × (n−1)!       0! = 1
S(n) = n + S(n−1)     S(0) = 0
```

**C++ 模板**：

```cpp
int factorial(int x) {
    if (x == 0) {
        return 1;                 // base case
    }
    return x * factorial(x - 1);  // recursive case
}
```

**factorial(3) 的调用过程**：

| 调用 | x | 计算 | 返回 |
|---|---:|---|---:|
| call 1 | 3 | 3 × factorial(2) | 6 |
| call 2 | 2 | 2 × factorial(1) | 2 |
| call 3 | 1 | 1 × factorial(0) | 1 |
| call 4 | 0 | base case | 1 |

展开：

```text
factorial(3)
= 3 * factorial(2)
= 3 * (2 * factorial(1))
= 3 * (2 * (1 * factorial(0)))
= 3 * 2 * 1 * 1
= 6
```

**内存栈**：

```text
每次调用：把参数、局部变量、返回地址压入栈
base case 返回：弹出一层，回到上一层继续算
调用太深：栈满 → stack overflow
```

**迭代 vs 递归**：

| | 迭代（循环） | 递归 |
|---|---|---|
| 停止条件 | 循环条件 | base case |
| 适用 | 次数明确、简单循环 | 树形结构、次数难估计、回溯 |
| 风险 | 死循环 | stack overflow |
| 速度 | 通常更快 | 函数调用开销大 |

> 阶乘增长极快，`int` 会溢出。课程 PDF 说“最大 n 是 16”，但按常见 32 位 `int`，`12!` 是最后一个能放下的，`13!` 已经超过 2,147,483,647。考试重点答“**会整数溢出，结果错误**”，不要死背具体 n。

### 4.2 线性查找（Linear Search）

```cpp
int linearsearch(int first, int last, int search) {
    int i, index = -1;
    for (i = first; i <= last; i++) {
        if (search == id[i]) {
            index = i;      // 课程代码没有 break
        }
    }
    return index;
}
```

**公式**：

```text
数据不需要排序
最坏比较次数 = N
时间复杂度 = O(N)
```

> 课程代码没有 `break`：如果数组里有重复值，它会扫完整个区间，返回**最后一个**匹配位置。按“找到就停”的常规算法计数时，比较次数是 `index+1`；严格按这段代码则是 `N`。考试先看题目问的是“算法概念”还是“这段代码”。

### 4.3 二分查找（Binary Search）

**前提**：数据必须已排序。

```cpp
int binarysearch(int first, int last, int search) {
    int middle, result;
    if (first > last) {
        return -1;                  // base case：找不到
    }
    middle = (first + last) / 2;    // 整数除法
    if (search == id[middle]) {
        result = middle;
    } else if (search > id[middle]) {
        result = binarysearch(middle + 1, last, search);
    } else {
        result = binarysearch(first, middle - 1, search);
    }
    return result;
}
```

**公式**：

```text
middle = (first + last) / 2      // 向下取整
找不到的 base case：first > last
时间复杂度 = O(log N)
最坏比较次数 ≈ floor(log2 N) + 1
```

**比较次数例子**：有序数组 `1..8`，查找 `6`。

| 步骤 | first | last | middle | id[middle] | 结果 |
|---|---:|---:|---:|---:|---|
| 1 | 0 | 7 | 3 | 4 | 6 > 4 → 右半 |
| 2 | 4 | 7 | 5 | 6 | 找到 |

线性查找（找到就停）：6 次；二分查找：2 次。

> 二分查找比线性快，但要求**先排序**；如果数据频繁插入/删除，排序成本可能让它不划算。

### 4.4 回溯（Backtracking）

**一句话**：先试一条路；走不通就退回上一个路口，换一条路再试。

**洞穴程序的核心伪代码**：

```text
findpath(here, last):
    if here == last:
        return true                  // 到达目标
    if marked[here] == true:
        return false                 // 已访问，别绕圈
    marked[here] = true              // 标记当前洞穴
    for each door c of here:
        if findpath(c, last) == true:
            return true
    return false                     // 所有门都失败
```

**版本 1 的问题**：没有 `marked`，可能 `0 → 4 → 3 → 0 → 4 → 3 → ...` 无限循环。

**版本 2 的三件事**：

1. 在 `cave_class` 里加 `bool marked;` 和 `getmark()/setmark()`。
2. 程序开始时 `removeallmarks()`，把所有洞穴设为未访问。
3. `findpath` 里先检查 `marked`（已访问就 `return false`），再在尝试门之前 `setmark(true)`。

> 回溯天然适合递归：每一层递归 = 站在一个路口；函数返回 = 退回上一个路口。课程明确说回溯是用递归实现的。

### 4.5 Week 8 常见错误

- 忘记 base case，或 base case 写错（`x == 1` vs `x == 0`）。
- 以为递归一定比循环快（通常更慢）。
- 二分查找用于未排序数组。
- `middle = (first + last) / 2` 写成浮点，或忘记整数除法。
- 数比较次数时只数“循环几轮”，没数每次 `==`。
- 回溯只加 `marked` 但忘记检查，或忘记开始时清空。
- 阶乘结果超过 `int` 范围，得到错误负数/乱码。

---

## 5. Week 9：图形、PPM 与命令行

### 5.1 像素、分辨率、RGB

| 术语 | 规则 |
|---|---|
| Pixel（像素） | 屏幕上的一个小点，每个点产生一种颜色 |
| Resolution（分辨率） | 横向像素数 × 纵向像素数，如 1920×1080 |
| 坐标 | `(x, y)`；x 向右增加，y **向下**增加 |
| 24-bit color | 每个像素 3 字节：R、G、B 各 1 字节 |

**公式**：

```text
像素数 = width × height
每像素字节数 = 3
图像原始字节数 = width × height × 3
```

例：1920×1080 = 2,073,600 像素 → 约 6 MB。

**RGB 取值**：每个分量 0–255。

| 颜色 | R | G | B |
|---|---:|---:|---:|
| 黑 | 0 | 0 | 0 |
| 白 | 255 | 255 | 255 |
| 红 | 255 | 0 | 0 |
| 绿 | 0 | 255 | 0 |
| 蓝 | 0 | 0 | 255 |
| 青 | 0 | 255 | 255 |
| 黄 | 255 | 255 | 0 |
| 紫（课程用） | 153 | 51 | 255 |
| 橙（课程用） | 255 | 153 | 0 |

### 5.2 PPM（P3）文件格式

PPM 是纯文本，分 header 和 RGB 数据。

```text
P3
# image.ppm
500 250
256
255 153 0  255 153 0  ...
```

| 行 | 内容 |
|---|---|
| 1 | `P3`（ASCII portable pixelmap） |
| 2 | `# 文件名` |
| 3 | **宽 高**（先 x，后 y） |
| 4 | `256`（0–255 共 256 个强度级） |
| 之后 | 每个像素 `R G B`，一行写完一整行，再 `endl` |

**写文件模板**：

```cpp
myfile << "P3\n";
myfile << "# " << filename << endl;
myfile << width << " " << height << endl;
myfile << 256 << endl;

for (y = 0; y < height; y++) {
    for (x = 0; x < width; x++) {
        picture[x][y].datatofile(myfile);
    }
    myfile << endl;   // 一行结束
}
myfile.close();
```

> 易错：第 3 行是“宽 高”，不是“高 宽”；每行要 `endl`；`256` 是级数，像素值仍是 0–255。

### 5.3 `pixel_class` 与二维数组

```cpp
class pixel_class {
private:
    int red, green, blue;
public:
    void loaddata(int v1, int v2, int v3);
    void datatofile(fstream &ppmfile);
    int getR() { return red; }
    int getG() { return green; }
    int getB() { return blue; }
};

void pixel_class::loaddata(int v1, int v2, int v3) {
    red = v1;
    green = v2;
    blue = v3;
}

void pixel_class::datatofile(fstream &ppmfile) {
    ppmfile << red << " " << green;
    ppmfile << " " << blue << "  ";
}
```

- 图像是二维数组：`pixel_class picture[width][height];`
- 访问：`picture[x][y].loaddata(255, 153, 0);`
- `datatofile` 的参数必须是 `fstream &`（文件流不能复制）。

### 5.4 画图模板

**铺满一个矩形**：

```cpp
for (y = 0; y < height; y++) {
    for (x = 0; x < width; x++) {
        picture[x][y].loaddata(255, 153, 0);
    }
}
```

**竖线**（x 固定）：

```cpp
for (y = 0; y < height; y++) {
    picture[50][y].loaddata(153, 51, 255);
}
```

**横线**（y 固定）：

```cpp
for (x = 0; x < width; x++) {
    picture[x][10].loaddata(153, 51, 255);
}
```

**图层思路**：先铺底色，再在指定区域覆盖另一种颜色。

**国旗比例与范围**：

| 国旗 | 尺寸 | 比例 | 颜色/范围 |
|---|---|---|---|
| 爱尔兰 | 500×250 | y:x = 1:2 | 绿 `22,155,98` x=0..166；白 `255,255,255` x=167..332；橙 `255,130,0` x=333..499 |
| 瑞典 | 480×300 | y:x = 5:8 | 蓝 `0,106,167`；黄 `254,204,2`；竖条 x=150..210；横条 y=120..180 |

> 爱尔兰橙色在 PDF 里是 `255,130,0`，示例代码里是 `255,136,62`；考试若题目给颜色，按题目。

### 5.5 命令行（Command Prompt）

| 命令 | 作用 |
|---|---|
| `cd folder` | 进入文件夹 |
| `cd..` | 返回上一级 |
| `dir`（Windows）/ `ls`（Mac） | 列出当前目录文件 |
| `prog1` | 运行当前目录的 `prog1.exe` |
| `system("dir")` | 在 C++ 里执行系统命令（`<cstdlib>`） |
| `system("cls")` / `system("clear")` | 清屏 |
| `dir > myfile.txt` | 把输出重定向到文件 |

> 命令行知识属于课程内容，但 159.102 不要求你必须使用。

### 5.6 Week 9 常见错误

- PPM 第 3 行写成“高 宽”。
- `picture[x][y]` 的 x/y 范围超过数组维度。
- 忘记每行 `endl`。
- `datatofile(fstream ppmfile)` 漏掉 `&`。
- 颜色三元组顺序写成 BGR。
- 把 `256` 当成像素最大值（像素最大 255）。
- 国旗比例算错：先确认题目给的是 `x:y` 还是 `y:x`。
- 先画条纹再铺底色，条纹被覆盖。

---

## 6. Week 10：数组、vector、stack 与 Big-O

### 6.1 数组（Array）

```cpp
float rain[12];                  // 12 个 float，下标 0..11
student_class student[2000];     // 2000 个对象
```

**规则**：

```text
下标从 0 开始，最后一个下标是 N-1
所有元素同一种类型
大小固定
支持直接访问（随机访问）：a[i]
```

**优缺点**：

| 优点 | 缺点 |
|---|---|
| 简单、快 | 固定大小 |
| 直接访问任意元素 | 只能存一种数据类型 |

> 课程建议：数组开得比需要大很多；要存多种数据，可以建一个类，再建“对象数组”。

### 6.2 vector

```cpp
#include <vector>
vector<int> data;
data.push_back(2);
data.push_back(4);
data.push_back(6);

for (int i = 0; i < data.size(); i++) {
    cout << data[i] << ", ";
}
```

**方法**：

| 方法 | 作用 |
|---|---|
| `push_back(x)` | 尾部加入 x |
| `pop_back()` | 删除最后一个 |
| `size()` | 元素个数 |
| `v[i]` | 下标访问（元素必须已存在） |
| `empty()` | 是否为空 |

**规则**：

```text
vector 是动态数组，大小可自动增长
下标只能访问已经 push_back 过的元素
只能存一种类型
比数组慢，但不需要提前猜大小
```

**初始化区别**：

```cpp
vector<int> a(5);      // 5 个 0
vector<int> b{5};      // 1 个 5
vector<int> c(5, 12);  // 5 个 12
```

### 6.3 stack

**一句话**：栈是 **LIFO（Last In First Out，后进先出）**，像一摞盘子，只能拿最上面。

| 方法 | 作用 | 注意 |
|---|---|---|
| `push(x)` | 放到栈顶 | 新元素成为 top |
| `pop()` | 删除栈顶 | **不返回**被删的值 |
| `top()` | 返回栈顶 | **不删除** |
| `empty()` | 是否为空 | `while (!s.empty())` |
| `size()` | 元素个数 | |

**倒序输出模板**：

```cpp
while (!mystack.empty()) {
    cout << mystack.top() << ", ";
    mystack.pop();
}
```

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
    int total;          // 当前个数，也是下一个空位
    int items[1000];
public:
    void push(int num);
    void pop();
    int top();
    bool empty();
};

void stack_class::push(int num) {
    items[total] = num;
    total++;
}
void stack_class::pop() {
    total--;
}
int stack_class::top() {
    return items[total - 1];
}
bool stack_class::empty() {
    return total == 0;
}
```

> 全局对象会自动把 `total` 初始化为 0；局部对象要自己写 `total = 0;`。

**栈与递归**：系统用内存栈保存每次函数调用的局部变量/返回地址；递归太深 → stack overflow。

### 6.4 Big-O

**规则**：

```text
忽略常数和低阶项，只看增长最快的项
O(1) < O(log N) < O(N) < O(N log N) < O(N^2) < O(N^3) < O(N!)
```

| 复杂度 | 典型例子 |
|---|---|
| O(1) | 直接计算、数组下标访问 |
| O(log N) | 二分查找 |
| O(N) | 线性查找、一层循环 |
| O(N log N) | quicksort、归并排序 |
| O(N²) | bubble sort、双层循环 |
| O(N³) | 三层嵌套循环 |
| O(N!) | 旅行商问题穷举所有排列 |

**嵌套循环公式**：

```text
for i = 1..N
  for j = 1..N
    for k = 1..N
      sum += i*j*k
→ 执行 N^3 次 → O(N^3)
```

**化简例子**：

```text
sum = N*N*N*(N+1)*(N+1)*(N+1)/8
→ 没有循环，固定几次运算 → O(1)
```

> Big-O 通常描述**最坏情况**；比较算法时先看增长级别，再看常数。

### 6.5 Week 10 常见错误

- 数组下标越界（`a[N]` 不是最后一个，`a[N-1]` 才是）。
- vector 下标在 `push_back` 之前使用。
- `vector<int> a(5)` 和 `vector<int> a{5}` 混淆。
- `top()` 只读不删；忘记 `pop()` 导致死循环。
- `pop()` 以为会返回被删的值。
- 自己实现栈时 `total` 没有初始化。
- 把 `O(N^2)` 写成 `O(N)`；忽略常数但不要忽略循环层数。
- 认为 vector 一定比数组好（vector 更慢、更复杂）。

---

## 7. Week 11：链表

### 7.1 节点与 listpointer

```cpp
class Node {
private:
    int value;
    Node *next;
public:
    void loaddata(int v, Node *p);
    int getvalue() { return value; }
    Node *getnext() { return next; }
    void setvalue(int v) { value = v; }
    void setnext(Node *p) { next = p; }
};

Node *listpointer;   // 指向第一个节点
```

**结构**：

```text
listpointer → [10|next] → [20|next] → [30|NULL]
```

**规则**：

```text
每个节点 = 数据 + next 指针
listpointer 指向第一个节点
最后一个节点的 next 必须是 NULL
空链表：listpointer == NULL
```

**创建节点**：

```cpp
Node *temp = new Node;
temp->loaddata(value, NULL);
```

### 7.2 前插与后插

**前插（front）**：

```cpp
temp = new Node;
temp->loaddata(number, listpointer);  // 新节点指向旧表头
listpointer = temp;                   // 新节点成为表头
```

输出顺序：输入 10、20、30 → 链表 `30 → 20 → 10` → 显示 `30, 20, 10,`（**倒序**）。

**后插（back）**：

```cpp
// 第一个节点
listpointer = new Node;
listpointer->loaddata(number, NULL);
lastnode = listpointer;

// 后续节点
temp = new Node;
temp->loaddata(number, NULL);
lastnode->setnext(temp);
lastnode = temp;
```

输出顺序：输入 10、20、30 → 链表 `10 → 20 → 30` → 显示 `10, 20, 30,`（**同序**）。

### 7.3 删除节点

**四步法**：

1. 找到要删的节点 `temp`。
2. 找到前一个节点 `previous`。
3. `temp2 = temp->getnext();`
4. `previous->setnext(temp2); delete temp;`

```cpp
temp = listpointer->getnext();   // 第二个节点
temp2 = temp->getnext();
previous = listpointer;
previous->setnext(temp2);
delete temp;
```

**删除第一个节点**是特殊情况：

```cpp
if (previous == NULL) {
    listpointer = temp2;
} else {
    previous->setnext(temp2);
}
delete temp;
```

### 7.4 遍历

```cpp
void displaylist() {
    Node *current = listpointer;
    while (current != NULL) {
        cout << current->getvalue() << ", ";
        current = current->getnext();   // 关键
    }
    cout << endl;
}
```

> **绝对不要写 `current++`**：链表节点不连续，`current++` 只是地址加一个 Node 的大小，不是走到 `next` 节点。

**递归倒序显示**：

```cpp
void recursiondisplaylist(Node *current) {
    if (current == NULL) {
        return;
    }
    recursiondisplaylist(current->getnext());
    cout << current->getvalue() << ", ";
}
```

### 7.5 STL 的 `list`

```cpp
#include <list>
list<int> mylist;
mylist.push_back(10);
mylist.push_front(5);

list<int>::iterator ptr;
for (ptr = mylist.begin(); ptr != mylist.end(); ptr++) {
    cout << *ptr << ", ";
}
```

| 方法 | 作用 |
|---|---|
| `push_back(x)` / `push_front(x)` | 尾部/头部加入 |
| `pop_back()` / `pop_front()` | 删除尾部/头部 |
| `size()` | 元素个数 |
| `begin()` | 指向第一个元素 |
| `end()` | 指向最后一个元素**之后** |

**迭代器规则**：

```text
ptr++     移动到下一个节点（不是“加 1”）
ptr != end()  循环条件，不要用 <=
*ptr      取当前值
ptr->m    调用成员
```

### 7.6 链表的优缺点

| 优点 | 缺点 |
|---|---|
| 内存不浪费，长度正好 | 比数组复杂，容易写错 |
| 不需要猜大小 | 只能顺序访问 |
| 每个节点可存不同数据（理论上） | 每个节点多一个 next 指针 |

**动态分配 vs 静态分配**：

```text
动态：用 new 时才分配，delete 释放（链表）
静态：数组在创建时分配固定大小
```

### 7.7 Week 11 常见错误

- 遍历写 `current++`，不是 `current = current->getnext()`。
- `listpointer` 没有初始化 `NULL`（局部变量时尤其重要）。
- 新节点的 `next` 没有设置，最后节点不是 `NULL`。
- 删除节点后继续使用已 `delete` 的指针。
- 删除头节点时忘记改 `listpointer`。
- STL 迭代器用 `<= end()`，应该用 `!= end()`。
- `ptr.display()` 应为 `ptr->display()`。
- `new` 后没有 `delete`；`new[]` 没有 `delete[]`。

---

## 8. Week 5–11 Workshop 常见题型与模板

### 8.1 Week 5：MASSEY 跟踪与手写

**跟踪模板**：

| 执行地址 | PC（下一条） | IR | 相关寄存器 | 相关内存 |
|---|---|---|---|---|
| 00 | 01 | 1000 | R0=... | ... |

步骤：

1. 从 00 开始，取 `IR = M[PC]`。
2. 按 opcode 更新寄存器/内存。
3. 普通指令 `PC++`；`D` 指令根据 `Rx==R0` 决定 `PC=YZ` 还是 `PC++`。
4. 遇到 `E000` 停。

**常见手写题**：

- 加法/减法：`LOAD` + `NEGATE` + `ADD` + `STORE`。
- `if (R1 >= R2)`：算 `R1-R2`，取 `0x8000` 符号位，等于 0 则 true。
- `if (R1 > R2)`：差值非零且符号位为 0。
- 循环：`R0=limit`、计数器、`R3=1`、条件跳转 + 无条件跳回。
- 自修改代码：`STORE` 一条 `E000` 到代码地址，覆盖原来的跳转（Week5 workshop 的“interesting program”）。

### 8.2 Week 6：指针/引用练习

**商和余数（4 个参数）**：

```cpp
void div(int a, int b, int *q, int *r) {
    *q = a / b;
    *r = a % b;
}
// 或引用版：
void div(int a, int b, int &q, int &r) {
    q = a / b;
    r = a % b;
}
```

**取最后两位数字**：

```cpp
void rem2(int &a) { a = a % 100; }
void rem22(int *a) { *a = *a % 100; }
```

**字符串长度（C 字符串）**：

```cpp
int len(char *a) {
    int count = 0;
    while (*a != '\0') {
        count++;
        a++;
    }
    return count;
}
```

**秒数转天/时/分/秒**：

```cpp
void convert(long long total, int &days, int &hours, int &mins, int &secs) {
    days  = total / 86400;
    total = total % 86400;
    hours = total / 3600;
    total = total % 3600;
    mins  = total / 60;
    secs  = total % 60;
}
```

**引用追踪题**：逐行记变量值；`&` 参数会改 main 的变量，普通参数不会。

### 8.3 Week 7：类设计练习

**商店商品类**：

```cpp
class item_class {
private:
    string name;
    float price;
    int stock;
public:
    void loaddata();
    void display();
};

item_class items[1000];   // 数组开得比需要大
```

**价格用“分”存**（避免浮点误差/满足题目要求）：

```cpp
price_in_cents = price * 100;
// 显示：
cout << price_in_cents / 100 << ".";
cout << price_in_cents % 100;
```

**对象指针错误题**：

```cpp
fruit_class *a, *b;
a = new fruit_class;
a.setpear("hello");   // 错：a 是指针，应 a->setpear(...)
b->setpear(27);       // 错：b 没 new；且 27 不是 string
```

正确：

```cpp
a = new fruit_class;
a->setpear("hello");
b = new fruit_class;
b->setpear("apple");
delete a;
delete b;
```

---

### 8.4 Week 8：递归、查找与回溯

**常见题 1：factorial 溢出 / 删掉 base case**

- 输入 24：`24!` 远超 `int` 范围 → 结果错误（整数溢出）。
- 删掉 base case：`5,4,3,2,1,0,-1,...` 无限递归 → stack overflow。

**常见题 2：组合数**

```cpp
int combinations(int n, int r) {
    return factorial(n) / (factorial(r) * factorial(n - r));
}
// C(6,2) = 6! / (2! * 4!) = 15
```

**常见题 3：线性 vs 二分比较次数**

```text
数组 1..10000，查 2500：
线性查找：2500 次（找到就停）
二分查找：2 次
  mid=4999 → 值 5000；2500 < 5000 → 左半
  mid=2499 → 值 2500；找到
```

**常见题 4：洞穴回溯**

- 没有 `marked` 会绕圈。
- 加 `bool marked`、`removeallmarks()`、`getmark/setmark()`。
- 进入洞穴先检查 `marked`，再 `setmark(true)`。

### 8.5 Week 9：图形与 PPM

**常见题 1：画青色矩形**

```cpp
for (y = 0; y < height; y++) {
    for (x = 0; x < width; x++) {
        picture[x][y].loaddata(0, 255, 255);   // cyan
    }
}
```

**常见题 2：写 PPM header**

图像 400 像素高、250 像素宽（x=250, y=400）：

```text
P3
# smallimage.ppm
250 400
256
```

> 第 3 行是“宽 高”（x y），不是“高 宽”。

**常见题 3：找 5 个错误**

按五类扫：

1. `fstream` 参数漏 `&`。
2. 缺 `P3` 或 header 行。
3. 循环范围与数组维度不一致（`picture[x][y]` 越界）。
4. 颜色值/变量名写错。
5. 文件没 `close()` 或文件名没声明。

**常见题 4：国旗**

- 先确认比例（x:y 还是 y:x）。
- 用“图层”：先铺底色，再画条纹/十字。
- 每条条纹写清 x/y 的起止范围。

### 8.6 Week 10：vector 与 stack

**常见题 1：vector 排序**

```cpp
void sort(vector<float> &v) {   // 必须引用，才能改原 vector
    int total = v.size();
    for (int pass = 0; pass < total; pass++) {
        for (int i = 0; i < total - 1; i++) {
            if (v[i] > v[i + 1]) {
                float temp = v[i];
                v[i] = v[i + 1];
                v[i + 1] = temp;
            }
        }
    }
}
```

> 把参数改成 `vector<float> v`（传值）后，函数内排序的是副本，main 里的 vector 不变。

**常见题 2：stack 输出**

```text
push(27), push(83), pop(), push(56)
栈（底→顶）：27, 56
全部弹出并打印：56, 27
```

**常见题 3：6 个错误（bank account）**

常见错误类型：

- 类外定义方法漏 `bank_account::`。
- `accounts` 没声明/没 `#include <vector>`。
- `getnum()` 不存在（应写 getter）。
- `if (num != search)` 逻辑反了（应 `==`）。
- `enteraccounts()` 没有把 `temp` `push_back` 进 vector。
- `cin >>` 后 `getline` 没清回车。

### 8.7 Week 11：链表

**常见题 1：前插/后插 3 个节点**

- 前插：循环 3 次，`temp->loaddata(number, listpointer); listpointer = temp;` → 输出倒序。
- 后插：先建第一个节点，`lastnode` 指向它；后续 `lastnode->setnext(temp); lastnode = temp;` → 输出同序。

**常见题 2：删除第 3 个节点**

```cpp
ptr1 = listpointer;
ptr2 = ptr1->getnext();
ptr3 = ptr2->getnext();
ptr4 = ptr3->getnext();
ptr2->setnext(ptr4);
delete ptr3;
```

**常见题 3：找 5 个错误（flight list）**

常见 5 类：

1. `for (i = 0; i <= 3; i++)` 多跑一次 → `i < 3`。
2. 迭代器用 `ptr <= l.end()` → `ptr != l.end()`。
3. `ptr.display()` → `ptr->display()`。
4. `cin >> minutes` 后没 `getchar()`，下一条 `getline` 读到空行。
5. 变量名写错：`minute` vs `minutes`。

**常见题 4：STL list**

```cpp
list<int> l;
l.push_back(1);
l.push_back(2);
while (!l.empty()) {
    cout << l.front() << ", ";
    l.pop_front();
}
```

---

## 9. 资料依据与注意

### 9.1 主要依据

| 主题 | 文件 |
|---|---|
| Week5 讲义 | `Week5 Massey Machine/MASSEY machine week 5.pdf` |
| Week5 笔记 | `Week5 Massey Machine/Massey Machine week5.docx` |
| Week5 结构/挑战 | `Week5 Massey Machine/Massey Machine Slides.pdf` |
| Week6 指针 | `Week6 Pointers and Call by Reference/Section 6 - Pointers + call by reference.pdf` |
| Week7 类 | `Week7 Classes, objects and pointers/Section 7 - Classes + objects + pointers.pdf` |
| Week7 笔记 | `Week7 Classes, objects and pointers/class notes.docx` |
| Week7 扩展 | `Week7 Classes, objects and pointers/Section 7-Classes objects and pointers-extension.pptx` |
| Week8 讲义 | `week8 Recursion/Section 8 - Recursion + searching + backtracking.pdf` |
| Week8 笔记/代码 | `week8 Recursion/Week8-class note.docx`、`week8 Recursion/FactorialRecursion.cpp`、`LinearSearch.cpp`、`BinarySearch.cpp`、`CavesBacktrackingExample.cpp` |
| Week9 讲义 | `week9 Graphics + Command prompt/Section 9 - Graphics + Command prompt.pdf` |
| Week9 笔记/示例 | `week9 Graphics + Command prompt/Week9-class note.docx`、三个国旗示例的 `main.cpp` |
| Week10 讲义 | `Week10 Data Structures/Section 10 - Data Structures + vectors + stacks.pdf` |
| Week10 笔记/代码 | `Week10 Data Structures/Week10-class note.docx`、`Week10 Data Structures/vector.cpp`、`stack.cpp`、`Workshopsolutions.cpp` |
| Week11 讲义 | `Week11 Linked Lists/Section 11 - Linked lists.pdf` |
| Week11 笔记/代码 | `Week11 Linked Lists/Week11-class note.docx`、`Week11 Linked Lists/LinkedList.cpp`、`ListLibraryExample.cpp` |
| Workshop | Week5–11 的 workshop / programming practice 文档 |

### 9.2 资料中的注意点

1. **Week5 Example 4 的 R3**：PDF 说明文字写“R3 = -1”，但同页 trace 写 `R3 = 01`；实际 `19 - 18 = 1`，按 trace。
2. **Week5 的 AND 行**：`Massey Machine week5.docx` 里 AND 行的 C++ 等价写成 `Rx = Ry + Rz`，正确是 `Rx = Ry & Rz`；PDF 表格是对的。
3. **Week5 slides 的 1+2+…+10 循环**：代码先加、后 `i++`、再判 `i==10`，实际加的是 1..9；若要含 10，把上限设为 11 或调整判断位置。考试跟踪按代码实际执行。
4. **`FactorialRecursion.cpp`**：文件里把 base case 注释掉了，是课堂练习（用来观察 stack overflow），不是正确阶乘程序；正确版见 4.1。
5. **`stack.cpp`**：同时写了 `stack_class mystack;` 和 `stack<string> mystack;`，直接编译会重复定义；用哪种就注释掉另一种。
6. **`LinkedList.cpp`**：`insertAfter`/`removeNode` 的边界情况（位置超出表长、删除最后一个节点）没有处理完整；考试按讲义 Program 4 的四步法，并自己补 first/last 判断。
7. **爱尔兰国旗橙色**：PDF 写 `255,130,0`，示例代码写 `255,136,62`；考试若题目给颜色，按题目。
8. **PPM maxval**：课程约定写 `256`（0–255 共 256 级），标准 PPM 常用 255；考试按课程写 `256`。
9. **学生 workshop 作答**不是官方答案；本文只把它当题型参考，标准写法以讲义为准。

> 这份总结覆盖 **Week 5–11**；Week 12 的 namespaces/argc/argv 不在本文范围。
