#include <iostream>
#include <string>
#include <set>
#include <utility>

class Message;

class Folder
{
public:
    friend class Message;
    friend void swap(Folder &lhs, Folder &rhs);
    Folder() = default;
    // 复制当前Folder中的消息关联，并为新Folder登记反向关联。
    Folder(const Folder &f);
    // 用另一个Folder的消息集合替换当前集合并同步反向关联。
    Folder &operator=(const Folder &f);
    // 销毁前从所有关联的Message中移除当前Folder。
    ~Folder();

    // 将指定Message加入当前Folder。
    void addMsg(Message *m);
    // 将指定Message从当前Folder中移除。
    void remMsg(Message *m);

    // 输出Folder中的消息内容，用于观察关联操作的结果。
    void print(std::ostream &os, const std::string &name) const;
private:
    std::set<Message *> messages; //  包含本Folder的Message
};

class Message
{
    friend class Folder;
    friend void swap(Folder &lhs, Folder &rhs);
    friend void swap(Message &lhs, Message &rhs);
public:
    // 创建一条内容为str、初始未加入任何Folder的Message。
    explicit Message(const std::string &str = "") : contents(str) {}

    // 复制消息内容，并把新Message加入源Message所在的Folder。
    Message(const Message &m);
    // 用另一条Message的内容和Folder关联替换当前对象。
    Message &operator=(const Message &m);
    // 销毁前从所有关联的Folder中移除当前Message。
    ~Message();

    // 将当前Message加入指定Folder，并维护双方的关联记录。
    void save(Folder &f);
    // 将当前Message从指定Folder移除，并维护双方的关联记录。
    void remove(Folder &f);

    // 输出消息内容及其所在Folder数量，用于观察复制、赋值和交换结果。
    void print(std::ostream &os, const std::string &name) const;

private:
    std::string contents;       // 实际消息文本
    std::set<Folder *> folders; //  包含本Message的Folder

    // 把当前Message登记到m所在的每个Folder中。
    void add_to_Folders(const Message &m);
    // 从当前Message所在的所有Folder中移除当前对象。
    void remove_from_Folders();
};


// 复制源Folder的消息集合，并在每条消息中登记新Folder。
Folder::Folder(const Folder &f) : messages(f.messages)
{
    for (auto m : messages)
        m->folders.insert(this);
}

// 解除旧关联，再复制并登记新关联；自赋值时不做处理。
Folder &Folder::operator=(const Folder &f)
{
    if (this == &f)
        return *this;

    for (auto m : messages)
        m->folders.erase(this);

    messages = f.messages;
    for (auto m : messages)
        m->folders.insert(this);

    return *this;
}

// 清理反向关联，避免Message保留已销毁Folder的地址。
Folder::~Folder()
{
    for (auto m : messages)
        m->folders.erase(this);
}

// 将Message指针加入当前Folder的集合。
void Folder::addMsg(Message *m)
{
    messages.insert(m);
}

// 从当前Folder的集合中删除Message指针。
void Folder::remMsg(Message *m)
{
    messages.erase(m);
}

// 输出Folder名称、消息数量及其中每条消息的内容。
void Folder::print(std::ostream &os, const std::string &name) const
{
    os << name << " (" << messages.size() << " message(s)):";
    for (auto m : messages)
        os << " [" << m->contents << "]";
    os << '\n';
}

// 交换两个Folder的消息集合，并同步更新Message中的Folder指针。
void swap(Folder &lhs, Folder &rhs)
{
    using std::swap;

    if (&lhs == &rhs)
        return;

    for (auto m : lhs.messages)
        m->folders.erase(&lhs);
    for (auto m : rhs.messages)
        m->folders.erase(&rhs);

    swap(lhs.messages, rhs.messages);

    for (auto m : lhs.messages)
        m->folders.insert(&lhs);
    for (auto m : rhs.messages)
        m->folders.insert(&rhs);
}


// 复制消息内容和Folder集合，并把新Message加入这些Folder。
Message::Message(const Message &m) : contents(m.contents), folders(m.folders)
{
    add_to_Folders(m); //  将本Message添加到m.folders指向的Folder中
}

// 将当前Message的旧关联替换成源Message的内容及Folder关联。
Message &Message::operator=(const Message &m)
{
    remove_from_Folders(); //  将本Message从folders指向的Folder中删除
    contents = m.contents; //  拷贝消息内容
    folders = m.folders;   //  拷贝Folder集合
    add_to_Folders(m);     //  将本Message添加到m.folders指向的Folder中

    // Message temp(m);
    // swap(*this, temp);
    return *this;
}

