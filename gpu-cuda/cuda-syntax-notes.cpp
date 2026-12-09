

//blocks, num of threads per block

//each block gets a blockIdx.x - threads/block becomes blockDim.x in kernel
vector_add<<1, 64>>(d_a, d_b, d_c, size);


//threadIdx.x - thread id inside block
//blockDim.x  - threads per block
//blockIdx.x  - which block im in 

//COUNTING

/*

blocks = B 
warps per block = T / 32 (round up)
total warps  = B x [T / 32]
threads = B * T

*/

//global index for all threads across ALL blocks
int i = blockIdx.x * blockDim.x + threadIdx.x;

//at most 1024 threads per block 
//hardware only schedules WHOLE WARPS, so having a block with say 40 threads would schedule a second warp that has 24 idle lanes


__global__ void vector_add(int *d_a, int *d_b, int*d_c, int size){}




