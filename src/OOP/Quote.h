#pragma once

#include <memory>
#include <cstddef>
#include <string>
#include <utility>

class Quote
{
public:
    Quote () = default;
    //  用户声明析构函数会阻止编译器隐式生成移动构造函数
    //  std::make_shared<Quote>(std::move(*this)) 实际可能退回调用拷贝构造
    //  可显式声明四个特殊成员函数
    Quote(const Quote&) = default;
    Quote(Quote&&) noexcept = default;
    Quote& operator=(const Quote&) = default;
    Quote& operator=(Quote&&) noexcept = default;

    Quote (const std::string& book, double sales_price)
        : bookNo(book), price(sales_price) {}
    virtual ~Quote () = default;

    virtual std::shared_ptr<Quote> clone () const & 
        { return std::make_shared<Quote>(*this); }
    virtual std::shared_ptr<Quote> clone () && 
        { return std::make_shared<Quote>(std::move(*this)); }

    const std::string& isbn () const { return bookNo; }
    virtual double net_price (std::size_t n) const { return n * price; }

private:
    std::string bookNo;

protected:
    double price = 0.0;
};

//  用于保存折扣值和购买数量的抽象基类
//  派生类使用这些数据可以实现不同的折扣策略
class Disc_quote : public Quote
{
public:
    Disc_quote () = default;
    Disc_quote (const std::string& book, double price,
                std::size_t qty, double disc)
        : Quote(book, price), quantity(qty), discount(disc) {}

    // 纯虚函数，派生类必须重定义
    double net_price (std::size_t n) const override = 0;
protected:
    std::size_t quantity = 0;   //  折扣适用的购买量
    double discount = 0.0;
};

class Bulk_quote : public Disc_quote
{
public:
    Bulk_quote () = default;
    Bulk_quote (const std::string& book, double p,
                std::size_t qty, double disc)
        : Disc_quote(book, p, qty, disc) {}

    std::shared_ptr<Quote> clone () const & override
        { return std::make_shared<Bulk_quote>(*this); }
    std::shared_ptr<Quote> clone () && override
        { return std::make_shared<Bulk_quote>(std::move(*this)); }

    double net_price (std::size_t) const override;
};

class Limit_quote : public Disc_quote
{
public:
    Limit_quote () = default;
    Limit_quote (const std::string& book, double p,
                 std::size_t qty, double disc)
        : Disc_quote(book, p, qty, disc) {}

    double net_price (std::size_t) const override;
};
