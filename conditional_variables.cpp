#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <sstream>
#include <chrono>
#include <fstream>

/**
 * Syntax: 1. notify_one()
 *         2. notify_all()
 * 
 *         1. wait(), wait_for(), wait_until()
 */

long balance = 0;
std::mutex m;
std::condition_variable cv;

void addMoney(int money){
    std::unique_lock<std::mutex> lock(m);
    balance += money;
    std::cout << "$ " << money << " credited " << std::endl;
    cv.notify_one();
}

void withdrawMoney(int money){
    std::unique_lock<std::mutex> lock(m);
    cv.wait(lock, [] { return balance!=0; });
    
    if(balance >= money){
        balance -= money;
        std::cout << "$ " << money << " withdrawn " << std::endl;
    }
    else{
        std::cout << "Cannot withdraw $" << money << std::endl;
    }
}

int main(){
    std::thread t1(addMoney, 200);
    std::thread t2(withdrawMoney, 200);

    t1.join();
    t2.join();
    return 0;
}