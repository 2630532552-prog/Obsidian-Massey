# Week 7-2 课程表案例（上：三个类与主流程）

> **一句话**：这个小程序用三个类——`student`、`course`、`session`——演示“类套类”，并检查一个学生的课程时间是否冲突。

---

## 一、程序要做什么？

一个学生选了几门课。
每门课有一个上课时段（星期几、几点、哪个教室）。
程序检查：**有没有两门课在同一时间上？**

```text
学生 → 有多门课 → 每门课有一个 session
                      ↓
              比较所有 session 的 day 和 hour
                      ↓
                相同 → 输出 Clash
```

> 比喻：
> 学生是一张课程表；
> 每门课是表上的一行；
> 每一行都有一个“星期几 + 几点”的格子。
> 检查冲突，就是看有没有两个格子重合。

---

## 二、三个类

| 类 | 保存什么 | 使用谁 |
|---|---|---|
| `session_class` | 星期、小时、教室 | 不依赖别的类 |
| `course_class` | 课程代码、是否核心课、一个 session | 使用 `session_class` |
| `student_class` | 学生姓名、课程数量、课程数组 | 使用 `course_class` |

### 类之间的关系

```text
student_class
   └── course_class
          └── session_class
```

> 这是“包含”关系：
> 学生**有**课程，课程**有**上课时段。

---

## 三、类的定义

### 1. session_class

```cpp
class session_class {
private:
    string day;    // 例如 "Thursday"
    int hour;      // 11 表示 11am，13 表示 1pm
    string room;   // 例如 "SNW300"

public:
    void loaddata();
    bool sametime(session_class other);
};
```

- `day`、`hour`、`room` 都是 private。
- `loaddata()` 让用户输入。
- `sametime()` 判断两个 session 是否同一时间。

### 2. course_class

```cpp
class course_class {
private:
    int code;              // 例如 159101
    bool core;             // 是否核心课
    session_class session; // 这门课的上课时段

public:
    void loaddata();
    int getcode() { return code; }
    bool sametime(course_class other);
};
```

- `course_class` 里面有一个 `session_class` 对象。
- `getcode()` 是一行短方法。

### 3. student_class

```cpp
class student_class {
private:
    string name;
    int num;
    course_class courses[30];

public:
    void loadname();
    void loadcourses();
    void checkclashes();
};
```

- `courses[30]`：最多存 30 门课。
- `num`：实际选了几门。

### 4. 全局对象

```cpp
student_class student;
```

这个对象定义在 `main` 外面，所以整个程序都能用它。

> 课程讲义说：先假设只有一个学生，之后再改成多个学生。

---

## 四、main：短得像个目录

```cpp
int main()
{
    cout << "Check a student timetable for clashes\n";

    student.loadname();
    student.loadcourses();

    cout << "\nThis student has the following clashes:\n";
    student.checkclashes();
}
```

### 为什么 main 这么短？

因为所有细节都交给类的方法了。

> 比喻：
> `main` 是餐厅前台，只负责说：
> “登记姓名 → 记录课程 → 检查冲突”。
> 具体怎么登记、怎么比较，是后厨（类）的事。

这也正是课程讲义说的第一个目标：

> **让 main 短、好读。**

---

## 五、session 的方法

### loaddata：输入一个时段

```cpp
void session_class::loaddata()
{
    cout << "Enter the day (e.g. Thursday): ";
    cin >> day;

    cout << "Enter the hour (e.g. 11 = 11am and 13 = 1pm): ";
    cin >> hour;
}
```

注意：`room` 没有被输入。
课程讲义说，有些数据（如 room、core）没有用到，可以自己补上。

### sametime：判断是否同一时间

```cpp
bool session_class::sametime(session_class other)
{
    if ((day == other.day) && (hour == other.hour)) {
        return true;
    }
    return false;
}
```

读法：

> 如果“我的 day 等于对方的 day”**并且**“我的 hour 等于对方的 hour”，
> 就是同一时间。

### 参数是按值传递

```cpp
bool sametime(session_class other)
```

`other` 是传进来的一份**拷贝**。
对 `other` 的修改不会影响原来的对象。

> 对这个小程序没问题；
> 如果对象很大，拷贝会浪费时间，后面会讲用指针解决。

---

## 六、course 的方法

### loaddata：输入课程

```cpp
void course_class::loaddata()
{
    cout << "Enter the course code (e.g. 159101): ";
    cin >> code;

    session.loaddata();
}
```

`session.loaddata()` 是让“这门课里面的那个 session 对象”自己去输入。

> 比喻：
> 课程说：“我的时段部分，请时段自己填。”
> 这就是对象之间的分工。

### sametime：转交给 session

```cpp
bool course_class::sametime(course_class other)
{
    if (session.sametime(other.session) == true) {
        return true;
    }
    return false;
}
```

读法：

> 两门课是否同一时间？
> 看“我的 session”和“对方的 session”是否同一时间。

`other.session` 能访问吗？
可以，因为 `sametime` 是 `course_class` 的方法，而 `other` 也是 `course_class`，同一个类的方法可以访问同类对象的 private 数据。

### getcode

```cpp
int getcode() { return code; }
```

`checkclashes()` 需要打印课程代码，但 `code` 是 private，
所以要通过 public 的 `getcode()` 取出来。

---

## 七、student 的方法

### loadname：输入姓名

```cpp
void student_class::loadname()
{
    cout << "Enter name of student ";
    getline(cin, name);
}
```

`getline` 可以读入带空格的整行姓名。

### loadcourses：输入多门课

```cpp
void student_class::loadcourses()
{
    int i;

    cout << "How many courses is this student doing? ";
    cin >> num;

    getchar();   // 清掉输入缓冲区里的换行符

    for (i = 0; i < num; i++) {
        courses[i].loaddata();
    }
}
```

### 为什么要 `getchar()`？

`cin >> num` 只读走数字，**换行符还留在输入缓冲区**。
如果不清理，后面的输入可能直接读到这个换行符，导致跳过输入。

> 比喻：
> 你从传送带上拿走了一个盒子（数字），
> 但盒子里还留着一张包装纸（换行符）。
> `getchar()` 就是把这张纸拿走。

### 循环

```cpp
for (i = 0; i < num; i++) {
    courses[i].loaddata();
}
```

- `i=0` 是第一门课；
- `i=num-1` 是最后一门；
- 每门课自己调用 `loaddata()`。

### 没有检查 num 是否超过 30

如果用户输入 50，`courses[30]` 之后就越界了。
课程讲义说“没有做数据验证”，这就是一个例子。

---

## 下一篇

[Week 7-2 课程表案例（下）](Week7-02-课程表案例-下.md)
