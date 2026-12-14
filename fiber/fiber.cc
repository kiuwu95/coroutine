#include"fiber.h"

namespace sylar {
    static thread_local Fiber* running_fiber = nullptr;//显示多个协程中正在运行的是哪个协程
    static thread_local std::shared_ptr<Fiber> main_fiber = nullptr;//主协程只能有一个

    Fiber::Fiber() {
        SetThis(this);
        getcontext(&m_ctx);
    }

    Fiber::Fiber(const std::function<void()>& cb, const std::size_t& stacksize) :
        cb_(cb), stack(new char[stacksize]) {
        getcontext(&m_ctx);

        m_ctx.uc_link = nullptr;
        m_ctx.uc_stack.ss_size = stacksize;
        m_ctx.uc_stack.ss_sp = stack;

        makecontext(&m_ctx, Fiber::mainFunc, 0);
    }

    Fiber::~Fiber() {
        if (stack) {
            delete[] stack;
        }
    }

    void Fiber::mainFunc() {
        std::shared_ptr<Fiber> ptr = GetThis();

        ptr->cb_();

        std::shared_ptr<Fiber> p = ptr;
        ptr.reset();
        p->yield();
    }

    //获取并保存当前主线程的上下文状态
    std::shared_ptr<Fiber> Fiber::GetThis() {
        if (running_fiber) {
            return running_fiber->shared_from_this();
        }

        std::shared_ptr<Fiber> mp = std::make_shared<Fiber>();//主协程的Fiber
        main_fiber = mp;

        return running_fiber->shared_from_this();
    }
    //设置当前运行的协程
    void Fiber::SetThis(Fiber* ptr) {
        running_fiber = ptr;
    }
    //主协程 -> 子协程
    void Fiber::resume() {
        SetThis(this);//将运行的协程设置为子协程
        swapcontext(&main_fiber->m_ctx, &m_ctx);
    }
    //子协程 -> 主协程
    void Fiber::yield() {
        SetThis(main_fiber.get());//将运行的协程设置为主协程
        swapcontext(&m_ctx, &main_fiber->m_ctx);
    }
}