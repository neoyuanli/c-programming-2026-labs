# Lab 10：实数矩阵基本运算

本实验用一块连续内存保存一个矩阵，并使用 `double` 表示每个元素。矩阵按行存储，第 `i` 行第 `j` 列的元素位于 `data[i * cols + j]`。

```c
typedef struct {
  size_t rows;
  size_t cols;
  double *data;
} Matrix;
```

## 要完成的操作

- 创建和释放矩阵：`matrix_create`、`matrix_free`
- 元素读写和打印：`matrix_set`、`matrix_get`、`matrix_print`
- 深拷贝和单位矩阵：`matrix_deep_copy`、`matrix_identity`
- 矩阵加法、减法、数乘：`matrix_add`、`matrix_sub`、`matrix_scalar_mul`
- 转置和矩阵乘法：`matrix_transpose`、`matrix_mul`
- **需要自己完成**：行列式 `matrix_det`、逆矩阵 `matrix_inv`

所有可能失败的操作返回 `MatrixStatus`。失败时应先完成参数和维度检查，再写入结果。运算的输出矩阵必须与输入矩阵是不同对象。空矩阵用 `Matrix A = {0};` 初始化；创建时行数和列数都必须大于零。

矩阵乘法 `C = A * B` 要求 `A->cols == B->rows`，且 `C` 的尺寸为 `A->rows × B->cols`。加减要求三个矩阵尺寸相同；转置结果的行列互换；单位矩阵要求方阵。

由于元素是浮点数，测试小数结果时使用误差范围比较，不要直接用 `==` 判断浮点运算结果。

## 需要完成：行列式和逆矩阵

在 `matrix.c` 中，其他基本操作已经实现。请只完成 `matrix_det` 和 `matrix_inv`，两者都使用**高斯消元并进行部分选主元**：每一列都从当前行及其下方选取绝对值最大的元素作为主元，必要时交换两行。选主元能减少除以很小数字造成的数值误差。

头文件定义了 `MATRIX_EPSILON`（默认 `1e-10`）。若主元绝对值小于该阈值，就将它视为零。`matrix_det` 此时可将行列式设为 0；`matrix_inv` 应返回 `MATRIX_ERR_SINGULAR`。如需适配课程数值范围，可以调整这个宏。

### 行列式 `matrix_det`

把输入矩阵复制到临时矩阵，对副本做前向消元，直到得到上三角矩阵。原矩阵不应被修改。上三角矩阵的行列式等于对角线元素的乘积；每交换一次行，结果的符号翻转。因此可以在消元过程中累乘主元，并记录行交换次数的奇偶性。输入必须是方阵，结果通过 `det` 输出。

### 逆矩阵 `matrix_inv`

构造增广矩阵 `[A | I]`，对左半部分做 Gauss-Jordan 消元：选主元并交换行，将主元所在行除以主元使主元变为 1，再用该行消去其他行在当前列的元素。成功后增广矩阵右半部分就是 `A⁻¹`。若发现零主元，返回 `MATRIX_ERR_SINGULAR`。请先在临时空间中完成计算，成功后再复制到输出矩阵，这样失败时输出不会被部分改写。

例如：

```text
A = [ 1  2 ]       [ A | I ]       [ I | A^-1 ]
    [ 3  4 ]  -->               -->
```

两个函数都要求方阵；求逆的输出矩阵必须与输入不同且尺寸相同。涉及实数计算，验证 `A * A_inv` 是否为单位矩阵时应使用 epsilon 容差，而不是直接比较浮点数是否相等。

## 编译

```bash
gcc -std=c99 -Wall -Wextra test_matrix.c matrix.c -lm -o test_matrix
./test_matrix
```
