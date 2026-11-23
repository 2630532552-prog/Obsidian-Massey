# Section 6-2 按值传递与按引用传递（Call by Value & Call by Reference）

> **来源**：159.102 Notes – Section 6（第 4–7 页）+ Week 6 幻灯片第 18–28 页
> **前置知识**：先看 `Section6-1-内存地址与指针.md`，知道 `&`、`*`、指针是什么。
> **本课要解决的问题**：**函数怎么才能改到 main 里的变量？**

---

## 先看一个“看起来完全正确”的程序

我们想写一个函数，交换两个变量的值：

```cpp
#include <iostream>
using namespace std;

void swap(int x, int y);

int main() {
    int a, b;
    a = 3;
    b = 5;

    cout << "a is " << a << " and b is " << b << endl;
    swap(a, b);
    cout << "a is " << a << " and b is " << b << endl;
}

void swap(int x, int y) {
    int temp;
    temp = x;
    x = y;
    y = temp;
}
```

输出却是：

```
a is 3 and b is 5
a is 3 and b is 5
```

**没换成功！** 为什么？

因为 C++ 默认使用 **按值传递（call by value）**。

> 小提示：老师讲义里有时把 swap 拼成 `swop`，意思完全一样，都是“交换”。

![幻灯片 18：按值传递的 swap（失败）](images/slide-18.png)

---

## 一、按值传递（Call by Value）

### 核心规则

> **函数收到的只是“值的副本”，不是变量本身。**

生活比喻：

- 你有一份文件（变量 `a`）。
- 同事要改，你**复印一份**给他（传递值）。
- 同事在复印件上怎么改，你的**原件都不会变**。

代码里的过程：

```cpp
swap(a, b);
```

可以想象成：

```cpp
int x = a;   // 把 a 的值复制给 x
int y = b;   // 把 b 的值复制给 y
```

然后函数里的 `x`、`y` 是**另外两个变量**，只是初始值碰巧和 a、b 一样。

### 逐步跟踪

初始：

```
main:   a = 3,  b = 5
```

调用 `swap(a, b)` 后，函数里创建副本：

```
main:   a = 3,  b = 5
swap:   x = 3,  y = 5
```

执行函数：

```
temp = x;   → temp = 3
x = y;      → x = 5
y = temp;   → y = 3
```

函数结束，副本消失：

```
main:   a = 3,  b = 5     ← 完全没变
swap:   x = 5,  y = 3     ← 随函数结束而消失
```

> **关键：函数里的 x、y 是局部变量（local variables）。函数一结束，它们就没了。**

![幻灯片 19：为什么按值传递不工作](images/slide-19.png)

### 那为什么还要用按值传递？

因为它有一个很重要的好处：**可以传表达式（计算结果）进去**。

```cpp
swap(a + 14 % 2, b - 3);
```

这里 `a + 14 % 2` 是一个算出来的值（`14 % 2` 是 0，所以就是 `a`），`b - 3` 也是一个值。按值传递只关心“值是多少”，所以完全没问题。

另外，按值传递**不会意外改坏**调用者的变量，比较安全。

### 但 return 只能返回一个值

你可能会想：那让函数 `return` 结果不就行了？

问题是：**C++ 的 `return` 只能返回一个值**。而 swap 需要带回**两个**新值（a 和 b 都要变）。这时候就需要让函数直接访问 main 里的变量。

---

## 二、解决办法 1：传指针（Call by Value with Pointers）

### 思路

> 如果函数不知道变量在哪，那就**把变量的地址告诉它**。

生活比喻：

- 按值传递 = 给同事一份**复印件**；
- 传指针 = 给同事你家的**地址和钥匙**，他可以进去直接改原件。

![幻灯片 20：把参数改成指针的思路](images/slide-20.png)

### 代码

```cpp
#include <iostream>
using namespace std;

void swap(int *ptr1, int *ptr2);

int main() {
    int a, b;
    a = 3;
    b = 5;

    cout << "a is " << a << " and b is " << b << endl;
    swap(&a, &b);          // 传的是地址！
    cout << "a is " << a << " and b is " << b << endl;
}

void swap(int *ptr1, int *ptr2) {
    int temp;
    temp = *ptr1;          // 取出 ptr1 指向的值
    *ptr1 = *ptr2;         // 把 ptr2 指向的值放进 ptr1 指向的地方
    *ptr2 = temp;
}
```

输出：

```
a is 3 and b is 5
a is 5 and b is 3
```

成功了！

### 三个关键点

