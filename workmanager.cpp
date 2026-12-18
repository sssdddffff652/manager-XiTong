#include <iostream>
#include <string>
#include <fstream>
#include "workmanager.h"
#include "work.h"
#include "employee.h"
#include "boss.h"
#include "manager.h"

/* workmanager ::workmanager()
{

}

workmanager::~workmanager()
{

} */


void workmanager::show_menu()
{
    cout << "********************************************" << endl;
    cout << "********* 欢迎使用职工管理系统！ **********" << endl;
    cout << "************* 0.退出管理程序 *************" << endl;
    cout << "************* 1.增加职工信息 *************" << endl;
    cout << "************* 2.显示职工信息 *************" << endl;
    cout << "************* 3.删除离职职工 *************" << endl;
    cout << "************* 4.修改职工信息 *************" << endl;
    cout << "************* 5.查找职工信息 *************" << endl;
    cout << "************* 6.按照编号排序 *************" << endl;
    cout << "************* 7.清空所有文档 *************" << endl;
    cout << "********************************************" << endl;
    cout << endl;
}

void workmanager::exitsys()
{
    cout << "欢迎下次使用！" << endl;
    system("pause");
    exit(0);
}


workmanager ::workmanager()
{
    
    
    
    ifstream ifs;
    ifs.open(FILENAME,ios :: in);
    
    //文件不存在情况
    if(!ifs.is_open())
    {
        cout << "文件不存在" << endl;  //测试输出
        this->m_empnum = 0; //初始化人数
        this->m_file = true; //初始化文件为空标志
        this->m_emparr = NULL;//初始化数组指针
        ifs.close(); //关闭文件
        return;
    }

    //文件存在，并且没有记录
    char ch;
    ifs >> ch;
    if (ifs.eof())
    {
        cout << "文件为空！" << endl;
        this->m_empnum = 0; //初始化人数
        this->m_file = true; //初始化文件为空标志
        this->m_emparr = NULL;//初始化数组指针
        ifs.close();
        return;
    }


    int num = this->get_empnum();
    cout << "职工个数为：" << num << endl;  //测试代码
    this->m_empnum = num;  //更新成员属性
    this->m_file = (num == 0);



    //根据职工数创建数组
    this->m_emparr = new worker *[this->m_empnum];
    //初始化职工
    init_emp();

    //测试代码
    for(int i = 0;i < m_empnum; i++)
    {
        cout << "职工号： " << this->m_emparr[i]->m_id << endl;
        cout << "职工姓名： " << this->m_emparr[i]->m_name << endl;
        cout << "职工号： " << this->m_emparr[i]->m_deptid << endl;
    }
    
}

void workmanager::add_emp()
{
    cout << "请输入增加职工的数量：" << endl;
    int addnum = 0;
    cin >> addnum;
    if(addnum > 0)
    {
        //计算新空间大小
        int newsize = this ->m_empnum + addnum;
        //开辟新空间
        worker ** newspace = new worker*[newsize];
        //将原空间下的内容存放到新的空间下
        if(this->m_emparr != NULL)
        {
            for(int i = 0; i < this ->m_empnum; i++)
            {
                newspace[i] = this -> m_emparr[i];
            }
        }
        //输入新数据
        for(int i = 0; i < addnum; i++)
        {
            int id;
            string name;
            int dselect;

            cout << "请输入第" << i + 1 << "个新职工编号：" << endl;
            cin >> id;

            cout << "请输入第 " << i + 1 << "个新职工姓名：" << endl;
            cin >> name;

            cout << "请选择该职工的岗位：" << endl;
            cout << "1. 普通职工" << endl;
            cout << "2. 经理" << endl;
            cout << "3. 老板" << endl;

            cin >> dselect;

            worker * worker = NULL;
            switch (dselect)
            {
            case 1:  //普通员工
                worker = new employee(id, name, 1);
                break;
            case 2:  //经理
                worker = new manager(id, name, 2);
                break;
            case 3:  //老板
                worker = new boss(id, name, 3);
                break;
            default:
                break;
            }
            newspace[this->m_empnum + i] = worker;
        }
        //释放原有空间
        delete[] this->m_emparr;

        //更改新空间的指向
        this->m_emparr = newspace;

        //更新新的个数
        this->m_empnum = newsize;

        //更新职工不为空标志
        this->m_file = false;

        //提示信息
        cout << "成功添加" << addnum << "名新职工！" <<endl;

        //保存到文件中
        this->save();
    }
    else
    {
        cout << "输入有误" << endl;
    }
    system("pause");
    system("cls");
}


