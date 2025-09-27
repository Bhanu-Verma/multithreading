#include <iostream>
#include <thread>
#include <mutex>
#include <sstream>
#include <chrono>

/**
 * Notes: 1. timed_mutex is blocked till timeout_time or the lock is acquired.
 *        2. True => Sucess, False => Failure
 * 
 * try_lock_for() -> wait until the timeout or capture of lock whichever comes first
 * 
 */

int amount = 0;
std::timed_mutex m;

void incr(int i){
    if(m.try_lock_for(std::chrono::seconds(2))){
        ++amount;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "Thread " << i << " Entered " << std::endl;
        m.unlock();
    }
    else{
        std::cout << "Thread " << i << " couldn't enter" << std::endl;
    }
}

/**
 * try_lock_until() => waits until a specified timeout_time has been reached or lock has been acquired whichever comes first.
 */

void incr2(int i){
    auto now = std::chrono::steady_clock::now();
    if(m.try_lock_until(now + std::chrono::seconds(2))){
        ++amount;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "Thread " << i << " Entered " << std::endl;
        m.unlock();
    }
    else{
        std::cout << "Thread " << i << " couldn't enter" << std::endl;
    }
}

int main(){
    std::thread t1(incr, 1);
    std::thread t2(incr, 2);

    t1.join();
    t2.join();

    std::thread t3(incr2, 1);
    std::thread t4(incr2, 2);

    t3.join();
    t4.join();
    return 0;
}

