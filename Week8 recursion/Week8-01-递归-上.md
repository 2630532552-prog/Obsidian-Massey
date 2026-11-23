# Week 8-1 递归（上）：函数自己调用自己

> **一句话**：递归就是**函数自己调用自己**；但必须有一个“出口”（base case），否则会一直调用到程序崩溃。

---

## 一、先从一个生活例子说起

### 俄罗斯套娃

一个大娃娃里面装着一个中娃娃，中娃娃里面装着一个小娃娃，小娃娃里面还有一个更小的……

每个娃娃都在“重复同一个模式”：**打开，里面还有一个娃娃**。

### 镜子里看镜子

两面镜子对着放，你会看到镜子里有镜子，镜子里又有镜子……

### 词典里的递归

据说某本词典是这样解释的：

> **Recursion**（递归）：see **Recursion**（见“递归”）。

你去看“递归”这个词，它让你去看“递归”——永远绕不出来。

💡 **比喻**：递归就是“用自己解释自己”。但正常的递归必须有一个**停止点**，不能真的无限绕。

---

## 二、递归的正式定义

> **Recursion occurs when something is defined in terms of itself.**
> 递归就是：一个东西用“它自己”来定义。

在计算机里：

> **A recursive function is a function that calls itself.**
> 递归函数就是：函数体里调用自己的函数。

![递归函数调用自己](images/slide-01-recursion-call.png)

图中：

- `main()` 调用 `recurse()` —— 这是普通函数调用；
- `recurse()` 里面又调用 `recurse()` —— 这就是**递归调用**。

⭐ **重点**：递归函数和普通函数没有本质区别，唯一特别的地方是：**它在自己里面调用自己**。

---

## 三、数学里的递归定义

### 自然数的递归定义

```text
1. 如果 n 是自然数，那么 n + 1 也是自然数
2. 0 是自然数
```

第 1 条用“自然数”定义“自然数”，这就是递归。
第 2 条是起点，相当于 base case。

（讲义说：这个例子和本课无关，只是让你感受一下递归的定义方式。）

### 阶乘的递归定义

阶乘写作 `n!`：

```text
n! = n × (n-1) × (n-2) × ... × 2 × 1
```

例如：

```text
5! = 5 × 4 × 3 × 2 × 1 = 120
4! = 4 × 3 × 2 × 1 = 24
```

注意一个规律：

```text
5! = 5 × 4!
4! = 4 × 3!
3! = 3 × 2!
```

所以：

```text
n! = n × (n-1)!
```

这就是阶乘的**递归定义**：`n!` 用 `(n-1)!` 来定义。

---

## 四、base case：递归的出口

> **All recursive definitions (and recursive functions) must have a base case.**
> 所有递归定义和递归函数都必须有一个 base case。

**base case** 就是“**不再用自己**的那一次”。

对阶乘来说：

```text
0! = 1
```

为什么？因为如果再写 `0! = 0 × (-1)!`，就会没完没了地往负数走。

所以规定：**0 的阶乘等于 1**。到了这里，递归停止。

⭐ **重点**：

| 名称 | 作用 | 阶乘里的例子 |
|---|---|---|
| base case（基准情形/递归出口） | 让递归停下来 | `0! = 1` |
| recursive case（递归情形） | 把问题变小，再交给自己 | `n! = n × (n-1)!` |

💡 **比喻**：
- 递归 = 下楼。
- base case = 一楼。
- 如果楼没有一楼，你就会一直往下走，永远到不了底。

---

## 五、阶乘的递归程序

讲义里的完整程序：

```cpp
#include <iostream>
using namespace std;

int factorial(int x);          // 函数声明（告诉编译器有这个函数）

int main() {
    int n, f;
    cout << "Enter a positive integer value ";
    cin >> n;

    f = factorial(n);
    cout << "The factorial of " << n << " is " << f << endl;
}

int factorial(int x) {
    int result;

    if (x == 0) {
        return 1;              // base case：0! = 1
    }

    result = x * factorial(x - 1);   // 递归调用
    return result;
}
```

### 逐行理解

| 代码 | 意思 |
|---|---|
| `int factorial(int x);` | 提前声明：有个函数叫 factorial，接收 int，返回 int |
| `f = factorial(n);` | 在 main 里第一次调用 |
| `if (x == 0) return 1;` | 出口：到了 0 就返回 1，不再调用自己 |
| `x * factorial(x - 1)` | 把问题从 `x!` 变成 `(x-1)!`，变小了 |
| `return result;` | 把这一层算出的结果交回上一层 |

### ⚠️ 讲义配套的 `FactorialRecursion.cpp` 有一个“故意留的坑”

打开 `原始资料/FactorialRecursion.cpp`，你会看到：

```cpp
int factorial(int n) {
    // if (n > 1) {
    //     return n * factorial(n - 1);
    // } else {  // base case if(n <= 1)
    //     return 1;
    // }

    return n * factorial(n - 1);
}
```

**正确的 base case 被注释掉了**，真正执行的只有最后一行。

这意味着：这个文件如果直接编译运行，会**无限递归**，最后报 **stack overflow（栈溢出）**。

这是老师上课用来演示“没有 base case 会怎样”的反面例子。

### 运行效果（反面教材）

如果你直接运行未注释的版本，输入 `5`，程序**不会**输出 `120`，而是不断递归，最后崩溃。常见提示类似：

```text
Enter a non-negative number: 5
Segmentation fault: 11
```

（不同系统的提示可能不同：有的显示 `stack overflow`，有的直接崩溃。核心是：**没有 base case，程序停不下来**。）

你自己写作业时，一定要把 base case 加回来：

