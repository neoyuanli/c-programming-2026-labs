# Lab 8：多项式求根

这次实验给出了一个**已经写好的多项式小函数库**，你要做两件事：

1. **读懂**这个库的代码（`poly.h` 和 `poly.c`）；
2. 在库里**补上一个函数** `polynomial_find_roots`：求多项式所有不同的实根。

除了这一个函数，其他代码都已经写好、测试也都能通过。读代码的能力和写代码一样重要——求根要用到库里现成的函数，先弄明白它们在做什么，再动手。

| 你要修改的文件 | 头文件（已给出，不要修改） | 测试文件（已给出） |
|---|---|---|
| `poly.c`（只改 `polynomial_find_roots`） | `poly.h` | `test_poly.c` |

## 这个库是什么

多项式结构体沿用课上“结构”和“函数1”两章中的定义：

```c
typedef struct {
  int degree;              // uses coefficients[0..degree]
  int capacity;            // number of doubles allocated
  double *coefficients;    // coefficients[i] is the coefficient of x^i
} Polynomial;
```

`coefficients[i]` 是 xⁱ 的系数。例如 3x³ − x + 5 存成 `degree = 3`，`coefficients = {5, -1, 0, 3}`。

库里约定：

- 最高次系数不为 0（零多项式除外，它的次数是 0、系数是 0）；
- 每个 `Polynomial` 用之前要 `polynomial_init`，用完要 `polynomial_free`；
- 每个可能出错的函数都**返回一个状态码**，真正的结果通过最后一个指针参数“带回来”（输入在前、输出在后）。

### 已经写好的函数

**公开的函数**（在 `poly.h` 里声明，测试程序也能调用）：

| 函数 | 作用 | 例子 |
|---|---|---|
| `polynomial_init` / `polynomial_free` | 初始化（得到零多项式）/ 释放 | |
| `polynomial_from_array` | 用系数数组创建多项式 | `{5, -1, 0, 3}` → 3x³ − x + 5 |
| `polynomial_evaluate` | 求多项式在 x 处的值（秦九韶算法） | p(2) |
| `polynomial_print` | 打印多项式，调试时很有用 | 打印 `3x^3 - x + 5` |
| `polynomial_add` | 加法 | (3x³ − x + 5) + (x − 1) = 3x³ + 4 |
| `polynomial_subtract` | 减法 | (x² + 1) − (x² + x) = −x + 1 |
| `polynomial_multiply` | 乘法 | (x − 1)(x + 1) = x² − 1 |
| `polynomial_derivative` | 求导 | (3x³ − x + 5)′ = 9x² − 1 |
| `poly_status_message` | 把状态码变成文字 | `"invalid argument"` |

**`poly.c` 内部的辅助函数**（`static`，只能在 `poly.c` 里用）：

| 函数 | 作用 |
|---|---|
| `coefficient_of` | 取 xⁱ 的系数；没有分配的位置算作 0 |
| `allocate_zero` | 分配一个指定次数、系数全为 0 的多项式 |
| `normalize` | 去掉最高次的 0 系数，例如 0x² + 3x + 1 → 3x + 1 |
| `move_into` | 把算好的结果“搬”进输出参数（会释放输出参数原来的数组） |
| `is_zero` | 判断是不是零多项式 |
| `bisect` | **二分法**：在 [low, high] 里找根，要求两端函数值异号（和 Lab 6 一样） |
| `root_bound` | 返回 M = 1 + max \|cᵢ / c_degree\|，所有实根都满足 \|x\| < M |

建议读代码时想一想：

- `polynomial_add` 等函数为什么先算到一个局部变量里，最后才 `move_into`？（提示：`polynomial_add(&p, &q, &p)`）
- `polynomial_derivative` 对常数求导时，结果的次数是多少？
- `bisect` 里循环什么时候停？为什么只需要记录 `f_low`？

### 状态码

