#include <iostream>
#include <mutex>
#include <thread>
#include <semaphore>
#include <chrono>

std::binary_semaphore mainToFunSignal{ 0 }; // requires C++ 20
std::binary_semaphore funToMainSignal{ 0 };

void fun(){
    mainToFunSignal.acquire();
    std::cout << "[Thread] got started" << std::endl;
    std::cout << "[Thread] is going to end" << std::endl;
    funToMainSignal.release();
}   

int main(){
    std::thread t(fun);
    std::cout << "Thread Can't start right now" << std::endl;
    std::cout << "Main is going to signal the thread" << std::endl;
    mainToFunSignal.release();
    funToMainSignal.acquire();
    t.join();   
    return 0;
}