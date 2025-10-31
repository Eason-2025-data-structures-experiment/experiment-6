#define _CRT_SECURE_NO_WARNINGS 1

#include <stdio.h>
#include <stdlib.h>

// 创建压缩存储矩阵
int* createCompressMatrix(int n);
// 释放压缩存储矩阵
void freeCompressMatrix(int* matrix);
// 获取压缩存储矩阵中的值
int getCompressMatrixValue(int* matrix, int i, int j);
// 向压缩存储矩阵中输入值
void inputCompressMatrixValue(int* matrix, int i, int j, int X);
// 矩阵相乘
int** multiplyMatrix(int* a, int* b, int n);
// 打印矩阵
void printMatrix(int** matrix, int n);
// 打印压缩存储矩阵
void printCompressMatrix(int* matrix, int n);

int* createCompressMatrix(int n){
    int size = n * (n + 1) / 2;
    int* matrix = (int*)malloc(size * sizeof(int));
    if (matrix == NULL) {
        printf("内存分配失败\n");
        exit(0);
    }
    for (int i = 0; i < size; i++) {
        matrix[i] = 0;
    }
    return matrix;
}

void freeCompressMatrix(int* matrix){
    free(matrix);
}

int getCompressMatrixValue(int* matrix, int i, int j){
    if(i < 0|| j < 0){
        printf("存储地址不合法\n");
        return -1;
    }
    // 保证对称性
    if(i < j){
        return matrix[j * (j + 1) / 2 + i];
    }else{
        return matrix[i * (i + 1) / 2 + j];
    }
}

void inputCompressMatrixValue(int* matrix, int i, int j, int X){
    if(i < 0|| j < 0 || i < j){
        printf("存储地址不合法\n");
        return;
    }
    // 保证对称性
    if(i < j){
        matrix[j * (j + 1) / 2 + i] = X;
    }else{
        matrix[i * (i + 1) / 2 + j] = X;
    }
}

int** multiplyMatrix(int* a, int* b, int n){
    int** C = (int**)malloc(n * sizeof(int*));
    for(int i = 0; i < n; i++){
        C[i] = (int*)malloc(n * sizeof(int));
    }
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            C[i][j] = 0;
            for(int k = 0; k < n; k++){
                C[i][j] += getCompressMatrixValue(a, i, k) * getCompressMatrixValue(b, k, j);
            }
        }
    }
    return C;
}

void printMatrix(int** matrix, int n){
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void printCompressMatrix(int* matrix, int n){
    for(int i = 0; i < n; i++){
        for(int j = 0; j <= i; j++){
            printf("%d ", getCompressMatrixValue(matrix, i, j));
        }
        printf("\n");
    }
}

int main(){
    int n;
    printf("请输入矩阵的阶数n：");
    scanf("%d", &n);

    printf("--------------------------\n");
    int *A = createCompressMatrix(n);
    int *B = createCompressMatrix(n);
    printf("请输入矩阵A的元素：\n");
    for(int i = 0; i < n; i++){
        for(int j = 0; j <= i; j++){
            int X;
            scanf("%d", &X);
            inputCompressMatrixValue(A, i, j, X);
        }
    }
    printf("请输入矩阵B的元素：\n");
    for(int i = 0; i < n; i++){
        for(int j = 0; j <= i; j++){
            int X;
            scanf("%d", &X);
            inputCompressMatrixValue(B, i, j, X);
        }
    }
    printf("矩阵A的压缩存储形式为：\n");
    printCompressMatrix(A, n);
    printf("矩阵B的压缩存储形式为：\n");
    printCompressMatrix(B, n);
    printf("--------------------------\n");
    int** C = multiplyMatrix(A, B, n);
    printf("矩阵A和矩阵B的乘积为：\n");
    printMatrix(C, n);
    for(int i = 0; i < n; i++){
        free(C[i]);
    }
    free(C);
    freeCompressMatrix(A);
    freeCompressMatrix(B);
    printf("--------------------------\n");


}