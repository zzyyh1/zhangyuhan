#include <stdio.h>
#include <stdlib.h>

typedef struct BiTNode
{
    char data;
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
    char ch;
    scanf_s("%c", &ch, 1);
    if (ch == '#')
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

// 3. 先序遍历
void PreOrderTraverse(BiTree T)
{
    if (T != NULL)
    {
        printf("%c ", T->data);
        PreOrderTraverse(T->lchild);
        PreOrderTraverse(T->rchild);
    }
}

// 4. 中序遍历
void InOrderTraverse(BiTree T)
{
    if (T != NULL)
    {
        InOrderTraverse(T->lchild);
        printf("%c ", T->data);
        InOrderTraverse(T->rchild);
    }
}

// 5. 后序遍历
void PostOrderTraverse(BiTree T)
{
    if (T != NULL)
    {
        PostOrderTraverse(T->lchild);
        PostOrderTraverse(T->rchild);
        printf("%c ", T->data);
    }
}


// 6. 销毁二叉树
void DestroyBiTree(BiTree* T)
{
    if (*T != NULL)
    {
        DestroyBiTree(&(*T)->lchild);
        DestroyBiTree(&(*T)->rchild);
        free(*T);
        *T = NULL;
    }
}



int main()
{
    BiTree T = NULL;

    printf("请输入二叉树的先序序列（'#' 表示空结点）：\n");
    CreateBiTree(&T);

    printf("\n先序遍历结果：");
    PreOrderTraverse(T);

    printf("\n中序遍历结果：");
    InOrderTraverse(T);

    printf("\n后序遍历结果：");
    PostOrderTraverse(T);

    DestroyBiTree(&T);
    return 0;
}