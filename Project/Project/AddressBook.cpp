#include <iostream>
using namespace std;

//定义联系人生日结构体
struct Birthday //联系人生日
{
	int year; //年
	int month; //月
	int day; //日
};

//定义联系人结构体
struct Contact
{
	char name[50]; //联系人姓名
	char phone[12]; //联系人电话
	Birthday birthday; //联系人生日
	int age; //联系人年龄
};

//定义通讯录结点结构体
struct Node
{
	Contact data; //联系人信息
	Node* next; //指向下一个结点的指针
};

//=================== 自写字符串工具（替代 cstring） ====================

// 字符串比较：a<b 返回负，a==b 返回0，a>b 返回正
int myStrcmp(const char* a, const char* b)
{
	while (*a && *b) { if (*a != *b) return *a - *b; ++a; ++b; }
	return *a - *b;
}

// 字符串长度
int myStrlen(const char* s)
{
	int n = 0;
	while (s[n]) ++n;
	return n;
}

//=================== 初始化链表 ====================

Node* initList()
{
	Node* head = new Node;
	if (head == nullptr) { cout << "内存分配失败！" << endl; return nullptr; }
	head->next = nullptr;
	return head;
}

//=================== 输入联系人 ====================

Contact inputContact()
{
	Contact data;
	cout << "请输入姓名："; cin >> data.name;
	cout << "请输入号码(最多11位)："; cin >> data.phone;
	while (myStrlen(data.phone) > 11) { cout << "号码最多11位，重输："; cin >> data.phone; }
	cout << "请输入生日(格式：年 月 日，例如 2000 1 1)：";
	cin >> data.birthday.year >> data.birthday.month >> data.birthday.day;
	cout << "请输入年龄："; cin >> data.age;
	return data;
}

//=================== 添加联系人（头插法） ====================

void addContact(Node* head)
{
	Contact c = inputContact();
	Node* p = new Node;
	if (p == nullptr) { cout << "内存分配失败！" << endl; return; }
	p->data = c;
	p->next = head->next;   // 头插：新结点指向原首元
	head->next = p;         // 头结点指向新结点
	cout << "添加成功：" << c.name << endl;
}

//=================== 显示全部联系人 ====================

bool showAll(Node* head)
{
	Node* p = head->next;
	if (p == nullptr) { cout << "通讯录为空！" << endl; return false; }
	while (p != nullptr)    // 从首元开始，p=p->next后移
	{
		cout << "姓名：" << p->data.name << " 号码：" << p->data.phone
			<< " 生日：" << p->data.birthday.year << "-"
			<< p->data.birthday.month << "-" << p->data.birthday.day
			<< " 年龄：" << p->data.age << endl;
		p = p->next;
	}
	return true;
}

//=================== 按姓名查找 ====================

Node* findByName(Node* head, const char* name)
{
	for (Node* p = head->next; p != nullptr; p = p->next)
		if (myStrcmp(p->data.name, name) == 0) return p;
	return nullptr;
}

//=================== 查找并显示 ====================

void searchContact(Node* head)
{
	char name[50];
	cout << "请输入姓名："; cin >> name;
	Node* p = findByName(head, name);
	if (p == nullptr) { cout << "未找到！" << endl; return; }
	cout << "姓名：" << p->data.name << " 号码：" << p->data.phone
		<< " 生日：" << p->data.birthday.year << "-"
		<< p->data.birthday.month << "-" << p->data.birthday.day
		<< " 年龄：" << p->data.age << endl;
}

//=================== 修改联系人 ====================

void modifyContact(Node* head)
{
	char name[50];
	cout << "请输入要修改的姓名："; cin >> name;
	Node* p = findByName(head, name);
	if (p == nullptr) { cout << "未找到！" << endl; return; }
	cout << "请输入新信息：" << endl;
	p->data = inputContact();
	cout << "修改成功！" << endl;
}

//=================== 删除联系人 ====================

