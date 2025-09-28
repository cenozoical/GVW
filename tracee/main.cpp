#include <iostream>
#include <pthread.h>
#include  <thread>
#include <sstream>
#include <chrono>
#include <functional>


#include  "global_vars.h"
using namespace std;
void read(volatile int &x) {
    stringstream s_stream;
    for (int i = 0; i < 10; i++) {
        s_stream << x << '\n';
        cout << s_stream.str();
        s_stream.str("");
        this_thread::sleep_for(chrono::seconds(1));
    }

}
void write(volatile int &x, int val) {
    for (int i = 0; i < 10; i++) {
        x = val + i;
        this_thread::sleep_for(chrono::seconds(1));
    }

}

int main() {

    thread t0 (read, ref(a));
    thread t1 (write, ref(a), 55);
    t0.join();
    t1.join();
}
