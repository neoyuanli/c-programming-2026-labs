# Lab 9：顺序表与链表

这次实验用**两种完全不同的存储方式**实现同一个「整数线性表」：

- **顺序表**（`SeqList`）：所有元素放在一块连续的动态数组里；
- **单链表**（`LinkedList`）：每个元素一个结点，结点之间用指针串起来。

两套接口覆盖同样的操作——读、写、打印、追加、插入、删除、查找、排序、拼接——但同一种操作的代价不一样。

| 你要修改的文件 | 头文件（已给出，不要修改） | 测试文件（已给出） |
|---|---|---|
| `seq_list.c`、`linked_list.c` | `seq_list.h`、`linked_list.h` | `test_seq_list.c`、`test_linked_list.c` |

## 两个结构体

```c
typedef struct {
  int *data;       // 元素，malloc/realloc 分配
  int length;      // 当前元素个数
  int capacity;    // data 最多能放多少个 int
} SeqList;

typedef struct ListNode {
  int data;              // 元素
  struct ListNode *next; // 下一个结点，最后一个结点的 next 是 NULL
} ListNode;

typedef struct {
  ListNode *head;  // 第一个结点；空表时是 NULL
  int length;      // 结点个数
} LinkedList;
```

链表长这样（**没有**「头结点 / 哨兵」，`head` 直接就是第一个元素）：

```
list.head
   |
   v
+------+      +------+      +------+
| data |      | data |      | data |
| next |----->| next |----->| next |----> NULL
+------+      +------+      +------+
```

两条不变式（invariant），写每个函数时都要保证成立：

- 顺序表：`0 <= length <= capacity`，只有 `data[0..length-1]` 是有效元素；
- 链表：`length` 等于从 `head` 数到底的结点个数，最后一个结点的 `next` 是 `NULL`，链上没有环。

## 两套接口的共同约定

- 每个可能失败的操作都返回状态码（`ListStatus` / `LLStatus`），调用者要检查；
- 结果通过指针参数带回来：**输入在前、输出在后**，例如 `list_get(&list, 3, &val)`；
- **失败时表必须保持原样**——先检查参数、先把容量扩好，再改动数据；
- `const` 参数不许修改；
- 打印格式：元素之间一个空格，最后换行；空表打印一个空行。

### 状态码

顺序表（`seq_list.h`）：

| 状态码 | 含义 |
|---|---|
| `LIST_OK` | 成功 |
| `LIST_ERR_NULL_PTR` | 必需的指针参数是 `NULL` |
| `LIST_ERR_INVALID_ARG` | 参数值不合法，例如 `capacity <= 0` |
| `LIST_ERR_NO_MEMORY` | `malloc` / `realloc` 失败 |
| `LIST_ERR_INDEX` | 下标越界 |
| `LIST_ERR_NOT_FOUND` | 找不到这个元素 |

链表（`linked_list.h`）：

| 状态码 | 含义 |
|---|---|
| `LL_OK` | 成功 |
| `LL_ERR_NULL_PTR` | 必需的指针参数是 `NULL` |
| `LL_ERR_NO_MEMORY` | `malloc` 失败，或表会大到超出 `INT_MAX` |
| `LL_ERR_INDEX` | 下标越界，或 `prev` 后面没有结点 |
| `LL_ERR_NOT_FOUND` | 找不到这个元素 |

用法：

```c
ListStatus status = list_insert(&list, 2, 42);
if (status != LIST_OK) {
  printf("error: %s\n", list_status_str(status));
}
```

## 已经给出的函数

`seq_list.c` 里已经写好、**不要修改**：

| 函数 | 作用 |
|---|---|
| `list_status_str` | 状态码转成文字 |
| `list_init` / `list_destroy` | 按容量 `malloc` 数组 / 释放数组并清零 |
| `list_get` / `list_set` | 按下标读 / 写，O(1) |
| `list_fprint` | 打印整个表 |
| `list_reserve` | 把容量改成 `new_capacity`（内部用 `realloc`），已经处理了「失败时不能让旧指针丢失」 |

`linked_list.c` 里已经写好、**不要修改**：

