# Section 6-3 练习与答案（商和余数的三种写法）

> **来源**：Week 6 幻灯片第 29–31 页的课堂练习与解答
> **前置知识**：`Section6-1`（指针）和 `Section6-2`（按值 / 按引用）
> **练习目标**：同一件事用三种传参方式各写一遍，彻底分清它们的区别。

---

## 一、题目

写 C++ 函数，计算两个整数 `a` 和 `b` 的**商**（`a / b`）和**余数**（`a % b`）。

要求用三种不同方式各写一个：

```cpp
// 1. 4 个参数，按地址传递（call by address，也就是传指针）
void callByAddress(int a, int b, int *q, int *r);

// 2. 4 个参数，按引用传递
void callByReference(int a, int b, int &q, int &r);

// 3. 只有 1 个参数，是一个数组
void usingArray(int args[]);
```

> 为什么需要“带回两个结果”？
> 因为 `return` 只能返回一个值，而商和余数是两个结果。

---

## 二、方法 1：按地址传递（传指针）

### 函数

```cpp
void callByAddress(int a, int b, int *q, int *r) {
    *q = a / b;      // 把商写进 q 指向的变量
    *r = a % b;      // 把余数写进 r 指向的变量
}
```

### 调用

```cpp
int q1, r1;
callByAddress(a1, b1, &q1, &r1);
```

### 逐行解释

| 代码 | 含义 |
|---|---|
| `int a, int b` | 输入，按值传递，函数只读 |
| `int *q, int *r` | 输出，传的是地址 |
| `*q = a / b;` | 找到 q 指向的变量，把商放进去 |
| `*r = a % b;` | 找到 r 指向的变量，把余数放进去 |
| `&q1, &r1` | 调用时传 q1、r1 的地址 |

> 记忆：**参数是 `int*`，调用就写 `&`，函数体里用 `*`。**

---

## 三、方法 2：按引用传递

### 函数

```cpp
void callByReference(int a, int b, int &q, int &r) {
    q = a / b;       // q 就是调用者变量的别名
    r = a % b;
}
```

### 调用

```cpp
int q2, r2;
callByReference(a2, b2, q2, r2);
```

### 逐行解释

| 代码 | 含义 |
|---|---|
| `int a, int b` | 输入，按值传递 |
| `int &q, int &r` | 输出，q、r 是调用者变量的别名 |
| `q = a / b;` | 直接改调用者的变量，不需要 `*` |
| `q2, r2` | 调用时直接写变量名，不需要 `&` |

> 记忆：**参数是 `int&`，调用直接写变量名，函数体里像普通变量一样用。**

---

## 四、方法 3：用数组

### 函数

```cpp
void usingArray(int args[]) {
    args[2] = args[0] / args[1];   // 商放在 args[2]
    args[3] = args[0] % args[1];   // 余数放在 args[3]
}
```

### 调用

```cpp
int args[4];
args[0] = a1;      // 第一个输入
args[1] = b1;      // 第二个输入
args[2] = 0;       // 先占位，用来放商
args[3] = 0;       // 先占位，用来放余数

usingArray(args);
cout << args[2] << endl;   // 商
cout << args[3] << endl;   // 余数
```

### 为什么数组能被函数改掉？

这是一个**很容易考**的点：

> 在 C++ 里，数组作为函数参数时，**不会复制整个数组**，而是传递**第一个元素的地址**。

所以：

```cpp
void usingArray(int args[])    // 看起来是数组
```

实际上等价于：

```cpp
void usingArray(int *args)     // 本质是指针
```

函数里的 `args[2]` 和调用者的 `args[2]` 是**同一块内存**，所以修改会保留下来。

> 这也解释了为什么数组参数不需要写 `&`：它本来就在“传地址”。

---

## 五、完整可运行程序

把三种方法放在一起：

