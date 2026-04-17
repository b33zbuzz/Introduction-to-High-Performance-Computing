#pragma once 

#include <chrono>

class Stopwatch {
public:
  Stopwatch() : isRunning(false) {}

  void start()
  {
    if(!isRunning)
    {
      t0 = std::chrono::high_resolution_clock::now();
      isRunning = true;
    }
  }

  void stop()
  {
    if(isRunning)
    {
      t1 = std::chrono::high_resolution_clock::now();
      isRunning = false;
    }
  }

  double elapsed() const
  {
    if(isRunning)
    {
      std::chrono::time_point<std::chrono::high_resolution_clock> now = std::chrono::high_resolution_clock::now();
      return std::chrono::duration_cast<std::chrono::nanoseconds>(now - t0).count()*1.0e-9;
    } else
    {
      return std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count()*1.0e-9;
    }
  }

private:
  std::chrono::time_point<std::chrono::high_resolution_clock> t0, t1;
  bool isRunning;
};
