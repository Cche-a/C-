#include "server.h"
#include <fstream>

using namespace std;
bool load_users_data()
{
	ifstream infile("users_data.txt");

	if (!infile.is_open())
	{
		cout << "·þÎñÆ÷·±Ã¦£¬ÇëÉÔºó£¡" << endl;
		return false;
	}

	client user;
	while (!infile.eof())
	{
	user.load_client(infile);
	while (infile >> user.m_id)
	{
		infile >> temp
	}
}