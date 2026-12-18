#pragma once
#include<iostream>
using namespace std;
#include "work.h"


class boss : public worker
{
    public:
        //构造函数
        boss(int id, string name, int did);

        //显示个人信息
        virtual void showinfo();

        //获取职工岗位信息
        virtual string getdeptname();
};