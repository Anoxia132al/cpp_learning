#include <iostream>
#include <vector>
#include <memory>

using std::cout;

std::vector<int>* create_vector () { return new std::vector<int>(); }
std::shared_ptr<std::vector<int>> create_vector2 ()
    { return std::make_shared<std::vector<int>>(); }

void read_input (std::vector<int>* ptr)
{
    int num;
    while (std::cin >> num)
    {
        ptr->push_back(num);
    }
}
//  read_input2 和 print_vector2 按值接收 shared_ptr 会增加引用计数
//  这里不需要它们拥有指针，可以用 const 引用
void read_input2 (const std::shared_ptr<std::vector<int>>& ptr)
{
    int num;
    while (std::cin >> num)
    {
        ptr->push_back(num);
    }
}

void print_vector (std::vector<int>* ptr)
{
    for (int val : *ptr)
    {
        cout << val << " ";
    }
    cout << '\n';
}
void print_vector2 (const std::shared_ptr<std::vector<int>>& ptr)
{
    for (int val : *ptr)
    {
        cout << val << " ";
    }
    cout << '\n';
}

void run_above ()
{
    std::vector<int>* p = create_vector ();
    read_input (p);
    print_vector (p);
    delete p;
    p = nullptr;
}
void run_above2 ()
{
    auto p = create_vector2 ();
    read_input2 (p);
    print_vector2 (p);
}

int main ()
{
    //  run_above ();
    run_above2 ();
    return 0;
}
