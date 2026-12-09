#include <thread>
#include <cstdio>
#include <vector>
#include <cstdlib>

//argc : argument counter - how many words in list 
//argv : argument vector - list itself. each entry is a c string char*

using namespace std;

void printMessage(int threadID){ 
    
    printf("Thread %d currently running\n", threadID);
}

int main(int argc, char* argv[]){

    if (argc < 2){
        return -1;
    }

    int num_threads = atoi(argv[1]);
    vector<thread> thread_container;

    for(int i  = 0; i < num_threads; i++){
        thread_container.emplace_back(printMessage, i);
    }

    for(auto &x : thread_container){
        x.join();
    }

}