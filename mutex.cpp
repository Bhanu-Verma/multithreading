#include <iostream>
#include <thread>
#include <mutex>

int totalMoney = 0;
std::mutex lock;

int main(){
    auto addMoney = [](int money) -> void {
        for(int i=0; i<money; ++i){
            lock.lock();
            ++totalMoney; 
            lock.unlock();
        }
    };

    std::thread t1(addMoney, 100000000);
    std::thread t2(addMoney, 100000000);

    t1.join();
    t2.join();

    std::cout << "Total money at this point: " << totalMoney << std::endl;
}