#include <iostream>
#include <thread>
#include <chrono>
#include <algorithm>
using ull = unsigned long long;

/* Program to find the addition of all even numbers from 1 to 1900000000 and all odd numbers from 1 to 1900000000*/

ull oddSum = 0;
ull evenSum = 0;

void findEven(ull st, ull en){
    for(ull i=st; i<=en; ++i){
        if(i&1) oddSum += i;
    }
}

void findOdd(ull st, ull en){
    for(ull i=st; i<=en; ++i){
        if(!(i&1)) evenSum += i;
    }
}

int main(){
    ull st = 0, en = 1900000000;

    auto startTime = std::chrono::high_resolution_clock::now();

    std::thread t1(findOdd, st, en);
    std::thread t2(findEven, st, en);

    t1.join();
    t2.join();

    auto stopTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stopTime - startTime);


    std::cout << "Odd sum: " << oddSum << '\n';
    std::cout << "Even sum: " << evenSum << '\n';

    std::cout << "Total seconds: " << duration.count() / 1000000 << '\n';
    return 0;   
}