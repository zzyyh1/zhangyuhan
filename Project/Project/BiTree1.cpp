#include<stdio.h>
#include<stdlib.h>
typedef struct BiTNode
{
	int data;
	struct BiTNode* lchild, * rchild;
} BiTNode, * BiTree;
// 1. 初始化二叉树（创建一个空的根结点）	
BiTree InitBiTree()
{
	BiTree T = (BiTree)malloc(sizeof(BiTNode));
	if (T != NULL)
	{
		T->lchild = NULL;
		T->rchild = NULL;
	}
	return T;
}
// 2. 创建二叉树（先序遍历，'#' 表示空）
void CreateBiTree(BiTree* T)
{
	int ch;
	scanf_s("%d", &ch);
	if (ch == -1)
	{
		*T = NULL;
	}
	else
	{
		*T = (BiTree)malloc(sizeof(BiTNode));
		if (*T == NULL)
			exit(-1);
		(*T)->data = ch;
		CreateBiTree(&(*T)->lchild);
		CreateBiTree(&(*T)->rchild);
	}
}
// 3. 利用队列实现二叉树的层序遍历
void LevelOrderTraverse(BiTree T)
{
	if (T == NULL)
		return;

	BiTree* queue = (BiTree*)malloc(100 * sizeof(BiTree));
	if (queue == NULL)
		exit(-1);

	int front = 0, rear = 0;
	queue[rear++] = T;                 // 根结点入队

	while (front < rear)
	{
		BiTree node = queue[front++];  // 出队
		printf("%d ", node->data);     // 访问

		if (node->lchild != NULL)
			queue[rear++] = node->lchild;
		if (node->rchild != NULL)
			queue[rear++] = node->rchild;
	}

	free(queue);
}
//4.计算二叉树的结点个数
int CountNodes(BiTree T)
{
	if (T == NULL)
		return 0;
	else
		return 1 + CountNodes(T->lchild) + CountNodes(T->rchild);
}
//5.计算叶子结点个数
int CountLeafNodes(BiTree T)
{
	if (T == NULL)
		return 0;
	if (T->lchild == NULL && T->rchild == NULL)
		return 1;
	else
		return CountLeafNodes(T->lchild) + CountLeafNodes(T->rchild);
}
//6.计算二叉树的深度
int Depth(BiTree T)
{
	if (T == NULL)
		return 0;
	int leftDepth = Depth(T->lchild);
	int rightDepth = Depth(T->rchild);
	return (leftDepth > rightDepth ? leftDepth : rightDepth) + 1;
}
//7.测试
int main()
{
	BiTree T;
	T = InitBiTree();
	printf("请输入二叉树的结点值（先序遍历，-1表示空）：\n");
	CreateBiTree(&T);
	printf("二叉树的层序遍历结果为：\n");
	LevelOrderTraverse(T);
	printf("\n二叉树的结点个数为：%d\n", CountNodes(T));
	printf("二叉树的叶子结点个数为：%d\n", CountLeafNodes(T));
	printf("二叉树的深度为：%d\n", Depth(T));
	return 0;
}