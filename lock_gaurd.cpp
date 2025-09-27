#include <iostream>
#include <thread>
#include <mutex>
#include <sstream>
#include <chrono>

/**
 * Syntax: (std::lock_guard<mutex> lock(m1))
 * 
 * Notes: 1. Wrapper for owning the mutex on scoped basis
 *        2. Acquires the mutex lock the moment you create the object of lock gaurd
 *        3. Automatically unlocks the lock when goes out of scope
 *        4. Can not explicitly unlock the lock_gaurd
 *        5. You can't copy the lock_gaud
 * 
 * When to Use: When you want the ownership of some mutex till the end of complete scope.
 */

int buffer = 0;
std::mutex m1;

void task(const char* thread_id, int loopFor){
    std::lock_guard<std::mutex> lock(m1);
    for(int i=0; i<loopFor; ++i){
        buffer++;
    }
}

int main(){
    std::thread t1(task, 10);
    std::thread t2(task, 10);

    t1.join();
    t2.join();
    return 0;
}