workmanager :: ~workmanager()
{
    if(this->m_emparr !=NULL)
    {
        delete[] this ->m_emparr;
    }
}


void workmanager::save()
{
    ofstream ofs;
    ofs.open(FILENAME,ios::out);
    for (int i = 0; i < this->m_empnum; i++)
    {
        ofs << this -> m_emparr[i]->m_id << " "
        << this ->m_emparr[i]->m_name << " "
        << this ->m_emparr[i]->m_deptid << endl;
    }

    ofs.close();

}


int workmanager ::get_empnum()
{
    ifstream ifs;
    ifs.open(FILENAME,ios::in);

    int id;
    string name;
    int did;

    int num = 0;

    while (ifs >> id && ifs >> name && ifs >> did)
    {
        //记录人数
        num++;
    }
    ifs.close();

    return num;
    
}

void workmanager::init_emp()
{
    ifstream ifs;
    ifs.open(FILENAME,ios::in);

    int id;
    string name;
    int did;

    int index = 0;
    while (ifs >> id && ifs >> name && ifs >> did)
    {
        worker * worker = NULL;
        //根据不同的部门id创建不同对象
        if(did == 1)   //1 普通员工
        {
            worker = new employee(id, name, did);
        }
        else if (did == 2) //2 经理
        {
            worker = new manager(id, name, did);
        }
        else //总裁
        {
            worker = new boss(id, name, did);
        }

        //存放在数组中
        this->m_emparr[index] = worker;
        index++;
    }
    
}


void workmanager::show_emp()
{
    if(this->m_file)
    {
        cout << "文件不存在或记录为空" << endl;
    }
    else
    {
        for (int  i = 0; i < m_empnum; i++)
        {
            this->m_emparr[i]->showinfo();
        }
        
    }
    system("pause");
    system("cls");

}


//判断职工是否存在
int workmanager::isexist(int id)
{
    int index = -1;
    for(int i = 0; i < this->m_empnum; i++)
    {
        if(this->m_emparr[i]->m_id == id)
        {
            index = i;

            break;
        }
    }
    return index;
}          

void workmanager::del_emp()
{
    if(this->m_file)
    {
        cout << "文件不存在或记录为空" << endl;
    }
    else
    {
        //按职工编号删除
        cout << "请输入想要删除的职工号：" << endl;
        int id = 0;
        cin >> id;
        int index = this->isexist(id);
        if(index != -1)
        {
            for(int i = index; i < this->m_empnum-1; i++)
            {
                this->m_emparr[i] = this->m_emparr[i+1];
            }
            this->m_empnum--;

            this->save(); //删除后数据同步到文件中

            cout << "删除成功！" << endl;
        }
        else
        {
            cout << "删除失败， 未找到职工" << endl;
        }
    }
    system("pause");
    system("cls");
}


void workmanager::mod_emp()
{
    if(this->m_file)
    {
        cout << "文件不存在或记录为空" << endl;
    }
    else
    {
        cout << "请输入修改职工的编号：" << endl;
        int id;
        cin >> id;

        int ret = this ->isexist(id);
        {
            if(ret != -1)
            {
                //查找到编号的职工

                delete this->m_emparr[ret];

                int newid = 0;
                string newname = "";
                int dselect = 0;

                cout << "查到： " << id << "号职工，请输入新的职工号：" << endl;
                cin >> newid;

                cout << "请输入新的姓名： " << endl;
                cin >> newname;

                cout << "请输入新的岗位： " << endl;
                cout << "1、普通职工" << endl;
                cout << "2、经理" << endl;
                cout << "3、老板" << endl;

                cin >> dselect;

                worker * worker = NULL;

                switch (dselect)
                {
                case 1:
                    worker = new employee (newid,newname,dselect);
                    break;
                case 2:
                    worker = new manager(newid, newname, dselect);
                    break;
                case 3:
                    worker = new boss(newid, newname, dselect);
                    break;
                default:
                    break;
                }

                this ->m_emparr[ret] = worker;

                cout << "修改成功" << endl;

                this->save();
            }
            else
            {
                cout << "修改失败， 查无此人" << endl;
            }
        }
        system("pause");
        system("cls");
    }
}


