#include<iostream>
using namespace std;
//结点结构体的定义
typedef int DataType;//
struct Node
{
	DataType data;
	Node* next;
};	
//队列结构体的定义
struct LinkQueue
{
	Node* front; //队首指针	
	Node* rear;//队尾指针
};
//初始化空的链式队列
LinkQueue* InitQueue()
{
	LinkQueue* queue = new LinkQueue{};
	if (queue == nullptr)
	{
		return nullptr;
	}
	Node* head = new Node{};
	if (head == nullptr)
	{
		delete queue;
		return nullptr;
	}
	head->next = nullptr;
	queue->front = head;
	queue->rear = head;
	return queue;
}
//判断队列是否为空
bool IsEmpty(LinkQueue* queue)
{
	if (queue == nullptr)
	{
		return true;
	}
	return queue->front == queue->rear;
}
//入队
bool EnQueue(LinkQueue* queue, DataType value)
{
	if (queue == nullptr)
	{
		return false;
	}
	Node* newNode = new Node{ value, nullptr };
	if (newNode == nullptr)
	{
		return false;
	}
	queue->rear->next = newNode;
	queue->rear = newNode;
	return true;
}
//出队
bool DeQueue(LinkQueue* queue, DataType& value)
{
	if (IsEmpty(queue))
	{
		return false;
	}
	Node* node = queue->front->next;
	value = node->data;
	queue->front->next = node->next;
	if (queue->rear == node)
	{
		queue->rear = queue->front;
	}
	delete node;
	return true;
}
//获取队首元素
bool GetFront(LinkQueue* queue, DataType& value)
{
	if (IsEmpty(queue))
	{
		return false;
	}
	value = queue->front->next->data;
	return true;
}
//主函数
int main()
{
	LinkQueue* queue = InitQueue();
	if (queue == nullptr)
	{
		cout << "队列初始化失败！" << endl;
		return 1;
	}
	if (IsEmpty(queue))
	{
		cout << "队列初始化为空。" << endl;
	}
	for (int i = 1; i <= 5; ++i)
	{
		if (!EnQueue(queue, i))
		{
			cout << "入队失败！" << endl;
			delete queue->front;
			delete queue;
			return 1;
		}
	}
	DataType frontValue;
	if (GetFront(queue, frontValue))
	{
		cout << "当前队首元素：" << frontValue << endl;
	}
	else
	{
		cout << "获取队首元素失败！" << endl;
	}
	DataType value;
	while (DeQueue(queue, value))
	{
		cout << "出队元素：" << value << endl;
	}
	if (IsEmpty(queue))
	{
		cout << "所有元素出队，队列为空。" << endl;
	}
	delete queue->front;
	delete queue;
	return 0;
}
