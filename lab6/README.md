# Lab 6：结构体与复数、二次方程、三次方程

本次实验有三个部分，后一个部分会用到前一个部分写好的函数：

| 部分 | 你要完成的文件 | 头文件（已给出，不要修改） | 测试文件（已给出） |
|---|---|---|---|
| 1. 复数 | `complex.c` | `complex.h` | `test_complex.c` |
| 2. 二次方程 | `quadratic.c` | `quadratic.h` | `test_quadratic.c` |
| 3. 三次方程 | `cubic.c` | `cubic.h` | `test_cubic.c` |

- **先读头文件**：`.h` 文件写明了每个结构体的含义和每个函数要做什么（“有什么”）；你在 `.c` 文件里写出函数的实现（“怎么做”）。
- 把 `.c` 文件里的 `// TODO: implement this function` 换成你的代码。
- **按顺序做**：先做复数，再做二次方程，最后做三次方程。`quadratic.c` 要用到 `complex.c` 里的函数，`cubic.c` 又要用到 `quadratic.c` 里的函数。

## 用 gcc 编译和运行

在 `lab6` 文件夹里打开命令行窗口，分别运行：

```bash
gcc test_complex.c complex.c -o test_complex -lm
gcc test_quadratic.c quadratic.c complex.c -o test_quadratic -lm
gcc test_cubic.c cubic.c quadratic.c complex.c -o test_cubic -lm
```

然后运行生成的程序。Windows 下输入 `test_complex`，Linux 或 macOS 下输入 `./test_complex`，另外两个程序也一样。

注意：

- **要把用到的 `.c` 文件都写在命令里**。例如测试三次方程时，`cubic.c`、`quadratic.c`、`complex.c` 一个都不能少，否则会出现 `undefined reference to ...` 的错误。
- **最后的 `-lm`** 表示链接数学库，`sqrt`、`atan2`、`cbrt` 等函数在数学库里。Linux 下不加 `-lm` 会出现链接错误；Windows 下加上也没有问题。
- 如果出现 `'for' loop initial declarations are only allowed in C99 mode`，在 `gcc` 后面加上 `-std=c99` 再编译。

## 用 Dev-C++ 编译和运行

测试程序由好几个 `.c` 文件组成，所以**要建一个项目**。只打开一个 `.c` 文件直接按 F11 是不行的，会出现 `undefined reference to ...` 的错误。

以第 1 部分（复数）为例：

1. 菜单 **文件 → 新建 → 项目**，选择 **Console Application**，选中 **C 项目**，项目名填 `lab6_complex`，保存到 `lab6` 文件夹。
2. Dev-C++ 会自动生成一个 `main.c`。在左边的项目管理窗口里，右键点击它，选择 **移除文件**（不用保存）。
3. 菜单 **项目 → 添加**，选中 `complex.c`、`complex.h`、`test_complex.c`，加到项目里。
4. 按 **F11**（编译运行）。

第 2、3 部分各建一个新项目，加入的文件分别是：

| 项目 | 要加入的文件 |
|---|---|
| `lab6_complex` | `test_complex.c`、`complex.c`、`complex.h` |
| `lab6_quadratic` | `test_quadratic.c`、`quadratic.c`、`quadratic.h`、`complex.c`、`complex.h` |
| `lab6_cubic` | `test_cubic.c`、`cubic.c`、`cubic.h`、`quadratic.c`、`quadratic.h`、`complex.c`、`complex.h` |

常见问题：

- `undefined reference to 'complex_add'` 等：表格里的某个 `.c` 文件没有加到项目里。
- `multiple definition of 'main'`：一个项目里只能有一个测试文件（一个 `main`），不要把两个 `test_xxx.c` 放进同一个项目。
- `'for' loop initial declarations are only allowed in C99 mode`：菜单 **工具 → 编译选项**，勾选“编译时加入以下命令”，填入 `-std=c99`。
- 如果提示 `sqrt` 等数学函数找不到：菜单 **项目 → 项目属性 → 参数**，在“链接”一栏加入 `-lm`。

## 怎么看测试结果

全部通过时，最后会输出：

```
Passed TestCase1
Passed TestCase2
...
All tests passed!
```

如果某个测试没有通过，程序会停下来并显示类似下面的信息：

```
Assertion failed: roots.count == 2, file test_quadratic.c, line 19
```

意思是 `test_quadratic.c` 第 19 行检查的条件不成立。打开测试文件看看那一行在测什么，再回去修改你的代码。

`test_complex.c` 的最后一个测试检查 `complex_print` 的输出格式，需要你自己用眼睛对比。
