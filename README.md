# DS2026 算法与数据结构实验

本仓库为 DS2026 课程实验的**必做部分**实现，选做部分未实现（一元正负号、Huffman 码表/树文件持久化、邻接表版 Dijkstra、外部排序）。四个应用全部调用 `mystl/` 中的自编数据结构与核心算法；标准库仅用于输入输出、字符串、计时与测试核对。

## 目录结构

```
DS2026/
├── README.md
├── mystl/                        自编容器与算法
├── tests/
│   └── mystl_smoke.cpp           自编库冒烟测试
└── exp/
    ├── exp1/  main.cpp  report.pdf   表达式计算器
    ├── exp2/  main.cpp  report.pdf   Huffman 文本编解码
    ├── exp3/  main.cpp  report.pdf   中国计量大学校园导航
    └── exp4/  main.cpp  report.pdf   计量检测记录排序
```

`exp/expN/data/` 为课程示例数据所在位置。解压 `DS2026_学生示例数据.zip` 后，已将其中 `exp/` 合并到本目录。

## 编译环境与构建

- 编译器：GCC 13.1.0（MinGW-w64，C++17）
- 开发环境：CLion 2025.2.2 / Windows 11 64 位
- CPU / 内存：Intel Core Ultra 9 285H，16 逻辑处理器，31.5 GB

从仓库根目录执行：

```bash
mkdir -p build
g++ -std=c++17 -O2 -Wall -Wextra -pedantic exp/exp1/main.cpp -o build/exp1
g++ -std=c++17 -O2 -Wall -Wextra -pedantic exp/exp2/main.cpp -o build/exp2
g++ -std=c++17 -O2 -Wall -Wextra -pedantic exp/exp3/main.cpp -o build/exp3
g++ -std=c++17 -O2 -Wall -Wextra -pedantic exp/exp4/main.cpp -o build/exp4
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -I mystl tests/mystl_smoke.cpp -o build/mystl_smoke
```

Windows PowerShell 下可写 `build\exp1.exe` 之类的输出名，并用 `.\build\exp1.exe` 运行。若 `g++` 不在 `PATH` 中，请把 MinGW 的 `bin` 加入 `PATH`，或使用 CLion 自带 MinGW 的绝对路径。

## mystl 自编结构清单

| 模块 | 文件 | 说明 |
|---|---|---|
| 向量 | `Vector.h/.cpp` | 动态数组、扩容/缩容、查找、去重、排序、遍历 |
| 列表 | `List.h/.cpp`, `ListNode.h` | 双向链表、查找/插入/删除/去重/归并排序；新增 `reverse()` |
| 栈 | `Stack.h` | 基于 `Vector` 的顺序栈 |
| 队列 | `Queue.h` | 基于 `Vector` 的 FIFO 队列（`Graph::BFS` 实际使用） |
| 位图 | `Bitmap.h/.cpp` | `set/clear/test/size`，动态扩容，`size()` 为置 1 位数 |
| 二叉树/节点 | `BinNode.h/.cpp`, `BinTree.h/.cpp` | 二叉链表、高度与规模维护、深拷贝、四种遍历 |
| 二叉搜索树 | `BST.h/.cpp` | `search/insert/remove`、3+4 重构、统一旋转 |
| AVL | `AVL.h/.cpp` | 插入/删除后的重平衡 |
| 伸展树 | `Splay.h/.cpp` | 自底向上双层伸展；查找/插入/删除 |
| 红黑树 | `RedBlack.h/.cpp` | 双红/双黑修正，`height` 为黑高度 |
| B 树 | `BTNode.h`, `BTree.h/.cpp` | 默认 3 阶，上溢分裂/下溢旋转与合并 |
| 图 | `Graph.h/.cpp`, `GraphMatrix.h/.cpp`, `GraphPU.h` | 抽象图、邻接矩阵图、BFS/DFS/BCC/PFS/Prim/Dijkstra |
| 词典 | `Dictionary.h`, `Entry.h`, `HashCode.h` | 词典 ADT、词条 |
| 散列表 | `Hashtable.h/.cpp` | 除余法 + 线性试探 + 懒惰删除 + 重散列 |
| 跳表 | `SkipList.h` | 概率层高、多层有序链表 |
| 优先级队列 | `PQ.h`, `PQ_ComplHeap.h/.cpp`, `PQ_LeftHeap.h` | 抽象 PQ、完全二叉堆、可合并左式堆 |
| 排序 | `Sorting.h` | 基于 `Vector` 的直接插入、希尔、快速、归并、堆排序及统一计数 |
| 比较器 | `Compare.h` | 通用 `lt(a,b)` 默认按 `operator<` |

`mystl` 中所有模板实现都随头文件对使用点可见；`Bitmap` 的实现也由 `Bitmap.h` 包含并以 `inline` 定义，因此只包含头文件即可编译链接。

## 四个实验入口

以下命令均从仓库根目录运行。

### exp1 表达式计算器

```bash
./build/exp1                                      # 内置必做演示（正确算例 + 错误算例）
./build/exp1 exp/exp1/data/expressions.txt        # 逐行处理表达式文件
./build/exp1 -                                    # 从标准输入逐行读取；出错后继续
```

支持多位数、小数、空格、括号及二元 `+ - * /`，除法左结合，括号、乘除、加减的优先级从高到低。错误输出包括 `除零错误`、`括号不匹配`、`缺操作数`、`缺运算符`、`非法字符: x`、`数值格式错误`、`空表达式`。按“不做选做”的要求，一元正负号不实现；`expressions.txt` 最后的 `2 * -(3 + 4)` 会输出 `缺操作数（不支持一元正负号）`。

