#include <bits/stdc++.h>
using namespace std;

class Resource{
    int m_val{};
    int m_readCount{};
    mutex m_readCountMutex{};
    binary_semaphore m_writerAllowed{1};
public:
    void write(int id, int val){
        m_writerAllowed.acquire();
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
        m_writerAllowed.release();
    }

    void read(int id){
        std::unique_lock<std::mutex> lock1(m_readCountMutex);
        ++m_readCount;
        if(m_readCount == 1){
            m_writerAllowed.acquire();
        }
        lock1.unlock();
        stringstream s1;
        s1 << "Reader " << id << " entered" << "\n";
        cout << s1.str();
        stringstream s;
        s << "Reader " << id << " read value: " << m_val << "\n";
        cout << s.str();
        this_thread::sleep_for(chrono::milliseconds(50));

        std::unique_lock<std::mutex> lock2(m_readCountMutex);
        --m_readCount;
        if(m_readCount == 0){
            m_writerAllowed.release();
        }
        stringstream s3;
        s3 << "Reader " << id << " exiting" << "\n";
        cout << s3.str();
        lock2.unlock();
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
