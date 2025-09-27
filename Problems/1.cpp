#include<iostream>
#include<thread>

int main(){

    int b{6};

    std::thread th{[&](int a){ std::cout<<"thread " << b << '\n'; return 0; }, 4};

    std::cout << "Parent 4 " << '\n';
    th.detach();

}
