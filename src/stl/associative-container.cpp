#include <iostream>
#include <fstream>
#include <sstream>
#include <iterator>
#include <algorithm>
#include <map>
#include <vector>
#include <set>
#include <stdexcept>

void algorithm_use ()
{
    std::vector<int> nums = {3, 2, 2};
    std::set<int> my_set;

    std::copy(nums.begin(), nums.end(), 
        std::inserter(my_set, my_set.begin()));

    my_set.insert({7, 6, 5, 4});

    for (const auto& val : my_set)
    {
        std::cout << val << " ";
    }
    std::cout << '\n';

    auto p = my_set.insert(my_set.cbegin(), 3);
    std::cout << *p << '\n';
}

//  =========================================

std::map<std::string, std::string> buildMap (std::ifstream& map_file)
{
    // 保存“待替换词 -> 替换文本”的对应关系。
    std::map<std::string, std::string> trans_map;
    std::string key, value;

    // 每轮先用 >> 读取一行开头的待替换词，再用 getline 读取该行剩余部分。
    // 例如规则行 "brb be right back" 会读到 key == "brb"，
    // value == " be right back"。
    while (map_file >> key && getline(map_file, value))
    {
        // 规则词后应有空格和替换文本。当前写法假设两者之间只有一个空格，
        // 因此用 substr(1) 去掉 value 开头的空格。
        if (value.size() > 1)
            trans_map[key] = value.substr(1);
        else
            // 没有替换文本时，规则无效，报告对应的待替换词。
            throw std::runtime_error("no rules for " + key);
    }

    // 返回读取完成的规则表。
    return trans_map;
}

const std::string& transform (const std::string& word, 
    const std::map<std::string, std::string>& trans_map)
{
    // 在规则表中查找当前单词。
    auto map_it = trans_map.find(word);

    // 找不到规则时返回原单词；找到时返回对应的替换文本。
    // 两种情况下返回的字符串都仍由调用者或规则表持有，因此可以返回引用。
    return map_it == trans_map.end() ? word : map_it->second;
}

void word_transform (std::ifstream& map_file, std::ifstream& input)
{
    // 先从规则文件建立替换表，后续每个单词都用这张表进行查询。
    auto trans_map = buildMap(map_file);
    std::string text;

    // 一次读取输入文件的一整行；循环直到文件结束或读取失败。
    while (getline(input, text))
    {
        // 用字符串流把当前行按空白字符拆分成一个个单词。
        std::istringstream stream(text);
        std::string word;

        // 标记是否已输出本行第一个单词，用于控制单词之间的空格。
        bool firstword = true;
        while (stream >> word)
        {
            // 第一个单词前不输出空格，之后每个单词前输出一个空格。
            if (firstword)
                firstword = false;
            else
                std::cout << " ";

            // 根据规则表转换当前单词并输出。
            std::cout << transform(word, trans_map);
        }

        // 当前输入行处理完毕，输出换行。
        std::cout << '\n';
    }
}

int main()
{
    std::ifstream map_file(R"(src\stl\rules.txt)");
    std::ifstream input_file(R"(src\stl\input.txt)");

    if (!map_file.is_open() || !input_file.is_open())
    {
        std::cerr << "Failed to open rules.txt or input.txt\n";
        return 1;
    }

    word_transform(map_file, input_file);
    return 0;
}