1. **函数参数变成了指针**：`int *ptr1, int *ptr2`
2. **调用时传地址**：`swap(&a, &b)`，不是 `swap(a, b)`
3. **函数里用 `*` 操作值**：`*ptr1` 就是 a，`*ptr2` 就是 b

函数虽然**不知道变量叫 a 和 b**，但它知道它们的地址，所以照样能改。

### 逐步跟踪

调用 `swap(&a, &b)`：

```
main:  a = 3,  b = 5
swap:  ptr1 = &a,  ptr2 = &b
```

也就是说：

```
ptr1 ──→ a = 3
ptr2 ──→ b = 5
```

执行：

```cpp
temp = *ptr1;    // temp = 3
*ptr1 = *ptr2;   // a = 5
*ptr2 = temp;    // b = 3
```

结果：

```
main:  a = 5,  b = 3   ✅
```

![幻灯片 21：用指针实现 swap](images/slide-21.png)

### 常见错误：只交换了指针本身

下面这个写法**不会**交换 a 和 b：

```cpp
void swap(int *ptr1, int *ptr2) {
    int *temp;
    temp = ptr1;
    ptr1 = ptr2;
    ptr2 = temp;
}
```

为什么？因为 `ptr1`、`ptr2` 本身也是**按值传递**的副本。你只是把两个“地址纸条”互换了，原来的 a、b 根本没动。

> **要改的是 `*ptr1`、`*ptr2`（地址里的值），不是 `ptr1`、`ptr2`（地址本身）。**

### 这种方法的缺点

课件原话：**working with pointers can get very messy**（指针用起来容易乱）。

于是 C++ 提供了另一种更干净的写法：**按引用传递**。

---

## 三、解决办法 2：按引用传递（Call by Reference）

### 代码

```cpp
#include <iostream>
using namespace std;

void swap(int &x, int &y);      // 注意这里的 &

int main() {
    int a, b;
    a = 3;
    b = 5;

    cout << "a is " << a << " and b is " << b << endl;
    swap(a, b);                  // 调用时不用写 &
    cout << "a is " << a << " and b is " << b << endl;
}

void swap(int &x, int &y) {
    int temp;
    temp = x;
    x = y;
    y = temp;
}
```

输出：

```
a is 3 and b is 5
a is 5 and b is 3
```

成功了，而且代码看起来和最开始那个“失败版”几乎一样！

### `int &x` 是什么意思？

> **`x` 不是 a 的副本，而是 a 的“别名”（alias）。**

生活比喻：

- a 的大名叫“张三”；
- `x` 是他的一个外号；
- 你叫外号“小张”，来的还是同一个人。

所以函数里写 `x = y;`，实际上就是 `a = b;`。

### 逐步跟踪

调用 `swap(a, b)` 后：

```
x 就是 a 的另一个名字
y 就是 b 的另一个名字
```

执行：

```cpp
temp = x;   // temp = a = 3
x = y;      // a = b = 5
y = temp;   // b = 3
```

结果：

```
main:  a = 5,  b = 3   ✅
```

### 三个关键点

1. **参数列表里用 `&`**：`int &x` 表示“x 是引用”。
2. **调用时正常写变量名**：`swap(a, b);`，不要写 `swap(&a, &b);`。
3. **函数体里像普通变量一样用**：直接写 `x`、`y`，不需要 `*`。

课件原话：

> It looks like there is no pointers in the program!
> （程序里看起来根本没有指针！）

但实际上，**按引用传递在底层就是用指针实现的，只是编译器帮我们隐藏了细节**。

![幻灯片 22：按引用传递的本质](images/slide-22.png)

![幻灯片 23：按引用传递](images/slide-23.png)

---

## 四、三种方式对比（重点）

| | 按值传递 | 按值传递 + 指针 | 按引用传递 |
|---|---|---|---|
| **函数声明** | `void f(int x)` | `void f(int *p)` | `void f(int &x)` |
| **调用写法** | `f(a)` | `f(&a)` | `f(a)` |
| **函数体里** | 直接用 `x` | 用 `*p` 取值 | 直接用 `x` |
| **能改调用者的变量吗** | ❌ 不能 | ✅ 能 | ✅ 能 |
| **需要显式写 `*` / `&` 吗** | 不需要 | 需要 | 不需要（声明处写一次 `&`） |
| **课程推荐** | 普通只读参数 | 尽量少用（容易乱） | ✅ 需要改外部变量时首选 |

### 课件总结的三句话

