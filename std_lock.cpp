#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <sstream>
#include <chrono>
#include <fstream>

/**
 * Syntax --> std::lock(m1, m2, m3, m4);
 * 
 * Notes: 1. All arguments are locked via a sequence of calls to lock(), try_lock(), or unlock() on each argument
 *        2. Order of locking is not defined. 
 *        3. Follows any order to lock but ensures no deadlock
 *        4. Blocking call
 * 
 *        5. Need to unlock explicitly.
 */

/**
 * This can still be a deadlock --
 *      Thread 1                Thread 2
 *      std::lock(m1,m2)        std::lock(m3,m4)
 *      std::lock(m3,m4)        std::lock(m1,m2)
 */

std::mutex m1, m2;

void task_a(){
    while(1){
        std::lock(m1, m2);
        std::cout << "task a\n";
        m1.unlock();
        m2.unlock();
    }
}

void task_b(){
    while(1){
        std::lock(m2, m1);
        std::cout << "task b\n";
        m1.unlock();
        m2.unlock();
    }
}

int main(){
    std::thread t1(task_a);
    std::thread t2(task_b);

    t1.join();
    t2.join();
    return 0;
}