| 函数 | 作用 |
|---|---|
| `ll_status_str` | 状态码转成文字 |
| `ll_init` | 初始化成空表（不分配内存） |
| `ll_destroy` | 释放所有结点，重置为空表 |
| `ll_get` / `ll_set` | 走到第 `idx` 个结点读 / 写，O(n) |
| `ll_fprint` | 打印整个表 |

`seq_list.c` 里留了一句提示：容量不够时按**翻倍**规则扩容（`capacity * 2`，还不够就再乘 2，直到放得下）。

## 你要实现的接口

下面这些函数在两个 `.c` 文件里都只留了 `TODO` 注释和一句占位的 `return`，由你补全。

### 顺序表：`seq_list.c`

| 函数 | 要做什么 | 复杂度 |
|---|---|---|
| `list_append(list, val)` | 末尾追加；满了先按翻倍规则扩容 | 均摊 O(1) |
| `list_insert(list, idx, val)` | 在 `idx` 处插入（`0 <= idx <= length`），`idx` 及之后的元素整体右移一格 | O(n) |
| `list_delete(list, idx, &removed)` | 删除 `idx` 处元素，后面的元素左移一格；`removed` 可以为 `NULL` | O(n) |
| `list_search(list, key, &idx)` | 顺序查找，返回**第一个**相等元素的下标；找不到返回 `LIST_ERR_NOT_FOUND` 且 `*idx = -1` | O(n) |
| `list_binary_search(list, key, &idx)` | 在**已经升序**的表里二分查找；找不到同样 `*idx = -1` | O(log n) |
| `list_sort(list)` | 升序排序（插入、选择、冒泡都可以，也可以用 `qsort`） | O(n²) 或 O(n log n) |
| `list_concat(list1, list2)` | 把 `list2` 的元素追加到 `list1` 末尾；`list1 == list2` 时变成翻倍 | O(n + m) |

### 链表：`linked_list.c`

链表的插入和删除**不按下标**，而是给一个**前驱结点 `prev`**，直接改指针，所以是 O(1)：

| 函数 | 要做什么 | 复杂度 |
|---|---|---|
| `ll_append(list, val)` | 末尾追加：先走到最后一个结点 | O(n) |
| `ll_search(list, key, &prev)` | 顺序查找，把命中结点的**前驱**写进 `*prev` | O(n) |
| `ll_insert(list, prev, val)` | 在 `prev` **之后**插入；`prev == NULL` 表示插在表头 | O(1) |
| `ll_delete(list, prev, &removed)` | 删除 `prev` **之后**的结点；`prev == NULL` 表示删除表头 | O(1) |
| `ll_reverse(list)` | 原地反转（三指针 `prev` / `cur` / `next`），不分配新结点 | O(n) |
| `ll_sort(list)` | 升序；可以只交换 `data`，也可以重排结点 | O(n²) 或 O(n log n) |
| `ll_concat(list1, list2)` | 把 `list2` 的结点**复制**一份接到 `list1` 末尾 | O(n + m) |

关于 `prev` 的约定：

- `prev == NULL` 表示「第一个位置」——第一个结点之前没有结点，只能用 `NULL` 表示表头。
- `ll_search` 也按这个约定报告位置：把命中结点的**前驱**写进 `*prev`；命中的是表头时 `*prev = NULL`，此时返回 `LL_OK`（这是成功，不是错误）；没找到返回 `LL_ERR_NOT_FOUND`，并且**不要修改** `*prev`。

于是「找到就删」只需要走一遍链：

```c
ListNode *prev;
if (ll_search(&list, 42, &prev) == LL_OK) {
  ll_delete(&list, prev, NULL);   // 查找 O(n)，删除 O(1)
}
```

## 两种存储的代价

| 操作 | 顺序表 `SeqList` | 链表 `LinkedList` |
|---|---|---|
| 按下标读 / 写 | O(1) | O(n)，要走过去 |
| 末尾追加 | 均摊 O(1)，满了要扩容 | O(n)，要走到尾 |
| 已知位置的插入 / 删除 | O(n)，要搬元素 | O(1)，只改两个指针 |
| 查找 | 无序 O(n)，有序 O(log n) | O(n) |
| 额外空间 | 可能预留用不到的空闲容量 | 每个结点多一个 `next` 指针 |

## 用 gcc 编译和运行

在 `lab9` 文件夹里打开命令行窗口。两个测试程序各有一个 `main`，要**分别编译**：

