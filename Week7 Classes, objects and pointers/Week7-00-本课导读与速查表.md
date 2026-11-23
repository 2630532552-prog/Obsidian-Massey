# Week 7 导读：Classes, Objects and Pointers（类、对象与指针）

> **一周一句话**：**类**是设计图，**对象**是按图造出来的实物；**指针**是写着“实物放在哪”的地址纸条。

---

## 这一课讲了什么（5 件事）

| 序号 | 主题 | 一句话 |
|---|---|---|
| 1 | 类与对象 | 类把“数据”和“操作数据的函数”打包在一起 |
| 2 | private / public | 数据藏起来，方法露出来；用 set/get 开门 |
| 3 | 课程表案例 | 三个类互相使用：student → course → session |
| 4 | 对象指针 | 用 `&` 拿地址，用 `->` 通过指针调用方法，用 `new` 造无名对象 |
| 5 | C 字符串与 C++ 字符串 | C++ 的 `string` 是类；有些旧函数要 `c_str()` 转成 C 字符串 |

---

## 资料来源

- `原始资料/Section 7 - Classes + objects + pointers.pdf`（9 页课程讲义）
- `原始资料/Section 7-Classes objects and pointers-extension.ppt`（4 页扩展）
- `原始资料/class notes.doc`

幻灯片图片来自 extension 的 4 页。

---

## 推荐阅读顺序

| 顺序 | 文件 | 内容 | 大约 |
|---|---|---|---|
| 1 | [Week7-01-类与对象（上）](Week7-01-类与对象-上.md) | 类、对象、private/public、set/get | 18 分钟 |
| 2 | [Week7-01-类与对象（下）](Week7-01-类与对象-下.md) | 完整例子、`类名::`、类套类、可移植性 | 18 分钟 |
| 3 | [Week7-02-课程表案例（上）](Week7-02-课程表案例-上.md) | 三个类如何协作、完整代码拆解 | 20 分钟 |
| 4 | [Week7-02-课程表案例（下）](Week7-02-课程表案例-下.md) | 冲突检查的 bug、修正、扩展练习 | 18 分钟 |
| 5 | [Week7-03-指针与对象（上）](Week7-03-指针与对象-上.md) | 对象指针、`->`、`new/delete`、对象数组 | 20 分钟 |
| 6 | [Week7-03-指针与对象（下）](Week7-03-指针与对象-下.md) | C 字符串、`c_str()`、常见错误、练习 | 18 分钟 |

---

## 速查表 1：类与对象

### 类 = 设计图，对象 = 实物

```cpp
class date_class {
private:
    int day, month, year;

public:
    void setdate(int d, int m, int y);
    int getday() { return day; }
    void displaydate();
};
```

- `class date_class { ... };` 是设计图。
- `date_class newyear;` 是按图造出来的一个对象。

> 比喻：
> **类** = 蛋糕模具；
> **对象** = 用这个模具烤出来的蛋糕。
> 一个模具可以烤很多蛋糕。

### 数据成员与方法

| 名称 | 是什么 | 例子 |
|---|---|---|
| 数据成员（data member） | 类里面的变量 | `day, month, year` |
| 方法（method） | 类里面的函数 | `setdate()`、`displaydate()` |

---

## 速查表 2：private 与 public

| 关键字 | 谁能用 |
|---|---|
| `private` | 只有类自己的方法能用 |
| `public` | 类里面、`main`、其他函数都能用 |

### 课程推荐的惯例

```text
所有数据 → private
所有方法 → public
需要读写数据时 → 写 set / get 方法
```

### 例子

```cpp
class student_class {
private:
    string name;
    int num;

public:
    void loadname();
    void loadcourses();
    void checkclashes();
};
```

> 比喻：
> `private` 是卧室，只有家里人能进；
> `public` 是客厅，客人可以进；
> `set/get` 是门铃和传菜口——客人不用进卧室，也能把东西递进去或取出来。

---

## 速查表 3：set 与 get

```cpp
class date_class {
private:
    int day;

public:
    void setday(int d) { day = d; }   // set：把值存进去
    int getday() { return day; }      // get：把值取出来
};
```

- **set**：接收一个参数，存进私有变量。
- **get**：返回私有变量的值。

### 为什么不能直接公开数据？

> 因为一旦公开，任何程序都能乱改。
> 用 set 可以在存入前检查（比如月份不能是 13），
> 用 get 可以控制“只读”。

---

## 速查表 4：对象指针

### 三个符号

