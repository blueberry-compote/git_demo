// 这段代码是 `ExecutorImpl.cpp` 的实现部分。让我们逐步解释每一部分的含义：

#include "ExecutorImpl.hpp"

namespace adas
{

// 这是一个静态工厂方法，用于创建 Executor 对象的实例。
// 它返回一个新的 ExecutorImpl 对象（多态基类指针），并采用了 nothrow 的方式防止 new 抛出异常。
Executor* Executor::NewExecutor(const Pose& pose) noexcept
{
    return new (std::nothrow) ExecutorImpl(pose);
}

// ExecutorImpl 的构造函数，接受一个 Pose 对象作为参数。
// 初始化车位置和朝向场景
ExecutorImpl::ExecutorImpl(const Pose& pose) noexcept 
    : pose(pose)  // 使用成员初始化列表初始化 pose 成员变量
{
    // 构造函数体为空，因为初始化已经在初始化列表中完成
}

// Execute 方法的定义。它接受一个 std::string 类型的命令参数。

void ExecutorImpl::Execute(const std::string& commands) noexcept
{
    // 遍历命令字符串中的每个字符
    for (char command : commands)
    {
        // 处理移动命令 'M'
        if (command == 'M')
        {
            // 根据当前朝向决定移动方向
            switch (pose.heading)
            {
                case 'E':  // 向东移动
                    pose.x += 1;
                    break;
                case 'W':  // 向西移动
                    pose.x -= 1;
                    break;
                case 'N':  // 向北移动
                    pose.y += 1;
                    break;
                case 'S':  // 向南移动
                    pose.y -= 1;
                    break;
                // 默认情况：无效朝向，不执行任何操作
                default:
                    break;
            }
        }
        else if(command=='L') {
            //左转指令的实现
            if (pose.heading == 'E') {
                pose.heading = 'N';
            } else if (pose.heading == 'N') {
                pose.heading = 'W';
            } else if (pose.heading == 'W') {
                pose.heading = 'S';
            } else if (pose.heading == 'S') {
                pose.heading = 'E';
            }
        }
        else if(command =='R') {
            //右转指令的实现
            if (pose.heading=='E') {
            pose.heading = 'S';
            } else if(pose.heading =='S'){
            pose.heading = 'W';
            } else if(pose.heading =='W'){
            pose.heading = 'N';
            }  
        } 
    }
}
    

// Query 方法用于获取当前位置（返回 pose）。const noexcept 表示此方法不会修改对象且不会抛出异常。
// 当前实现为返回 pose，pose 可能是类中的一个成员变量。
Pose ExecutorImpl::Query() const noexcept
{
    return pose;
}

} // namespace adas