```bash
gcc test_seq_list.c seq_list.c -o test_seq_list
gcc test_linked_list.c linked_list.c -o test_linked_list
```

然后运行（Windows 下直接输入程序名，Linux / macOS 加 `./`）：

```bash
./test_seq_list
./test_linked_list
```

如果出现 `'for' loop initial declarations are only allowed in C99 mode`，在 `gcc` 后面加上 `-std=c99` 再编译。

## 用 Dev-C++ 编译和运行

两个测试程序不能放在同一个项目里（一个项目只能有一个 `main`）。需要建两个项目：

1. 菜单 **文件 → 新建 → 项目**，选择 **Console Application**、**C 项目**，项目名填 `lab9_seq`，保存到 `lab9` 文件夹。
2. 在左边的项目管理窗口里右键点击自动生成的 `main.c`，选择 **移除文件**（不用保存）。
3. 菜单 **项目 → 添加**，选中 `seq_list.c`、`seq_list.h`、`test_seq_list.c` 加到项目里。
4. 按 **F11**（编译运行）。
5. 重复第 1～4 步，建第二个项目 `lab9_linked`，放 `linked_list.c`、`linked_list.h`、`test_linked_list.c`。

## 怎么看测试结果

每个测试通过时会打印一行 `Passed TestXxx`。第一个失败的 `assert` 会终止程序，并告诉你文件和行号。

还没开始写时：顺序表程序会先通过前 7 个测试（状态码、建表、释放、读、写、打印、扩容），然后停在 `TestListAppend`；链表程序会先通过前 6 个测试（状态码、初始化、释放、读、写、打印），然后停在 `TestLLAppend`。报错长这样：

```
Assertion failed: (list.length == i + 1), function TestLLAppend, file test_linked_list.c, line 183.
```

意思是 `test_linked_list.c` 第 183 行检查的条件不成立——`ll_append` 没有把 `length` 加一。打开测试文件看看那一行在测什么，再回去改对应的函数。调试时可以用 `list_fprint(stdout, &list)` / `ll_fprint(stdout, &list)` 把表打印出来。

全部通过时，最后会输出：

```
All tests passed!
```

顺序表测试：

| 测试 | 测什么 |
|---|---|
| `TestListStatusStr` | 状态码转文字（已给出） |
| `TestListInit` | 建表、非法容量、`NULL` 参数（已给出） |
| `TestListDestroy` | 释放、重复释放（已给出） |
| `TestListGet` / `TestListSet` | 按下标读写、越界（已给出） |
| `TestListFprint` | 打印格式（已给出） |
| `TestListReserve` | 扩容、缩小不变、失败不改、空表扩容（已给出） |
| `TestListAppend` | 追加、容量翻倍序列（1→2→4→8…）、1000 次追加后旧元素还在 |
| `TestListInsert` | 头 / 中 / 尾插入、越界、满表时翻倍 |
| `TestListDelete` | 删除、`removed`、容量不缩小、越界 |
| `TestListSearch` | 顺序查找、重复元素、找不到 |
| `TestListBinarySearch` | 二分查找（要求已升序）、偶数个元素、空表 |
| `TestListSort` | 各种输入的升序结果 |
| `TestListConcat` | 拼接、自拼接翻倍、空表、扩容翻倍 |

链表测试：

| 测试 | 测什么 |
|---|---|
| `TestLLStatusStr` | 状态码转文字（已给出） |
| `TestLLInit` | 空表初始化（已给出） |
| `TestLLDestroy` | 释放、重复释放（已给出） |
| `TestLLGet` / `TestLLSet` | 按下标读写、越界（已给出） |
| `TestLLFprint` | 打印格式（已给出） |
| `TestLLAppend` | 追加、1000 次追加后链还完整 |
| `TestLLInsert` | `prev == NULL` 插表头、插中间、插尾部 |
| `TestLLDelete` | 删头、删中间、删尾、空表、`prev` 是尾结点 |
| `TestLLRemoveAll` | 边找边删（`prev` 的典型用法） |
| `TestLLSearch` | 返回前驱、命中表头、找不到、重复元素 |
| `TestLLReverse` | 反转两次还原、空表、单元素 |
| `TestLLSort` | 各种输入的升序结果 |
| `TestLLConcat` | 深拷贝、自拼接、空表 |
