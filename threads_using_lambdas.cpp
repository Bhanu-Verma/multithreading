#include <iostream>
#include <thread>

int main(){
    auto f = [](int x) -> void {
        while(x){
            std::cout << "x=" << x << std::endl;
            --x;
        }
    };

    std::thread t(f, 10);
    t.join();
    return 0;
}