| 状态码 | 含义 | 什么时候返回 |
|---|---|---|
| `POLY_OK` | 成功 | |
| `POLY_OUT_OF_MEMORY` | 内存不够 | `allocate_zero` 或 `malloc` 失败 |
| `POLY_INVALID_ARGUMENT` | 参数不合法 | 某个指针参数是 `NULL` |
| `POLY_ZERO_POLYNOMIAL` | 对零多项式没有意义 | 对零多项式求根（每个 x 都是根，没法列出来） |

用法：

```c
PolyStatus status = polynomial_add(&p, &q, &sum);
if (status != POLY_OK) {
  printf("error: %s\n", poly_status_message(status));
}
```

## 你要写的函数：find_roots

```c
PolyStatus polynomial_find_roots(const Polynomial *poly, double roots[], int *count);
```

- 把 `poly` 所有**不同的**实根**从小到大**放进 `roots`，根的个数放进 `*count`（可以是 0）；
- 重根只算一次，例如 (x − 1)²(x + 2) 的根是 −2, 1；
- 调用者保证 `roots` 至少能放 `poly->degree` 个 `double`；
- 不能修改 `poly`；
- 出错时：有指针是 `NULL` 返回 `POLY_INVALID_ARGUMENT`；`poly` 是零多项式返回 `POLY_ZERO_POLYNOMIAL`。

| 多项式 | 根 |
|---|---|
| 2x − 4 | 2 |
| x² − 2 | −√2, √2 |
| x² + 1 | （没有实根） |
| x³ − 6x² + 11x − 6 | 1, 2, 3 |
| x³ − 3x + 2 = (x − 1)²(x + 2) | −2, 1 |
| 7 | （没有实根） |

## 求根的思路

核心想法：**用导数把实数轴切成单调的小段，每一段里用二分法。**

在 p′ 相邻的两个根之间，p′ 不变号，所以 p **单调**（一直增或者一直减），这一段里 p **最多有一个根**。只要这一段两端的函数值异号，就一定恰好有一个根，用二分法就能找到。

而 p′ 的根怎么求？p′ 也是多项式，次数比 p 低 1——**递归**调用 `polynomial_find_roots` 自己就行了。次数一路降到 1 时，直接解一次方程。

具体步骤：

1. **检查参数**：有 `NULL` 返回 `POLY_INVALID_ARGUMENT`；`is_zero(poly)` 为真返回 `POLY_ZERO_POLYNOMIAL`。
2. **次数是 0**（非零常数）：没有根，`*count = 0`。
3. **次数是 1**：c₀ + c₁x = 0 的根是 x = −c₀ / c₁，`*count = 1`。
4. **次数 ≥ 2**：
   1. 用 `polynomial_derivative` 求出导数 p′；
   2. 用 `malloc` 分配一个能放 `p′ 的次数` 个 `double` 的临时数组；
   3. **递归**调用 `polynomial_find_roots(&p′, 临时数组, &k)`，得到 p′ 的根（临界点）c₁ < c₂ < … < cₖ；
   4. 用 `root_bound` 得到 M，按顺序检查这些小段：

      ```
      −M, c₁, c₂, …, cₖ, M
      ```

      对每一段 [左端, 右端]：
      - 如果两端的函数值**都不接近 0 并且异号**，就用 `bisect` 在这一段里找到那个根；
      - 如果右端是某个临界点 cᵢ 并且 |p(cᵢ)| < `EPS`，那么 cᵢ 本身就是根（这是**重根**，例如 (x − 1)² 的 1）；
   5. 按从左到右的顺序把根放进 `roots`，它们自然就是从小到大排好的；
   6. 别忘了 `free` 临时数组，`polynomial_free` 导数。

以 p = x³ − 3x + 2 为例：p′ = 3x² − 3，它的根是 −1, 1（递归求出）。M = 1 + 3 = 4，于是检查 [−4, −1]、[−1, 1]、[1, 4]：

