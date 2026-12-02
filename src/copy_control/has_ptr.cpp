#include <iostream>
#include <string>

// C++ Primer 第 13 章: 拷贝控制 (rule of three)
class HasPtr
{
public:
    HasPtr (const std::string& s = std::string())
        : ps(new std::string(s)), i(0) {}

    // 拷贝构造: 深拷贝, 每个对象拥有自己的 string
    HasPtr (const HasPtr& p)
        : ps(new std::string(*p.ps)), i(p.i) {}

    // 拷贝赋值: 先拷贝右侧资源, 再释放旧资源, 保证自赋值安全
    HasPtr& operator= (const HasPtr& rhs)
    {
        auto new_ps = new std::string(*rhs.ps);
        delete ps;
        ps = new_ps;
        i = rhs.i;
        return *this;
    }

    // 析构: 释放自己持有的资源
    ~HasPtr () { delete ps; }

    const std::string& value () const { return *ps; }
    void set (const std::string& s) { *ps = s; }

private:
    std::string* ps;
    int i;
};

int main ()
{
    HasPtr a("hello");
    HasPtr b = a;      // 拷贝构造
    b.set("world");

    std::cout << "a: " << a.value() << '\n';
    std::cout << "b: " << b.value() << '\n';

    HasPtr c;
    c = a;             // 拷贝赋值
    c.set("copy assignment");
    std::cout << "a: " << a.value() << '\n';
    std::cout << "c: " << c.value() << '\n';
    return 0;
}
