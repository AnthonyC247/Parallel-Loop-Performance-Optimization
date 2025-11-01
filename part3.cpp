#include <iostream>
#include <thread>
#include <vector>
using namespace std;

/** You may add additional functions as needed in this file. */

/** Write your sequential computation here. */
void sequential_increment(volatile int *a, int size, int k) {
  // Implement me!
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < k; j++) {
      a[i]++;
    }
  }

}

/** Write your round robin computation here.*/
void round_robin_increment(volatile int *b, int size, int k, int num_threads) {
  // Implement me!
  // a lambda function to perform the increment task
  auto increment_task = [&](int tid) {

    //calculate chunk size
    int chunk_size = (size + num_threads - 1) / num_threads;

    //determine start index
    int start = tid * chunk_size;

    //determine end index
    int end = min(start + chunk_size, size);

    //increment elements in the assigned chunk
    for (int i = start; i < end; i++) {
      for (int j = 0; j < k; j++) {
        b[i]++;
      }
    }
  };

  std::vector<std::thread> threads;
  for (int i = 0; i < num_threads; i++) {
    threads.push_back(std::thread(increment_task, i));
  }

  for (auto &thread : threads) {
    thread.join();
  }



}

/** Write your custom computation here. */
void custom_increment(volatile int *c, int size, int k, int num_threads) {
  // Implement me!

  // creating a lambda function for the incrementing task
  auto increment_task = [&](int tid) {

    //calculating the chunk size 
    int chunk_size = (size + num_threads - 1) / num_threads; 

    //determine the starting index 
    int start = tid * chunk_size;

    //determine ending index
    int end = std::min(start + chunk_size, size);

    //now increment the elements in the assigned chunk
    for (int i = start; i < end; i++) {
      for (int j = 0; j < k; j++) {
        c[i]++;
      }
    }
  };

  //creating a vector to hold the threads 
  std::vector<std::thread> threads;

  //Launch the threads
  for (int i = 0; i < num_threads; i++) {
    threads.push_back(std::thread(increment_task, i));
  }

  //Now join the threads
  for (auto &thread : threads) {
    //join them individually
    thread.join();
  }


}