1. **Call by value**：最常用。值被复制，函数里改了也不影响 main。
2. **Call by value using pointers**：参数是指针，能改 main，但指针容易乱，**不推荐**。
3. **Call by reference**：用 `&` 标记需要改的变量，**简单好用**，程序正确。

> **最终建议**：如果你想让函数改 main 里的变量，**优先用按引用传递**，避免显式指针。
> 但要记住：**按引用传递本质上仍然用了指针，只是藏起来了。**

![幻灯片 24：三种传参方式总结](images/slide-24.png)

---

## 五、一次带回多个结果

前面说过，`return` 只能返回一个值。用引用参数，就能“带回”任意多个结果。

```cpp
#include <iostream>
using namespace std;

void calculate(int a, int b, int &sum, int &diff, int &product);

int main() {
    int add, sub, mult;

    calculate(15, 10, add, sub, mult);

    cout << "Sum: " << add << endl;
    cout << "Difference: " << sub << endl;
    cout << "Product: " << mult << endl;
}

void calculate(int a, int b, int &sum, int &diff, int &prod) {
    sum = a + b;
    diff = a - b;
    prod = a * b;
}
```

输出：

```
Sum: 25
Difference: 5
Product: 150
```

### 怎么读这个函数

```cpp
void calculate(int a, int b, int &sum, int &diff, int &product);
```

- `a`、`b`：**输入**，按值传递，函数只读它们；
- `sum`、`diff`、`product`：**输出**，按引用传递，函数把结果写回去。

调用：

```cpp
calculate(15, 10, add, sub, mult);
```

- `15`、`10` 直接传给 `a`、`b`；
- `add` 成为 `sum` 的别名；
- `sub` 成为 `diff` 的别名；
- `mult` 成为 `product` 的别名。

函数里 `sum = a + b;` 就等于 `add = 15 + 10;`。

> **实用规则**：
> **只读输入 → 普通参数；需要带回结果 → 加 `&`。**

![幻灯片 25：用引用一次返回多个结果](images/slide-25.png)

---

## 六、引用不只用在 main 里

课件强调：所谓 “variables back in main” 不一定指 `main` 函数，**也可以指任何调用这个函数的函数**。

看这个例子：

```cpp
void select(char op, int a, int b);          // 选运算
void add(int a, int b, int &sum);            // 加法，结果用引用带回
void diff(int a, int b, int &diff);          // 减法
void mult(int a, int b, int &mult);          // 乘法
```

`main` 调用 `select`，`select` 里有一个局部变量 `res`：

```cpp
void select(char op, int a, int b) {
    int res;

    switch (op) {
        case 'a':
            add(a, b, res);          // res 按引用传给 add
            cout << a << "+" << b << "=" << res << endl;
            break;
        case 's':
            diff(a, b, res);
            cout << a << "-" << b << "=" << res << endl;
            break;
        case 'm':
            mult(a, b, res);
            cout << a << "*" << b << "=" << res << endl;
            break;
        default:
            cout << "Invalid Operation" << endl;
    }
}
```

而：

```cpp
void add(int a, int b, int &sum) {
    sum = a + b;      // 直接改 select 里的 res
}
```

这里 `res` 是 `select` 的局部变量，不是 `main` 的。`add` 通过引用修改它，`select` 立刻能看到新值。

> **所以“改调用者的变量”才是准确说法，不要死记“改 main 的变量”。**

![幻灯片 26：在非 main 函数之间使用引用 I](images/slide-26.png)

![幻灯片 27：在非 main 函数之间使用引用 II](images/slide-27.png)

![幻灯片 28：在非 main 函数之间使用引用 III](images/slide-28.png)

---

## 七、常见错误与注意事项

### 错误 1：声明和定义都忘了写 `&`

```cpp
void swap(int &x, int &y);     // 声明有 &

void swap(int x, int y) {      // ❌ 定义没有 &，变成按值传递
    ...
}
```

**声明和定义的参数类型必须完全一致。**

### 错误 2：调用引用函数时多写了 `&`

```cpp
void swap(int &x, int &y);

swap(&a, &b);    // ❌ 类型不匹配：int* 不能当成 int&
swap(a, b);      // ✅
```

### 错误 3：给非 const 引用传常量或表达式

```cpp
void swap(int &x, int &y);

swap(3, 5);           // ❌ 编译错误
swap(a + 1, b);       // ❌ 编译错误
```

原因：引用必须绑定到一个**真实存在的变量**（能取地址的东西）。`3`、`a + 1` 只是临时值，没有固定地址。

