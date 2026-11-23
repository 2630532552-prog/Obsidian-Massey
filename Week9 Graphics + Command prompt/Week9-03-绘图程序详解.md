# Week 9-03：绘图程序详解（像素类 + 二维数组 + 程序 1、2）

> 这一篇把课程里的第一个完整绘图程序拆开讲。读懂它，后面的国旗程序只是“换个上色规则”而已。

---

## 1. 整体思路：先造“像素”，再拼“画布”，最后“导出”

课程的程序都遵循同一个套路：

```
① 定义一个“像素”类 pixel_class（存 R、G、B，能写进文件）
                ↓
② 声明一个二维数组 picture[宽][高]（整幅画布）
                ↓
③ 写一个函数给每个像素上色（决定画什么）
                ↓
④ main 里：先上色 → 打开文件 → 写文件头 → 逐行逐像素写数据 → 关闭
```

![绘图程序的执行顺序：先上色，再写文件头，最后逐行写像素](images/w9-program-flow.png)

> 记住这个顺序。最常见的错误之一，是先打开文件写数据，却忘了先调用上色函数，结果写出一堆垃圾值。

💡 **比喻**：像素类是“一颗颗彩色小灯珠”，二维数组是“插满灯珠的板子”，上色函数是“决定每颗灯珠亮什么颜色”，最后把整块板子的状态抄到一张清单（PPM 文件）里。

---

## 2. 像素类 `pixel_class`

### 2.1 代码

```cpp
class pixel_class {
private:
  int red, green, blue;
public:
  void loaddata(int v1, int v2, int v3);
  void datatofile(fstream & ppmfile);
  int getR() { return red; }
  int getG() { return green; }
  int getB() { return blue; }
};

void pixel_class::loaddata(int v1, int v2, int v3) {
  red = v1;
  green = v2;
  blue = v3;
}

void pixel_class::datatofile(fstream & ppmfile) {
  ppmfile << red << " " << green;
  ppmfile << " " << blue << "  ";
}
```

### 2.2 逐句解释

| 代码                                     | 作用                            |
| -------------------------------------- | ----------------------------- |
| `class pixel_class {`                  | 定义一种新的数据类型，名字叫 `pixel_class`  |
| `private:`                             | 下面的成员**只有类内部的函数**能直接访问，外部不能   |
| `int red, green, blue;`                | 三个整数，存这个像素的红、绿、蓝强度            |
| `public:`                              | 下面的成员**外部也可以调用**              |
| void loaddata(int v1, int v2, int v3); | 声明一个方法：把三个值装进这个像素（只有声明，定义在下面） |
| `void datatofile(fstream & ppmfile);`  | 声明一个方法：把这个像素的 RGB 写进文件        |
| `int getR() { return red; }`           | 直接写在类里的“小函数”，返回红色值（这叫内联定义）    |
| `};`                                   | 类定义结束，**必须有分号**               |

类外定义方法时，函数名前要加 `pixel_class::`，表示“这是 `pixel_class` 里的那个函数”，而不是一个碰巧同名的普通函数。

```cpp
void pixel_class::loaddata(int v1, int v2, int v3) {
  red = v1;        // 把第一个参数存进 red
  green = v2;      // 第二个 → green
  blue = v3;       // 第三个 → blue
}
```

### 2.3 为什么要有 `loaddata`，不能直接赋值吗

不能。因为 `red`、`green`、`blue` 是 `private` 的，类外面写：

```cpp
picture[x][y].red = 255;   // ❌ 编译错误：red 是私有的
```

只能通过公开的方法：

```cpp
picture[x][y].loaddata(255, 153, 0);   // ✅
```

这叫**封装（encapsulation）**：数据藏起来，只留几条“正规通道”进出，防止外部乱改。

💡 **比喻**：`red` 像银行金库，不能自己伸手拿；`loaddata` 是柜台，按规定办业务。

### 2.4 `datatofile` 为什么参数是 `fstream &`

```cpp
void pixel_class::datatofile(fstream & ppmfile)
```

