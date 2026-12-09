class Account {

    int balance = 0;
    int max_amount;
    std::mutex m;

    public:
        void deposit(int amount){
            m.lock();

            int b = balance;
            if(b + amount <= max_amount) balance = b + amount;

            m.unlock();

        }


};


//Cost

//Overhead and fences, no parallelism inside, blocking 
//risks an eearly return before hitting unlock() -- std::lock_guard prevents this 


