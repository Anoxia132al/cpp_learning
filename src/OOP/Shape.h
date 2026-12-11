#pragma once

#include <iostream>
#include <string>


//  顶层基类
class Shape
{
public:
    Shape(const std::string& n) : name(n) {}
    virtual ~Shape() = default;

    const std::string& getName() const { return name; }

    virtual void print() const  { std::cout << "Shape: " << name << '\n'; }
protected:
    std::string name;
};

//  中间层: 二维图形
class Shape2D : public Shape
{
public:
    Shape2D(const std::string& n) : Shape(n) {}

    virtual double area() const = 0;    //  面积
    virtual double perimeter() const = 0;   //  周长

    void print() const override
    {
        std::cout << "2D Shape: " << name
                << ", Area: " << area() << '\n';
    }
};

//  中间层: 三维图形
class Shape3D : public Shape
{
public:
    virtual double volume() const = 0;  //  体积
    virtual double surfaceArea() const = 0; //  表面积
};

//
class Circle : public Shape2D
{
public:
    Circle(double r) : Shape2D("Circle"), radius(r) {}

    double area() const override { return 3.14159 * radius * radius; }
    double perimeter() const override { return 2 * 3.14159 * radius; }
protected:
    double radius;
};

class Square : public Shape2D
{

};

//
class Sphere : public Shape3D
{

};

class Cone : public Shape3D
{

};