# 159.102 Quiz 2 考前最后大复习

> **适用**：明天考试前的最后一遍。  
> **依据**：`quiz2/Preparing for Final Exam.pdf` + Week 5–11 讲义、笔记、workshop、示例代码。  
> **考试通知写的时间**：**2026 年 12 月 4 日（周五）14:30–17:30**，3 小时，闭卷，机房电脑，无 IDE/网络。  
> **提醒**：你说“明天考”，但 PDF 写的是 12 月 4 日；出发前再核对一下学校最新通知/考场时间。下面按通知的 **Week 5–11、六题 50 分**整理。

---

## 0. 考前 60 秒：考试怎么考

| 项目 | 内容 |
|---|---|
| 形式 | 闭卷、线下监考、机房电脑；**没有 IDE、没有网络、没有外部软件** |
| 范围 | **Week 5–11**；Week 12 不考 |
| 总分 | **50 分**，占课程 **40%** |
| 六题 | Q1 6；Q2 7；Q3 6；Q4 6；Q5 15；Q6 10 |
| 高分关键 | **Q5 + Q6 = 25 分，占总分一半** |
| 答题 | 下载 `159102-FinalExam-2026.pdf` 和 `159102-answer-sheet.txt`；答案写进 answer sheet；文件名改成 **[Massey ID]-[Full Name].txt**；最后上传 |
| 必带 | 学生证、笔；不用带笔记本电脑；草稿纸会发并收回；计算器允许但可能用不上 |
| 老师强调 | Q3 **不要求设计新递归程序**；Q4 **不要求设计新图像**；Q5 **要求完整程序**；Q6 **找 5 个错误** |

**时间分配（180 分钟）**：

| 时间 | 题目 |
|---|---|
| 0–5 | 通读全卷 |
| 5–25 | Q1 MASSEY |
| 25–50 | Q2 指针/引用/栈 |
| 50–70 | Q3 递归/查找/回溯 |
| 70–90 | Q4 图形 |
| 90–140 | Q5 类 + vector（必须留 50 分钟） |
| 140–175 | Q6 找错 |
| 175–180 | 检查文件名、补空白 |

> 某题卡住超过计划时间，先跳过；Q1 做得再完美，也不值得让 Q5 空着。

---

## 1. 六题得分地图

| 题 | 分值 | 考什么 | 你必须会 |
|---|---:|---|---|
| Q1 | 6 | MASSEY 机器码 | 读指令、跟踪 PC/IR/寄存器/内存、写简单程序 |
| Q2 | 7 | 指针、引用、栈 | `&`/`*`/`->`、三种传参、栈的 LIFO |
| Q3 | 6 | 递归、查找、回溯 | 递归展开、线性/二分比较次数、`marked` 防死循环 |
| Q4 | 6 | 图形、PPM | header、RGB、`picture[x][y]`、行优先 |
| Q5 | 15 | 类 + `vector` | 从零写完整程序：类、方法、vector、统计 |
| Q6 | 10 | 类 + 链表找错 | Node/listpointer、前插/后插/删除、5 类错误 |

**一句话策略**：**Q1/Q2/Q3/Q4 拿稳基础分（25 分），Q5 写完整（15 分），Q6 按五类扫（10 分）。**

---

## 2. Q1：MASSEY（6 分）

### 2.1 13 条指令（看到 4 位十六进制就要会拆）

| 机器码 | 含义 | 公式 |
|---|---|---|
| `1xYZ` | 立即数 | `Rx = YZ`（YZ 只有 8 位，00–FF） |
| `20xy` | 寄存器复制 | `Rx = Ry`（第 2 位固定是 0） |
| `3xYZ` | 读内存 | `Rx = M[YZ]` |
| `4xYZ` | 写内存 | `M[YZ] = Rx` |
| `6xyz` | 加 | `Rx = (Ry + Rz) & 0xFFFF` |
| `70x0` | 取负 | `Rx = (~Rx + 1) & 0xFFFF` |
| `8xYZ` | 右移 | `Rx = Rx >> YZ` |
| `9xYZ` | 左移 | `Rx = (Rx << YZ) & 0xFFFF` |
| `Axyz` | AND | `Rx = Ry & Rz` |
| `Bxyz` | OR | `Rx = Ry \| Rz` |
| `Cxyz` | XOR | `Rx = Ry ^ Rz` |
| `DxYZ` | 条件跳转 | `if (Rx == R0) PC = YZ; else PC++` |
| `E000` | 停机 | — |

### 2.2 四个必背模板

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

**乘法（没有 MUL）**：

```text
P = 0
while (b != 0) {
    if (b & 1) P = P + a;
    a = a << 1;
    b = b >> 1;
}
```