- `fstream` 是文件流类型。
- `&` 表示**按引用传递**：函数里操作的 `ppmfile` 就是 `main` 里那个 `myfile` 本身，不是复制品。

**为什么必须用 `&`？**

1. **文件流对象不能被复制**。C++ 禁止复制流（它代表一个打开的文件，复制一份没有意义）。如果不用引用，编译器直接报错。
2. 即使能复制，往复制品里写，`main` 里的文件位置也不会前进，数据就乱了。

⚠️ 这是考试爱问的点：**“文件流参数必须按引用传递”**。

### 2.5 输出的格式

```cpp
ppmfile << red << " " << green;
ppmfile << " " << blue << "  ";
```

假设 red=255, green=153, blue=0，写进文件的内容是：

```
255 153 0  
```

- `255` 后一个空格
- `153` 后一个空格
- `0` 后**两个空格**

这正好符合 PPM 的“像素之间两个空格”的约定。

### 2.6 getR / getG / getB

```cpp
int getR() { return red; }
```

这叫 **getter（取值器）**。数据是私有的，外面想知道颜色，就调用它。本课绘图程序其实没用到它们，但它们是“好类的标准配置”，后面课程可能用。

---

## 3. 二维数组 = 整幅画布

### 3.1 声明

```cpp
pixel_class picture[250][100];
```

意思是：创建一个 **250 列 × 100 行** 的表格，每个格子里放一个 `pixel_class` 对象。

- 第一个方括号是 **x（横向、列）**
- 第二个方括号是 **y（纵向、行）**
- 一共 `250 × 100 = 25,000` 个像素对象

访问某个像素：

```cpp
picture[x][y].loaddata(255, 153, 0);
```

先写 `picture[x][y]` 找到那个对象，再用 `.` 调用它的方法。

![二维数组：第一个下标是 x（列），第二个下标是 y（行）](images/w9-2d-array-xy.png)

> 图中橙色格子是 `picture[2][1]`：第 2 列、第 1 行。行和列都从 0 开始数。

⚠️ **不要写成 `picture[y][x]`**。C++ 不会检查你的“意图”，它只按你写的下标去取。写反了，图会旋转 90°（并且可能越界）。

### 3.2 二维数组在内存里长什么样

C++ 的二维数组本质是“数组的数组”，在内存里是**连续**排布的：

```
picture[0][0], picture[0][1], ..., picture[0][99],
picture[1][0], picture[1][1], ..., picture[1][99],
...
picture[249][0], ...
```

也就是说，**先变化的是第二个下标（y）**，同一列的所有行挨在一起。

📝 **补充说明**：这和“逐行写文件”的顺序不一样（文件是先 x 后 y）。两者不矛盾：数组怎么存是内存的事，文件怎么写是我们用循环决定的事。写文件时用 `for y { for x }` 就能按行取出来。

### 3.3 为什么放在全局

```cpp
pixel_class picture[250][100];   // 写在所有函数外面
```

- 全局变量所有函数都能用（`createpicture`、`purpleline`、`main` 都要访问它）。
- 全局数组放在**静态存储区**，不在“栈”上，所以 25,000 个对象（约 300 KB）没问题。
- 如果把它写进 `main` 里，它会成为**局部变量**，放在栈上；图再大一点就可能“栈溢出”（Week 10 会讲栈）。

⚠️ **大小估算**：每个对象 3 个 `int`，通常 12 字节；25,000 × 12 = 300,000 字节 ≈ 293 KB。500 × 250 的国旗则是 1.5 MB。

---

## 4. 程序 1：纯橙色矩形

### 4.1 先看整体目标

程序要生成一幅 **250 像素宽 × 100 像素高**、**整幅都是橙色** 的图，存成 `myImage.ppm`。

橙色的 RGB 是 `(255, 153, 0)`。

### 4.2 完整代码

