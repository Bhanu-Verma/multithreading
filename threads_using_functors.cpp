#include <iostream>
#include <thread>

class A{
public:
    void operator()(int x){
        while(x){
            std::cout << "x=" << x << std::endl;
            --x;
        }
    }
};

int main(){
    std::thread t(A{}, 10);
    t.join();
    return 0;
}