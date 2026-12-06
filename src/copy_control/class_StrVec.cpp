#include <iostream>
#include <string>
#include <memory>
#include <utility>
#include <initializer_list>
#include <algorithm>

using std::string;

class StrVec
{
public:
    StrVec()
        : elements(nullptr), first_free(nullptr), cap(nullptr) {}
    StrVec(const StrVec&);
    StrVec(std::initializer_list<string>);
    StrVec& operator= (const StrVec&);
    StrVec& operator+=(const StrVec& rhs);
    string& operator[](const size_t index) { return elements[index]; }
    const string& operator[](const size_t index) const { return elements[index]; }
    ~StrVec();

    void push_back(const string&);
    size_t size() const { return elements ? first_free - elements : 0; }
    size_t capacity() const { return elements ? cap - elements : 0; }

    string* begin() const { return elements; }
    string* end() const { return first_free; }

private:
    //  只有声明，还需要在类外定义一次
    static std::allocator<string> alloc;

    void chk_n_alloc()  { if (size() == capacity())   reallocate(); }
    std::pair<string*, string*> alloc_n_copy(const string*, const string*);

    void reallocate();
    void free();

    string* elements;
    string* first_free;
    string* cap;
};
std::allocator<string> StrVec::alloc;

StrVec::StrVec(const StrVec& s)
{
    auto newdata = alloc_n_copy(s.begin(), s.end());
    elements = newdata.first;
    first_free = cap = newdata.second;
}

StrVec::StrVec(std::initializer_list<string> il)
{
    auto newdata = alloc_n_copy(il.begin(), il.end());
    elements = newdata.first;
    first_free = cap = newdata.second;
}

StrVec::~StrVec() { free(); }

StrVec& StrVec::operator= (const StrVec& rhs)
{
    auto data = alloc_n_copy(rhs.begin(), rhs.end());
    free();
    elements = data.first;
    first_free = cap = data.second;
    return *this;
}

std::ostream& operator<<(std::ostream& os, const StrVec& v)
{
    os << '[';
    // for (auto it = v.begin(); it != v.end(); ++it)
    // {
    //     if (it != v.begin())
    //         os << ", ";
    //     os << *it;
    // }
    for (auto it = v.begin(); it != v.end(); ++it)
        os << *it << (it + 1 != v.end() ? ", " : "");
    return os << ']';
}

std::istream& operator>>(std::istream& is, StrVec& v)
{
    string s;
    while (is >> s)
    {
        if (s == ":q")
            break;
        v.push_back(s);
    }
    return is;
}

StrVec& StrVec::operator+=(const StrVec& rhs)
{
    if (this == &rhs)
    {
        // 自身追加自身时先复制，避免 push_back 扩容使 rhs 的迭代器失效。
        StrVec copy(rhs);
        for (const auto& value : copy)
            push_back(value);
    }
    else
    {
        for (const auto& value : rhs)
            push_back(value);
    }

    return *this;
}

StrVec operator+(StrVec lhs, const StrVec& rhs)
{
    lhs += rhs;
    return lhs;
}

void StrVec::push_back(const string& s)
{
    if (size() == capacity())
    {
        // s 可能引用本容器中的元素；扩容会销毁旧存储，所以先复制保留它。
        string value(s);
        reallocate();
        std::allocator_traits<decltype(alloc)>::construct(
            alloc, first_free, std::move(value));
    }
    else
    {
        std::allocator_traits<decltype(alloc)>::construct(alloc, first_free, s);
    }
    ++first_free;
}

std::pair<string*, string*> 
StrVec::alloc_n_copy(const string* beg, const string* end)
{
    if (beg == end)
        return {nullptr, nullptr};

    auto data = alloc.allocate(end - beg);
    try
    {
        return {data, std::uninitialized_copy(beg, end, data)};
    }
    catch (...)
    {
        alloc.deallocate(data, end - beg);
        throw;
    }
}

void StrVec::free()
{
    if (elements)
    {
        for (auto p = first_free; p != elements; )
            std::allocator_traits<decltype(alloc)>::destroy(alloc, --p);
        alloc.deallocate(elements, cap - elements);
    }

    elements = first_free = cap = nullptr;

    // if (elements)
    // {
    //     std::for_each(elements, first_free, 
    //         [this](string &s) { alloc.destroy(&s); });
    //     alloc.deallocate(elements, cap - elements);
    // }
}

void StrVec::reallocate()
{
    const auto old_size = size();
    auto newcapacity = old_size ? 2 * old_size : 1;
    auto newdata = alloc.allocate(newcapacity);

    auto desk = newdata;
    auto elem = elements;
    try
    {
        for (size_t i = 0; i != old_size; ++i, ++elem, ++desk)
        {
            std::allocator_traits<decltype(alloc)>::construct(
                alloc, desk, std::move_if_noexcept(*elem));
        }
    }
    catch (...)
    {
        while (desk != newdata)
            std::allocator_traits<decltype(alloc)>::destroy(alloc, --desk);
        alloc.deallocate(newdata, newcapacity);
        throw;
    }

    free();
    elements = newdata;
    first_free = desk;
    cap = elements + newcapacity;
}

void print(const StrVec& vec, const string& name)
{
    std::cout << name
              << ": size=" << vec.size()
              << ", capacity=" << vec.capacity()
              << ", values=[";

    for (auto it = vec.begin(); it != vec.end(); ++it)
    {
        if (it != vec.begin())
            std::cout << ", ";
        std::cout << *it;
    }
    std::cout << "]\n";
}

void test_1()
{
    // 测试 initializer_list 构造函数
    StrVec original{"C++", "move"};
    print(original, "original");

    // 测试 push_back；初始容量已满，这次会触发 reallocate
    original.push_back("allocator");
    print(original, "original after push_back");

    // 测试拷贝构造函数和 alloc_n_copy
    StrVec copied(original);
    print(copied, "copied");

    // 测试拷贝赋值运算符和 alloc_n_copy
    StrVec assigned{"old value"};
    assigned = original;
    print(assigned, "assigned");

    // 测试在尚有容量时追加元素
    copied.push_back("extra");
    print(copied, "copied after another push_back");

    // 测试再次扩容
    copied.push_back("growth");
    print(copied, "copied after reallocation");

    // 函数结束时，三个 StrVec 的析构函数会自动调用 free()
}

int main()
{
    StrVec original{"Hello", "World"};
    original.push_back("Linux");

    std::cout << "input strings (type ':q' to quit): " << '\n';
    std::cin >> original;
    std::cout << original << '\n';

    original = original + StrVec{"C++", "move"};
    std::cout << original << '\n';

    for (size_t i = 0; i < original.size(); ++i)
        std::cout << "original[" << i << "] = " << original[i] << '\n';
    return 0;
}