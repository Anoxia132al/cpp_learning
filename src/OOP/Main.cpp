#include <iostream>
#include <memory>
#include <vector>

#include "Quote.h"
#include "Shape.h"
#include "Basket.h"

void test_Quote()
{
    Basket basket;
    basket.add_item(Quote("C++ Primer", 100.0));
    basket.add_item(Bulk_quote("C++ Primer", 100.0, 5, 0.2));
    std::cout << basket.total_receipt(std::cout) << '\n';

    Quote q("C++ Primer", 100.0);
    Bulk_quote b("C++ Primer", 100.0, 5, 0.2);

    std::cout << "Quote:      " << q.net_price(10) << '\n';
    std::cout << "Bulk_quote: " << b.net_price(10) << '\n';

    // 通过基类引用调用, 动态绑定到 Bulk_quote::net_price
    Quote& ref = b;
    std::cout << "via ref:    " << ref.net_price(10) << '\n';
}

void test_Basket()
{
    Basket basket;

    Quote plain("ISBN-STD", 100.0);
    basket.add_item(plain);                     // 左值：复制报价
    basket.add_item(Quote("ISBN-STD", 100.0)); // 右值：移动克隆报价

    Bulk_quote bulk("ISBN-BULK", 50.0, 3, 0.2);
    basket.add_item(bulk);
    basket.add_item(Bulk_quote("ISBN-BULK", 50.0, 3, 0.2));
    basket.add_item(bulk); // 3 本达到折扣门槛：总价 120

    Limit_quote limited("ISBN-LIMIT", 40.0, 2, 0.25);
    basket.add_item(limited);
    basket.add_item(Limit_quote("ISBN-LIMIT", 40.0, 2, 0.25));
    basket.add_item(limited); // 前 2 本打折，第 3 本原价：总价 100

    std::cout << "Basket receipt:\n";
    const double total = basket.total_receipt(std::cout);
    std::cout << "Returned total: " << total << '\n';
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
    test_Basket();
    return 0;
}