void deleteContact(Node* head)
{
	char name[50];
	cout << "请输入要删除的姓名："; cin >> name;
	Node* pre = head;
	Node* p = head->next;
	while (p != nullptr)
	{
		if (myStrcmp(p->data.name, name) == 0)
		{
			pre->next = p->next;   // 前驱跨过p
			delete p;              // 再删p
			cout << "删除成功！" << endl;
			return;
		}
		pre = p; p = p->next;
	}
	cout << "未找到！" << endl;
}

//=================== 排序（姓名/生日共用） ====================

bool BirthdayEarlier(const Birthday& a, const Birthday& b)
{
	if (a.month != b.month) return a.month < b.month;
	if (a.day != b.day) return a.day < b.day;
	return a.year < b.year;
}

void sortContacts(Node* head, bool byBirthday)
{
	int n = 0;
	for (Node* p = head->next; p != nullptr; p = p->next) ++n;
	if (n < 2) { cout << "少于2人，无需排序！" << endl; return; }

	Contact* arr = new Contact[n];
	Node* p = head->next;
	for (int i = 0; i < n; ++i) { arr[i] = p->data; p = p->next; }

	for (int i = 0; i < n - 1; ++i)          // 外层 n-1 轮
		for (int j = 0; j < n - 1 - i; ++j)  // 内层末尾 i 个已排好
		{
			bool needSwap = byBirthday
				? !BirthdayEarlier(arr[j].birthday, arr[j + 1].birthday)
				: myStrcmp(arr[j].name, arr[j + 1].name) > 0;
			if (needSwap)
			{
				Contact tmp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = tmp;
			}
		}

	p = head->next;
	for (int i = 0; i < n; ++i) { p->data = arr[i]; p = p->next; }
	delete[] arr;
	cout << "排序完成，共 " << n << " 人：" << endl;
	showAll(head);
}

//=================== 清空通讯录 ====================

void cleanContact(Node* head)
{
	if (head->next == nullptr) { cout << "通讯录是空的。" << endl; return; }
	char confirm;
	cout << "确定清空全部联系人吗？y/Y确认，其他键取消："; cin >> confirm;
	if (confirm != 'y' && confirm != 'Y') { cout << "已取消。" << endl; return; }

	Node* p = head->next;
	while (p != nullptr)
	{
		Node* q = p->next;   // 先存后继
		delete p;            // 再删当前，防泄漏
		p = q;
	}
	head->next = nullptr;
	cout << "已清空！" << endl;
}

//=================== 释放内存 ====================

void destroyList(Node* head)
{
	Node* p = head;
	while (p != nullptr) { Node* q = p->next; delete p; p = q; }
}

//=================== 菜单 ====================

void showMenu()
{
	cout << "\n--- 通讯录 ---" << endl;
	cout << "1.添加 2.显示 3.查找 4.修改 5.删除" << endl;
	cout << "6.按姓名排序 7.按生日排序 8.清空 0.退出系统" << endl;
	cout << "请选择：";
}

//=================== 主函数 ====================

int main()
{
	Node* head = initList();
	if (head == nullptr) return 0;

	// 预置测试数据（尾插法）
	Contact testArr[3] = {
		{ "张三","17485947741",{ 2007,1,19 },19 },
		{ "李四","17855243301",{ 2005,2,14 },20 },
		{ "王五","18322584602",{ 2003,7,24 },23 }
	};
	for (int i = 0; i < 3; ++i)
	{
		Node* nd = new Node;
		if (nd == nullptr) return 0;
		nd->data = testArr[i];
		nd->next = nullptr;
		Node* p = head;
		while (p->next) p = p->next;   // 找尾结点
		p->next = nd;                  // 新结点接其后（尾插）
	}

	int choice;
	while (true)
	{
		showMenu();
		cin >> choice;
		switch (choice)
		{
		case 1: addContact(head); break;
		case 2: showAll(head); break;
		case 3: searchContact(head); break;
		case 4: modifyContact(head); break;
		case 5: deleteContact(head); break;
		case 6: sortContacts(head, false); break;  // 按姓名
		case 7: sortContacts(head, true); break;   // 按生日
		case 8: cleanContact(head); break;
		case 0: destroyList(head); cout << "再见！" << endl; return 0;
		default: cout << "输入有误！" << endl;
		}
	}
	return 0;
}