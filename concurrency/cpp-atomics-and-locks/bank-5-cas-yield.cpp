#include <thread>
#include <atomic>

class Account {
    
    public: 

        Account(int max) : balance(0), max_amount(max){}

        void deposit(int a){
            
            while(true){
                int b = balance.load();
                
                if(b + a <= max_amount && balance.compare_exchange_strong(b, b + a)) return;
                std::this_thread::yield();
            }

        }

        void withdraw(int a){

            while(true){
                int b = balance.load();
                if(b - a >= 0 && balance.compare_exchange_strong(b, b - a)) return;
                std::this_thread::yield();
            }


        }

        private:
        std::atomic_int balance;
        int max_amount; 

};



