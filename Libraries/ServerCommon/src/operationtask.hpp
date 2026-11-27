#pragma once

#include <optional>
#include <stdint.h>

#include <exception>
#include <coroutine>

namespace ROD {

/**
 * @brief The OperationStatus enum  Execution result of an operation task
 */
enum OperationStatus : uint8_t
{
    Ok = 0,
    Failed,
    HasWarnings,
    HasNotices,
};


/**
 * @brief The OperationTask class   Coroutine task. Single-use only
 */
struct OperationTask
{
    struct promise_type;
    using cor_t = std::coroutine_handle<promise_type>;

    OperationTask(const OperationTask&) = delete;
    OperationTask& operator =(const OperationTask&) = delete;

    OperationTask(OperationTask&& oTsk) noexcept;
    OperationTask& operator =(OperationTask&& oTsk) noexcept;

    explicit OperationTask(cor_t hdl);
    ~OperationTask();

    /**
     * @brief get   Get result of coroutine, if awailable
     * @return      For non-complete (sleeping, for example) coroutines return std::nullopt
     */
    std::optional<OperationStatus> get() & noexcept(false);

    auto operator co_await() noexcept;

private:
    cor_t m_hdl;
};


/**
 * @brief The OperationTask::promise_type class Promise for coroutines
 */
struct OperationTask::promise_type
{
    std::coroutine_handle<> m_continuation {};
    std::exception_ptr      m_exception {};
    OperationStatus         m_result {OperationStatus::Failed};

    OperationTask get_return_object() { return OperationTask{cor_t::from_promise(*this)}; }

    std::suspend_always initial_suspend() { return {}; }

    void return_value(OperationStatus val) { m_result = val; }

    void unhandled_exception() { m_exception = std::current_exception(); }

    auto final_suspend() noexcept {
        struct Awaiter
        {
            bool await_ready() const { return false; }
            std::coroutine_handle<> await_suspend(cor_t currentHdl) {
                if (currentHdl.promise().m_continuation) {
                    return currentHdl.promise().m_continuation;
                }
                return std::noop_coroutine();
            }
            void await_resume() {  }
        } awaiter;
        return awaiter;
    };
};

// ============================================= //
//               IMPLEMENTATIONS                 //
// ============================================= //

inline OperationTask::OperationTask(OperationTask&& oTsk) noexcept {
    std::swap(m_hdl, oTsk.m_hdl);
}
inline OperationTask& OperationTask::operator =(OperationTask&& oTsk) noexcept {
    std::swap(m_hdl, oTsk.m_hdl);
    return *this;
}


inline OperationTask::OperationTask(cor_t hdl) :
    m_hdl {hdl}
{

}

inline OperationTask::~OperationTask() {
    if (m_hdl) {
        m_hdl.destroy();
    }
}

inline std::optional<OperationStatus> OperationTask::get() & noexcept(false) {
    if (!m_hdl) { return OperationStatus::Failed; }
    if (!m_hdl.done()) { return {}; }
    if (m_hdl.promise().m_exception) {
        std::rethrow_exception(m_hdl.promise().m_exception);
    }
    return m_hdl.promise().m_result;
}

inline auto OperationTask::operator co_await() noexcept {
    struct TaskAwaiter {
        cor_t coro;

        bool await_ready() const noexcept {
            return !coro || coro.done();
        }

        std::coroutine_handle<> await_suspend(std::coroutine_handle<> caller) noexcept {
            coro.promise().m_continuation = caller;
            return coro;
        }

        OperationStatus await_resume() {
            if (!coro) { return OperationStatus::Failed; }
            if (coro.promise().m_exception) {
                std::rethrow_exception(coro.promise().m_exception);
            }
            return coro.promise().m_result;
        }
    };
    return TaskAwaiter{m_hdl};
}

}