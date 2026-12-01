#pragma once

#include <fstream>
#include <sstream>
#include <memory>
#include <string>
#include <vector>
#include <map>
#include <set>

#include "class_QueryResult.h"

class TextQuery
{
public:
    using line_n = std::vector<std::string>::size_type;
    TextQuery (std::ifstream&);
    QueryResult query (const std::string&) const;

private:
    std::shared_ptr<std::vector<std::string>> file;
    //  word -> line
    std::map<std::string, 
        std::shared_ptr<std::set<line_n>>> wm;
};