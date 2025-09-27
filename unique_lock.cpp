#include <iostream>
#include <thread>
#include <mutex>
#include <sstream>
#include <chrono>
#include <fstream>

/**
 * Syntax: std::unique_lock<mutex> lock(m1)
 * 
 * Concept: 1. Wrapper class
 *          2. Owns the mutex passed
 * 
 * Functionality: 
 *          1. Mulitple locking strategies
 *          2. time-constrained attempts on locking
 *          3. recursive locking
 *          4. transfer of locking (move not copy)
 * 
 * Locking Strategies:
 *          1. defer_lock: don't acquire ownership of the mutex
 *          2. try_to_lock: try to acquire the ownership of the mutex without blocking 
 *          3. adopt_lock: assume that calling thread already has the ownership
 */

std::mutex m;
int buffer = 0;
std::ofstream fout{ "output.txt" };

// Example 1
void task(const char* thread_id, int loopFor){
    for(int i=0; i<loopFor; ++i){
        std::unique_lock<std::mutex> lock(m);
        buffer++;
        fout << thread_id << ": " << buffer << std::endl;
    }
}

// Example 2
void task(const char* thread_id, int loopFor){
    std::unique_lock<std::mutex> lock(m, std::defer_lock);
    lock.lock();    // Lock it explicitly
    for(int i=0; i<loopFor; ++i){
        buffer++;
        fout << thread_id << ": " << buffer << std::endl;
    }
    // lock.unlock() --> Don't write as it will be unlocked in the destructor
}

int main(){
    std::thread t1(task, "A", 1000);
    std::thread t2(task, "B", 1000);

    t1.join();
    t2.join();
}

