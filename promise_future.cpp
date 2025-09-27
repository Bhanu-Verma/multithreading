#include <iostream>
#include <thread>
#include <mutex>
#include <future>

// Problem : we want to get the value backk from a function passed into thread
using ull = unsigned long long;

void findOdd(std::promise<ull>&& oddSumPromise, ull start, ull end){
    ull res = 0;
    for(ull i=start; i<=end; ++i){
        if(i&1){
            res += i;
        }
    }
    oddSumPromise.set_value(res);
}

int main(){
    ull start = 0, end = 1000000000;
    std::promise<ull> oddSum;
    std::future<ull> oddFuture = oddSum.get_future();

    std::cout << "Thread Created!!" << std::endl;
    std::thread t1(findOdd, std::move(oddSum), start, end);

    std::cout << "Waiting for result" << std::endl;
    std::cout << "Odd Sum: " << oddFuture.get() << std::endl;

    std::cout << "Completed!!" << std::endl;
    t1.join();
    return 0;
}