#include<stdio.h>
#include<stdlib.h>

#define ElemType int

typedef struct TreeNode
{
	ElemType data;
	struct TreeNode* lchild;
	struct TreeNode* rchild;
}TreeNode;

typedef TreeNode* BiTree;

//-1是空节点
int treeNode[] = { 70,55,49,30,-1,39,-1,-1,53,-1,-1,-1,80,75,-1,-1,98,95,-1,-1,-1 };
int idx = 0;

//递归先序创建二叉树
void createTree(BiTree* T)
{
	ElemType num = treeNode[idx++];
	if (num == -1)
	{
		*T = NULL;
	}
	else
	{
		*T = (BiTree)malloc(sizeof(TreeNode));
		(*T)->data = num;
		createTree(&(*T)->lchild);
		createTree(&(*T)->rchild);
	}
	
}

//递归先序遍历二叉树
void preOrder(BiTree T)
{
	if (T == NULL)
	{
		return;
	}
	printf("%d ", T->data);
	preOrder(T->lchild);
	preOrder(T->rchild);
	return;
}

int search_bst(BiTree T, ElemType value, BiTree parent, BiTree* pos)
{
	if (T == NULL)
	{
		*pos = parent;//如果没有找到，pos指向父节点
		return 0;
	}
	if (T->data == value)
	{
		*pos = T;
		return 1;
	}
	if (T->data > value)//目标值小于才去左子树
	{
		return search_bst(T->lchild, value, T, pos);
	}
	else 
	{
		return search_bst(T->rchild, value, T, pos);
	}
}

int main()
{
	BiTree T;
	createTree(&T);

	BiTree  searchT;
	search_bst(T, 53, NULL, &searchT);//NULL那个位置是放父节点的，暂时不需要，所以放NULL

	//前序
	preOrder(T);
	printf("\n");

	printf("%d\n", searchT->data);
	return 0;
}