```cpp
#include <iostream>
using namespace std;

void callByAddress(int a, int b, int *q, int *r);
void callByReference(int a, int b, int &q, int &r);
void usingArray(int args[]);

int main() {
    // 方法 1 用的变量
    int a1, b1, q1, r1;

    // 方法 2 用的变量
    int a2, b2, q2, r2;

    // 方法 3 用的数组：[0]=a, [1]=b, [2]=商, [3]=余数
    int args[4];

    cout << "Enter two integers:" << endl;
    cin >> a1 >> b1;

    // 复制一份给方法 2
    a2 = a1;
    b2 = b1;

    // 初始化输出变量
    q1 = q2 = r1 = r2 = 0;

    // 初始化数组
    args[0] = a1;
    args[1] = b1;
    args[2] = 0;
    args[3] = 0;

    // ---------- 方法 1：按地址 ----------
    callByAddress(a1, b1, &q1, &r1);
    cout << "Results from callByAddress:" << endl;
    cout << "Quotient: " << q1 << endl;
    cout << "Remainder: " << r1 << endl;

    // ---------- 方法 2：按引用 ----------
    callByReference(a2, b2, q2, r2);
    cout << "Results from callByReference:" << endl;
    cout << "Quotient: " << q2 << endl;
    cout << "Remainder: " << r2 << endl;

    // ---------- 方法 3：数组 ----------
    usingArray(args);
    cout << "Results from usingArray:" << endl;
    cout << "Quotient: " << args[2] << endl;
    cout << "Remainder: " << args[3] << endl;
}

void callByAddress(int a, int b, int *q, int *r) {
    *q = a / b;
    *r = a % b;
}

void callByReference(int a, int b, int &q, int &r) {
    q = a / b;
    r = a % b;
}

void usingArray(int args[]) {
    args[2] = args[0] / args[1];
    args[3] = args[0] % args[1];
}
```

### 运行示例

输入：

```
Enter two integers:
12 5
```

输出：

```
Results from callByAddress:
Quotient: 2
Remainder: 2
Results from callByReference:
Quotient: 2
Remainder: 2
Results from usingArray:
Quotient: 2
Remainder: 2
```

因为 `12 / 5 = 2`（整数除法，小数部分丢掉），`12 % 5 = 2`。

> ⚠️ 如果输入 `b = 0`，`a / b` 和 `a % b` 都会出错（除以零）。真实程序里应该先判断 `b != 0`，课件为了简化没有写。

![幻灯片 29：课堂练习题目](images/slide-29.png)

![幻灯片 30：参考解答 I](images/slide-30.png)

![幻灯片 31：参考解答 II](images/slide-31.png)

---

## 六、三种方法对比

| | 方法 1：指针 | 方法 2：引用 | 方法 3：数组 |
|---|---|---|---|
| 函数参数 | `int *q, int *r` | `int &q, int &r` | `int args[]` |
| 调用写法 | `f(a, b, &q, &r)` | `f(a, b, q, r)` | `f(args)` |
| 函数体写法 | `*q = ...` | `q = ...` | `args[2] = ...` |
| 能改调用者吗 | ✅ | ✅ | ✅ |
| 需要显式 `*` / `&` | 需要 | 声明处一个 `&` | 不需要 |
| 可读性 | 一般，容易乱 | ✅ 最好 | 适合批量数据 |
| 适用场景 | 需要显式地址操作 | **多个返回值首选** | 一组相关数据 |

### 一句话总结

> **同样的功能，引用写法最干净；指针写法最“底层”；数组写法适合“数据本来就是一组”的情况。**

---

## 七、额外练习

### 练习 1：预测输出

```cpp
#include <iostream>
using namespace std;

int main() {
    int a = 10;
    int *p = &a;
    int b = *p;

    *p = 20;
    b = b + 5;

    cout << a << " " << b << " " << *p << endl;
}
```

输出是什么？

### 练习 2：找错误

下面每段代码至少有一个错误，请指出并改正：

```cpp
// (a)
int *p;
p = 100;

// (b)
int *p;
*p = 5;

// (c)
void swap(int &x, int &y);
int main() {
    int a = 1, b = 2;
    swap(&a, &b);
}

// (d)
void f(int &x);
int main() {
    f(3);
}
```

