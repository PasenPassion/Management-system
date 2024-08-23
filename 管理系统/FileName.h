#pragma once
#include<iostream>
#include"worker.h"
#include<fstream>
#define FILENAME "worker.txt"
using namespace std;


class ManageSystem
{
public:

	ManageSystem();

	void ShowMenu();

	void Exit();

	//记录员工人数
	int m_EmpNum;

	//员工数组指针
	Worker** m_EmpArray;

	void Add();
	//添加员工

	void save();
	//保存文件

	bool m_FileIsEmpty;
	//判断文件是否为空

	int get_EmpNum();
	//统计文件中的人数

	void init_Emp();
	//初始化员工

	void Show_Emp();
	//显示员工

	void Del();

	int IsExist(int id);

	void Change();

	void Find();
	//查找员工

	void Sort();

	~ManageSystem();
};
