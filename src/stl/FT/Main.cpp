#include <iostream>

#include "class_TextQuery.h"

std::ostream &print(std::ostream &os, const QueryResult &qr)
{
    os << qr.sought << " occurs " << qr.lines->size() << " "
       << (qr.lines->size() == 1 ? "time" : "times") << std::endl;
    for (auto num : *qr.lines)
        os << "\t(line " << num + 1 << ") "
           << *(qr.file->begin() + num) << std::endl;
    return os;
}

void runQueries(std::ifstream &infile)
{
    TextQuery tq(infile);

    while (true)
    {
        std::cout << "enter word to look for, or q to quit: ";
        std::string s;

        if (!(std::cin >> s) || s == "q")
            break;
        print(std::cout, tq.query(s)) << std::endl;
    }
}

int main()
{
    std::ifstream ol_file("src/stl/FT/test.txt");
    if (!ol_file) 
    {
        std::cerr << "无法打开测试文件\n";
        return 1;
    }

    runQueries(ol_file);
    return 0;
}