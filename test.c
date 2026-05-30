#include <stdio.h>
#include<stdlib.h>

#define ElemType int

typedef struct TreeNode
{
	ElemType data;
	struct TreeNode* lchild;
	struct TreeNode* rchild;
}TreeNode, * Bitree;

//先序遍历
void preOrder(Bitree T)
{
	if (T == NULL)
	{
		return;
	}
	printf("%d ", T->data);
	preOrder(T->lchild);
	preOrder(T->rchild);
}

//查找
int search_bst(Bitree T, ElemType value, Bitree parent, Bitree* pos)
{
	if (T == NULL)
	{
		*pos = parent;
		return 0;
	}
	if (T->data == value)
	{
		*pos = T;
		return 1;
	}
	if (value < T->data)
	{
		return search_bst(T->lchild, value, T, pos);
	}
	else
	{
		return search_bst(T->rchild, value, T, pos);
	}
}

//创建与插入 
int insert_bst(Bitree* T, ElemType value)
{
	Bitree parent, pos;
	Bitree curr;
	//找到插入位置,有了这个数返回1，没有这个数返回0
	int status = search_bst(*T, value, NULL, &pos);
	if (status == 0)
	{
		//没有找到就创建新节点
		curr = (Bitree)malloc(sizeof(TreeNode));
		curr->data = value;
		curr->lchild = NULL;
		curr->rchild = NULL;
		//看看要插的位置是什么情况
		//空
		if (pos == NULL)
		{
			*T = curr;
		}
		else if(value<pos->data)
		{
			pos->lchild = curr;
		}
		else
		{
			pos->rchild = curr;
		}
		return 0;
	}
	else
	{
		return 1;
	}
}

int main()
{
	int i = 0;
	Bitree T = NULL;

	int treeArr[] = { 70,55,49,30,39,53,80,75,98,95 };
	// 构建二叉树
	for (int i = 0; i < 10; i++)
	{
		insert_bst(&T, treeArr[i]);
	}
	// 先序遍历二叉树
	preOrder(T);
	printf("\n");

	// 插入一个新的节点
	insert_bst(&T, 99);
	preOrder(T);
	printf("\n");

	return 0;
}