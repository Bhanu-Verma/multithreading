#include <iostream>
#include <thread>
#include <mutex>

/**
 * Notes: 1. try to lock. True -> Success. False -> Failure
 *        2. non-blocking. (don't get blocked if not successful in locking)
 *        3. if trylock is called by the thread which owns the lock -> undefined behaviour
 */

int money = 0;
std::mutex m{};

int main(){
    auto increase1M = []() {
        for(int i=0; i<1000000; ++i){
            // If we write like this it is not guaranteed to give the expected value
            // if(m.try_lock()){
            //     ++money;
            //     m.unlock();
            // }

            // In this case it will give the expected value
            while (!m.try_lock());
            ++money;
            m.unlock();
        }
    };

    std::thread t1(increase1M);
    std::thread t2(increase1M);

    t1.join();
    t2.join();

    std::cout << "Now money is: " << money << '\n';
    return 0;
}