#include <iostream>
#include <memory>
#include <set>
#include <vector>
#include <string>

class QueryResult
{
    using line_n = std::vector<std::string>::size_type;
friend std::ostream& print (std::ostream&, const QueryResult&);

public:
    QueryResult (std::string s,
        std::shared_ptr<std::set<line_n>> p,
        std::shared_ptr<std::vector<std::string>> f)
    : sought(s), lines(p), file(f) {}

private:
    std::string sought;
    std::shared_ptr<std::set<line_n>> lines;
    std::shared_ptr<std::vector<std::string>> file;
};