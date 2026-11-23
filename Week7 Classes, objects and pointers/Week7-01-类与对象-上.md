# Week 7-1 类与对象（上：类、封装与 set/get）

> **一句话**：类把“数据”和“操作数据的函数”装进同一个盒子；对象是这个盒子造出来的一个具体实例。

---

## 一、为什么需要类？

假设你要存一个学生的信息：

```cpp
string name;
int age;
string degree;
int completedCourses;
```

如果只有一个学生，这样写没问题。
但如果有 100 个学生呢？

```cpp
string name1, name2, ..., name100;
int age1, age2, ..., age100;
```

很快就乱了。

### 类的想法

> 把“属于同一个东西的数据”和“操作这些数据的函数”打包在一起。

```cpp
class student_class {
private:
    string name;
    int age;
    string degree;

public:
    void loaddata();
    void display();
};
```

这样，一个 `student_class` 对象就自带：

- 自己的名字、年龄、学位；
- 自己的 `loaddata()` 和 `display()`。

> 比喻：
> 不用类 = 把 100 个学生的名字、年龄、专业分别装在 300 个抽屉里；
> 用类 = 每个学生一个文件夹，里面装他自己的全部资料。

---

## 二、类与对象的关系

### 类（class）

类是一张**设计图**，本身不占“一个具体学生”的内存。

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
```

### 对象（object）

对象是按设计图造出来的**实物**。

```cpp
date_class newyear;    // 造一个对象，名字叫 newyear
date_class today;      // 再造一个对象，名字叫 today
```

每个对象都有自己独立的一份 `day, month, year`。

> 比喻：
> `date_class` 是饼干模具；
> `newyear` 和 `today` 是两块不同的饼干。
> 在 `newyear` 上咬一口，不会影响 `today`。

---

## 三、数据成员与方法

### 数据成员（data members）

类里面的变量：

```cpp
private:
    int day, month, year;
```

它们描述“这个对象有什么”。

### 方法（methods）

类里面的函数：

```cpp
public:
    void setdate(int d, int m, int y);
    void displaydate();
```

它们描述“这个对象能做什么”。

### 方法有两大作用

课程讲义里说：

1. **让 `main` 更短、更好读**；
2. **让类可以移植（portable）**，放进库给别的程序用。

> 比喻：
> 数据是食材，方法是菜谱。
> 把食材和菜谱一起打包，别人拿到就能直接做菜，不用再问你。

---

## 四、private 与 public

### 访问权限

| 关键字 | 含义 | 谁能访问 |
|---|---|---|
| `private` | 私有 | 只有类自己的方法 |
| `public` | 公有 | 类里面、`main`、其他函数 |

### 例子

```cpp
class date_class {
private:
    int day;          // 只有类自己的方法能碰

public:
    void setday(int d);   // 任何人都能调用
    int getday();         // 任何人都能调用
};
```

### 在 main 里

```cpp
date_class d;

d.day = 5;        // ❌ 错：day 是 private
d.setday(5);      // ✅ 对：通过 public 方法
```

### 为什么要把数据藏起来？

> 因为如果谁都能改，数据很容易被改坏。
> 比如月份被改成 99，程序还怎么显示日期？
>
> 把数据设为 private，只留下 set/get 作为“正式入口”，
> 就可以在入口处检查、控制读写。

### 课程推荐的惯例

```text
所有数据 → private
所有方法 → public
需要读写时 → 写 set / get
```

---

## 五、set 与 get

### set：把值存进去

```cpp
void date_class::setdate(int d, int m, int y)
{
    day = d;
    month = m;
    year = y;
}
```

调用：

```cpp
d.setdate(1, 1, 2018);
```

### get：把值取出来

```cpp
int date_class::getday()
{
    return day;
}
```

调用：

```cpp
cout << d.getday();
```

### 短方法可以写成一行

```cpp
class date_class {
private:
    int day;

public:
    int getday() { return day; }
};
```

这叫“内联定义”（定义在类里面）。
短小的 get/set 很适合这样写。

> 比喻：
> `set` 是存包处，你把包交给工作人员；
> `get` 是取包处，你凭号码把包拿回来。
> 你不需要知道包具体放在哪个柜子。

---

## 下一篇

[Week 7-1 类与对象（下）](Week7-01-类与对象-下.md)
