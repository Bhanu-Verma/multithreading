#include <bits/stdc++.h>
using namespace std;

queue<int> g_customers{};
mutex m{};
condition_variable isCustomer{};
mutex io_mut{};
std::mt19937_64 rng(std::random_device{}());
const int MAX_SEATS = 3;
bool moreCustomers = true;

void cut(int id){
    std::unique_lock lock(io_mut);
    std::cout << "Barber cutting hair of customer " << id << std::endl;
    // simulate haircut
    this_thread::sleep_for(chrono::milliseconds(200 + (id % 5) * 50));
}   


//  


void Barber(){

    while (true)
    {
        unique_lock<mutex> lock(m);
        isCustomer.wait(lock, [](){ return !g_customers.empty() || !moreCustomers; });
        if(g_customers.empty() && !moreCustomers){
            break;
        }
        int currCustomer = g_customers.front();
        g_customers.pop();
        lock.unlock();
        cut(currCustomer);
    }
    {
        // std::unique_lock<mutex> lock(io_mut);
        cout << "Closing the shop now" << std::endl;
    }
    
}

void showArrival(int id){
    std::unique_lock lock(io_mut);
    std::cout << "Customer " << id << " arrived at the shop" << std::endl;
}

void showDeparture(int id){
    std::unique_lock lock(io_mut);
    std::cout << "Customer " << id << " left the shop due to no seat" << std::endl;
}

void arrive(int id){
    showArrival(id);
    unique_lock<mutex> lock(m);
    if(g_customers.size() >= MAX_SEATS-1){
        showDeparture(id);
        lock.unlock();  // ..
        return;
    }
    g_customers.push(id);
    if(g_customers.size() == 1){
        isCustomer.notify_one();
    }
}

void customer(int id) {
    for(int i=0; i<1; i++){
        arrive(id);
        uniform_int_distribution<int> d(200, 800);
        this_thread::sleep_for(chrono::milliseconds(d(rng)));
    }
}

int main(){
    std::thread barber_thread(Barber);
    vector<thread> customers;
    for(int i=0; i<10; ++i){
        customers.emplace_back(customer, i);
    }
    for(int i=0; i<10; ++i){
        customers[i].join();
    }
    moreCustomers = false;
    isCustomer.notify_one();
    barber_thread.join();
    return 0;
}