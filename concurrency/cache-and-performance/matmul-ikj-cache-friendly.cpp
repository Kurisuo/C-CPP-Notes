#include <iostream>


//index = rows * numCols + Cols
void matmul(const int* A, const int*B, int* res, int d1, int d2, int d3){

    //Handle zeroing res
    int resSize = d1 * d3;
    for(int i = 0; i < resSize; i++){
        res[i] = 0;
    }

    for(int i = 0; i < d1; i++){
        for(int k = 0; k < d2; k++){
            auto a_value = A[i * d2 + k];
            for(int j = 0; j < d3; j++){
                res[i * d3 + j] += a_value * B[k * d3 + j];
            }
        }
    }
}


int main(){

    int d1 = 3, d2 = 3, d3 = 3;
    int A[3] = {1, 2, 3};
    int B[3] = {3, 2, 1};
    int res[3];

    matmul(A, B, res, d1, d2, d3);


    return 0;
}