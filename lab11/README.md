# Lab 11：函数指针与数值计算

本实验用函数指针把待计算的函数传给数值算法。`double (*f)(double)` 表示 `f` 指向一个接收 `double` 并返回 `double` 的函数。算法拿到它之后，直接用 `f(x)` 计算函数值。

`numerical.c` 已提供数值积分 `integrate`、求根 `find_root`，以及使用默认预算的 `find_argmax`。你需要在这个文件中实现 `find_argmax_with_budget`。

## 实验任务

```c
double find_argmax_with_budget(double (*f)(double), double left, double right,
  size_t max_evals);
```

在闭区间 `[left, right]` 上搜索，使 `f(x)` 尽可能大，返回找到的最佳点 `x`。端点也可以是答案。有多个点达到同样的最大值时，返回任意一个即可。`max_evals` 是调用 `f` 的次数上限，`find_argmax(f, left, right)` 默认使用 4096 次。若 `f` 为 `NULL`、端点不是有限数、`left > right` 或预算小于 2，返回 `NAN`。

## 算法提示

1. 先检查两个端点，再在区间里随机或等距选一些起点。多试几个起点，有机会找到更高的峰。
2. 从起点出发，用一个步长试探左右两侧，候选点要留在区间内。哪一侧的函数值更高，就往哪一侧走。两侧都没有改善时，把步长减半。
3. 每次调用 `f` 都计入预算。保存已算出的函数值，搜索结束时返回所有试过的点中函数值最大的那个点。

## 编译与测试

完成实现后，在本目录运行：

```bash
gcc -std=c99 -Wall -Wextra test_numerical.c numerical.c -lm -o test_numerical
./test_numerical
```

测试会检查返回的 `x` 是否在区间内，以及 `f(x)` 是否足够接近已知最大值。
