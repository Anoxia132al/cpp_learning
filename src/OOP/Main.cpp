#include <iostream>
#include <memory>

#include "Quote.h"
#include "Shape.h"

void test_Quote()
{
    Quote q("C++ Primer", 100.0);
    Bulk_quote b("C++ Primer", 100.0, 5, 0.2);

    std::cout << "Quote:      " << q.net_price(10) << '\n';
    std::cout << "Bulk_quote: " << b.net_price(10) << '\n';

    // 通过基类引用调用, 动态绑定到 Bulk_quote::net_price
    Quote& ref = b;
    std::cout << "via ref:    " << ref.net_price(10) << '\n';
}

void test_Shape()
{
    Circle circle(2.0);
    Shape* s = &circle;
    Shape2D* ss = &circle;

    //  没有发生 string 的深拷贝和内存分配
    Circle c = std::move(circle);
    
    c.print();
    circle.print();
    
    std::cout << "=============" << '\n';
    //  在堆上动态分配
    auto tts = std::make_unique<Circle>(2.0);
    //  不能对临时对象取址
    //  使用 const 左值引用延长生命周期
    const Shape& ts = Circle(2.0);

    std::cout << circle.getName() << '\n';
    circle.print();
    s->print();
    std::cout << ss->area() << '\n';

    ts.print();
    tts->print();
}

int main ()
{
    test_Shape();
    return 0;
}
