# Week 10-03：栈 Stack（后进先出）

> 这一篇回答：**如果一种结构只允许你“从最上面放、从最上面拿”，它能用来干什么？**

---

## 1. 栈是什么

> **专业术语**：**栈（stack）** 是一种**只在一端**进行插入和删除的数据结构。这一端叫 **栈顶（top）**。

> **专业术语**：**LIFO** = **L**ast **I**n, **F**irst **O**ut，**后进先出**。最后放进去的元素，最先被取出来。

![栈：一摞盘子，只能从顶部取放](images/w10-stack-plates.png)

### 1.1 盘子比喻（讲义用的）

想象一摞盘子：

- 新盘子只能**放在最上面**。
- 拿盘子也只能**从最上面拿**。
- 你想拿最底下那个？必须先把上面的一个个拿走。

这就是栈。**所有操作都发生在顶部**，中间和底部的元素在正常情况下碰不到。

### 1.2 栈的三条规则

1. 插入只能在**顶部**（叫 `push`）。
2. 删除只能在**顶部**（叫 `pop`）。
3. 想找中间某个元素？只能不断 `pop`，直到它变成顶部。

⚠️ **不能随机访问**。栈没有 `stack[3]` 这种用法。这是它和数组最大的区别。

💡 **比喻**：栈像**只有一个开口的箱子**。你先放进去的东西被压在最底下，最后放的在最上面，也最先拿出来。

---

## 2. 栈的基本操作

| 操作 | 名称 | 作用 | 返回值 |
|---|---|---|---|
| 压栈 | `push(x)` | 把 x 放到顶部 | 无 |
| 弹栈 | `pop()` | 删除顶部元素 | **无**（不返回被删的值） |
| 看栈顶 | `top()` | 读取顶部元素 | 顶部元素的值 |
| 判空 | `empty()` | 栈是否为空 | `true` / `false` |
| 大小 | `size()` | 元素个数 | 整数 |

![栈的 push 与 pop：新元素放在最上面，也只能从最上面拿走](images/w10-stack-pushpop.png)

> 三幅图从左到右：初始栈、`push(7)` 之后、`pop()` 之后。注意 `pop()` 拿走的永远是当前最上面的那个元素。

🔥 **最容易混的一对：`top()` 和 `pop()`**

- `top()`：**只看不拿**，元素还在栈里。
- `pop()`：**拿走**，但**不告诉你拿的是什么**。

所以“取出并删除”要两步：

```cpp
char c = mystack.top();   // 先看
mystack.pop();            // 再删
```

💡 **比喻**：`top()` 是掀开箱子看一眼最上面是什么；`pop()` 是把它拿出来扔掉。你只看一眼就扔，当然不知道扔了什么。

⚠️ **对空栈调用 `top()` 或 `pop()` 是未定义行为**，程序可能崩溃。标准做法是先检查：

```cpp
if (!mystack.empty()) {
  char c = mystack.top();
  mystack.pop();
}
```

---

## 3. 程序 1：输入字符，倒序输出

### 3.1 整体目标

让用户不断输入字符，直到输入 `?` 为止；然后按**相反的顺序**把所有字符打印出来。

例如输入 `a b c ?`，输出 `c, b, a,`。

### 3.2 完整代码

```cpp
#include <iostream>
#include <stack>
using namespace std;

void displayandempty();

stack<char> mystack;

int main() {
  char ch;
  while (ch != '?') {
    cout << "Enter a character (? to stop) ";
    cin >> ch;
    if (ch != '?') {
      mystack.push(ch);
    }
  }
  displayandempty();
}

void displayandempty() {
  char k;
  cout << "The data in reverse order:\n";
  while (mystack.empty() != true) {
    k = mystack.top();
    cout << k << ", ";
    mystack.pop();
  }
  cout << endl;
  cout << "All items have now been removed from the stack\n";
}
```

### 3.3 逐句解释

#### 创建栈

```cpp
#include <stack>
stack<char> mystack;
```

- `<stack>`：栈所在的库。
- `stack<char>`：一个装 `char`（单个字符）的栈。
- `mystack`：栈的名字，全局变量，两个函数都能用。

和 vector 一样，尖括号里写元素类型。想装整数就 `stack<int>`。

#### 输入循环

