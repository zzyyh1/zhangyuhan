#include<iostream>
using namespace std;
typedef int DataType;
//顺序队列的数据结构
struct SeqQueue
{
	DataType* elements; //队列元素的存储空间
	int front; //队头指针
	int rear; //队尾指针
	int maxsize; //队列的最大容量
};
//初始化队列
int InitQueue(SeqQueue& Q, int maxsize)
{
	Q.elements = new DataType[maxsize];
	if (!Q.elements)
		return 0; //内存分配失败
	Q.front = 0;
	Q.rear = 0;
	Q.maxsize = maxsize;
	return 1; //初始化成功
}
//判断队列是否为空
int IsEmpty(SeqQueue Q)
{
	return Q.front == Q.rear;
}
//判断队列是否为满
int IsFull(SeqQueue Q)
{
	return (Q.rear + 1) % Q.maxsize == Q.front;
}
//入队
int EnQueue(SeqQueue& Q, DataType x)
{
	if (IsFull(Q))
		return 0; //队列已满，入队失败
	Q.elements[Q.rear] = x;
	Q.rear = (Q.rear + 1) % Q.maxsize;
	return 1; //入队成功
}
//出队
int DeQueue(SeqQueue& Q, DataType& x)
{
	if (IsEmpty(Q))
		return 0; //队列为空，出队失败
	x = Q.elements[Q.front];
	Q.front = (Q.front + 1) % Q.maxsize;
	return 1; //出队成功
}
//获取队头元素
int GetFront(SeqQueue Q, DataType& x)
{
	if (IsEmpty(Q))
		return 0; //队列为空，获取队头元素失败
	x = Q.elements[Q.front];
	return 1; //获取队头元素成功
}
//测试
int main()
{
	// 使用 UTF-8 控制台代码页，配合 UTF-8 源文件输出中文
	SeqQueue Q;
	int maxsize = 5;
	if (!InitQueue(Q, maxsize))
	{
		cout << "队列初始化失败" << endl;
		return 0;
	}
	cout << "队列初始化成功" << endl;
	//入队测试
	for (int i = 1; i <= 5; i++)
	{
		if (EnQueue(Q, i))
			cout << "入队成功: " << i << endl;
		else
			cout << "入队失败: " << i << endl;
	}
	//获取队头元素测试
	DataType frontElement;
	if (GetFront(Q, frontElement))
		cout << "队头元素为: " << frontElement << endl;
	else
		cout << "获取队头元素失败" << endl;
	//出队测试
	for (int i = 1; i <= 5; i++)
	{
		DataType x;
		if (DeQueue(Q, x))
			cout << "出队成功: " << x << endl;
		else
			cout << "出队失败" << endl;
	}
	return 0;
}