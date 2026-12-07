#include <iostream>
#include <initializer_list>
#include <memory>
#include <string>
#include <vector>

using std::cout;
using std::string;

class StrBlobPtr;

class StrBlob
{
public:
    friend class StrBlobPtr;

    using size_type = std::vector<string>::size_type;

    //  让 data 指向空的 vector
    StrBlob () : data(std::make_shared<std::vector<string>>()) {}
    
    //  **initializer_list 专门用来接收 {} 传来的数据，作为轻量级的中转站
    StrBlob(std::initializer_list<string> il)
        : data(std::make_shared<std::vector<string>>(il)) {}

    string& operator[] (std::size_t n) { return (*data)[n]; }

    size_type size () const { return data->size(); }
    bool empty () const { return data->empty(); }

    void push_back (const string& t) { data->push_back(t); }
    void pop_back () { data->pop_back(); }
    
    //  front()、back()：访问首元素、末元素
    string& front () { return data->front(); }
    const string& front () const { return data->front(); }
    string& back () { return data->back(); }
    const string& back () const { return data->back(); }

    //  begin()、end()：返回 StrBlobPtr 指针，指向首元素、末元素
    StrBlobPtr begin();
    StrBlobPtr end();

private:
    std::shared_ptr<std::vector<string>> data;
};

class StrBlobPtr
{
public:
    StrBlobPtr () : curr(0) {}
    StrBlobPtr (StrBlob& a, std::size_t sz = 0)
        : wptr (a.data), curr (sz) {}

    StrBlobPtr& operator++();
    StrBlobPtr& operator--();
    StrBlobPtr operator++(int);
    StrBlobPtr operator--(int);
    string& operator*() const { return deref(); }
    //  -> 返回类的指针或者自定义了箭头运算符的类的对象
    string* operator->() const { return &deref(); }
    bool operator!= (const StrBlobPtr& rhs) const { return curr != rhs.curr; }

    //  deref()：返回当前元素的引用
    string& deref () const { return (*wptr.lock())[curr]; }
    StrBlobPtr& incr () { ++curr; return *this; }
private:
    std::weak_ptr<std::vector<string>> wptr;
    std::size_t curr;   //  在数组中的当前位置
};

StrBlobPtr& StrBlobPtr::operator++()
{
    ++curr;
    return *this;
}

StrBlobPtr& StrBlobPtr::operator--()
{
    --curr;
    return *this;
}

StrBlobPtr StrBlobPtr::operator++(int)
{
    StrBlobPtr ret = *this;
    ++*this;
    return ret;
}

StrBlobPtr StrBlobPtr::operator--(int)
{
    StrBlobPtr ret = *this;
    --*this;
    return ret;
}

StrBlobPtr StrBlob::begin() { return StrBlobPtr(*this); }
StrBlobPtr StrBlob::end() { return StrBlobPtr(*this, data->size()); }

void test_StrBlob()
{
    StrBlob words{"C++", "shared_ptr", "weak_ptr"};
    StrBlob copy = words;  //  拷贝构造函数，拷贝 shared_ptr，引用计数 +1

    words.push_back("StrBlob");

    for (auto iter = copy.begin(); iter != copy.end(); ++iter)
        cout << *iter << ' ';
    cout << '\n';
    for (size_t i = 0; i != copy.size(); ++i)
        cout << copy[i] << ' ';
    cout << '\n';
}

int main()
{
    //  test_StrBlob();
    StrBlob a1 = {"C++", "move", "allocator"};
    StrBlobPtr p1(a1);
    a1[2] = "Linux";
    cout << p1->size() << '\n';
    for (auto iter = a1.begin(); iter != a1.end(); ++iter)
        cout << *iter << ' ';
    return 0;
}