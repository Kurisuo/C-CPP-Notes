#include <vector>
#include <thread>
#include <cstdio>
#include <atomic>

std::atomic_int counter; //what barrier stores - track num threads arrived
int num_threads; //N 
std::atomic_bool sense; //Flips once per Barrier ; shared light
bool *thread_sense; //Each thread's expected light color

constructor() : counter(0), sense(false){
    for(int i : arr){
        thread_sense[i] = true;
    }
}

//fetch_add returns the PREV value

int thread_arrived_id = std::atomic_fetch_add(&counter, 1); //increase counter atomically
//check if last thread
if(thread_arrived_id == num_threads - 1){
    //im last

    counter.store(0);
    sense.store(thread_sense[tid]);
}

else { 
    //wait cause im early
    while(sense.load() != thread_sense[tid]); //spin
}

thread_sense[tid] = !thread_sense[tid];

//At start, all threads expected sense is true
int main(int argc, char* argv[]){
    
    return 0;
}