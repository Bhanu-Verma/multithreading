#include <iostream>
#include <thread>
#include <mutex>
#include <sstream>

// Syntax: scoped_lock lock(m1, m2, m3, ...)
// Note: 1. Locks multiple mutexes at the same time. 
//       2. Uses std::lock mechanism to avoid deadlock.
//       3. As it is scoped so no need to unlock while going out of the function.

std::mutex m1, m2;

void processData(int id){
    std::scoped_lock(m1, m2);
    std::stringstream s;
    s << "Thread " <<  id << ": processing data with mutex1 and mutex2" << std::endl;
    std::cout << s.str();
}

int main(){
    const int numThreads = 3;
    std::thread threads[numThreads];
    for(int i=0; i<numThreads; ++i){
        threads[i] = std::thread(processData, i);
    }
    for(int i=0; i<numThreads; ++i){
        threads[i].join();
    }
    return 0;
}