void workmanager::find_emp()
{
    if(this->m_file)
    {
        cout << "文件不存在或记录为空" << endl;
    }
    else
    {
        cout << "请输入查找的方式：" << endl;
        cout << "1.按职工编号查找" << endl;
        cout << "2.按姓名查找" << endl;

        int select = 0;
        cin >> select;

        if(select == 1) //按职工编号查找
        {
            int id;
            cout << "请输入查找的职工编号： "<< endl;
            cin >> id;

            int ret = isexist(id);
            if(ret !=-1)
            {
                cout << "查找成功， 该职工信息如下" << endl;
                this ->m_emparr[ret]->showinfo();
            }
            else
            {
                cout << "查无此人" << endl;
            }
        }
        else if(select == 2) //按姓名查找
        {
            string name;
            cout << "请输入查找的姓名：" << endl;
            cin >> name;

            bool flag = false;  //查找到的标志
            for(int i = 0; i < m_empnum; i++)
            {
                if(m_emparr[i]->m_name == name)
                {
                    cout << "查找成功，职工编号为：" <<m_emparr[i]->m_id 
                    << "号的信息如下" << endl;

                    flag = true;

                    this->m_emparr[i]->showinfo();
                }
            }
            if(flag == false)
            {
                cout << "查找失败 查无此人" << endl;
            }
        }

        else
        {
            cout << "输入选项有误" << endl;
        }
    }

    system("pause");
    system("cls");
}


void workmanager ::sort_emp()
{
    if(this->m_file)
    {
        cout << "文件不存在或记录为空" << endl;
        system("pause");
        system("cls");
    }
    else
    {
        cout << "请选择排序方式" << endl;
        cout << "1、按职工号进行升序" << endl;
        cout << "2、按职工号进行降序" << endl;

        int select = 0;

        cin >> select;

        for(int i = 0; i < m_empnum; i++)
        {
            int ace = i;
            for(int j = i + 1;j < m_empnum; j++)
            {
                if(select == 1) //升序
                {
                    if(m_emparr[ace]->m_id > m_emparr[j]->m_id)
                    {
                        ace = j;
                    }
                }
                else
                {
                    if (m_emparr[ace]->m_id < m_emparr[j]->m_id)
                        {
                            ace = j;
                        }
                }
            }

            if (i != ace)
            {
                worker * temp = m_emparr[i];
                m_emparr[i] = m_emparr[ace];
                m_emparr[ace] = temp;
            } 
        }

        cout << "排序成功 排序结果为：" << endl;
        this->save();
        this->show_emp();
    }
}



void workmanager::clean_file()
{
    cout << "确认清空？" << endl;
    cout << "<1> 确认" << endl;
    cout << "<2> 返回" << endl;
    
    int select = 0;

    cin >> select;
    if(select == 1)
    {
        //打开模式  ios：：trunc 如果存在，删除并重新创建
        ofstream ofs(FILENAME,ios::trunc);
        ofs.close();
        if(this->m_emparr != NULL)
        {
            for(int i = 0; i < this->m_empnum; i++)
            {
                if(this->m_emparr[i] != NULL)
                {
                    delete this->m_emparr[i];
                }
            }
            this->m_empnum = 0;
            delete[] this->m_emparr;
            this->m_emparr = NULL;
            this->m_file = true;
        }
        cout << "清空成功" << endl;
    } 

    system("pause");
    system("cls");
}