| 段 | 左端值 | 右端值 | 结论 |
|---|---|---|---|
| [−4, −1] | p(−4) = −50 | p(−1) = 4 | 异号，二分得到 −2 |
| [−1, 1] | p(−1) = 4 | p(1) = 0 | 右端 1 是临界点且 p(1) = 0，1 是根 |
| [1, 4] | p(1) = 0 | p(4) = 54 | 左端已经算过，不重复 |

结果：−2, 1。

**注意**：

- 判断“等于 0”要用 `fabs(...) < EPS`，不能用 `== 0`；
- 一个根不要放两次：同一个临界点既当右端又当下一段的左端，只在它当右端时检查它是不是根；
- 递归时，次数 ≥ 2 的多项式的导数次数 ≥ 1，一定不是零多项式，所以不会返回 `POLY_ZERO_POLYNOMIAL`；但仍然要检查它的返回值（比如内存不够）。

## 用 gcc 编译和运行

在 `lab8` 文件夹里打开命令行窗口，运行：

```bash
gcc test_poly.c poly.c -o test_poly -lm
```

然后运行生成的程序：Windows 下输入 `test_poly`，Linux 或 macOS 下输入 `./test_poly`。

- 最后的 `-lm` 表示链接数学库（`fabs`、`sqrt` 在数学库里）。
- 如果出现 `'for' loop initial declarations are only allowed in C99 mode`，在 `gcc` 后面加上 `-std=c99` 再编译。

## 用 Dev-C++ 编译和运行

和 Lab 6 一样**要建一个项目**：

1. 菜单 **文件 → 新建 → 项目**，选择 **Console Application**，选中 **C 项目**，项目名填 `lab8`，保存到 `lab8` 文件夹。
2. 在左边的项目管理窗口里右键点击自动生成的 `main.c`，选择 **移除文件**（不用保存）。
3. 菜单 **项目 → 添加**，选中 `poly.c`、`poly.h`、`test_poly.c`，加到项目里。
4. 按 **F11**（编译运行）。

## 怎么看测试结果

还没写 `polynomial_find_roots` 时，前 8 个测试（测已经写好的函数）就能通过，然后停在第一个求根测试上：

```
Passed test_polynomial_from_array
...
Passed test_arithmetic_errors
Assertion failed: polynomial_find_roots(NULL, roots, &count) == POLY_INVALID_ARGUMENT, file test_poly.c, line 235
```

意思是 `test_poly.c` 第 235 行检查的条件不成立。打开测试文件看看那一行在测什么，再回去修改你的代码。调试时可以用 `polynomial_print` 打印多项式，用 `printf` 打印你求出的根。

全部通过时，最后会输出：

```
Passed test_find_roots_hard_cases

All tests passed!
```

| 测试 | 测什么 |
|---|---|
| `test_polynomial_from_array` | 用数组创建多项式（已给出的函数） |
| `test_polynomial_evaluate` | 求值（已给出的函数） |
| `test_polynomial_add` | 加法（已给出的函数） |
| `test_polynomial_subtract` | 减法（已给出的函数） |
| `test_polynomial_multiply` | 乘法（已给出的函数） |
| `test_polynomial_derivative` | 求导（已给出的函数） |
| `test_output_same_as_input` | 输出参数和输入参数是同一个变量（已给出的函数） |
| `test_arithmetic_errors` | 运算函数的错误码（已给出的函数） |
| `test_find_roots_errors` | 求根：`NULL` 参数；零多项式 |
| `test_find_roots_constant` | 求根：非零常数没有根 |
| `test_find_roots_linear` | 求根：一次多项式 |
| `test_find_roots_quadratic` | 求根：二次多项式（两个根、无理根、没有根、首项系数为负） |
| `test_find_roots_cubic` | 求根：三次多项式（三个根、只有一个根、没有临界点） |
| `test_find_roots_multiple_roots` | 求根：重根只列一次，例如 (x − 1)²、(x − 2)³、x⁴ |
| `test_find_roots_higher_degree` | 求根：四到六次多项式 |
| `test_find_roots_hard_cases` | 求根：很大的根、很小的根、靠得很近的两个根、七次多项式 |
