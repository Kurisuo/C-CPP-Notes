#include <atomic>
#include <thread>
#include <cstdio>


class Account {

    private:
        std::atomic_int balance_;
        int max_amount;
    public: 

    Account(){
        balance = 0;
        this.max_amount = max_amount;
    }

    void deposit(int a){
            while(true){
                int b.load(balance);
                if(b + a > max_amount){
                    return;
                }
                if(balance.compare_exchange_weak(b, b+ a)) return;
            }
        
    }

    void withdraw(int a){
        while(true){
            int b = balance;
            if (b - a >= 0){
                balance.fetch_add(-a);
                return;
            }
        }
    }


};