#include <iostream>
#include <mutex>
#include <thread>
#include <string>
#include <vector>
#include <condition_variable>


int idx = 0;
int turn = 0;
std::mutex m{};
std::condition_variable cv{};
std::vector<std::thread> v;

void waitForAllThreads(int numThreads){
    while (v.size() != numThreads);
}

void printGrp(const std::string& s, int grpSize, int threadIdx, int numThreads){
    while(true)
    {   
        waitForAllThreads(numThreads);
        std::unique_lock<std::mutex> lock(m);
        cv.wait(lock, [threadIdx](){ return turn==threadIdx; });
        std::cout << "Thread " << threadIdx << " : ";
        for(int j=0; j<grpSize; ++j){
            std::cout << s[idx];
            ++idx;
            if(idx == s.length()) idx = 0;
        }
        std::cout << std::endl;
        ++turn;
        if(turn == numThreads) turn = 0;
        cv.notify_all();
    }
}

int main(){
    std::string s{};
    std::cout << "Enter the string that you want to print: ";
    std::cin >> s;

    int grpSize{};
    std::cout << "Enter the size of group: ";
    std::cin >> grpSize;

    int numThreads{};
    std::cout << "Number of threads that you would like to use: ";
    std::cin >> numThreads;

    v.reserve(numThreads);
    for(int i=0; i<numThreads; ++i){
        v.emplace_back(printGrp, s, grpSize, i, numThreads);
    }
    for(int i=0; i<numThreads; ++i){
        v[i].join();
    }
    return 0;
}