**IF / 循环**：

```text
if (x >= y)  ⇔  (x-y) & 0x8000 == 0
if (x <  y)  ⇔  (x-y) & 0x8000 != 0
无条件跳转：D0YZ（R0 == R0，永远相等）
```

循环骨架：

```text
R0 = 0（给 JUMP 用）
R1 = 计数器 / 累加器
loop:
  ... 循环体 ...
  if (R1 == R0) goto end
  goto loop
end:
  HALT
```

### 2.3 跟踪题怎么写

| 执行地址 | 指令 | 动作 | 执行后关键值 |
|---|---|---|---|
| 00 | `...` | `R1 = ...` | R1 = ... |
| 01 | `...` | `...` | ... |

步骤：

1. `IR = M[PC]`，按 opcode 拆。
2. 普通指令 `PC++`；`D` 指令看 `Rx == R0`。
3. 逐条更新寄存器/内存。
4. 16 位截断；答案写 4 位十六进制。
5. 最后检查有没有执行到数据区。

### 2.4 Q1 最容易被扣分的点

- `1xYZ` 是立即数，`3xYZ` 是访存；不要混。
- `20xy` 第 2 位固定 0；`20A7` 是 `RA = R7`。
- `70x0` 第 3 位才是寄存器；**`7030` 才是 R3 取负**，`7300` 不是。
- `DxYZ` 是和 **R0** 比，不是和 0 比；通常先把 R0 设 0。
- `9008` 是左移 **8 位**，不是 8 个十六进制位。
- 数据不要放在 PC 会执行到的地址。
- 程序末尾要有 `E000`。

---

## 3. Q2：指针、引用、栈（7 分）

### 3.1 三个符号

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

### 3.2 三种传参（必考）

| 方式 | 函数参数 | 调用 | 能否改 main |
|---|---|---|---|
| 传值 | `void f(int x)` | `f(a)` | 不能（副本） |
| 传指针 | `void f(int *p)` | `f(&a)` | 能（`*p` 改） |
| 传引用 | `void f(int &r)` | `f(a)` | 能（`r` 是别名） |

**swap 模板**：

```cpp
// 传值：不工作
void swop(int x, int y) { int t=x; x=y; y=t; }

// 传指针：工作
void swop(int *p1, int *p2) { int t=*p1; *p1=*p2; *p2=t; }
// 调用 swop(&a, &b);

// 传引用：工作
void swop(int &x, int &y) { int t=x; x=y; y=t; }
// 调用 swop(a, b);
```

### 3.3 栈（LIFO）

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

> 输入 `A, B, C` → 输出 `C, B, A`。`top()` 后必须 `pop()`，否则死循环。

### 3.4 Q2 易错

- `int* p1, p2;` 只有 p1 是指针。
- `ptr = 3;` 错；应先 `ptr = &x;` 或 `new`。
- 解引用 `NULL`/野指针。
- 引用参数调用不要写 `&a`；指针参数要写 `&a`。
- 栈当队列：输出顺序反了。
- `pop()` 以为会返回值。

---

## 4. Q3：递归、查找、回溯（6 分）

### 4.1 递归三件套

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

`factorial(3)`：`3 → 2 → 1 → 0`，回代 `1 → 1 → 2 → 6`（结果是 6）。

> 没有 base case → 无限递归 → **stack overflow**。阶乘增长快，`int` 会溢出；考试重点答“溢出，结果错误”。

### 4.2 线性 vs 二分

| | 线性查找 | 二分查找 |
|---|---|---|
| 数据 | 不必排序 | **必须排序** |
| 复杂度 | O(N) | O(log N) |
| 比较次数 | 最坏 N | 最坏约 `⌊log₂N⌋+1` |
| 写法 | 从头到尾 | `middle=(first+last)/2` |

**二分模板**：

```cpp
int binarysearch(int first, int last, int search) {
    if (first > last) return -1;          // base：找不到
    int middle = (first + last) / 2;
    if (search == id[middle]) return middle;
    if (search > id[middle])
        return binarysearch(middle + 1, last, search);
    return binarysearch(first, middle - 1, search);
}
```

**数比较次数**：画表，写 `first/last/middle`，每次 `==` 算一次。

> 课程 `linearsearch` 没有 `break`：严格按代码会扫完整个区间；题目只问“找到要几次”时通常按“找到就停”。两种口径都要知道。

### 4.3 回溯（防死循环）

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
2. 开始时 `removeallmarks()`。
3. 进入时先检查，再标记，然后递归门。

> `setmark` 放在循环之后 = 还没标记就递归，仍会绕圈。

### 4.4 Q3 易错

