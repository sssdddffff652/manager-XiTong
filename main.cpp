#include <iostream>
#include <string>
#include <fstream>
#include "workmanager.h"
#include "work.h"
#include "employee.h"
#include "manager.h"
#include "boss.h"
using namespace std;

#define MAX 1000

#ifdef _WIN32
#include <windows.h>
#endif


void test()
{

    //测试员工
    worker * worker = NULL;
    worker = new employee(1,"张三",1);
    worker->showinfo();
    delete worker;

    //测试经理
    worker = new manager(2,"里斯",2);
    worker->showinfo();
    delete worker;
    
    //测试老板
    worker = new boss(3,"王武",3);
    worker->showinfo();
    delete worker;

}

 int main()
{ 
    #ifdef _WIN32
    // 让 Windows 控制台按 UTF-8 输出，否则中文乱码（控制台默认编码是 GBK/936）
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    #endif


    workmanager vm;
    int choice = 0;
    while (true)
    {
        //test();
        //展示菜单
        vm.show_menu();
        cout << "请输入您的选择：" << endl;
        cin >> choice;

        switch (choice)
        {
        case 0: //退出系统
            vm.exitsys();
            break;
        case 1: //添加职工
            vm.add_emp();
            break;
        case 2: //显示职工
            vm.show_emp();
            break;
        case 3: //删除职工
            vm.del_emp();
            break;
        case 4: //修改职工
            vm.mod_emp();
            break;
        case 5: //查找职工
            vm.find_emp();
            break;
        case 6: //排序职工
            vm.sort_emp();
            break;
        case 7: //清除文件
            vm.clean_file();
            break;
        default:
            system("cls");
            break;
        }
    }
    
    


    system("pause");


    return 0;




} 