# Week 7-3 指针与对象（下：C 字符串、c_str 与练习）

> 这一部分讲：C 字符串与 C++ 字符串的区别、`c_str()`、`fstream::open` 的要求，以及常见错误和练习。

---

## 六、C 字符串 vs C++ 字符串

### 1. C 字符串：字符数组 + `'\0'`

```cpp
char str[60];
```

- 最多存 59 个字符，最后一位留给 `'\0'`；
- `'\0'` 是“字符串结束”的标志；
- 不能用 `=` 整体赋值；
- 不能用 `==` 比较内容。

```cpp
char str[60];
str = "Hello";          // ❌ 数组不能整体赋值
if (str1 == str2)       // ❌ 比较的是地址，不是内容
```

### 2. C++ 字符串：`string` 类

```cpp
string str;
str = "Hello";          // ✅
if (str1 == str2)       // ✅ 比较内容
```

`string` 是一个类，内部仍然装着 C 字符串，但帮你管理好了长度和内存。

### 3. `c_str()`：把 C++ 字符串变成 C 字符串

```cpp
string str = "Good bye";
const char *p = str.c_str();
```

`c_str()` 返回一个指向内部字符数组的指针，结尾保证有 `'\0'`。

> 为什么需要它？
> 因为很多旧函数只认识 C 字符串，不认识 C++ 的 `string`。

---

## 七、例子：数一数字符串有几个字符

```cpp
#include <iostream>
using namespace std;

int counting(char *ptr);

string str;

int main()
{
    int total;
    char *strptr;

    str = "Good bye";
    strptr = (char*) str.c_str();

    total = counting(strptr);

    cout << "The string has " << total
         << " characters.\n";
}

int counting(char *ptr)
{
    int i = 0;

    while (ptr[i] != '\0') {
        i++;
    }

    return i;
}
```

输出：

```text
The string has 8 characters.
```

### 程序怎么走？

1. `str = "Good bye";` 存一个 C++ 字符串。
2. `str.c_str()` 取得内部的 C 字符串地址。
3. `counting` 从第一个字符开始数，直到遇到 `'\0'`。
4. 返回字符数。

### 为什么 `counting` 的参数是 `char *`？

因为它是“C 风格”的函数，只认识 C 字符串。
`char *ptr` 可以读作：

> “给我一个字符数组的起始地址，我自己顺着往后读，直到 `'\0'`。”

### `(char*)` 是什么？

现代 C++ 的 `c_str()` 返回 `const char*`（只读）。
课程代码用 `(char*)` 强制转换成可写指针。

> 注意：
> 这只是为了让旧函数能接收。
> **不要真的去修改 `c_str()` 返回的内容**，否则行为未定义。

---

## 八、`fstream::open` 也要求 C 字符串

你之前可能写过：

```cpp
datafile.open(filename.c_str(), fstream::out);
```

为什么不能直接写 `filename`？

因为 `open` 的第一个参数要求的是 `const char*`，
而 `filename` 是 C++ 的 `string` 对象。

所以要用 `.c_str()` 取出内部的 C 字符串。

> 这是“C++ 字符串”和“C 字符串”并存的一个典型场景。

---

## 九、常见错误

### 错误 1：指针没有初始化就使用

```cpp
date_class *ptr;
ptr->setdate(...);   // ❌ 野指针
```

先：

```cpp
ptr = &obj;
// 或
ptr = new date_class;
```

### 错误 2：`new` 后忘记 `delete`

内存泄漏。

### 错误 3：`delete` 后继续用

```cpp
delete ptr;
ptr->displaydate();   // ❌ 悬空指针
```

### 错误 4：`new[]` 用 `delete` 释放

```cpp
date_class *p = new date_class[10];
delete p;      // ❌
delete[] p;    // ✅
```

### 错误 5：把 `.` 和 `->` 用反

```cpp
ptr.setdate(...)    // ❌
ptr->setdate(...)   // ✅
```

### 错误 6：以为 `ptr++` 是地址加 1 字节

它移动的是“一个对象的大小”。

### 错误 7：C 字符串忘记 `'\0'`

`counting` 会一直往后读，冲出数组。

### 错误 8：修改 `c_str()` 返回的内容

```cpp
char *p = (char*) str.c_str();
p[0] = 'X';   // ❌ 未定义行为
```

---

## 十、自测题

### 题目 1

`&x` 和 `*p` 分别是什么意思？

### 题目 2

对象指针用 `.` 还是 `->` 访问成员？

### 题目 3

`new date_class` 做了什么？

### 题目 4

`new[]` 应该用哪个 `delete`？

### 题目 5

为什么用指针传参数比按值传对象快？

### 题目 6

C 字符串靠什么表示结尾？

### 题目 7

怎样把 `string` 转成 C 字符串？

---

## 十一、答案

1. `&x` 取 x 的地址；`*p` 取 p 指向的值。
2. `->`。
3. 分配一块能装 `date_class` 的内存，并返回地址。
4. `delete[]`。
5. 按值传递要复制整个对象；指针只复制一个地址。
6. `'\0'`。
7. `str.c_str()`。

---

## 上一篇

[Week 7-3 指针与对象（上）](Week7-03-指针与对象-上.md)

## 下一篇

[Week7-00-本课导读与速查表](Week7-00-本课导读与速查表.md)