- 忘记 base case，或 `x==1` / `x==0` 写错。
- 二分用于未排序数组。
- `middle` 用浮点。
- 只数循环轮数，不数每次 `==`。
- 回溯只加 `marked` 不检查，或忘记清空。

---

## 5. Q4：图形、PPM（6 分）

### 5.1 像素与 RGB

```text
像素数 = width × height
每像素 3 字节（R,G,B 各 1 字节，0–255）
图像字节数 = width × height × 3
```

- 坐标：x 向右，y **向下**。
- 黑 `(0,0,0)`，白 `(255,255,255)`，红 `(255,0,0)`，绿 `(0,255,0)`，蓝 `(0,0,255)`，青 `(0,255,255)`，黄 `(255,255,0)`。

### 5.2 PPM P3 header

```text
P3
# image.ppm
500 250
256
```

| 行 | 内容 |
|---|---|
| 1 | `P3` |
| 2 | `# 文件名` |
| 3 | **宽 高**（先 x 后 y） |
| 4 | `256`（0–255 共 256 级） |

数据：每个像素 `R G B`；一行写完 `endl`，再下一行。

### 5.3 pixel_class + 二维数组

```cpp
class pixel_class {
private:
    int red, green, blue;
public:
    void loaddata(int v1, int v2, int v3);
    void datatofile(fstream &ppmfile);
};

void pixel_class::loaddata(int v1, int v2, int v3) {
    red = v1;
    green = v2;
    blue = v3;
}

void pixel_class::datatofile(fstream &ppmfile) {
    ppmfile << red << " " << green << " " << blue << "  ";
}
```

```cpp
pixel_class picture[W][H];
for (y = 0; y < H; y++) {
    for (x = 0; x < W; x++) {
        picture[x][y].datatofile(myfile);
    }
    myfile << endl;
}
```

- **y 外层、x 内层**；反过来图像会转置。
- `datatofile` 必须 `fstream &`（文件流不能复制）。

### 5.4 国旗范围（背比例）

| 国旗 | 尺寸 | 比例 | 关键范围 |
|---|---|---|---|
| 爱尔兰 | 500×250 | y:x = 1:2 | 绿 x=0..166；白 167..332；橙 333..499 |
| 瑞典 | 480×300 | y:x = 5:8 | 蓝底；竖黄条 x=150..210；横黄条 y=120..180 |

> 爱尔兰橙色 PDF 写 `255,130,0`，示例代码写 `255,136,62`；题目给哪个用哪个。

### 5.5 Q4 易错

- PPM 第 3 行写成“高 宽”。
- `picture[x][y]` 越界。
- 忘记每行 `endl`。
- `datatofile(fstream ppmfile)` 漏 `&`。
- 颜色顺序写成 BGR。
- 把 `256` 当像素最大值（像素最大 255）。

---

## 6. Q5：类 + vector 完整程序（15 分）

### 6.1 类的最小骨架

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
};
```

规则：

```text
数据 private
方法 public
需要读 → get 方法
需要写 → set 方法
类外定义 → Item::method
类定义末尾 → };
```

### 6.2 vector 五个方法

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

### 6.3 完整程序模板（背结构）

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
    if (name == "END") return;   // 结束标志：不再读价格/数量
    cout << "Price: ";
    cin >> price;
    cout << "Qty: ";
    cin >> qty;
    getchar();                    // 清掉回车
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

### 6.4 Q5 评分点

| 评分点 | 分值 | 检查 |
|---|---:|---|
| 类定义 | 4 | 数据 private、方法 public、类型正确 |
| 成员函数 | 4 | `loaddata`/`display`/getter、`Item::` |
| vector + 输入 | 3 | `#include <vector>`、`push_back`、循环 |
| 处理/输出 | 3 | 遍历、筛选、平均、条件 |
| 完整性/边界 | 1 | `n>0`、`return 0`、分号 |

### 6.5 Q5 易错

- `cin >> n` 后直接 `getline` → 第一个名字空行；要 `getchar()`。
- `v[i]` 在 `push_back` 之前用。
- `for (i=0; i<=v.size(); i++)` 越界。
- 平均时不判断 `n==0`。
- 类外定义漏 `Item::`。
- main 直接访问 private。
- 类定义末尾漏 `;`。

---

## 7. Q6：链表找 5 个错误（10 分）

### 7.1 Node 与 listpointer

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

### 7.2 四个操作（记顺序）

**前插**：

```cpp
temp = new Node;
temp->loaddata(v, listpointer);
listpointer = temp;
```

**后插**：

```cpp
temp = new Node;
temp->loaddata(v, NULL);
lastnode->setnext(temp);
lastnode = temp;
```

