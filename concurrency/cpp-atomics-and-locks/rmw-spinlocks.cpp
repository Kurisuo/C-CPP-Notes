

void lock() {while(flag.exchange(true) == true);}
void unlock {flag.store(false);}

void lock(){

    bool e = false, acquired = false;
    while(!aquired){
        aquired = flag.compare_exhange_strong(e, true);
        //want this to be strong, cannot risk swapping when we have aquired the lock or not for a thread
        e = false;
    }

    
}

