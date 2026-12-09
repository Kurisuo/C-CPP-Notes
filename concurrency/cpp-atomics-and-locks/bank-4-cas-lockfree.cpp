//CAS - compare and swap 

//optimistic: assumes no one interfered, verify at moment of writing, retry if wrong
//mutexes are pessimistic; lock everyone out first

//whole thing done i one undivisible step
bool compare_exchange_strong(atomic<int>& a, int& expected, int desired){
    int tmp = a.load();
    
    //
    if(tmp == expected){
        a.store(desired);
        return true;
    }
   //on failure expected is overwritten with the current value
    expected = tmp;

    return false;

}



void deposit(int a ) {

    while(true){
        int b = balance.load();
        if(b + a > max_amount){
            return;
        }
        if(balance.compare_exchange_weak(b, b + a)){
            return;
        }
    }

}


//Comapres with CURRENT balance value in memory before write NOT against b 
//the CAS is the write
//CAS DOES NOT hand old value

//obj.compare_exchange_weak(expected, desired);

int withdraw(int a){
    while(true){
        int b = balance.load();
        //not allowed
        if(b - a >= 0 ){      
            if(balance.compare_exchange_weak(b, b - a)){
                return;
            }
        }
    }   
}


//weak comapre and exchange may sitll fail on a true - costs us maybe just one extra loop


//LP: Linearization Point - the undivisible atomic step
//the single indivisible step where the operation takes effect

//the LP atomic step is what decided the outcome 

//Blocking - a delay or crash in a thread can stop others. lock-based code is blocking 
//non-blocking/lock-free: atomics, no locks; stalled threads dont stop others
//Lock-free guarentees PROGRESS not SPEED
//


//1.B 2. True - just very slow 3.