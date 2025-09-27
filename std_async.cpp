#include <iostream>
#include <future>

/**
 * Note: 1. Run a function asynchornously.
 *       2. Three launch policies
 *              a. std::launch::async   -->     create a thread
 *                                              eager evaluation -> starts in a new thread and immediately
 * 
 *              b. std::lauch::deffered -->     don't create a thread
 *                                              lazy evaluation -> evaluate when encountered call to .get() but in the same thread 
 * 
 *              c. std::launch::async | std::launch::deffered   --> you see whatever appropriate
 * 
 */

using ull = unsigned long long;

ull findOdd(ull start, ull end){
    // std::cout << "Thread ID: " << std::this_thread::get_id() << std::endl;
    ull res = 0;
    for(ull i=start; i<=end; ++i){
        if(i&1){
            res += i;
        }
    }
    return res;
}

int main(){
    ull start = 0, end = 1000000000;
    // std::cout << "Thread ID: " << std::this_thread::get_id() << std::endl;
    std::cout << "Thread created with policy std::launch::async!!" << std::endl;
    std::future<ull> oddSum = std::async(std::launch::deferred, findOdd, start, end);   // Try changing the policy here

    std::cout << "Waiting for the result!!" << std::endl;
    std::cout << "Odd sum: " << oddSum.get() << std::endl;

    std::cout << "Completed!!" << std::endl;
    return 0;
}