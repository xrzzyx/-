#include <stdio.h>
#include <stdlib.h>

#define ElemType int

typedef struct TreeNode
{
	ElemType data;
	struct TreeNode* lchild, * rchild;
}TreeNode,*BiTree;

void preOrder(BiTree T)
{
	if (T != NULL)
	{
		printf("%d ", T->data);
		preOrder(T->lchild);
		preOrder(T->rchild);
	}
}

//找到为1，没找到为0
int search_bst(BiTree T, int value, BiTree parent, BiTree* pos)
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

int insert_bst(BiTree* T, int value)
{
	BiTree parent, pos;
	BiTree curr;
	int status = search_bst(*T, value, NULL, &pos);
	if (status == 0)
	{
		curr = (BiTree)malloc(sizeof(TreeNode));
		curr->data = value;
		curr->lchild = NULL;
		curr->rchild = NULL;
		if (pos == NULL)
		{
			*T = curr;
		}
		else if (value < pos->data)
		{
			pos->lchild = curr;
		}
		else
		{
			pos->rchild = curr;
		}
		return 1;
	}
	return 0;
}

int deletee(BiTree* d)
{
	BiTree temp, record;
	if ((*d)->rchild == NULL)//只有左子树或没有，那左子树上来
	{
		temp = *d;
		*d = (*d)->lchild;
		free(temp);
	}
	else if ((*d)->lchild == NULL)//只有右子树，那右子树上来
	{
		temp = *d;
		*d = (*d)->rchild;
		free(temp);
	}
	else
	{
		temp = *d;
		record = (*d)->lchild;
		// 走到左子树最右端
		while (record->rchild != NULL)
		{
			temp = record;
			record = record->rchild;
		}
		//替换
		(*d)->data = record->data;
		if (temp != (*d))
		{
			temp->rchild = record->lchild;
		}
		else
		{
			temp->lchild = record->lchild;
		}
		free(record);
	}
	return 1;
}

int delete_bst(BiTree* T, int value)
{
	if (*T == NULL)
	{
		printf("not found!\n");
		return 0;
	}
	else
	{
		if ((*T)->data == value)
		{
			return deletee(T);
		}
		else if((*T)->data > value)
		{
			return delete_bst(&(*T)->lchild, value);
		}
		else
		{
			return delete_bst(&(*T)->rchild, value);
		}
	}
}

int main()
{
	int i = 0;
	BiTree T = NULL;
	int treeArr[] = { 70,55,49,30,39,53,80,75,98,95 };
	for(int i = 0; i < 10; i++)
	{
		insert_bst(&T, treeArr[i]);
	}

	preOrder(T);
	printf("\n");

	//删除
	delete_bst(&T, 49);

	preOrder(T);
	printf("\n");
	return 0;
}