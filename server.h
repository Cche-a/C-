#ifndef SERVER_H
#define SERVER_H

#include <iostream>
#include <string>
#include <unordered_map>
#include "client.h"
using namespace std;

// 服务端代码实现
class server
{
public:
    server() = default;
    // 拷贝构造
    server(const server& other) : idMap_users(other.idMap_users), idMap_events(other.idMap_events) {}
    // 移动语义快速拷贝大对象
    server(server&& other) noexcept : idMap_users(std::move(other.idMap_users)), idMap_events(std::move(other.idMap_events)) {}

    // 显示所有用户信息
    void show_all_users()
    {
        if (idMap_users.size() <= 0)
            return;
        for (auto user : idMap_users)
        {
            user.second.showInformation();
            user.second.show_dispatch_history();
            user.second.show_accpect_history();
        }
    }

    // 用户注册
    bool register_client(client_string name, client_string id, client_string gender, client_string phone, client_string password, client_string email)
    {
        if (idMap_users.find(id) != idMap_users.end())
        {
            cout << "该序列号已存在" << endl;
            return false;
        }
        client new_user(name, id, gender, phone, password, email);
        idMap_users[id] = std::move(new_user);
        return true;
    }

    // 创建管理员账户
    bool creat_administrator_account(client_string name, client_string id, client_string gender, client_string phone, client_string password, client_string email)
    {
        if (idMap_users.find(id) != idMap_users.end())
        {
            cout << "该序列号已存在" << endl;
            return false;
        }
        client administrator(name, id, gender, phone, password, email, true);
        idMap_users[id] = std::move(administrator);
        return true;
    }

    // 通过序列号来查找委托人
    client* find_client(client_string& id)
    {
        auto it = idMap_users.find(id);
        if (it != idMap_users.end())
            return &(it->second);
        return nullptr;
    }

    // 发布委托
    void dispatch(client_string& Boss_id, entrustment_string id, entrustment_string name, time_t time, entrustment_string location, entrustment_string content, entrustment_double profit)
    {
        // 委托人
        entrustment event = (*find_client(Boss_id)).Creat_entrustment(id, name, time, location, content, profit);
        idMap_events[id] = std::move(event);
    }

    // 账户注销
    void delete_account(client_string& id)
    {
        idMap_users.erase(id);
    }

	static bool load_users_data();
	static void save_users_data();
	static bool load_entrustmens_data();
	static void save_entrustmens_data();

    static void waiting_ui(string prompt);
    static void ui();
    static void user_login_ui();
	static void user_register_ui();
    static void admin_ui();

protected:
    unordered_map<client_string, client> idMap_users;
    unordered_map<entrustment_string, entrustment> idMap_events;
};

#endif // SERVER_H
