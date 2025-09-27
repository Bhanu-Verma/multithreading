#include <bits/stdc++.h>
using namespace std;

class Resource{
    int m_val{};
    int m_readCount{};
    std::shared_mutex m{};
public:
    void write(int id, int val){
        std::unique_lock<std::shared_mutex> lock(m);

        stringstream s1; 
        s1 << "Writer " << id << " entered \n";
        cout << s1.str();

        stringstream s2;
        s2 << "Writer " << id << " writing " << val << "\n";
        cout << s2.str();

        m_val = val;

        this_thread::sleep_for(chrono::milliseconds(100));
        
        stringstream s3;
        s3 << "Writer " << id << " exiting\n";
        cout << s3.str();
    }

    void read(int id){
        std::shared_lock<std::shared_mutex> lock1(m);
        stringstream s1;
        s1 << "Reader " << id << " entered" << "\n";
        cout << s1.str();

        stringstream s;
        s << "Reader " << id << " read value: " << m_val << "\n";
        cout << s.str();

        this_thread::sleep_for(chrono::milliseconds(50));

        stringstream s3;
        s3 << "Reader " << id << " exiting" << "\n";
        cout << s3.str();
    }
};

int main(){
    Resource res;

    vector<thread> threads;

    // Writers
    for(int i=0; i<3; i++){
        threads.emplace_back([&res,i](){
            for(int val=1; val<=5; val++){
                res.write(i, val*10 + i);
                this_thread::sleep_for(chrono::milliseconds(150));
            }
        });
    }

    // Readers
    for(int i=0; i<5; i++){
        threads.emplace_back([&res,i](){
            for(int k=0; k<5; k++){
                res.read(i);
                this_thread::sleep_for(chrono::milliseconds(80));
            }
        });
    }

    for(auto &t: threads) t.join();

    return 0;
}
