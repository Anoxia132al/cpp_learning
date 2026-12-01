#include "class_TextQuery.h"

TextQuery::TextQuery (std::ifstream& is) 
    : file(new std::vector<std::string>)
{
    std::string text;
    while (getline(is, text))
    {
        file->push_back(text);
        int n = file->size() - 1;

        std::istringstream line(text);
        std::string word;
        while (line >> word)
        {
            auto& lines = wm[word];
            if (!lines)
                lines.reset(new std::set<line_n>);
            lines->insert(n);
        }
    }
}

QueryResult TextQuery::query (const std::string& sought) const
{
    static std::shared_ptr<std::set<line_n>> nodata(new std::set<line_n>);
    auto loc = wm.find(sought);
    if (loc == wm.end())
        return QueryResult(sought, nodata, file);
    else
        return QueryResult(sought, loc->second, file);
}