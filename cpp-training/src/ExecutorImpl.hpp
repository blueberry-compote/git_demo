#pragma once
#include "Executor.hpp"

// 这个头文件定义了adas命名空间下的ExecutorImpl类。
// ExecutorImpl是Executor的最终派生类（final），意味着不能再被继承。
// 它管理一个Pose对象，实现了Executor接口中的两个主要方法：Execute和Query。
// - Execute方法用于执行传入的命令（字符串），应为线程安全（noexcept）。
// - Query方法返回当前的Pose状态（位置/姿态），同样保证不抛异常。
// 构造时需要传入初始的Pose，并且禁用了拷贝构造和拷贝赋值运算符（防止资源重复拷贝）。
// 析构函数使用默认 noexcept 实现。

namespace adas
{
    class ExecutorImpl final : public Executor
    {
    public:
        // 使用指定的Pose初始化ExecutorImpl对象，noexcept表示构造不会抛异常
        explicit ExecutorImpl(const Pose &pose) noexcept;

        // 默认析构函数，noexcept表示析构不会抛异常
        ~ExecutorImpl() noexcept = default;

        // 禁止拷贝构造
        ExecutorImpl(const ExecutorImpl &) = delete;

        // 禁止拷贝赋值
        ExecutorImpl &operator=(const ExecutorImpl &) = delete;

    public:
        // 执行给定命令，保证不抛异常
        void Execute(const std::string &command) noexcept override;

        // 查询当前Pose，保证不抛异常
        Pose Query(void) const noexcept override;

    private:
        // 当前的Pose对象
        Pose pose;

    };
}