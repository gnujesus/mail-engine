#include "ThreadPool.h"

ThreadPool::ThreadPool(std::size_t m_num_threads){
	for(size_t i = 0; i < m_num_threads; ++i){
		m_threads_.emplace_back([this] {
			while(true){
				// declare task beforehand
				std::function<void()> task;

				// naked block / local scope
				{
					// lock the mutex (hold the key) so that other threads can't access the queue
					std::unique_lock<std::mutex> lock(m_queue_mutex_);

					// wait until there is a task to execute or you're told to stop
					m_cv_.wait(lock, [this]{
						return !m_tasks_.empty() || m_stop_;
					});

					// if you're told to stop and there are no more tasks, then just leave
					if(m_stop_ && m_tasks_.empty()){
						return;
					}

					task = std::move(m_tasks_.front());
					m_tasks_.pop();
				}

				task();
			}
		});
	}
}

ThreadPool::~ThreadPool(){

	{
		// hold the key to update the flag safely
		std::unique_lock<std::mutex> lock(m_queue_mutex_);
		m_stop_ = true;
	}

	// everybody, wake up!
	m_cv_.notify_all();

	for(auto &thread : m_threads_){
		thread.join();
	}
}

void ThreadPool::enqueue(std::function<void()> task){
	{
		// same drill, hold the key to emplace safely.
		std::unique_lock<std::mutex> lock(m_queue_mutex_);

		// don't copy the task (what .push() does), instead, use the memory the task
		// already takes and re-seat it into the queue. Like, a pointer swap.
		m_tasks_.emplace(std::move(task));
	}

	m_cv_.notify_one();
}
