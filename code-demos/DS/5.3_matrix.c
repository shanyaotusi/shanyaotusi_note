#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define Elemtype int
#define MAX_LEN 100
//对称矩阵的存储
typedef struct {
	Elemtype *data;//数据基址
	int n;//行列数
} *sym_matrix;

sym_matrix new_sym_matrix(int n) {
	if(n < 0||n > MAX_LEN) return NULL;
	int total = n*(n+1)/2;
	sym_matrix m;
	if(!(m = (sym_matrix)malloc(sizeof(*m)))) exit(-1);
	if(!(m->data = (Elemtype*)malloc(total * sizeof(Elemtype)))) exit(-1);
	m->n = n;
	return m;
}

sym_matrix free_sym_matrix(sym_matrix m) {
	if(m) {
		free(m->data);
		free(m);
	} 
	return NULL;
}

// i j 为逻辑下标
Elemtype get_sym_matrix_elem(sym_matrix m, int i, int j) {
	if(!m || i > m->n || j > m->n || i < 1 || j < 1) return -1;
	if(i < j)
		return m->data[j * (j-1)/2 + i-1];
	return m->data[i * (i-1)/2 + j-1]; 
}

//下三角矩阵的存储（上三角类似）
typedef struct {
	Elemtype *data;//数据基址
	int n;//行列数
	int constants;//上三角常数
} *tri_matrix;

//稀疏矩阵的存储
//三元组存储
typedef struct {
	Elemtype e;// 数据元素
	int i,j;// 行和列
} triple;
 
typedef struct {
	triple *data;// 数据基址,0下标置空
	int row, col, len;// 行数和列数、数据个数
	int size;// 三元组容量
} *TSMat;

TSMat new_TSMat(int row, int col, int len) {
	TSMat m;
	if(!(m = (TSMat)malloc(sizeof(*m)))) exit(-1);
	m->col = col;
	m->row = row;
	if(!(m->data = (triple*)malloc(len*sizeof(triple)))) exit(-1);
	m->size = m->len = len;
	return m;
}

TSMat free_TSMat(TSMat m) {
	if(m) {
		free(m->data);
		free(m);
	}
	return NULL;
}
//稀疏矩阵中的主序为行序，列序也按小到大顺序排列
//稀疏矩阵的转置（普通算法）
TSMat transpose_TSMat(TSMat m) {
	if(!m) return NULL;
	TSMat t = new_TSMat(m->col, m->row, m->len);
	for(int i = 1, pos = 1;i <= m->col;++i) {
		for(int j = 1;j <= m->len;++j) {
			//如果原数据的列序等于本次扫描的列序i,加入t
			if(m->data[j].j = i){
				t->data[pos].j = m->data[j].i;
				t->data[pos].i = m->data[j].j;
				t->data[pos].e = m->data[j].e;
			}
			++pos;
		}
	}
	return t;
}


//优化算法：快速稀疏矩阵转置
//增设num[col]和cpos[col]数组，存储m每列非零元的数量和t第一个非零元的存储位置
TSMat fast_transpose_TSMat(TSMat m) {
	if(!m) return NULL;
	TSMat t = new_TSMat(m->col, m->row, m->len);
	//计算num数组，第一位置零
	int *num;
	if(!(num = (int*)calloc(m->col+1, sizeof(int)))) exit(-1);
	for(int i = 1;i <= m->len;++i) {
		num[m->col]++;
	}
	//计算cpos数组
	int *cpos;
	if(!(cpos = (int*)calloc(m->col+1, sizeof(int)))) exit(-1);
	cpos[1] = 1;
	for(int i = 2; i <= m->col;++i) {
		cpos[i] = cpos[i-1] + num[i-1];
	}
	//转置矩阵
	for(int i = 1;i <= m->len;++i) {
		t->data[cpos[m->data[i].j]].i = m->data[i].j;
		t->data[cpos[m->data[i].j]].j = m->data[i].i;
		t->data[cpos[m->data[i].j]].e = m->data[i].e;
		cpos[m->data[i].j]++;
	}
	free(cpos);
	free(num);
	return t;
}

//行逻辑链接的顺序表
//增加行辅助信息的矩阵
typedef struct {
	triple *data;
	int row, col, len;
	int size;
	int  *rpos;//存储每行第一个非零元
} *RLSMat;

//十字链表存储的矩阵
//节点
typedef struct cnode{
	Elemtype e;
	int i,j;
	struct cnode *right, *down;
}cnode, *clink;
