#pragma once
#include <iostream>
using namespace std;
#include "work.h"
#include <fstream>
#define FILENAME "empfile.txt"

class workmanager
{
    public:
        //构造函数
        workmanager();

        //展示菜单
        void show_menu();

        //退出系统
        void exitsys();
        
        //析构函数
        ~workmanager();
    public:
        //记录文件中的人数个数  
        int m_empnum;

        worker ** m_emparr;

        void add_emp();

        //保存文件
        void save();

        //标志文件是否为空
        bool m_file;

        //统计人数
        int get_empnum();

        //初始化员工
        void init_emp();

        //显示职工
        void show_emp();

        //删除职工
        void del_emp();

        //按照职工编号判断职工是否存在，若存在返回职工在数组中的位置，不存在返回-1
        int isexist(int id);

        //修改职工
        void mod_emp();

        //查找职工
        void find_emp();

        //排序职工
        void sort_emp();

        //清空文件
        void clean_file();



        
};