#include <vector>
#include <thread>
#include <cstdlib>
#include <cstdio>

using namespace std;

const int SIZE = 1024;

double *in = new double[SIZE]; //on the heap
double *out = new double[SIZE];

void double_chunk(double* in, double* out, int size, int tid, int num_threads){
    const int count = size - 2;
    const int chunk = count / num_threads;
    int start = 1 + tid * chunk;
    int end = (tid == num_threads - 1) ? size - 1 : start + chunk;

    for(int i = start; i < end; i++){
        out[i] = 2 * in[i];
    }
}

int main(int argc, char* argv[]){
    if(argc < 2){
        printf("usage %s <num_threads>\n", argv[0]);
        return 1;
    }

    for(int i = 0; i < SIZE; i++){
        in[i] = i;
        out[i] = -1;
    }

    int num_threads = atoi(argv[1]);
    std::vector<std::thread> thread_container;

    for(int i = 0; i < num_threads; i++){
        thread_container.emplace_back(double_chunk, in, out, SIZE, i, num_threads);
    }

    for(auto &x : thread_container){
        x.join();
    }


    bool ok = true;
    for(int i = 1; i <= SIZE; i++){
        if(out[0] != -1 || out[SIZE - 1] != -1) ok = false;
    }

    printf(ok ? "PASS\n" : "FAIL\n");

    delete[] in;
    delete[] out;
    return 0;
}