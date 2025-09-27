#include <iostream>
#include <thread>

class A{
public:
    static void run(int x){
        while(x){
            std::cout << "x=" << x << std::endl;
            --x;
        }
    }
};

int main(){
    std::thread t(&A::run, 10);
    t.join();
    return 0;
}   