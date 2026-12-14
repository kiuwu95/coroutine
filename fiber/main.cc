#include"fiber.h"
#include<vector>
#include<utility>
#include<iostream>
#include<chrono>
#include<thread>

class schedule {
public:
    void addTask(const std::function<void()>& cb) {
        std::shared_ptr<sylar::Fiber> task = std::make_shared<sylar::Fiber>(cb);
        tasks.push_back(std::move(task));
    }
    void run() {
        std::shared_ptr<sylar::Fiber> task;
        for (auto it = tasks.begin();it != tasks.end();it++) {
            task = *it;
            task->resume();
        }
    }
private:
    std::vector<std::shared_ptr<sylar::Fiber>> tasks;
};

int main() {
    sylar::Fiber::GetThis();

    schedule sch;

    for (int i = 0;i < 10;i++) {
        sch.addTask([i] {
            std::cout << "子协程     " << i << std::endl;
            std::this_thread::sleep_for(std::chrono::seconds(1));
            });
    }

    sch.run();
}