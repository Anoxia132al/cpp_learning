#pragma once

#include <iostream>
#include <memory>
#include <set>

#include "Quote.h"

class Basket
{
public:
    void add_item(const Quote& sale) 
        { items.insert(sale.clone()); }
    void add_item(Quote&& sale) 
        { items.insert(std::move(sale).clone()); }
    //  打印每本书的总价和购物篮中所有书籍的总价
    double total_receipt(std::ostream& os) const;
private:
    //  比较两个 shared_ptr 指向的 Quote 对象的 isbn
    static bool compare(const std::shared_ptr<Quote>& lhs,
                        const std::shared_ptr<Quote>& rhs)
    { return lhs->isbn() < rhs->isbn(); }

    //  multiset 保存多个报价，按照 compare 成员排序
    //  items{compare} 调用 multiset 的构造函数，传入 compare 函数指针
    //  以后插入元素时，multiset 会使用 compare 函数来比较元素的大小，从而保持集合的有序性
    std::multiset<std::shared_ptr<Quote>, decltype(compare)*> items{compare};
};

double Basket::total_receipt(std::ostream& os) const
{
    double sum = 0.0;   //  保存所有书籍的总价
    //  items 中每个元素都是 shared_ptr<Quote>
    for (auto iter = items.cbegin(); iter != items.cend(); iter = items.upper_bound(*iter))
    {
        //  iter 是一个 shared_ptr<Quote>，指向某本书的报价
        //  upper_bound 返回一个迭代器，指向与 *iter 相同 isbn 的下一个元素
        //  count 返回与 *iter 相同 isbn 的元素个数
        os << "ISBN: " << (*iter)->isbn() << " # sold: "
            << items.count(*iter) << " total price: "
            << (*iter)->net_price(items.count(*iter)) << '\n';
        sum += (*iter)->net_price(items.count(*iter));
    }
    os << "Total Sale: " << sum << '\n';
    return sum;
}