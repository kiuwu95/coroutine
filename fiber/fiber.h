#pragma once
#include<ucontext.h>
#include<memory>
#include<functional>

namespace sylar {
    class Fiber : public std::enable_shared_from_this<Fiber> {
    public:
        Fiber(const std::function<void()>& cb, const std::size_t& stacksize = 64 * 1024);
        ~Fiber();

        void resume();//运行子协程
        void yield();//切换回主协程
    public:
        static void mainFunc();//运行子协程函数
        static std::shared_ptr<Fiber> GetThis();//获得当前运行的协程的指针
        static void SetThis(Fiber* ptr);//设置当前运行的协程
    public:
        Fiber();
    private:
        ucontext_t m_ctx;//子协程
        std::function<void()> cb_;

        char* stack;
        std::size_t stacksize;
    };
}