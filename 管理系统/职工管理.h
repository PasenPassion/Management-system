#pragma once
#include<iostream>
#include"worker.h"
using namespace std;


class WorkerManage
{
public:

	WorkerManage();

	void ShowMenu();

	void ExitSystem();

	int m_EmpNum;

	Worker** m_EmpArray;

	void AddEmp();

	~WorkerManage();
};
