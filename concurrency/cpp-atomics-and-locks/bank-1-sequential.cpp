class Account {



    private: 
        int max_amount;
        int balance = 0;


    public:
        Account(int max_amount){
            balance = 0;
            this->max_amount = max_amount;
        }
    
        void deposit(int amount){

            int balance_ = balance;
            if(amount + balance_ <= max_amount){
                balance = balance_ + amount;
            }

            

        }


};