**删除**：

```cpp
temp2 = temp->getnext();
previous->setnext(temp2);
delete temp;
```

> 如果删的是**第一个节点**：没有 `previous`，要写 `listpointer = temp2;` 再 `delete temp;`。

**遍历**：

```cpp
current = listpointer;
while (current != NULL) {
    cout << current->getvalue() << ", ";
    current = current->getnext();
}
```

> **绝对不要 `current++`**：链表节点不连续。

### 7.3 找错“五连扫”

1. **语法**：类末尾 `};`、函数声明、分号。
2. **权限**：main 是否直接访问 `node->value`（private）→ 用 `getvalue()`。
3. **循环**：`i <= 3` 是否多跑一次；遍历是否 `current = current->getnext()`。
4. **指针**：`listpointer` 是否 `NULL`；新节点 `next` 是否设置；`->` vs `.`；`new/delete`。
5. **输入**：`cin >>` 后 `getline` 是否 `getchar()`。

### 7.4 Q6 答题格式

每个错误写：

```text
第 X 行：____
错误类型：编译错 / 逻辑错
原因：____
改正：____
```

> 题目说 5 个就写 5 个最确定的；不要拿“按值传 list 效率低”凑数。

---

## 8. 最后 20 条必背

1. `1xYZ` 立即数；`3xYZ` 访存。
2. `20xy` 第 2 位固定 0。
3. `70x0` 取负；**`7030` 才是 R3 取负**。
4. `DxYZ` 和 **R0** 比；`D0YZ` 永远跳。
5. `9008` 是左移 8 **位**。
6. 减法 = 取负 + 加法。
7. 乘法 = 移位相加。
8. `x>=y` ⇔ `(x-y)&0x8000 == 0`。
9. `*(&x) == x`。
10. 传值 = 副本；传指针/引用能改 main。
11. 栈 LIFO；`top()` 不删，`pop()` 不返回值。
12. 二分查找必须排序；`middle=(first+last)/2`。
13. 递归必须有 base case。
14. 回溯防死循环：`marked` + 开始清空 + 进入检查/设置。
15. PPM header：`P3`、`# 文件`、**宽 高**、`256`。
16. PPM 写文件：y 外层、x 内层、每行 `endl`；`fstream &`。
17. 类：数据 private，方法 public。
18. vector：`push_back`、`size()`；下标只能访问已存在元素。
19. 链表：`current = current->getnext()`，不是 `current++`。
20. **Q5 + Q6 = 25 分**，不要留空。

---

## 9. 今晚 3 小时复习计划

| 时间 | 做什么 |
|---|---|
| 0:00–0:40 | Q1 指令表 + 四个模板；Q2 三种传参 + 栈输出 |
| 0:40–1:10 | Q3 递归/二分/回溯；Q4 PPM header + 双层循环 |
| 1:10–2:00 | **手写一遍 Q5 完整程序**（类 + vector + 平均 + 边界） |
| 2:00–2:30 | Q6 五连扫 + 手写链表前插/遍历 |
| 2:30–3:00 | 背第 8 节 20 条 + 第 10 节一页速记；检查考试物品 |

> 今晚不要追求“看完所有资料”；**Q5/Q6 模板 + Q1/Q2 公式**优先。

---

## 10. 考试当天 Checklist

- [ ] 学生证、笔（至少两支）
- [ ] 不需要笔记本电脑（机房提供）
- [ ] 草稿纸会发并收回；计算器允许但可能用不上
- [ ] 确认考试时间/考场（通知写 12 月 4 日 14:30–17:30）
- [ ] 下载 `159102-FinalExam-2026.pdf` 和 `159102-answer-sheet.txt`
- [ ] answer sheet 改名：**[Massey ID]-[Full Name].txt**
- [ ] 六题都写，没有整题空白
- [ ] Q5 有 `#include`、类、方法、`main`
- [ ] Q6 正好 5 个错误，每个有“原因 + 改正”
- [ ] 上传 answer sheet（不是只保存）

---

## 11. 一页纸速记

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
D 和 R0 比；永远跳 D0YZ；9008 = 左移 8 位
0xFFFF=-1；0x8000 符号位
```

### 指针/栈

```text
&x 取地址；*p 解引用；p->m = (*p).m
传值=副本；传指针/引用=能改 main
栈 LIFO；push/pop/top/empty；top 不删，pop 不返回
```

### 递归/查找/回溯

```text
递归必须有 base case；没有 → stack overflow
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
vector：push_back / pop_back / size / v[i]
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

> **最后提醒**：进考场前只看这一页和第 8 节；Q5/Q6 模板在脑子里过一遍。不会的题先写结构/公式，拿过程分。