```cpp
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class pixel_class {
private:
  int red, green, blue;
public:
  void loaddata(int v1, int v2, int v3);
  void datatofile(fstream & ppmfile);
  int getR() { return red; }
  int getG() { return green; }
  int getB() { return blue; }
};

void createpicture();

string filename;
pixel_class picture[250][100];

int main() {
  int x, y;
  fstream myfile;
  createpicture();
  filename = "myImage.ppm";
  myfile.open(filename.c_str(), fstream::out);
  myfile << "P3\n";
  myfile << "# " << filename << endl;
  myfile << 250 << " " << 100 << endl;
  myfile << 256 << endl;
  for (y = 0; y < 100; y++) {
    for (x = 0; x < 250; x++) {
      picture[x][y].datatofile(myfile);
    }
    myfile << endl;
  }
  myfile.close();
}

void createpicture() {
  int x, y;
  for (y = 0; y < 100; y++) {
    for (x = 0; x < 250; x++) {
      picture[x][y].loaddata(255, 153, 0);
    }
  }
}

//--------------- methods for the pixel_class ------------
void pixel_class::loaddata(int v1, int v2, int v3) {
  red = v1;
  green = v2;
  blue = v3;
}

void pixel_class::datatofile(fstream & ppmfile) {
  ppmfile << red << " " << green;
  ppmfile << " " << blue << "  ";
}
```

### 4.3 逐句解释

#### 头部

```cpp
#include <iostream>   // cout、endl
#include <string>     // string 类型
#include <fstream>    // fstream 文件流
using namespace std;
```

- `<iostream>`：屏幕输入输出。
- `<string>`：本程序用 `string filename;`，所以要包含。
- `<fstream>`：文件读写。
- `using namespace std;`：省得每次写 `std::cout`。

#### 全局变量与函数声明

```cpp
void createpicture();            // 提前告诉编译器：有这个函数
string filename;                 // 存文件名
pixel_class picture[250][100];   // 整幅画布
```

函数定义在 `main` 后面，所以要先声明，否则 `main` 里调用时编译器不认识。

#### main 的第一步：上色

```cpp
int x, y;
fstream myfile;
createpicture();
```

`createpicture()` 把画布上每个像素都设成橙色。**必须在上色之后才写文件**，否则写出去的是未初始化的垃圾值。

#### main 的第二步：打开文件

```cpp
filename = "myImage.ppm";
myfile.open(filename.c_str(), fstream::out);
```

- `filename.c_str()`：把 C++ 的 `string` 转成老式 C 字符串（`open` 的老接口要求）。
- `fstream::out`：以“写出”模式打开；文件不存在就创建，存在就覆盖。

#### main 的第三步：写文件头

```cpp
myfile << "P3\n";
myfile << "# " << filename << endl;
myfile << 250 << " " << 100 << endl;
myfile << 256 << endl;
```

生成的文件开头是：

```
P3
# myImage.ppm
250 100
256
```

注意第二行：`"# "` 后面接变量 `filename`，结果是 `# myImage.ppm`。

#### main 的第四步：写像素数据

```cpp
for (y = 0; y < 100; y++) {
  for (x = 0; x < 250; x++) {
    picture[x][y].datatofile(myfile);
  }
  myfile << endl;
}
```

执行顺序：

1. `y = 0`，`x` 从 0 到 249：写出第一行的 250 个像素。
2. `myfile << endl;`：第一行结束，换行。
3. `y = 1`，`x` 又从 0 到 249：第二行。
4. ……
5. `y = 99`，写完最后一行。

`datatofile` 每调用一次，写一个像素的 `R G B`（带两个空格）。

#### main 的最后

```cpp
myfile.close();
```

关闭文件，确保所有数据落盘。

#### createpicture 函数

```cpp
void createpicture() {
  int x, y;
  for (y = 0; y < 100; y++) {
    for (x = 0; x < 250; x++) {
      picture[x][y].loaddata(255, 153, 0);
    }
  }
}
```

对画布上**每一个**像素调用 `loaddata(255, 153, 0)`。循环结构同样是“y 外层、x 内层”，但这里顺序其实无所谓——因为每个像素都要涂成同一个颜色，先涂哪都行。真正要求顺序的是**写文件**那一步。

### 4.4 执行过程（变量值怎么变）

用一个小例子来跟踪：假设画布是 **3 宽 × 2 高**（真实程序是 250 × 100）。

`createpicture()`：

