using namespace std;
#include"FileName.h"
#include<iostream>
#include"worker.h"



Boss::Boss(int id, string name, int did)
{
	this->m_ID = id;
	this->m_Name = name;
	this->m_Dept = did;
}

void Boss::showInfo()
{
	cout << "职工编号：" << this->m_ID
		<< "\t职工姓名：" << this->m_Name
		<< "\t职工岗位：" << this->getDeptName() << endl;

}

string Boss::getDeptName()
{
	return string("老板");
}



Employee::Employee(int id, string name, int did)
{
	this->m_ID = id;
	this->m_Name = name;
	this->m_Dept = did;

}

void Employee::showInfo()
{
	cout << "职工编号：" << this->m_ID
		<< "\t职工姓名：" << this->m_Name
		<< "\t职工岗位：" << this->getDeptName() << endl;

}

string Employee::getDeptName()
{

	return string("员工");
}




Manager::Manager(int id, string name, int did)
{
	this->m_ID = id;
	this->m_Name = name;
	this->m_Dept = did;
}

void Manager::showInfo()
{
	cout << "职工编号：" << this->m_ID
		<< "\t职工姓名：" << this->m_Name
		<< "\t职工岗位：" << this->getDeptName() << endl;
}

string Manager::getDeptName()
{
	return string("经理");
}



int main()
{

	ManageSystem man;

	int choice = 0;
	while (true)
	{
		man.ShowMenu();

		cout << "请输入你的选择" << endl;
		cin >> choice;
		switch (choice)
		{
		case 1:
			man.Add();
			break;
		case 2:
			man.Show_Emp();
			break;
		case 3:
			man.Del();
			break;
		case 4:
			man.Change();
			break;
		case 5:
			man.Find();
			break;
		case 6:
			man.Sort();
			break;
		default:
			system("cls");
			break;
		}
	}


	system("pause");
	return 0;
}
