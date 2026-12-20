#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <cctype>
#include <vector>
#include <utility>
#include <algorithm>

// 把一段文本按“非字母/数字”切成单词，并全部转成小写
// 例如 "Hello,world. C++" -> {"hello", "world", "c"}
std::vector<std::string> split_words(const std::string& text)
{
	std::vector<std::string> words;
	std::string cur;
	for (unsigned char ch : text) {
		if (std::isalnum(ch)) {                        // 字母或数字：加入当前单词
			cur.push_back(static_cast<char>(std::tolower(ch)));
		} else if (!cur.empty()) {                     // 空白或标点：结束当前单词
			words.push_back(cur);
			cur.clear();
		}
	}
	if (!cur.empty()) {                                // 文本结尾处的最后一个单词
		words.push_back(cur);
	}
	return words;
}

int main(int argc, char* argv[])
{
	if (argc != 2) {
		std::cerr << "用法: " << argv[0] << " 文本文件名\n";
		return 1;
	}

	std::ifstream fin(argv[1]);
	if (!fin.is_open()) {
		std::cerr << "无法打开文件：" << argv[1] << "\n";
		return 1;
	}

	std::unordered_map<std::string, int> word_cnt;
	std::string word;
	while (fin >> word) {
		for (const std::string& w : split_words(word)) {
			word_cnt[w]++;
		}
	}

	// 把 map 的键值对放进 vector，才能按出现次数排序
	std::vector<std::pair<std::string, int>> vec(word_cnt.begin(), word_cnt.end());
	std::sort(vec.begin(), vec.end(),
		[](const auto& a, const auto& b) {
			if (a.second != b.second) return a.second > b.second;
			return a.first < b.first;
		});

	const size_t limit = 10;
	std::cout << "Top " << limit << " 词频:\n";
	for (size_t i = 0; i < vec.size() && i < limit; ++i) {
		std::cout << vec[i].first << " : " << vec[i].second << "\n";
	}

	return 0;
}