| 步骤 | y | x | 执行的动作 |
|---|---|---|---|
| 1 | 0 | 0 | `picture[0][0].loaddata(255,153,0)` |
| 2 | 0 | 1 | `picture[1][0]...` |
| 3 | 0 | 2 | `picture[2][0]...` |
| 4 | 0 | 3 → 循环结束 | 内层退出 |
| 5 | 1 | 0 | `picture[0][1]...` |
| 6 | 1 | 1 | `picture[1][1]...` |
| 7 | 1 | 2 | `picture[2][1]...` |
| 8 | 2 → 循环结束 | — | 外层退出，全部涂完 |

写文件时：

| y | x 的取值 | 写出的内容 |
|---|---|---|
| 0 | 0,1,2 | 三个橙色像素，然后 `endl` |
| 1 | 0,1,2 | 三个橙色像素，然后 `endl` |

**关键观察**：同一行里 y 不变、x 变；换行时 y 加 1、x 归零。这正是“一行一行写”的节奏。

### 4.5 运行结果

程序运行后，文件夹里出现 `myImage.ppm`。用 VSCode 的 PPM 插件打开，看到的是一整块均匀的橙色矩形（250 × 100）。

文件内容（开头部分）：

```
P3
# myImage.ppm
250 100
256
255 153 0  255 153 0  255 153 0  ...（一行 250 组）
255 153 0  255 153 0  ...
...
```

一共 100 行数据，每行 250 个像素。

**结果是怎么产生的？**

- 文件头告诉查看器：这是 P3 文本图，宽 250、高 100。
- 查看器读第一行 250 组 RGB → 画出最上面一行像素。
- 读到换行 → 知道第一行结束，开始第二行。
- 每一组都是 `255 153 0`，所以整幅图都是橙色。

---

## 5. 程序 2：分层画图（矩形 + 线）

### 5.1 核心思想：一层一层盖上去

讲义给了一个非常实用的技巧：

> **先铺底色，再在需要的位置“覆盖”成别的颜色。**

💡 **比喻**：先刷一整面橙色墙，再用紫色油漆画一条线。后画的颜色会盖住先画的颜色。

### 5.2 改动很小

在 `main` 里多加一次调用：

```cpp
createpicture();   // 第一步：整幅涂橙
purpleline();      // 第二步：把某些像素改成紫色
```

新函数：

```cpp
void purpleline() {
  // 竖线（一像素宽），位置 x = 10
  int y;
  for (y = 0; y < 100; y++) {
    picture[10][y].loaddata(153, 51, 255);
  }

  // 横线（一像素高），位置 y = 10
  int x;
  for (x = 0; x < 250; x++) {
    picture[x][10].loaddata(153, 51, 255);
  }
}
```

### 5.3 逐句解释

**竖线：**

```cpp
for (y = 0; y < 100; y++) {
  picture[10][y].loaddata(153, 51, 255);
}
```

- `x` 固定为 10，`y` 从 0 到 99 变化。
- 也就是从上到下，把第 10 列的每个像素都涂紫。
- 结果是一条**一像素宽的竖线**。

**横线：**

```cpp
for (x = 0; x < 250; x++) {
  picture[x][10].loaddata(153, 51, 255);
}
```

- `y` 固定为 10，`x` 从 0 到 249 变化。
- 结果是一条**一像素高的横线**。

两条线在 `(10, 10)` 交叉。谁后写，交叉点就是谁的颜色；这里都是紫色，看不出来。

### 5.4 讲义和代码的差异（要知道）

| 项目 | 讲义文字 | 实际示例代码 |
|---|---|---|
| 紫线位置 | 竖线在 `x = 50` | 竖线 `x = 10`，**并且**多了一条横线 `y = 10` |
| 文件 | 只描述“一条竖线” | 文件名是 “Rectangle with two lines” |

**结论**：以代码为准（老师给的工程叫 “two lines”）。阅读理解时，知道“固定 x 扫 y = 竖线；固定 y 扫 x = 横线”就行。

### 5.5 运行结果

打开生成的 `myImage.ppm`：

