#include <iostream>
#include <sstream>
#include <thread>

void fun(int x, char name){
    while (x--)
    {   
        // Interesting case --
        // when we have something like this it might be the case that the output is mixed for both the threads

        // std::cout << name << ' ' << x << std::endl;
        std::stringstream s{};
        s << name << ' ' << x << std::endl;
        std::cout << s.str();
    }
}

int main(){
    std::thread t1(fun, 10, 'A');
    std::thread t2(fun, 10, 'B');

    t1.join();
    t2.join();
    return 0;
}