> 对比：按值传递 `swap(3, 5)` 是**可以**的，因为它只复制值。
> 这是按值传递的一个优势。

### 错误 4：引用变量声明时不初始化

```cpp
int &r;          // ❌ 引用必须在声明时绑定到一个变量
int &r = a;      // ✅
```

引用一旦绑定，就不能再改成“别人的别名”。

### 错误 5：以为引用是“新变量”

```cpp
int a = 10;
int &r = a;

r = 20;
cout << a;       // 输出 20，不是 10
```

`r` 不是独立变量，它就是 a 的另一个名字。改 `r` 就是改 `a`。

### 错误 6：指针版 swap 里交换了指针而不是值

```cpp
// ❌ 只交换了局部指针副本
int *temp = ptr1;
ptr1 = ptr2;
ptr2 = temp;
```

必须写：

```cpp
// ✅ 交换地址里的值
int temp = *ptr1;
*ptr1 = *ptr2;
*ptr2 = temp;
```

---

## 八、怎么选？一张决策表

| 你的需求 | 推荐写法 |
|---|---|
| 函数只读参数，不需要改 | 按值 `int x` |
| 函数要修改调用者的一个变量 | 按引用 `int &x` |
| 函数要带回多个结果 | 多个引用参数 `int &a, int &b` |
| 参数是数组 | 写 `int arr[]`（本质传地址，见下一份练习） |
| 需要处理“可能没有值”的指针 | 指针 `int *p`，配合 `NULL` 判断 |
| 大型对象、避免复制 | 通常用引用（后续课程会讲 `const` 引用） |

**课程风格总结：**

> 能不用显式指针，就不用；需要改外部变量时，**用引用最省心**。

---

## 九、记忆口诀

```
按值传递 = 给复印件      → 改复印件，原件不变
传指针   = 给地址和钥匙   → 能改原件，但写起来乱
按引用   = 给变量起外号   → 叫外号就是叫本人，最方便
```

再看符号：

| 位置 | 符号 | 意思 |
|---|---|---|
| 表达式里 | `&a` | 取 a 的地址 |
| 参数列表里 | `int &x` | x 是调用者变量的别名（引用） |
| 声明里 | `int *p` | p 是指针类型 |
| 表达式里 | `*p` | 取 p 指向的值 |

> **同一个 `&`、同一个 `*`，在不同位置有不同工作。做题时先看它出现在哪里。**

---

## 十、自测题（答案在后面）

1. 为什么第一个 `swap(int x, int y)` 不能交换 main 里的 a、b？
2. 指针版 swap 中，`temp = *ptr1;` 能不能写成 `temp = ptr1;`？为什么？
3. 引用版 swap 的调用应该写 `swap(a, b)` 还是 `swap(&a, &b)`？
4. 写一个函数，同时算出两个整数的和与积，用引用带回结果。函数头怎么写？
5. 下面程序输出什么？

```cpp
void f(int x, int &y) {
    x = 100;
    y = 200;
}

int main() {
    int a = 1, b = 2;
    f(a, b);
    cout << a << " " << b << endl;
}
```

6. 为什么 `swap(3, 5)` 对按值传递合法，对引用传递不合法？

<details>
<summary>点开看答案</summary>

1. 因为按值传递只把 a、b 的**副本**给 x、y。函数改的是副本，函数结束后副本消失，main 里的 a、b 没变。
2. 不能。`ptr1` 是**地址**，`*ptr1` 才是地址里的**值**。`temp` 是 `int`，不能装地址；而且交换地址不会改变 a、b 的值。
3. `swap(a, b)`。引用参数在调用时直接写变量名，不能写 `&`。
4. 例如：
   ```cpp
   void sumAndProduct(int a, int b, int &sum, int &product);
   ```
   函数体里写 `sum = a + b; product = a * b;`。
5. 输出 `1 200`。`x` 是按值传递，改 `x` 不影响 a；`y` 是引用，`y = 200` 就是 `b = 200`。
6. 按值传递只关心“值”，常量 `3`、`5` 也是值，可以复制；引用必须绑定到一个**真实变量**，常量没有地址，不能绑定。

</details>

---

## 十一、这份笔记对应的原片

- 完整幻灯片：`原始资料/Week6-FabianasSlides.pdf`（第 18–28 页）
- 课程讲义：`原始资料/Section6-Notes.pdf`（第 4–7 页）

下一份笔记：**Section6-3 练习与答案**（商和余数的三种写法）。