- 底色：橙色 (255, 153, 0)
- 在 x=10 处有一条从上到下的紫色竖线
- 在 y=10 处有一条从左到右的紫色横线

![程序 2 输出的左上角放大：紫色竖线在 x=10，横线在 y=10](images/w9-orange-cross-zoom.png)

> 线只有一像素宽，整幅图缩小时几乎看不见；放大后就能清楚看到它靠近左上角。

**结果怎么来的？**

1. `createpicture()` 先把所有像素设为橙色。
2. `purpleline()` 后执行，把第 10 列、第 10 行的像素**改写**为紫色。
3. 写文件时，读到的就是“改过之后”的最终状态。程序不会记录“先画了什么”，只记录**当前每个像素是什么颜色**。

⚠️ **顺序很重要**：如果先调用 `purpleline()` 再 `createpicture()`，橙色会把紫线全部盖掉，最后只剩纯橙色。

---

## 6. 常见错误

| 错误 | 后果 | 正确做法 |
|---|---|---|
| `picture[y][x]` | 图旋转/越界 | 统一 `picture[x][y]` |
| 文件头写 250×100，循环写 100×250 | 图错位、斜掉 | 两处保持一致 |
| `for (x = 0; x <= 250; x++)` | 越界写 `picture[250][...]` | 用 `<`，不是 `<=` |
| `datatofile(fstream ppmfile)` 少了 `&` | 编译错误（流不能复制） | 加 `&` |
| 忘记 `myfile.close()` | 文件可能不完整 | 结尾关闭 |
| 先写文件再上色 | 写出垃圾值 | 先 `createpicture()` |
| 把大数组定义在 `main` 里 | 可能栈溢出 | 放全局（本课做法） |
| 忘了 `#include <fstream>` | 不认识 `fstream` | 加上 |
| 类定义结尾漏 `;` | 编译错误 | `};` |

---

## 7. 本篇小结

| 部件 | 作用 |
|---|---|
| `pixel_class` | 存一个像素的 R/G/B，并能写进文件 |
| `private` 数据 + `public` 方法 | 封装：外部只能通过 `loaddata` 改颜色 |
| `fstream &` | 文件流必须按引用传递 |
| `picture[宽][高]` | 二维对象数组 = 整幅画布 |
| `createpicture()` | 铺底色 |
| `purpleline()` | 在底色上覆盖线条（分层） |
| 双层循环 `for y { for x }` | 按“行”顺序写文件 |
| `close()` | 确保数据落盘 |

---

## 🧪 自测

1. `pixel_class` 里为什么 `red` 要放在 `private:` 下面？
2. `datatofile` 的参数为什么必须写成 `fstream & ppmfile`？
3. `picture[250][100]` 里，`picture[3][7]` 是第几列第几行？
4. 写文件时如果外层循环是 x、内层是 y，会发生什么？
5. `createpicture()` 和 `purpleline()` 的调用顺序反过来会怎样？
6. 为什么 `picture` 数组通常放在所有函数外面？
7. 写一个循环，把第 20 行（y=20）整行涂成蓝色 (0,0,255)。

<details>
<summary>答案</summary>

1. 防止外部代码随意修改颜色，只能通过 `loaddata` 这个正规入口，保证数据受控（封装）。
2. 文件流对象不能被复制，而且必须操作 `main` 里那个真实的文件流；按引用传递才能做到。
3. 第 3 列（x=3）、第 7 行（y=7）。
4. 会先写所有行的第 0 个像素，再写所有行的第 1 个像素……文件里的“行”被打乱，图会转置/错乱。
5. 橙色会覆盖紫线，最后只剩纯橙色（后执行的覆盖先执行的）。
6. 因为数组很大（几万到几十万个对象），放全局在静态存储区，避免局部变量放在栈上导致栈溢出；同时多个函数都要访问它。
7. ```cpp
   for (int x = 0; x < 250; x++) {
     picture[x][20].loaddata(0, 0, 255);
   }
   ```

</details>

---

**上一篇**：[02 PPM 文件格式](Week9-02-PPM文件格式.md)　|　**下一篇**：[04 国旗案例](Week9-04-国旗案例.md)