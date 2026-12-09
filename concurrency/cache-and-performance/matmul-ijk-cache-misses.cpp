#include <vector>
#include <cstdio>



int main(){

    const int d1 = 3, d2 = 3, d3 = 3;
    int A[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int res[3][3] = {{9, 8, 7}, {6, 5, 4}, {3, 2, 1}};
    for(int i = 0; i < d1; i++){
        for(int j = 0; j < d3; j++){
            res[i][j] = 0;
            //std::printf("Index %d, %d. Value: %d\n", i, j, A[i][j]);
            for(int k = 0; k < d2; k++){
                res[i][j] += A[i][k] * B[k][j];
            }
        }
    }





}