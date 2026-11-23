# Week 7-3 指针与对象（上：对象指针与 new）

> **一句话**：对象指针不存对象本身，只存“对象住在哪”；用 `&` 拿地址，用 `->` 访问，用 `new/delete` 借还内存。

---

## 一、指针是什么？

普通变量存的是**值**：

```cpp
int x = 42;
```

可以想成：

```text
x 的盒子： [ 42 ]
```

指针存的是**地址**：

```cpp
int *p = &x;
```

可以想成：

```text
p 的盒子： [ x 的地址 ] ───→ x 的盒子： [ 42 ]
```

| 写法 | 读法 | 意思 |
|---|---|---|
| `&x` | x 的地址 | 取出 x 住在哪 |
| `*p` | p 指向的值 | 顺着地址找到那个值 |
| `p` | 地址本身 | 一串内存编号 |

> 比喻：
> 对象是房子，指针是写着“某街 5 号”的纸条。
> 纸条不是房子；但拿着纸条，就能找到房子。

---

## 二、对象指针：指向一个已有对象

### 例子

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

date_class newyear;
date_class *ptr;

int main()
{
    ptr = &newyear;          // ptr 保存 newyear 的地址
    ptr->setdate(1, 1, 2018);
    newyear.displaydate();
}
```

输出：

```text
1/1/2018
```

### 关键点

1. `date_class *ptr;` 声明一个“指向 date_class 的指针”。
2. `ptr = &newyear;` 让指针指向 `newyear`。
3. `ptr->setdate(...)` 通过指针调用方法。
4. `newyear` 从来没有直接调用过 `setdate`，但它的值被改了——因为指针指的就是它。

![通过指针访问类成员](images/slide-02.png)

### `->` 怎么读？

```cpp
ptr->setdate(1, 1, 2018);
```

读作：

> **对 ptr 指向的那个对象，执行 setdate。**

它等价于：

```cpp
(*ptr).setdate(1, 1, 2018);
```

但 `->` 更好读，也更常用。

### `.` 和 `->` 的区别

```cpp
newyear.setdate(...)   // newyear 是对象，用 .
ptr->setdate(...)      // ptr 是指针，用 ->
```

> 口诀：**对象用点，指针用箭头。**

---

## 三、没有名字的对象：`new`

有时候你不想给对象起名字，只想让指针记住它。

```cpp
date_class *ptr1, *ptr2;

int main()
{
    ptr1 = new date_class;   // 分配一块能装 date_class 的内存
    ptr2 = new date_class;

    ptr1->setdate(14, 7, 1789);
    ptr2->setdate(15, 8, 1947);

    ptr1->displaydate();
    ptr2->displaydate();
}
```

输出：

```text
14/7/1789
15/8/1947
```

### `new` 做了什么？

```text
1. 向系统要一块足够大的内存；
2. 返回这块内存的地址；
3. 把地址存进指针。
```

### 为什么必须用 `new`？

因为这两个对象没有名字，也没有在声明时分配空间。
不用 `new`，指针就是空的，没有地方存数据。

> 比喻：
> `date_class newyear;` 是“买一套已经建好的房子”；
> `new date_class` 是“向开发商要一块地，自己建一套没有门牌号的房子”；
> 指针就是这块地的地址。

### 用完要 `delete`

```cpp
delete ptr1;
delete ptr2;
ptr1 = nullptr;
ptr2 = nullptr;
```

> `new` 是借，`delete` 是还。
> 只借不还 → 内存泄漏（memory leak）。

---

## 四、对象数组与指针

### 1. 普通对象数组

```cpp
date_class dates[3];
dates[0].setdate(1, 1, 2020);
dates[1].setdate(2, 2, 2020);
```

### 2. 用指针访问数组

数组名可以当作“第一个元素的地址”：

```cpp
date_class *ptr = dates;

ptr->displaydate();       // 第 0 个
(ptr + 1)->displaydate(); // 第 1 个
(ptr + 2)->displaydate(); // 第 2 个
```

### 3. 指针加法

```cpp
ptr + 1
```

不是“地址加 1 个字节”，而是“跳到下一个对象”。

如果 `date_class` 占 12 个字节，那么 `ptr + 1` 的地址会增加 12。

> 比喻：
> 一排房子，每套一样大。
> “下一套”就是往后走一整套房子的距离，而不是走一米。

![指针与数组](images/slide-03.png)

### 4. `ptr++`

```cpp
ptr++;
```

让指针移动到下一个元素。

```cpp
date_class *ptr = dates;

ptr->displaydate();   // 第 0 个
ptr++;                // 移到第 1 个
ptr->displaydate();   // 第 1 个
```

![指向对象数组的指针](images/slide-04.png)

### 5. 动态对象数组

```cpp
date_class *ptr = new date_class[10];

ptr[0].setdate(1, 1, 2020);
ptr[1].setdate(2, 2, 2020);

delete[] ptr;   // 数组要用 delete[]
```

> 注意：
> `new[]` 配 `delete[]`；
> `new` 配 `delete`。
> 配错可能出严重问题。

---

## 五、用指针传参数：更快

### 按值传递：复制整个对象

```cpp
void display(date_class d)
{
    d.displaydate();
}
```

调用：

```cpp
display(newyear);
```

这里 `d` 是 `newyear` 的一份**拷贝**。
如果对象很大（比如里面有 1000 个元素的数组），复制会很慢。

### 按指针传递：只复制地址

```cpp
void display(date_class *p)
{
    p->displaydate();
}
```

调用：

```cpp
display(&newyear);
```

这里只复制一个地址（通常 8 个字节），快得多。

> 比喻：
> 按值传递 = 把整栋房子搬过来给函数看；
> 按指针传递 = 把房子的地址写给函数，让它自己走过去看。

### 不想让函数改对象？加 `const`

```cpp
void display(const date_class *p)
{
    p->displaydate();   // 只能读，不能改
}
```

> 这是好习惯：
> 只是查看，就明确告诉编译器“别改”。

---

## 下一篇

[Week 7-3 指针与对象（下）](Week7-03-指针与对象-下.md)