```cpp
char ch;
while (ch != '?') {
  cout << "Enter a character (? to stop) ";
  cin >> ch;
  if (ch != '?') {
    mystack.push(ch);
  }
}
```

执行顺序：

1. 检查 `ch != '?'`。第一次 `ch` 还没赋值，值是**不确定的**——这是一个隐患（见下方说明）。
2. 提示用户输入。
3. `cin >> ch` 读一个字符。
4. 如果不是 `?`，压入栈。
5. 回到第 1 步。

⚠️ **代码隐患**：`char ch;` 没有初始化就参与 `while (ch != '?')` 判断。第一次判断用的是内存里的随机值，属于未定义行为。**正确写法**是先赋值，例如：

```cpp
char ch = ' ';   // 或 char ch = 0;
```

课程代码能跑，是因为运气好（那个随机值恰好不是 `?`）。自己写时要初始化。

更好的写法是用 `do-while`：

```cpp
do {
  cout << "Enter a character (? to stop) ";
  cin >> ch;
  if (ch != '?') mystack.push(ch);
} while (ch != '?');
```

#### 输出并清空

```cpp
void displayandempty() {
  char k;
  cout << "The data in reverse order:\n";
  while (mystack.empty() != true) {
    k = mystack.top();
    cout << k << ", ";
    mystack.pop();
  }
  ...
}
```

- `mystack.empty() != true` 就是“**只要栈不为空**”。
- 每次循环：读顶部 → 打印 → 删除顶部。
- 循环结束时，栈里一个元素都不剩（函数名 `displayandempty` 就是“显示并清空”的意思）。

📝 更自然的写法是 `while (!mystack.empty())`，效果完全一样。

### 3.4 执行过程（变量跟踪）

假设用户依次输入 `a`、`b`、`c`、`?`。

**输入阶段：**

| 输入 | 判断 | 动作 | 栈（底 → 顶） |
|---|---|---|---|
| `a` | 不是 ? | push('a') | `a` |
| `b` | 不是 ? | push('b') | `a, b` |
| `c` | 不是 ? | push('c') | `a, b, c` |
| `?` | 是 ? | 不压入，退出循环 | `a, b, c` |

**输出阶段：**

| 循环 | `top()` | 打印 | `pop()` 后栈 |
|---|---|---|---|
| 1 | `c` | `c, ` | `a, b` |
| 2 | `b` | `b, ` | `a` |
| 3 | `a` | `a, ` | 空 |
| 4 | 栈空，退出 | — | 空 |

**运行结果：**

```
Enter a character (? to stop) a
Enter a character (? to stop) b
Enter a character (? to stop) c
Enter a character (? to stop) ?
The data in reverse order:
c, b, a, 
All items have now been removed from the stack
```

**为什么是倒序？** 因为栈是 LIFO：最后进去的 `c` 在最上面，最先出来。

---

## 4. 自己实现一个栈（不用 `<stack>`）

讲义给了一个简化版实现，用**数组**模拟栈：

```cpp
class stack_class {
// WARNING: this stack cannot hold more than 1000 items
private:
  int total;
  int items[1000];
public:
  void push(int num);
  // include some other methods here
};

void stack_class::push(int num) {
  items[total] = num;
  total++;
}
```

### 4.1 思路

- `items[1000]`：一块固定大小的存储空间。
- `total`：当前装了**几个**元素，同时也正好是“下一个空位”的下标。
- 栈顶元素永远是 `items[total - 1]`。

```
total = 3
items: [8][2][10][ ][ ][ ]...
下标:    0  1   2  3  4  5
              ↑
           栈顶 (total-1)
```

### 4.2 `push` 做了什么

```cpp
items[total] = num;   // 放在当前空位
total++;              // 元素个数 +1
```

例：`total = 3` 时 push(7)：

1. `items[3] = 7`
2. `total = 4`
3. 新栈顶是 `items[3]`，正是 7 ✓

### 4.3 其他方法（示例 `stack.cpp` 里的完整版）

```cpp
void stack_class::pop() {
  total = total - 1;
}

string stack_class::top() {
  string topv = items[total - 1];
  return topv;
}

bool stack_class::empty() {
  if (total > 0) return false;
  else return true;
}
```

- `pop()`：只是把 `total` 减 1。**并没有真的擦掉数据**，只是“逻辑上不再属于栈”。下次 push 会覆盖它。
- `top()`：返回 `items[total-1]`。
- `empty()`：`total == 0` 就是空。

