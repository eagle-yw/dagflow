#include "gtest/gtest.h"

import dagflow;

import std;

TEST(TheadPool, TheadPool) {

  using namespace dagflow;

  // 原子计数器，用于验证任务是否全部执行
  std::atomic<int> counter{0};

  // 创建 Executor 类型擦除对象
  auto ex = Executor(ThreadPool());
  

  ex.start(4); // 启动 4 个线程

  const int num_tasks = 10;

  // 提交任务，每个任务计数器 +1
  for (int i = 0; i < num_tasks; ++i) {
    ex.submit([&counter, i] {
      std::this_thread::sleep_for(std::chrono::milliseconds(50)); // 模拟工作

      std::println("Thread ID: {}, Task ID: {} executed.", std::this_thread::get_id(), i);
      ++counter;
    });
  }

  // 等待任务完成
  std::this_thread::sleep_for(std::chrono::seconds(1));

  // 停止 Executor
  ex.stop();

  // 断言：所有任务都执行了
  assert(counter == num_tasks);
  std::cout << "All " << num_tasks << " tasks executed successfully.\n";
}
