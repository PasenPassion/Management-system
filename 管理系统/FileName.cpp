#include "FileName.h"
#include<iostream>
using namespace std;


ManageSystem::ManageSystem()
{
	//文件不存在
	ifstream ifs;
	ifs.open(FILENAME, ios::in);   //读文件

	if(!ifs.is_open())     //如果文件未打开
	{
		//cout << "文件不存在" << endl;
		this->m_EmpNum = 0;
		this->m_EmpArray = NULL;
		this->m_FileIsEmpty = true;
		ifs.close();
		return;
	}
	//文件存在，但没有数据
	char ch;
	ifs >> ch;
	if (ifs.eof())     //文件已经读完(读到文件尾）
	{
		//cout << "文件为空" << endl;
		this->m_EmpNum = 0;
		this->m_EmpArray = NULL;
		this->m_FileIsEmpty = true;
		ifs.close();
		return;
	}

	//当文件存在，并且里面存有数据
	int num = this->get_EmpNum();
	this->m_EmpNum = num;

	//开辟空间，将文件中的数据存到数组中
	this->m_EmpArray = new Worker * [this->m_EmpNum];
	this->init_Emp();

	

}



void ManageSystem::ShowMenu()
{
	cout << "———————————————————" << endl;
	cout << "     欢迎来到职工管理系统    " << endl;
	cout << "    1.增加新员工信息         " << endl;
	cout << "    2.显示已有员工信息       " << endl;
	cout << "    3.删除员工信息           " << endl;
	cout << "    4.修改员工信息           " << endl;
	cout << "    5.查看职工信息           " << endl;
	cout << "    6.整理已有员工信息       " << endl;
	cout << "———————————————————" << endl;
	cout << endl;
}




void ManageSystem::Exit()
{
	cout << "欢迎下次使用" << endl;
	system("pause");
	exit(0);             //-->退出程序
}



void ManageSystem::Add()
{
	cout << "请输入添加职工的数量: " << endl;
	int addNum = 0;
	cin >> addNum;
	if (addNum > 0)
	{
		
		int newSize = this->m_EmpNum + addNum;
		Worker** newSpace = new Worker * [newSize];
		if (this->m_EmpArray != NULL)
		{
			for (int i = 0; i < this->m_EmpNum; i++)
			{
				newSpace[i] = this->m_EmpArray[i];
			}
		}
		for (int i = 0; i < addNum; i++)
		{
			int id;
			string name;
			int dSelect; //部门选择

			cout << "请输入第 " << i + 1 << "个新员工的编号:  " << endl;
			cin >> id;

			cout << "请输入第 " << i + 1 << "个新员工的姓名:  " << endl;
			cin >> name;

			cout << "请选择该员工的岗位： " << endl;
			cout << "1.普通职工" << endl;
			cout << "2.经理" << endl;
			cout << "3.老板" << endl;
			cin >> dSelect;

			Worker* worker = NULL;
			switch (dSelect)
			{
			case 1:
				worker = new Employee(id, name, 1);
				break;
			case 2:
				worker = new Manager(id, name, 2);
				break;
			case 3:
				worker = new Boss(id, name, 3);
				break;

			default:
				break;
			}

			newSpace[this->m_EmpNum + i] = worker;
		}
		//释放原有空间
		delete[] this->m_EmpArray;
		//更改新空间的指向
		this->m_EmpArray = newSpace;
		//更新新的职工人数
		this->m_EmpNum = newSize;
		//更新员工不为空的标志
		this->m_FileIsEmpty = false;

		cout << "成功添加" << addNum << "名新员工" << endl;

		this->save();    //保存数据
	}
	else
		cout << "输入数据有误" << endl;
	system("pause");
	system("cls");
}


void ManageSystem::save()
{
	ofstream ofs;
	ofs.open(FILENAME, ios::out);  //以输出的方式打开文件

	for (int i = 0; i < this->m_EmpNum; i++)
	{
		ofs << this->m_EmpArray[i]->m_ID << " " <<
			this->m_EmpArray[i]->m_Name << " " <<
			this->m_EmpArray[i]->m_Dept << endl;
	}


	//关闭文件
	ofs.close();
}





int ManageSystem::get_EmpNum()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);

	int id;
	string name;
	int did;
	int num = 0;

	while (ifs>>id&&ifs>>name&&ifs>>did)
	{
		//统计人数
		num++;
	}
	return num;
}




void ManageSystem::init_Emp()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);

	int id;
	string name;
	int did;

	int index = 0;

	while (ifs >> id && ifs >> name && ifs >> did)
	{
		Worker* worker = NULL;

		if (did == 1)
		{
			worker = new Employee(id, name, did);
		}
		else if (did == 2)
		{
			worker = new Manager(id, name, did);
		}
		else
		{
			worker = new Boss(id, name, did);
		}
		this->m_EmpArray[index] = worker;
		index++;
	}
	ifs.close();
}




void ManageSystem::Show_Emp()
{
	if (this->m_FileIsEmpty)
	{
		cout << "无记录" << endl;
	}
	else
	{
		for (int i = 0; i < m_EmpNum; i++) {
			this->m_EmpArray[i]->showInfo();
		}
	}
	system("pause");
	system("cls");
}



