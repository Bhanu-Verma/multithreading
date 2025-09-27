#include <iostream>
#include <mutex>
#include <thread>
#include <atomic>

std::atomic<int> counter = 0;

void incr(int times){
    for(int i=0; i<times; ++i){
        ++counter;
    }
}

void add(int number){
    for(int i=0; i<number; ++i){
        counter.fetch_add(1);
    }
}

int main(){
    std::thread t1(incr, 1000000);
    std::thread t2(incr, 1000000);

    t1.join();
    t2.join();

    std::cout << "Counter: " << counter << std::endl;

    // Atomic variables also have specialized member functions as fetch_add
    // Fetch_add -- Atomically add the argument to the value of atomic variable and fetch previous value
    // That means fetch and add wala lock bna skta hu main isse. heheeheee
    std::thread t3(add, 1000000);
    std::thread t4(add, 1000000);

    t3.join();
    t4.join();

    std::cout << "Counter: " << counter << std::endl;
    return 0;
}