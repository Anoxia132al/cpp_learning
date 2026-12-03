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
    ~StrVec();

    void push_back(const string&);
    size_t size() const { return first_free - elements; }
    size_t capacity() const { return cap - elements; }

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

void StrVec::push_back(const string& s)
{
    chk_n_alloc();
    alloc.construct(first_free++, s);
}

std::pair<string*, string*> 
StrVec::alloc_n_copy(const string* beg, const string* end)
{
    auto data = alloc.allocate(end - beg);
    return { data, uninitialized_copy(beg, end, data) };
}

void StrVec::free()
{
    if (elements)
    {
        for (auto p = first_free; p != elements; )
            alloc.destroy(--p);
        alloc.deallocate(elements, cap - elements);
    }

    // if (elements)
    // {
    //     std::for_each(elements, first_free, 
    //         [this](string &s) { alloc.destroy(&s); });
    //     alloc.deallocate(elements, cap - elements);
    // }
}

void StrVec::reallocate()
{
    auto newcapacity = size() ? 2 * size() : 1;
    auto newdata = alloc.allocate(newcapacity);

    auto desk = newdata;
    auto elem = elements;
    for (size_t i = 0; i != size(); ++i)
        // std::move 本质上相当于把它转换成右值引用，类型是 string&&
        alloc.construct(desk++, std::move(*elem++));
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

int main()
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
    return 0;
}