| 符号 | 读法 | 作用 |
|---|---|---|
| `&x` | x 的地址 | 取得对象所在的内存地址 |
| `*p` | p 指向的东西 | 通过指针访问对象本身 |
| `p->method()` | p 指向的对象的方法 | 通过指针调用方法 |

### 例子

```cpp
date_class newyear;
date_class *ptr;

ptr = &newyear;          // ptr 保存 newyear 的地址
ptr->setdate(1, 1, 2018); // 通过指针调用方法
newyear.displaydate();    // 输出 1/1/2018
```

> `ptr->setdate(...)` 可以读成：
> **“对 ptr 指向的那个对象，执行 setdate。”**

### `->` 和 `.` 的区别

```cpp
newyear.setdate(...)   // 对象本身用 .
ptr->setdate(...)      // 指针用 ->
```

> 记忆：**有星号用箭头，没星号用点。**

---

## 速查表 5：new 与 delete

### 没有名字的对象

```cpp
date_class *ptr1;
ptr1 = new date_class;   // 向系统要一块能装 date_class 的内存
ptr1->setdate(14, 7, 1789);
```

- `new` 在堆（heap）上分配内存；
- 返回这块内存的地址；
- 对象没有名字，只能通过指针找到它。

### 用完要还

```cpp
delete ptr1;
ptr1 = nullptr;
```

> `new` 像向图书馆借书，`delete` 像还书。
> 只借不还，程序会“内存泄漏”。

### 对象数组

```cpp
date_class *ptr = new date_class[10];

ptr[0].setdate(1, 1, 2020);
ptr[1].setdate(2, 2, 2020);
// 或者
(ptr + 1)->setdate(2, 2, 2020);

delete[] ptr;
```

> 数组用 `delete[]`，单个对象用 `delete`，不要配错。

---

## 速查表 6：C 字符串 vs C++ 字符串

### C 字符串

```cpp
char str[60];
```

- 本质是字符数组；
- 结尾必须有 `'\0'`（空字符），表示“到此结束”；
- 不能用 `=` 直接赋值；
- 不能用 `==` 直接比较内容。

### C++ 字符串

```cpp
string str;
str = "Hello";        // 可以直接赋值
if (str1 == str2)     // 可以直接比较
```

- `string` 是一个类；
- 内部仍然装着 C 字符串；
- 提供 `length()`、`push_back()` 等方法。

### 转成 C 字符串

```cpp
const char *p = str.c_str();
```

有些旧函数（如 `fstream::open`）只接受 C 字符串，所以要 `c_str()`。

---

## 最容易错的 10 个点

### 1. 忘记类定义末尾的分号

```cpp
class date_class {
    ...
};   // ← 这个分号不能少
```

### 2. 在 `main` 里直接访问 private 数据

```cpp
newyear.day = 1;   // ❌ day 是 private
```

应该用 `setday(1)`。

### 3. 把 `->` 写成 `.`

```cpp
ptr.setdate(...)    // ❌ ptr 是指针
ptr->setdate(...)   // ✅
```

### 4. 忘记给指针赋值就使用

```cpp
date_class *ptr;
ptr->setdate(...);   // ❌ ptr 是野指针
```

先 `ptr = &obj;` 或 `ptr = new date_class;`。

### 5. `new` 之后忘记 `delete`

会内存泄漏。

### 6. `delete` 之后继续使用

```cpp
delete ptr;
ptr->displaydate();   // ❌ 对象已经没了
```

### 7. 数组用错 delete

```cpp
delete[] ptr;   // new[] 要用 delete[]
```

### 8. 以为 `char str[60]` 能直接赋值

```cpp
char str[60];
str = "Hello";   // ❌ 数组不能整体赋值
```

### 9. 忘记 C 字符串结尾的 `'\0'`

遍历时可能冲出数组边界。

### 10. 把 `c_str()` 的结果当成永久有效

如果 `string` 被修改，原来的指针可能失效。
需要长期保存时，复制一份。

---

## 30 秒自测

1. 类和对象的区别是什么？
2. `private` 数据谁能访问？
3. `ptr->setdate(...)` 里的 `->` 是什么意思？
4. `new` 出来的对象，用完要用什么释放？
5. C 字符串靠什么符号表示结尾？
6. C++ 的 `string` 怎样转成 C 字符串？

### 答案

1. 类是设计图，对象是按图造出来的实例。
2. 只有类自己的方法。
3. 对指针指向的对象调用方法。
4. `delete`（数组用 `delete[]`）。
5. `'\0'`。
6. `str.c_str()`。

---

## 下一步

先看：[Week7-01-类与对象（上）](Week7-01-类与对象-上.md)