### 练习 3：写一个 minMax 函数

写一个函数，同时求两个整数的**最小值**和**最大值**，用引用带回：

```cpp
void minMax(int a, int b, int &minValue, int &maxValue);
```

### 练习 4：三种方式写 swap

分别用“指针”和“引用”写 `swap`，并说明调用时有什么不同。

### 练习 5：解释数组参数

为什么下面这个函数能改掉调用者的数组？

```cpp
void doubleAll(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = arr[i] * 2;
    }
}
```

---

## 八、练习答案

<details>
<summary>点开看答案</summary>

### 练习 1

输出：

```
20 15 20
```

过程：

1. `a = 10`，`p` 指向 a；
2. `b = *p` → `b = 10`（复制的是值，不是地址）；
3. `*p = 20` → a 变成 20；
4. `b = b + 5` → b 变成 15（b 和 a 是独立变量）；
5. 输出 `a`、`b`、`*p` → `20 15 20`。

### 练习 2

**(a)** `p = 100;` 错误。指针只能装地址，不能装普通整数。

```cpp
int a = 100;
int *p = &a;
```

**(b)** `*p = 5;` 错误。`p` 没有初始化，是野指针。应先让它指向一个变量：

```cpp
int a;
int *p = &a;
*p = 5;
```

**(c)** 调用错误。引用参数应直接传变量名：

```cpp
swap(a, b);
```

**(d)** 错误。不能把常量 `3` 绑定到非 const 引用。应传一个变量：

```cpp
int x = 3;
f(x);
```

### 练习 3

```cpp
void minMax(int a, int b, int &minValue, int &maxValue) {
    if (a < b) {
        minValue = a;
        maxValue = b;
    } else {
        minValue = b;
        maxValue = a;
    }
}
```

调用：

```cpp
int lo, hi;
minMax(7, 3, lo, hi);
cout << lo << " " << hi << endl;   // 3 7
```

### 练习 4

指针版：

```cpp
void swapPtr(int *p1, int *p2) {
    int temp = *p1;
    *p1 = *p2;
    *p2 = temp;
}

// 调用
swapPtr(&a, &b);
```

引用版：

```cpp
void swapRef(int &x, int &y) {
    int temp = x;
    x = y;
    y = temp;
}

// 调用
swapRef(a, b);
```

区别：

- 指针版：声明和调用都要写 `*` / `&`，函数体用 `*`；
- 引用版：声明写一次 `&`，调用直接写变量名，函数体像普通变量。

### 练习 5

因为数组作为函数参数时，传递的是**第一个元素的地址**（数组会“退化”成指针），并不会复制整个数组。

所以 `arr[i]` 改的就是调用者原来的数组元素。

等价写法：

```cpp
void doubleAll(int *arr, int size);
```

</details>

---

## 九、交作业 / 考试前检查清单

- [ ] 知道 `&a` 是地址，`*p` 是地址里的值。
- [ ] 知道 `int *p` 中的 `*` 是“指针类型”，不是解引用。
- [ ] 知道 `int &x` 在参数列表里是“引用”，调用时不要写 `&`。
- [ ] 知道按值传递只复制，改不到调用者。
- [ ] 知道指针版 swap 要交换 `*ptr`，不能交换 `ptr`。
- [ ] 知道引用本质也是指针，只是语法上隐藏了。
- [ ] 知道数组参数传的是地址，所以能改原数组。
- [ ] 知道 `return` 只能返回一个值，多结果要用引用或指针带回。

---

## 十、这份笔记对应的原片

- 完整幻灯片：`原始资料/Week6-FabianasSlides.pdf`（第 29–31 页）
- 课程讲义：`原始资料/Section6-Notes.pdf`（第 1–7 页）

返回：`Section6-1-内存地址与指针.md`、`Section6-2-按值传递与按引用传递.md`。