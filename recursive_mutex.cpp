#include <iostream>
#include <thread>
#include <mutex>
#include <sstream>
#include <chrono>

/**
 * Used to solve the problem the locks in case of recursive function calls
 * It checks that if the calling thread is the owner for the recursive_mutex it allows the re-locking of the mutex.
 * 
 * Note: 1. Number of times the mutex is locked = number of times it is unlocked
 *       2. There is a system dependent number that bounds the number of times we can lock a recursive_mutex. If we try to go beyond the limit, we get a system error in case of lock() and false in case of try_lock();
 */

int buffer = 0;
std::recursive_mutex m;

void fun(int thread_id, int count){
    if(count <= 0) return;
    m.lock();
    ++buffer;
    std::cout << thread_id << " Buffer: " << buffer << std::endl;
    fun(thread_id, --count);
    m.unlock();
}

int main(){ 
    std::thread t2(fun, 2, 10);
    std::thread t1(fun, 1, 10);

    t1.join();
    t2.join();
}