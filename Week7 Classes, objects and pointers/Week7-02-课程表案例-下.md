# Week 7-2 课程表案例（下：冲突检查的 bug 与修正）

> 这一部分讲：冲突检查为什么出错、怎样修、重复代码的取舍，以及可以怎么扩展程序。

---

## 八、checkclashes：冲突检查

### 原始代码

```cpp
void student_class::checkclashes()
{
    int code1, code2, i, k;

    for (i = 0; i < num; i++) {
        for (k = 0; k < num; k++) {
            if (courses[i].sametime(courses[k]) == true) {
                code1 = courses[i].getcode();
                code2 = courses[k].getcode();
                cout << "Clash - " << code1
                     << " against " << code2 << endl;
            }
        }
    }
}
```

### 它做了什么？

对每一门课 `i`，都和每一门课 `k` 比较：

```text
i=0 和 k=0,1,2,... 比
i=1 和 k=0,1,2,... 比
...
```

### 问题 1：每门课都和自己冲突

当 `i == k` 时：

```text
courses[i].sametime(courses[i])
```

一门课当然和自己的时间相同，所以一定返回 `true`。

结果会输出：

```text
Clash - 159101 against 159101
Clash - 159102 against 159102
...
```

这就是课程讲义问的：“结果有什么问题？”

### 问题 2：每一对冲突打印两次

假设课程 0 和课程 1 冲突：

```text
i=0, k=1 → Clash - 159101 against 159102
i=1, k=0 → Clash - 159102 against 159101
```

同一件事说了两遍。

### 问题 3：自己和自己比较浪费

如果有 30 门课，内层循环要跑 30 次，
其中至少 30 次是“自己和自己比”，完全没必要。

---

## 九、怎么修？

### 修法：只比较“后面的课”

```cpp
void student_class::checkclashes()
{
    int code1, code2, i, k;

    for (i = 0; i < num; i++) {
        for (k = i + 1; k < num; k++) {
            if (courses[i].sametime(courses[k]) == true) {
                code1 = courses[i].getcode();
                code2 = courses[k].getcode();
                cout << "Clash - " << code1
                     << " against " << code2 << endl;
            }
        }
    }
}
```

### 改了什么？

```cpp
for (k = i + 1; k < num; k++)
```

- `k` 从 `i+1` 开始，所以 `k` 永远大于 `i`；
- 不会出现 `i == k`，避免自己和自己比；
- 每对只比较一次，避免重复打印。

### 图解

```text
i=0: 和 1,2,3 比
i=1: 和 2,3 比
i=2: 和 3 比
i=3: 不比
```

只覆盖“右上三角”，正好每对一次。

> 比喻：
> 10 个人互相握手，不需要自己和自己握，
> 也不需要 A 和 B 握完、B 又和 A 握一次。
> 只让每个人和“排在他后面的人”握手即可。

---

## 十、两个 sametime 的重复代码

### 现象

`session_class` 有一个 `sametime`：

```cpp
bool session_class::sametime(session_class other)
```

`course_class` 也有一个 `sametime`：

```cpp
bool course_class::sametime(course_class other)
```

它们做的事情很像：都是判断“时间是否相同”。

### 为什么会重复？

因为 `session` 是 `course_class` 的 private 数据。
`course_class::sametime` 不能直接比较两个 session 的 private 字段，
只能调用 `session_class` 自己的 `sametime`。

### 这是不是一个设计问题？

课程讲义说：这确实造成了代码重复，
但原因是“所有数据都 private”的惯例。

两种选择：

1. **坚持 private**：接口干净，但可能要多写一点转发代码；
2. **把部分数据改成 public**：少写代码，但破坏了封装。

> 课程讲义的态度：
> 没有绝对答案，要看具体场景。
>
> 对初学者来说，先遵守“数据 private、方法 public”，
> 等你有经验了，再根据情况权衡。

---

## 十一、这个程序的简化

课程讲义列出的简化：

- 只支持一个学生；
- 每个 session 只占 1 小时；
- 时间只用整数小时表示；
- 每门课只有一个 session；
- 只检查时间冲突，不检查教室冲突；
- 没有数据验证；
- 课程数据没有从文件读取。

### 你可以怎么改？

1. 支持多个学生：把 `student` 改成 `student_class students[100]`。
2. 支持多个 session：把 `session_class session;` 改成数组。
3. 检查教室冲突：比较 `room`。
4. 防止越界：输入 `num` 后检查 `num <= 30`。
5. 从文件读课程：用 `ifstream`。

> 这些小改动是很好的练习，能帮你真正理解“类套类”。

---

## 十二、常见错误

### 错误 1：`courses[30]` 但允许输入超过 30

会越界，可能崩溃或改坏别的数据。

### 错误 2：忘记 `getchar()`

`cin >> num` 后的换行符会干扰后面的输入。

### 错误 3：`checkclashes` 从 `k=0` 开始

会自己和自己比，还会重复打印。

### 错误 4：以为 `course_class` 能直接访问 `session` 的 private 数据

不能。要通过 `session_class` 的 public 方法。

### 错误 5：把 `student_class student;` 定义在 main 里面

也能用，但其他函数就看不见它了。
课程里放在全局，是为了让方法直接访问。

---

## 十三、自测题

### 题目 1

三个类分别保存什么？

### 题目 2

`course_class` 和 `session_class` 是什么关系？

### 题目 3

`checkclashes` 原始代码为什么会输出“课程和自己冲突”？

### 题目 4

怎样修改才能避免自己和自己比、并且每对只打印一次？

### 题目 5

`getchar()` 在这里的作用是什么？

### 题目 6

为什么 `course_class::sametime` 要调用 `session.sametime(...)`，而不是直接比较 `session.day`？

---

## 十四、答案

1. `session` 存时段；`course` 存课程代码和时段；`student` 存姓名和课程数组。
2. 包含关系：一门课有一个 session 对象。
3. 因为内层循环 `k` 也从 0 开始，会出现 `i == k`，课程和自己时间相同。
4. 把内层循环改成 `for (k = i + 1; k < num; k++)`。
5. 清掉 `cin >> num` 留在缓冲区里的换行符。
6. 因为 `session` 的 `day/hour` 是 private，`course_class` 不能直接访问，只能调用 `session_class` 的 public 方法。

---

## 上一篇

[Week 7-2 课程表案例（上）](Week7-02-课程表案例-上.md)

## 下一篇

[Week7-03-指针与对象](Week7-03-指针与对象-上.md)
