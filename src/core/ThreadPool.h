#include <condition_variable>
#include <iostream>
#include <queue>
#include <stdlib.h>
#include <thread>
#include <vector>
#include <functional>
#include <mutex>

#ifndef THREADPOOL_H
#define THREADPOOL_H

class ThreadPool{

public:
/**
 * @brief m_num_threads => The total number of worker threads available in the pool.
 *				(this value should be considered only a hint)
 *				(c++ can't guarantee this threads aren't busy with other things)
 */
	ThreadPool(std::size_t m_num_threads = std::thread::hardware_concurrency());

/**
 * @brief We need a destruction. Prevent memory leaks.
 */
	~ThreadPool();

/**
 * @brief The thread pool is also in charge to add new tasks into the queue.
 * @param task The task to enqueue.
 */
	void enqueue(std::function<void()> task);

private:

/**
 * @brief Vector to store the worker threads.
 */
	std::vector<std::thread> m_threads_;

	std::queue<std::function<void()>> m_tasks_;

/**
 * @brief Key to prevent crashes if two threads try to access the same task.
 */
	std::mutex m_queue_mutex_;

/**
 * @brief Condition before the mutex can be freed.
 */
	std::condition_variable m_cv_;

/**
 * @brief Flag to indicate if the thread pool should stop or not.
 */
	bool m_stop_ = false;
};

#endif
