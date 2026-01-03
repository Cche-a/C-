#include <fstream>
#include "server.h"

using namespace std;

void server::waiting_ui(string prompt)
{
	cout << prompt << "，请稍后";
	_sleep(500);
	for (int j = 0; j < 3; ++j)
	{
		cout << ".";
		_sleep(500);
	}
}

void server::ui()
{
	for (int i = 0; i < 2; ++i)
	{
		system("cls");
		cout << "************************************************************************************************************************" << endl << endl;
		cout << "                                              欢迎使用帮个忙！" << endl << endl;
		cout << "************************************************************************************************************************" << endl;
		waiting_ui("正在加载中");
	}
	_sleep(200);
	system("cls");

	while (1)
	{
		cout << "**********************" << endl;
		cout << "* 请选择操作：" << endl;
		cout << "* 1 用户登录" << endl;
		cout << "* 2 用户注册" << endl;
		cout << "* 3 管理员登录" << endl;
		cout << "* 0 退出" << endl;
		cout << "**********************" << endl;

		int choice;
		cin >> choice;
		switch (choice)
		{
		case 1:
			user_login_ui();
			break;
		case 2:
			user_register_ui();
			break;
		case 3:
			admin_ui();
			break;
		case 0:
			return;
		default:
			cout << "输入有误，请重新输入！" << endl;
			system("pause");
			break;
		}
	}
}

// 用户登录界面
void server::user_login_ui()
{
	client users;

	if (!load_users_data())
		return;

	string phone_or_email;
	system("cls");
	cout << "请输入手机号或电子邮箱：" << endl;
	cin >> phone_or_email;

	fin.close();
}

void server::user_register_ui()
{

}

void server::admin_ui()
{

}