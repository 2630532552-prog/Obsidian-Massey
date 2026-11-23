# Week 7-1 类与对象（下：完整例子、类套类与可移植性）

> 这一部分讲：完整日期类、`类名::` 的定义方式、类套类、对象数组和可移植性。

---

## 六、方法定义在类外：`类名::方法名`

类里面只写“声明”：

```cpp
class date_class {
private:
    int day, month, year;

public:
    void setdate(int d, int m, int y);
    void displaydate();
};
```

类外面写“定义”，要用 `date_class::` 说明“这是哪个类的方法”：

```cpp
void date_class::setdate(int d, int m, int y)
{
    day = d;
    month = m;
    year = y;
}

void date_class::displaydate()
{
    cout << day << "/" << month << "/" << year << endl;
}
```

### `::` 是什么？

叫**作用域解析运算符**（scope resolution operator）。

读作：

```text
date_class 里面的 setdate
```

> 比喻：
> 同一个小区里，每栋楼都有“101 室”。
> 只说“101 室”不够，要说“A 栋的 101 室”。
> `date_class::setdate` 就是“date_class 这栋楼的 setdate”。

---

## 七、完整例子：日期类

```cpp
#include <iostream>
using namespace std;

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

int main()
{
    date_class newyear;

    newyear.setdate(1, 1, 2018);
    newyear.displaydate();

    return 0;
}

void date_class::setdate(int d, int m, int y)
{
    day = d;
    month = m;
    year = y;
}

void date_class::displaydate()
{
    cout << day << "/" << month << "/" << year << endl;
}
```

输出：

```text
1/1/2018
```

### 程序怎么走？

1. `date_class newyear;` 造一个对象。
2. `newyear.setdate(1, 1, 2018);` 把日期存进对象的私有数据。
3. `newyear.displaydate();` 让对象自己把日期打印出来。

> 注意：`main` 完全不知道 `day/month/year` 存在，
> 它只知道“我可以调用 setdate 和 displaydate”。
> 这就是封装的好处。

---

## 八、类可以使用别的类

一个类里面可以有另一个类的对象。

```cpp
class session_class {
private:
    string day;
    int hour;
    string room;

public:
    void loaddata();
};

class course_class {
private:
    int code;
    session_class session;   // course 里面有一个 session 对象

public:
    void loaddata();
};
```

### 怎么理解？

> 一门课（course）有一个上课时段（session）。
> 所以 `course_class` 里面放一个 `session_class` 对象，很自然。

访问方法：

```cpp
course.loaddata();
course.session.loaddata();   // 如果 session 是 public
```

但在课程表案例里，`session` 是 private，所以只能在 `course_class` 的方法里访问。

---

## 九、对象数组

可以像普通数组一样，造一组对象：

```cpp
student_class students[30];
```

这表示：

```text
students[0]  第 1 个学生
students[1]  第 2 个学生
...
students[29] 第 30 个学生
```

每个元素都是一个完整的对象，都有自己的数据和方法。

调用：

```cpp
students[0].loaddata();
students[1].display();
```

> 比喻：
> `student_class` 是档案袋模板；
> `students[30]` 是 30 个档案袋排成一排。

### 注意数组下标

```cpp
students[0]   // 第一个
students[29]  // 最后一个（如果大小是 30）
students[30]  // ❌ 越界！
```

---

## 十、可移植的类（Portable Classes）

### 什么叫可移植？

> 这个类可以拿到别的程序里直接用，
> 不需要修改使用它的代码。

### 为什么 private 能帮助可移植？

假设 `course_class` 原来把课程代码存成 `int`：

```cpp
class course_class {
private:
    int code;

public:
    int getcode() { return code; }
};
```

后来老师想改成 `string`，以便检查非法输入：

```cpp
class course_class {
private:
    string code;

public:
    int getcode();   // 内部转换，外部接口不变
};
```

对使用这个类的程序来说：

```cpp
int c = course.getcode();
```

**完全不用改**。

> 因为 `code` 是 private，外界本来就看不见它。
> 你换的是“内部装修”，外面的门牌号没变。

### 课程讲义列出的修改原因

- 增加类里的变量；
- 增加新方法（但尽量别改旧方法）；
- 改变量类型，让它更高效或更通用；
- 换内部数据结构（比如数组换 `vector`）。

> 核心原则：
> **public 接口尽量稳定，private 实现随便改。**

---

## 十一、常见错误

### 错误 1：类定义末尾漏分号

```cpp
class date_class {
    ...
}   // ❌
```

```cpp
class date_class {
    ...
};  // ✅
```

### 错误 2：在 main 里访问 private

```cpp
d.day = 1;   // ❌
```

### 错误 3：类外定义方法忘记 `类名::`

```cpp
void setdate(...) { ... }          // ❌ 这不是类的方法
void date_class::setdate(...) { }  // ✅
```

### 错误 4：把对象当类用

```cpp
date_class.setdate(...);   // ❌ date_class 是类名
newyear.setdate(...);      // ✅ newyear 是对象
```

### 错误 5：以为一个对象改了会影响另一个

```cpp
date_class a, b;
a.setdate(1,1,2020);
b.displaydate();   // b 的日期不会被 a 改变
```

每个对象有自己独立的数据。

---

## 十二、自测题

### 题目 1

类和对象的区别是什么？

### 题目 2

`private` 数据能被 `main` 直接访问吗？

### 题目 3

`set` 方法和 `get` 方法各自做什么？

### 题目 4

类外定义方法时，`date_class::` 的作用是什么？

### 题目 5

为什么要让数据 private、方法 public？

### 题目 6

`student_class students[30];` 表示什么？

---

## 十三、答案

1. 类是设计图；对象是按图造出来的具体实例。
2. 不能，只能通过类的 public 方法访问。
3. `set` 把值存进私有变量；`get` 把私有变量的值返回。
4. 说明这个方法属于 `date_class`，不是普通函数。
5. 保护数据不被乱改；同时保持 public 接口稳定，让类可移植。
6. 一个包含 30 个 `student_class` 对象的数组。

---

## 上一篇

[Week 7-1 类与对象（上）](Week7-01-类与对象-上.md)

## 下一篇

[Week7-02-课程表案例](Week7-02-课程表案例-上.md)