### exp2 Huffman 文本编解码

```bash
./build/exp2                                                            # aaabbc 内置演示
./build/exp2 exp/exp2/data/tiny_aaabbc.txt exp/exp2/data/tiny_aaabbc.txt
./build/exp2 exp/exp2/data/training_letters.txt exp/exp2/data/tiny_aaabbc.txt
./build/exp2 exp/exp2/data/training_letters.txt exp/exp2/data/training_letters.txt
./build/exp2 --freqs exp/exp2/data/avalon_frequencies.txt "Dream!"
```

- 只统计 A–Z，统一转小写；频数为 0 的字母不建叶结点；单一字母时约定码字为 `0`。
- 完全二叉堆的比较规则被反转：`HuffHeapItem::operator<` 让**权重越小优先级越高**；同权时按入堆编号小的优先。因此同频时不同 tie-breaking 会得到不同的码字，但最优加权路径长度相同。
- 码表用自编 `BinTree` 遍历得到，编码位串用自编 `Bitmap` 存储，解码沿同一棵树进行。输出包含频数表、码表、0/1 位串、有效位数、解码文本与回验。
- 空语料会报错退出；待编码文本含码表未收录字母时给出缺失字母并返回非零。

### exp3 中国计量大学校园导航

```bash
./build/exp3                                      # 主地图 + 不可达测试地图的脚本化演示
./build/exp3 exp/exp3/data/campus_map.txt         # 从标准输入逐行读命令
./build/exp3 exp/exp3/data/campus_map.txt bfs 01 08
./build/exp3 exp/exp3/data/campus_map.txt distance 01 08 02
```

交互/管道命令（每行一条）：

```
bfs <起点> <终点>               最少路段（广度优先，自编 Queue）
distance <起点> <终点> [经停点]  最短距离（Dijkstra，可带一个经停点）
close <端点1> <端点2>            关闭一条双向道路（两个方向都删）
open <端点1> <端点2>             恢复原先的该双向道路及权重
quit / exit
```

输出为“编号 名称 → … → 编号 名称，段数 段、总距离 米”。无效编号、同点、不可达均有明确提示。道路的原始权重保存在地图对象中，`open` 只能恢复地图中原本存在的道路。程序使用 `mystl::GraphMatrix`、`mystl::Graph::bfs`（内部为自编 `Queue`）和 `mystl::Graph::dijkstra`。

### exp4 百万条计量检测记录排序

```bash
./build/exp4                                         # 8 条小样例：每趟希尔排序 + 完整清单 + 汇总
./build/exp4 exp/exp4/data/readings_demo.txt build/sorted_demo.txt
./build/exp4 --summary exp/exp4/data/benchmark/random_1000000.txt
./build/exp4 --benchmark > exp/exp4/benchmark_results.csv
```

- `exp4 <输入文件> [输出文件]`：按绝对误差升序排序，写出同样格式的完整清单；默认输出 `sorted.txt`，并在标准输出打印 `n=… P50=… P95=… P99=… MAX=… OUT=…`。
- `--summary <输入文件>`：只输出统计量，不写清单。
- `--benchmark`：运行 1 万、10 万、100 万 × 乱序/近乎有序/按工位分段有序 的九份必做基准；每个算法每组计时三次取中位数；1 万条还额外运行直接插入排序；结果以 CSV 输出到 stdout（列：`pattern,n,algorithm,median_ms,comparisons,moves,aux_space`）。
- 分位数用最近秩法：排序后第 `ceil(p*n)` 项（位置从 1 开始），`p=0.50, 0.95, 0.99`；超差为 `|误差| > 100`。相同绝对误差的相对次序任意。
- 计时口径：读文件、复制到工作向量、校验和打印均在计时外；每种算法每次从同一原始序列的副本开始，只把排序函数本身计入时间。`SortMetrics` 口径：`comparisons` 为关键码比较次数；`moves` 为整条记录写入数组槽的次数（`swap` 按 3 次写入计，局部变量备份不计，归并的辅助数组写入/回写也计入）。辅助空间：插入/希尔/堆为 `O(1)`，快速为 `O(log n)`，归并为 `O(n)`。
- 选做“外部排序”未实现，`external/` 目录仅保留课程数据，不参与本程序。

## 验证入口

```bash
./build/mystl_smoke
```

`tests/mystl_smoke.cpp` 对 `Vector/Stack/Queue/List/Bitmap/PQ_ComplHeap/PQ_LeftHeap/SkipList/Hashtable/GraphMatrix/Sorting` 做基本操作检查（含希尔排序 8 条示范序列、堆的提取序列、跳表的随机模型等）。四个实验的演示入口见上；报告中对示例数据、边界输入和性能测量结果有详细记录。

## 数据与报告

- 每个 `exp/expN/report.pdf` 均根据《人工智能系-实验报告模板》生成，包含实验目的、内容、环境、算法设计、运行结果、复杂度与心得。
- `exp/exp4/benchmark_results.csv` 是本机（上述环境、`g++ -O2`）运行 `--benchmark` 得到的实测数据，报告中的基准表由该 CSV 生成。换机器/换编译选项后时间会变化，请用同一命令重跑。
- 示例包中的 `exp/exp4/data/benchmark/` 与 `exp/exp4/data/external/` 属于大规模本地数据，不纳入 Git 提交；`.gitignore` 已排除 `build/`、中间/二进制产物和这些大规模数据。演示小样本、源码、README、四份报告以及本机基准结果保留在仓库内。