📝 **补充说明**：这种实现里，`pop()` 返回 `void`，和 STL 的 `stack` 一致；想拿值必须先 `top()`。

### 4.4 🔥 示例代码里的两个问题（一定要知道）

`stack.cpp` 直接复制运行是**编译不过**的，有两处问题：

**问题 1：`total` 没有初始化**

```cpp
class stack_class {
private:
  int total;          // ❌ 没有赋初值
  string items[1000];
```

`total` 的值是随机的，`push` 会写到 `items[随机数]`，直接越界。

✅ 解决：在构造函数里初始化，或声明时给初值：

```cpp
int total = 0;
```

或者在 `main` 里先调用一个 `init()`。

**问题 2：两个同名变量**

```cpp
stack_class mystack;     // 自定义栈
stack<string> mystack;   // STL 栈
```

同一个作用域里声明了两个都叫 `mystack` 的变量，编译器会报“重复定义”。

✅ 解决：**注释掉其中一个**，只留你要测试的那个。示例代码的本意是让你二选一。

⚠️ 除了这两个，`pop()` 在空栈上调用会把 `total` 变成 -1，再 `push` 就越界；`top()` 在空栈上会读 `items[-1]`。**这些边界检查在实际使用中必须补上**：

```cpp
void stack_class::pop() {
  if (total > 0) total--;
}

string stack_class::top() {
  if (total > 0) return items[total - 1];
  return "";   // 或者报错
}
```

---

## 5. 栈的用途

### 5.1 撤销（Undo）

扩展幻灯片用一个编辑器举例：

| 操作 | 栈的变化 |
|---|---|
| 输入 “Add Function” | push(“Add Function”) |
| 输入 “Delete Word” | push(“Delete Word”) |
| 输入 “Indent Comment” | push(“Indent Comment”) |
| 按 Ctrl+Z | pop() → 撤销 “Indent Comment” |
| 再按 Ctrl+Z | pop() → 撤销 “Delete Word” |
| 再按 Ctrl+Z | pop() → 撤销 “Add Function” |

💡 为什么用栈？因为**最后做的操作应该最先被撤销**。这正是 LIFO。

### 5.2 十进制转二进制

讲义给了一个经典例子：不断除以 2，余数从**低位到高位**产生，但写出来要**反过来**。栈正好能反转顺序。

```cpp
#include <iostream>
#include <stack>
using namespace std;

stack<int> digits;

int main() {
  int num;
  cout << "Enter a decimal number ";
  cin >> num;
  while (num > 0) {
    digits.push(num % 2);   // 余数入栈
    num = num / 2;          // 除以 2
  }
  cout << "The binary number is ";
  while (digits.empty() != true) {
    cout << digits.top();   // 从高位到低位输出
    digits.pop();
  }
  cout << endl;
}
```

**以 13 为例：**

| 步骤 | num | `num % 2`（余数） | 压入后栈（底→顶） | `num / 2` |
|---|---|---|---|---|
| 1 | 13 | 1 | `1` | 6 |
| 2 | 6 | 0 | `1, 0` | 3 |
| 3 | 3 | 1 | `1, 0, 1` | 1 |
| 4 | 1 | 1 | `1, 0, 1, 1` | 0 |
| 5 | 0 | 循环结束 | — | — |

弹出顺序：`1, 1, 0, 1` → 输出 **1101**。

验算：`1×8 + 1×4 + 0×2 + 1×1 = 13` ✓

**为什么栈能解决？** 因为最先算出的余数是**最低位**，最后算出的才是**最高位**；栈把顺序倒过来，正好先输出最高位。

⚠️ **输入 0 的情况**：`while (num > 0)` 一次都不执行，最后什么也不输出。严谨的程序应特判 `num == 0`，输出 `0`。

### 5.3 其他用途（了解）

- 括号匹配检查：遇到左括号 push，右括号 pop 并比对。
- 函数调用（见下一篇的内存栈）。
- 浏览器“后退”、计算器表达式求值、深度优先搜索。

---

## 6. 栈的优缺点

### 6.1 优点

| 优点 | 说明 |
|---|---|
| 规则简单 | 只有顶部能操作，不容易想错 |
| 实现容易 | 一个数组 + 一个计数器就够了 |
| 天然适合 LIFO 场景 | 撤销、反转、括号匹配 |