```cpp
int factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}
```

⚠️ **注意**：`n <= 1` 和 `n == 0` 在这里都对，因为 `1! = 1`。
但 `n <= 1` 会把负数也一并返回 1——这虽然能防止无限递归，可负数本来就没有阶乘。
所以更稳妥的做法是：在 `main` 里先检查 `n >= 0`，再调用 `factorial(n)`。

---

## 六、手动走一遍：`factorial(3)`

这是本课最重要的手算。**考试很可能让你写出调用过程。**

假设 `main` 调用 `factorial(3)`：

### 第一阶段：一路往下“递”

| 第几次调用 | x 的值 | 这一层在算什么 | 它在等谁 |
|---|---|---|---|
| call 1 | 3 | `result = 3 * factorial(2)` | 等 call 2 |
| call 2 | 2 | `result = 2 * factorial(1)` | 等 call 3 |
| call 3 | 1 | `result = 1 * factorial(0)` | 等 call 4 |
| call 4 | 0 | `return 1`（base case） | 不用等了 |

![阶乘递归的调用与返回示意](images/slide-02-factorial-trace.png)

> 这张图以 `factorial(4)` 为例：左边箭头向下是“递”，右边虚线箭头向上是“归”。
> 每一层都在等下一层的结果，拿到结果后再乘上自己的 `n`。

### 第二阶段：一路往上“归”

```text
call 4 返回 1
call 3 算出 1 * 1 = 1，返回 1
call 2 算出 2 * 1 = 2，返回 2
call 1 算出 3 * 2 = 6，返回 6
main 收到 6
```

### 结果

```text
factorial(3) = 6
```

⭐ **重点**：递归有两个阶段：

1. **递**：一层一层往下调用，问题越来越小；
2. **归**：到了 base case 后，一层一层往上返回，把结果乘起来。

💡 **比喻**：
你在公司问老板一个问题，老板说“我先问经理”，经理说“我先问组长”，组长说“我先问前台”，前台直接知道答案。
然后答案从前台 → 组长 → 经理 → 老板 → 你，一层层传回来。
**每个人都在等下面的人回答**，这就是递归调用栈。

---

## 七、计算机怎么“记住”每一层？

讲义里有一句很重要的话：

> The computer needs to “remember” where it is.
> 计算机必须记住“我当前算到哪了”。

`factorial(3)` 在等 `factorial(2)` 的时候，它必须记住：

- 我现在是 `x = 3`；
- 我等会儿要用 `3 * (下面传回来的结果)`；
- 我算完之后要返回给 `main`。

这些信息放在哪里？**栈（stack）**。

### 栈是什么？

💡 **比喻**：一摞盘子。

- 每调用一次函数，就往最上面放一个盘子（保存这一层的参数、局部变量、返回地址）。
- 函数返回时，把最上面的盘子拿走。
- 最后放上去的，最先拿走 —— 这叫 **LIFO**（Last In, First Out，后进先出）。

`factorial(3)` 的栈大致是：

```text
| call 4: x = 0 |  ← 最上面，最先返回
| call 3: x = 1 |
| call 2: x = 2 |
| call 1: x = 3 |
+---------------+
| main          |
+---------------+
```

call 4 返回后，它的盘子被拿走；然后 call 3 返回，依此类推。

### 栈溢出 stack overflow

如果递归没有 base case，或者层数太多，盘子会一直往上堆，最后**桌子放不下**——这就是 **stack overflow**。

⚠️ **易错**：栈溢出不是“内存不够”，而是“调用层数太深，栈空间用完了”。

---

## 八、完整运行结果

输入 `3`：

```text
Enter a positive integer value 3
The factorial of 3 is 6
```

输入 `5`：

```text
Enter a positive integer value 5
The factorial of 5 is 120
```

---

## 九、这一节的重点与难点

### ⭐ 重点

1. 递归函数的定义：函数自己调用自己。
2. 递归必须有 **base case**。
3. 阶乘的递归定义：`n! = n × (n-1)!`，`0! = 1`。
4. 会手算 `factorial(3)`、`factorial(4)` 的调用与返回过程。
5. 知道递归调用会占用**栈**空间。

### 🔥 难点

1. **“递”和“归”是两个方向**：先往下调用，再往上返回。
2. **每一层都有自己的局部变量**：call 1 的 `result` 和 call 2 的 `result` 不是同一个。
3. **栈的 LIFO 顺序**：最后调用的最先返回。

### ⚠️ 易错

1. 忘记写 base case。
2. base case 写错，导致永远到不了。
3. 递归调用写成 `factorial(n + 1)`，越走越远。
4. 直接运行 `FactorialRecursion.cpp` 的未注释版本，导致栈溢出。

---

## 十、自测

1. 用一句话解释什么是递归函数。
2. 阶乘的递归定义是什么？base case 是什么？
3. `factorial(4)` 的调用顺序是怎样的？最后结果是多少？
4. 如果没有 base case，会发生什么？
5. 计算机用什么结构保存每一层递归调用的信息？
6. 为什么说递归有“递”和“归”两个阶段？

### 答案

1. 函数在自己的函数体里调用自己。
2. `n! = n × (n-1)!`；base case 是 `0! = 1`。
3. `4 → factorial(3) → factorial(2) → factorial(1) → factorial(0)`；返回 `1 → 1 → 2 → 6 → 24`，结果是 24。
4. 会无限调用自己，直到栈空间用完，发生 stack overflow。
5. 栈（stack）。
6. 先一层层向下调用（递），到达 base case 后再一层层向上返回（归）。

---

## 下一步

继续看：[Week8-01-递归-下](Week8-01-递归-下.md)