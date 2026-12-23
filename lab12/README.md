# Lab 12：用 Huffman 编码压缩文本文件

在 `huffman.c` 中实现 `huffman.h` 声明的压缩和解压函数。`main.c` 提供命令行入口，`-c` 压缩，`-d` 解压。

Huffman 编码根据字节出现的频率构建二叉树。每次合并频率最低的两个节点，直到只剩一个根节点。从根走到叶子的路径就是该字节的编码。压缩时把编码按位写入文件，解压时根据位流沿树找到原来的字节。

自行设计 `.huf` 文件结构。想一想解压程序需要保存哪些信息，才能仅凭压缩文件确定如何解码、何时停止。

## 测试

先在终端进入 `2026/lab12`。本实验提供两种不同的测试：单元测试直接调用压缩和解压函数；端到端测试运行命令行程序，检查完整的使用流程。

### 单元测试

`test_huffman.c` 直接调用 `huffman_compress` 和 `huffman_decompress`，检查三篇文本能否逐字节无损还原，以及压缩率是否不超过 70%。

#### macOS

```sh
cc -std=c99 -Wall -Wextra test_huffman.c huffman.c -o test_huffman
./test_huffman
```

#### Windows

在命令提示符中使用 GCC：

```bat
gcc -std=c99 -Wall -Wextra test_huffman.c huffman.c -o test_huffman.exe
test_huffman.exe
```

也可以在 **Developer Command Prompt for VS** 中使用 Visual Studio C 编译器：

```bat
cl /nologo /std:c11 /W4 test_huffman.c huffman.c /Fe:test_huffman.exe
test_huffman.exe
```

### 端到端测试

端到端脚本会运行 `main.c` 编译出的命令行程序，分别用 `-c` 和 `-d` 完成压缩与解压。脚本检查三篇文本是否无损还原、压缩率是否不超过 70%，并额外测试空文件、单一字节、混合字节和全部 256 种字节。

#### macOS

```sh
cc -std=c99 -Wall -Wextra main.c huffman.c -o huffman
./test_huffman.sh ./huffman
```

#### Windows 命令提示符

使用 GCC：

```bat
gcc -std=c99 -Wall -Wextra main.c huffman.c -o huffman.exe
test_huffman.cmd
```

或在 **Developer Command Prompt for VS** 中使用 Visual Studio C 编译器：

```bat
cl /nologo /std:c11 /W4 main.c huffman.c /Fe:huffman.exe
test_huffman.cmd
```

#### Windows PowerShell

先编译 `huffman.exe`，然后运行：

```powershell
powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File .\test_huffman.ps1
```

测试文本位于 `texts/`，来自 Project Gutenberg：[Hamlet](https://www.gutenberg.org/ebooks/1122)、[Macbeth](https://www.gutenberg.org/ebooks/1533)、[Romeo and Juliet](https://www.gutenberg.org/ebooks/1112)。