// 从所有关联Folder中移除当前Message。
Message::~Message()
{
    remove_from_Folders(); //  将本Message从folders指向的Folder中删除
}

// 建立Message到Folder及Folder到Message的双向关联。
void Message::save(Folder &f)
{
    folders.insert(&f); //  将Folder的地址添加到folders中
    f.addMsg(this);     //  将当前Message添加到指定Folder中
}

// 删除Message到Folder及Folder到Message的双向关联。
void Message::remove(Folder &f)
{
    folders.erase(&f); //  将Folder的地址从folders中删除
    f.remMsg(this);    //  将当前Message从指定Folder中删除
}

// 输出消息文本和当前关联的Folder数量。
void Message::print(std::ostream &os, const std::string &name) const
{
    os << name << ": \"" << contents << "\", in "
       << folders.size() << " folder(s)\n";
}

// 将当前Message登记到源Message所在的每个Folder。
void Message::add_to_Folders(const Message &m)
{
    for (auto f : m.folders)
    {
        f->addMsg(this); //  将当前Message添加到每个Folder中
    }
}

// 从当前Message所在的每个Folder中删除当前Message。
void Message::remove_from_Folders()
{
    for (auto f : folders)
    {
        f->remMsg(this); //  将当前Message从每个Folder中删除
    }
}

// 交换两条Message的内容和Folder关联，并同步更新Folder集合。
void swap(Message &lhs, Message &rhs)
{
    using std::swap;

    if (&lhs == &rhs)
        return;

    for (auto f : lhs.folders)
    {
        f->remMsg(&lhs); //  将lhs从每个Folder中删除
    }
    for (auto f : rhs.folders)
    {
        f->remMsg(&rhs); //  将rhs从每个Folder中删除
    }
    swap(lhs.contents, rhs.contents); //  交换消息内容
    swap(lhs.folders, rhs.folders);   //  交换Folder集合
    for (auto f : lhs.folders)
    {
        f->addMsg(&lhs); //  将lhs添加到每个Folder中
    }
    for (auto f : rhs.folders)
    {
        f->addMsg(&rhs); //  将rhs添加到每个Folder中
    }
}

// 运行示例，覆盖Message和Folder的复制、赋值、交换及关联增删。
int main()
{
    Folder inbox;
    Folder archive;
    Message first("first message");
    Message second("second message");

    std::cout << "1. Save messages\n";
    first.save(inbox);
    second.save(archive);
    inbox.print(std::cout, "inbox");
    archive.print(std::cout, "archive");
    first.print(std::cout, "first");
    second.print(std::cout, "second");

    std::cout << "\n2. Copy first, then save the copy to archive\n";
    Message copied(first);
    copied.save(archive);
    inbox.print(std::cout, "inbox");
    archive.print(std::cout, "archive");
    copied.print(std::cout, "copied");

    std::cout << "\n3. Assign first to second (second leaves archive and joins inbox)\n";
    second = first;
    inbox.print(std::cout, "inbox");
    archive.print(std::cout, "archive");
    second.print(std::cout, "second");

    std::cout << "\n4. Test self-assignment\n";
    first = first;
    inbox.print(std::cout, "inbox");
    first.print(std::cout, "first");

    std::cout << "\n5. Swap messages with different folder memberships\n";
    Message other("other message");
    other.save(archive);
    swap(first, other);
    inbox.print(std::cout, "inbox");
    archive.print(std::cout, "archive");
    first.print(std::cout, "first");
    other.print(std::cout, "other");

    std::cout << "\n6. Copy, assign, and swap folders\n";
    Folder inbox_copy(inbox);
    Folder archive_copy;
    archive_copy = archive;
    inbox_copy.print(std::cout, "inbox_copy");
    archive_copy.print(std::cout, "archive_copy");
    swap(inbox_copy, archive_copy);
    inbox_copy.print(std::cout, "inbox_copy after swap");
    archive_copy.print(std::cout, "archive_copy after swap");

    std::cout << "\n7. Remove copied from inbox\n";
    copied.remove(inbox);
    inbox.print(std::cout, "inbox");
    archive.print(std::cout, "archive");
    copied.print(std::cout, "copied");

    std::cout << "\n8. Check destructor cleanup\n";
    {
        Message temporary("temporary message");
        temporary.save(inbox);
        inbox.print(std::cout, "inbox with temporary");
    }
    inbox.print(std::cout, "inbox after temporary destruction");

    {
        Folder temporary_folder;
        other.save(temporary_folder);
        other.print(std::cout, "other in temporary_folder");
    }
    other.print(std::cout, "other after temporary Folder destruction");

    std::cout << "Test operations completed\n";
    return 0;
}
