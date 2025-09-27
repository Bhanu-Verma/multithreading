#include <bits/stdc++.h>
using namespace std;

const int N = 10;
array<mutex, N> forks;
mutex io_mut;
std::mt19937_64 rng(std::random_device{}());

class Philosopher{
    int m_id{};
public:
    Philosopher() = default;
    Philosopher(int id): m_id{id} {}

    void think(){
        // random small delay to reduce synchronized contention
        uniform_int_distribution<int> d(200, 800);
        this_thread::sleep_for(chrono::milliseconds(d(rng)));
    }

    void eat(){
        int left = m_id;
        int right = (m_id + 1) % N;

        // pick opposite order for last philosopher to avoid circular wait
        if (m_id == N - 1)
            std::scoped_lock lock(forks[right], forks[left]);
        else
            std::scoped_lock lock(forks[left], forks[right]);

        {
            lock_guard lock(io_mut);
            cout << "Philosopher " << m_id << " started eating\n";
        }

        this_thread::sleep_for(chrono::milliseconds(300 + (m_id * 10) % 200));

        {
            lock_guard lock(io_mut);
            cout << "Philosopher " << m_id << " finished eating\n";
        }
        // forks unlocked automatically when `lock` goes out of scope
    }

    void simulate(){
        int count = 3;
        while (count--) {
            think();
            eat();
        }
    }
};

int main(){
    vector<Philosopher> philosophers;
    philosophers.reserve(N);
    for(int i=0; i<N; ++i) philosophers.emplace_back(i);

    vector<thread> v;
    v.reserve(N);
    for(int i=0; i<N; ++i) v.emplace_back(&Philosopher::simulate, &philosophers[i]);

    for(auto &t: v) t.join();
    return 0;
}
