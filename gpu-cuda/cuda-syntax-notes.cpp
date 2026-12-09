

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


// CHUNKED WORK DIVISION

//The code below finds chunk size to see how many entries each thread will work with
//Each thread is given a range to work from, start - end.
__global__ void vector_add(int *d_a, int *d_b, int*d_c, int size){

    int chunk_size = (blockDim.x + size - 1) / blockDim.x;
    int start = chunk_size * threadIdx.x;
    int end = min(start + chunk_size, size);
    for(int i = start; i < end; i++){
        d_a[i] = d_b[i] + d_c[i];
    }
}

vector_add<<1, 64>>(d_a, d_b, d_c, size);

//STRIDED ACCESS

//This is a better alternative to chunking, does not miss any element and
//accesses neighboring elements
__global__ void vector_add(int *d_a, int *d_b, int *d_c){

    for(int i = threadIdx.x; i < size; i+= blockDim.x){
        d_a[i] = d_b[i] + d_c[i];
    }
}


//Every 4 neighboring threads share ONE memory fetcher, and each trip brings back 16 bytws that sit next to each other in memory

/*

LD/ST = load store

LD/ST unit: Hardware that goes to memory and performs the reads/writes
- Acts as a courier for the GPU, the GPU can do arithmatic, but it itself cannot fetch from memory, so it hands the request to the LD/ST

One a chip with 32 cores and only 8 couriers, we can divide work with
numCores / numCouriers = x threads per courier
32 / 8 = 4 threads per Courier

Because all 32 threads in a warp run at the same time, when they hit say 
x = d_b[...] each courier recieves 4 requests at once. 

It can carry a 16-byte box per trip

4 threads -> 1 courier -> 16 bytes per trip

*/



//Coalescing = merging multiple thread requests into one fetch as they land on the same chunk 
//Box - holds the value - decided by array index'
//count per courier then add

//Strided gives each courier 4 values from ONE box - 1 trip
//Chunked gives its 4 values from FOUR boxes - 4 trips

/*
Lock-Step: All threads run the same line at the same time
-
Full-Warp (8 Couriers): chunked = 32 trips 
Strided = 8 - 4x speedup

The CPU performs better on chunked because it can avoid false sharing
The GPU prefers coalescing since warp threads run together

*/

//LATENCY HIDING

/*
The GPU can instantly switch to another ready warp if another is waiting
More warps = more waiting hidden

- Switching is instant, the warp register already livce on the chip; the CPU has to save and restore them
- <1, 1024> beats <1, 32>, since we had more warps to switch between and do worj

Latency Hiding: keeps the chip busy while trips are in flight - we nede more warps for this
Coalescing: makes fewer trips - needs strided access


*/

//READ-COUNT Problems

/*

For one array in one instruction; 

1. write which index each thread touches 
2.gorup threads by COURIER: t0- t3, t4 - t7 ....
3. For each courier, convert each index to a BOX (index / 4), and count DIFFERENT BOXES = its trips
4. add up all 8 couriers 
Assumes: 32 threads, box = 16 bytes, 4 threads per courier, array starts at box 0.


-> Contigous is not enough, accesses have to line up with the BOX BOUNDARIES
1 read = 1 trip

*/

//take-aways

/*

Use the global index and gaurd with an if-statement clause

*/


__global__ void vector_add(int *d_a, int *d_b, int *d_c, int size){
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if(i < size){
        d_a[i] = d_b[i] + d_c[i]; 
    }

}
vector_add<<(SIZE + 1023 / 1024), 1024>>(d_a, d_b, d_c, SIZE);

/*
Launch   	Pattern	    Result	 Reason
<<<1, 1>>>	one thread	~1000x   slower than CPU one slow GPU thread
<<<1, 32>>>	chunked	~14x         faster	32 threads
<<<1, 1024>>> chunked~2x faster	latency hiding
<<<1, 1024>>>	strided	~4x faster	coalescing
<<<1024, 1024>>>	one per element	matches CPU at ~10x less power	all SMs
*/

//Branch Divergence

/*

Threads on the same warp that take different if branches causes the warp to run each branch one after the other while the others wait
Passes = num of diff branches inside the warp

We can fix this by making the condition the same across the entire warp - each warp takes 1 path

PAttern: Strided is good for memory; Chunked is good for if-conditions

*/