void ManageSystem::Del()
{
	if (this->m_FileIsEmpty)
	{
		cout << "无记录" << endl;
	}
	else
	{
		cout << "请输入想要删除的员工编号： " << endl;
		int id = 0;
		cin >> id;

		int index = this->IsExist(id);

		if (index!= 1)
		{
			for (int i = index; i < this->m_EmpNum - 1; i++)
			{
				this->m_EmpArray[i] = this->m_EmpArray[i + 1];
			}
			this->m_EmpNum--;
			this->save();

			cout << "删除成功" << endl;
		}
		else
		{
			cout << "删除失败，未找到该员工" << endl;
		}
	}
	system("pause");
	system("cls");
}





int ManageSystem::IsExist(int id)
{
	int index = -1;
	for (int i = 0; i < this->m_EmpNum; i++)
	{
		if (this->m_EmpArray[i]->m_ID == id)
		{
			index = i;

			break;
		}
	}
	return index;
}




void ManageSystem::Change()
{
	if (this->m_FileIsEmpty)
	{
		cout << "无记录" << endl;
	}
	else
	{
		cout << "请输入修改的员工编号： " << endl;
		int id;
		cin >> id;
		int ret =this->IsExist(id);
		if (ret != -1)
		{
			delete this->m_EmpArray[ret];

			int newId = 0;
			string newName = "";
			int dSelect = 0;

			cout << "查找到" << id << "号员工，请输入新员工号：" << endl;
			cin >> newId;

			cout << "请输入新姓名" << endl;
			cin >> newName;
			
			cout << "请输入新的岗位： " << endl;
			cout << "1.普通职工" << endl;
			cout << "2.经理" << endl;
			cout << "3.老板" << endl;

			cin >> dSelect;

			Worker* worker = NULL;
			switch (dSelect)
			{
			case 1:
				worker = new Employee(newId, newName, dSelect);
				break;
			case 2:
				worker = new Manager(newId, newName, dSelect);
				break;
			case 3:
				worker = new Boss(newId, newName, dSelect);
				break;
			default:
				break;
			}

			this->m_EmpArray[ret] = worker;

			cout << "修改成功" << endl;
			this->save();
		}
		else
			cout << "未找到该员工" << endl;
	}
	system("pause");                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               
	system("cls");
}




void ManageSystem::Find()
{
	if (this->m_FileIsEmpty)
	{
		cout << "无记录" << endl;
	}
	else
	{
		cout << "请输入查找的方式：" << endl;
		cout << "1.根据职工编号查找" << endl;
		cout << "2.根据职工姓名查找" << endl;

		int select = 0;
		cin >> select;

		if (select == 1)
		{
			int id;
			cout << "请输入要查找职工的编号: " << endl;
			cin >> id;

			int ret = IsExist(id);

			if (ret != -1)
			{
				cout << "查找成功" << endl;
				cout << "信息如下： " << endl;
				this->m_EmpArray[ret]->showInfo();
			}
			else
			{
				cout << "输入有误" << endl;
			}

		}
		else if (select == 2)
		{
			string name;
			cout << "请输入要查找职工的姓名： " << endl;
			cin >> name;

			bool flag = false;                      //判断是否查到的标志

			for (int i = 0; i < m_EmpNum; i++)
			{
				if (this->m_EmpArray[i]->m_Name == name)
				{
					cout << "查找成功" << endl;
					cout << "信息如下：" << endl;
					flag = true;
					this->m_EmpArray[i]->showInfo();
				}
			}
			if (flag == false)
			{
				cout << "查无此人" << endl;
			}
		}
		else
		{
			cout << "输入有误" << endl;
		}
	}
	system("pause");
	system("cls");
}






void ManageSystem::Sort()
{
	if (this->m_FileIsEmpty)
	{
		cout << "无记录" << endl;
		system("pause");
		system("cls");
	}
	else
	{
		cout << "请选择排序方式： " << endl;
		cout << "1.按照员工编号升序排列" << endl;
		cout << "2.按照员工编号降序排列" << endl;

		
		int select = 0;
		cin >> select;
		//升序
		if (select == 1)
		{

			for (int i = 0; i < m_EmpNum - 1; i++)
			{
				
				for (int j = m_EmpNum - 1; j > i; j--)
				{

					if (m_EmpArray[j]->m_ID < m_EmpArray[j - 1]->m_ID)
					{
						Worker* temp = m_EmpArray[j];
						m_EmpArray[j] = m_EmpArray[j - 1];
						m_EmpArray[j - 1] = temp;
						
					}
					
				}

			}
		}
		//降序
		else
		{
			for (int i = 0; i < m_EmpNum - 1; i++)
			{
				
				for (int j = m_EmpNum - 1; j > i; j--)
				{
					if (m_EmpArray[j]->m_ID > m_EmpArray[j - 1]->m_ID)
					{
						Worker* temp = m_EmpArray[j];
						m_EmpArray[j] = m_EmpArray[j - 1];
						m_EmpArray[j - 1] = temp;
						
					}
				
				}
			}
		}
		
	}
	this->save();
	system("pause");
	system("cls");

}


ManageSystem::~ManageSystem()
{
	if (this->m_EmpArray != NULL)
	{
		delete[] this->m_EmpArray;
		this->m_EmpArray = NULL;
	}
}