### 6.2 缺点

| 缺点 | 说明 |
|---|---|
| 不能随机访问 | 想拿中间的元素，必须一个个弹出 |
| 可能栈溢出 | 放太多元素，超出容量 |
| 只能后进先出 | 需要先进先出的场景（如排队）不能用它 |

⚠️ **关于“栈溢出”的两种含义**（讲义这里容易混）：

1. **自定义栈满了**：`items[1000]` 只能装 1000 个，第 1001 个就写越界。
2. **内存栈（call stack）用完**：函数调用/递归太深，系统为函数调用预留的栈空间耗尽。这是下一篇的主题。

讲义原文 “create too many objects on the stack can increase the risk of stack overflow” 更接近第 2 种（内存栈）。**注意区分：数据结构课里的 “stack” 和操作系统里的 “stack” 不是同一个东西，只是都遵循 LIFO。**

📝 **补充说明**：标准库的 `stack` 默认用 `deque` 在**堆**上存元素，本身不在调用栈上；所以“往 `stack` 里放一百万个数”通常不会导致调用栈溢出，而是占堆内存。真正导致调用栈溢出的是**递归调用**或**巨大的局部数组**。

---

## 7. 常见错误

| 错误 | 后果 | 解决 |
|---|---|---|
| 空栈调用 `top()`/`pop()` | 崩溃或未定义行为 | 先 `empty()` 检查 |
| 以为 `pop()` 会返回值 | 编译错误 | 先 `top()` 再 `pop()` |
| 循环里忘了 `pop()` | 死循环，永远不空 | 每次循环都 pop |
| 想用 `stack[2]` 访问 | 编译错误 | 栈不支持下标 |
| 自定义栈的 `total` 没初始化 | 越界写 | 初始化为 0 |
| 同时声明两个 `mystack` | 重复定义 | 注释掉一个 |
| 把“数据结构栈”和“内存栈”混为一谈 | 概念混乱 | 记住两者只是同名 |

---

## 8. 本篇小结

| 问题 | 答案 |
|---|---|
| 栈是什么 | 只在一端操作的数据结构 |
| LIFO | 后进先出 |
| 顶部叫什么 | top（栈顶） |
| 压入 | `push(x)` |
| 弹出 | `pop()`（不返回值） |
| 看顶部 | `top()` |
| 判空 | `empty()` |
| 能随机访问吗 | 不能 |
| 典型用途 | 撤销、反转、进制转换、递归 |
| 用数组怎么实现 | `items[total] = x; total++;` |

---

## 🧪 自测

1. 依次 push 1、2、3，然后连续 pop 两次，取出的是什么？栈里还剩什么？
2. `top()` 和 `pop()` 的区别是什么？
3. 为什么空栈不能 `pop()`？
4. 用栈把十进制 6 转成二进制，写出每一步。
5. 自定义栈里 `total` 的作用是什么？为什么必须初始化为 0？
6. 为什么编译器编辑器的“撤销”适合用栈？
7. `stack.cpp` 为什么直接编译会失败？至少说出一个原因。
8. 栈能用来实现“先进先出”的排队吗？为什么？

<details>
<summary>答案</summary>

1. 先弹出 3，再弹出 2；栈里还剩 `1`。
2. `top()` 只读取顶部元素，不删除；`pop()` 删除顶部元素，不返回它的值。
3. 空栈没有顶部元素，`pop()` 会访问不存在的位置，属于未定义行为。
4. 6%2=0 入栈，6/2=3；3%2=1 入栈，3/2=1；1%2=1 入栈，1/2=0。栈内（底→顶）`0,1,1`，弹出输出 `1,1,0`，即 110。
5. `total` 记录元素个数，同时是下一个空位的下标；不初始化为 0 就会用随机下标写入，越界。
6. 因为撤销总是针对“最近一次操作”，正好是 LIFO。
7. ① `total` 未初始化；② 同时声明了 `stack_class mystack` 和 `stack<string> mystack`，重复定义。
8. 不能。栈是后进先出，排队需要先进先出（FIFO），应该用队列（queue）。

</details>

---

**上一篇**：[02 vector](Week10-02-vector.md)　|　**下一篇**：[04 内存栈与递归](Week10-04-内存栈与递归.md)