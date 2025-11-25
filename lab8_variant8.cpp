
#include <chrono>
#include <future>
#include <iostream>
#include <string>
#include <syncstream>
#include <thread>
using namespace std;
using namespace std::chrono;
using namespace std::chrono_literals;

static void exec_task(const string &name, seconds dur)
{
  this_thread::sleep_for(dur);
  osyncstream(cout) << name << '\n';
}
static void quick(const string &name) { exec_task(name, 1s); }
static void slow(const string &name) { exec_task(name, 7s); }

void work()
{
  const auto t0 = steady_clock::now();
  
  auto fC2 = async(launch::async, []
                   { slow("C2"); });

  auto fB2B3 = async(launch::async, []
                     {
        quick("B2");
        quick("B3"); });

  quick("A");
  slow("B1");
  fB2B3.get();
  quick("C1");
  fC2.wait();
  quick("D");

  const auto t1 = steady_clock::now();
  osyncstream(cout) << "Elapsed seconds: "
                    << duration_cast<seconds>(t1 - t0).count() << '\n';
  osyncstream(cout) << "Work is done!" << '\n';
}

int main() { work(); }
