# wordcounter

一个用 C++17 写的命令行词频统计小工具，用来练习 `std::string`、`std::unordered_map`、`std::vector` 和 `std::sort` 的实际使用。

## 功能

- 从命令行传入文本文件，统计每个单词出现的次数
- 切词规则：连续出现的字母/数字算一个词；空白和标点都是分隔符
- 不区分大小写（统一转成小写）
- 按出现次数从高到低输出 Top 10；次数相同时按字典序排列
- 参数不对或文件打不开时有错误提示

## 编译

需要 C++17 编译器（g++ / clang++ / MinGW 都可以）：

```bash
g++ -std=c++17 -Wall -Wextra -g word_counter.cpp -o word_counter
```

## 运行

```bash
./word_counter test.txt
```

`test.txt` 的输出：

```text
Top 10 词频:
the : 19
a : 13
code : 8
and : 7
every : 5
program : 5
is : 4
kernel : 4
process : 4
table : 4
```

`test.txt` 一共 137 个词，60 个不同的单词。

## 实现要点

- `std::ifstream` 读文件，`argc` / `argv` 接收命令行参数
- `std::isalnum` + `std::tolower` 做规范化；调用前先 `static_cast<unsigned char>`，避免 `char` 为负值时传进 `<cctype>` 是未定义行为
- `std::unordered_map<std::string, int>` 做词频计数
- 把键值对拷进 `std::vector<std::pair<std::string, int>>`，再用 `std::sort` + lambda 排序
- 排序规则：先按次数降序，次数相同再按单词字典序升序

## 文件结构

```
wordcounter/
├── word_counter.cpp   # 源码
├── test.txt           # 测试文本
└── README.md
```

## 已知限制 / 后续可以做的

- 只把 ASCII 字母/数字当单词字符，中文文本会被当作分隔符
- Top 10 是写死的，后续可以改成命令行参数
- 还没有单元测试
