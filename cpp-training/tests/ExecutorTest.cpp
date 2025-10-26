#include <gtest/gtest.h>       // 包含Google Test框架头文件。gtest提供了C++的单元测试功能和常用断言宏。
#include <memory>              // 包含智能指针相关定义。std::unique_ptr在本例中用于资源安全管理。
#include <tuple>               // 提供std::tie等工具，用于生成元组，实现简洁比较。
#include "Executor.hpp"        // 声明Executor, Pose等相关类和接口。
namespace adas
{
    // 1. 运算符重载 operator==
    // 此处自定义了用于Pose对象的相等比较运算符。
    // 形参为常量引用，避免不必要的拷贝，提高效率。
    // 函数体使用了std::tie —— 这是tuple库提供的函数，用于把多个变量绑成一个tuple对象。
    // 这样就可以直接对三个成员变量整体做==比较：tuple自动按成员顺序依次比较。
    // 这种写法简化了代码（否则需要分别比较x, y, heading），也提高了可读性和可维护性。
    bool operator==(const Pose &lhs, const Pose &rhs)
    {
        // std::tie(lhs.x, lhs.y, lhs.heading)生成一个包含三个成员的tuple，
        // 实现了tuple内的逐成员比较。
        return std::tie(lhs.x, lhs.y, lhs.heading) == std::tie(rhs.x, rhs.y, rhs.heading);
    }
// 该测试用例验证了：在未执行任何命令的情况下（即初始状态），Executor 应该返回初始化时设置的 Pose。
// 测试遵循 Arrange-Act-Assert (AAA) 模式：
// Arrange：准备测试所需的对象和初始状态
// Act：执行测试动作（本例中无操作）
// Assert：断言预期结果
TEST(ExecutorTest, should_return_init_pose_when_without_command)
{
    // Arrange
    std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));

    // Act
    // 无命令执行

    // Assert
    const Pose target({0, 0, 'E'});
    ASSERT_EQ(target, executor->Query());
}


    // 2. TEST宏定义单元测试用例
    // TEST是GoogleTest提供的宏，用于定义单元测试。其语法为TEST(测试套件名, 用例名)。
    // GoogleTest会自动收集和运行所有以TEST宏定义的测试方法。
    
    // 这个测试用例的意思是：当没有给定初始位置参数且没有执行任何命令时，Executor应该返回默认的Pose。
    // 默认的Pose一般是坐标(0,0)，朝向'N'（北）。
    TEST(ExecutorTest, should_return_default_pose_when_without_init_and_command)
    {
        // given（即准备阶段）：创建一个没有指定初始Pose的Executor实例
        std::unique_ptr<Executor> executor(Executor::NewExecutor());

        // then（验证阶段）：期望返回值是默认的Pose
        const Pose target({0, 0, 'N'});
        ASSERT_EQ(target, executor->Query());
    }

    // 移动指令支持，向东移动1步
    TEST(ExecutorTest, should_return_x_plus_1_given_command_is_M_and_facing_is_E)
    {
        // given
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'E'}));
        // when
        executor->Execute("M");
        // then
        const Pose target({1, 0, 'E'});
        ASSERT_EQ(target, executor->Query());
    }
    // 移动指令支持，向西移动1步
    TEST(ExecutorTest, should_return_x_minus_1_given_command_is_M_and_facing_is_W)
    {
        // given
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'W'}));
        // when
        executor->Execute("M");
        // then
        const Pose target({-1, 0, 'W'});
        ASSERT_EQ(target, executor->Query());
    }
    // 移动指令支持，向北移动1步
    TEST(ExecutorTest, should_return_y_plus_1_given_command_is_M_and_facing_is_N)
    {
        // given
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'N'}));
        // when
        executor->Execute("M");
        // then
        const Pose target({0, 1, 'N'});
        ASSERT_EQ(target, executor->Query());
    }
    // 移动指令支持，向南移动1步
    TEST(ExecutorTest, should_return_y_minus_1_given_command_is_M_and_facing_is_S)
    {
        // given
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0, 0, 'S'}));
        // when
        executor->Execute("M");
        // then
        const Pose target({0, -1, 'S'});
        ASSERT_EQ(target, executor->Query());
    }

    // 左转指令，当朝向为东时，左转后朝向为北
    TEST(ExecutorTest, should_return_facing_N_given_command_is_L_and_facing_is_E)
    {
        // given
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0, 'E'}));

        // when
        executor->Execute("L");

        // then
        const Pose target({0,0, 'N'});
        ASSERT_EQ(target,executor->Query());
    }

    // 左转指令，当朝向为北时，左转后朝向为西
    TEST(ExecutorTest, should_return_facing_W_given_command_is_L_and_facing_is_N)
    {
        // given
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0, 'N'}));

        // when
        executor->Execute("L");

        // then
        const Pose target({0,0, 'W'});
        ASSERT_EQ(target,executor->Query());
    }
    // 左转指令，当朝向为西时，左转后朝向为南
    TEST(ExecutorTest, should_return_facing_S_given_command_is_L_and_facing_is_W)
    {
        // given
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0, 'W'}));

        // when
        executor->Execute("L");

        // then
        const Pose target({0,0, 'S'});
        ASSERT_EQ(target,executor->Query());
    }

    // 左转指令，当朝向为南时，左转后朝向为东
    TEST(ExecutorTest, should_return_facing_E_given_command_is_L_and_facing_is_S)
    {
        // given
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0, 'S'}));

        // when
        executor->Execute("L");

        // then
        const Pose target({0,0, 'E'});
        ASSERT_EQ(target,executor->Query());
    }
    //右转指令，当朝向为东时，右转后朝向为南
    TEST(ExecutorTest, should_return_facing_S_given_command_is_R_and_facing_is_E)
    {
        // given
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0, 'E'}));

        // when
        executor->Execute("R");

        // then
        const Pose target({0,0, 'S'});
        ASSERT_EQ(target,executor->Query());
    }
    
    //右转指令，当朝向为南时，右转后朝向为西
    TEST(ExecutorTest, should_return_facing_W_given_command_is_R_and_facing_is_S)
    {
        // given
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0, 'S'}));

        // when
        executor->Execute("R");

        // then
        const Pose target({0,0, 'W'});
        ASSERT_EQ(target,executor->Query());
    }
     
    //右转指令，当朝向为西时，右转后朝向为北
    TEST(ExecutorTest, should_return_facing_N_given_command_is_R_and_facing_is_W)
    {
        // given
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0, 'W'}));

        // when
        executor->Execute("R");

        // then
        const Pose target({0,0, 'N'});
        ASSERT_EQ(target,executor->Query());
    }
    //右转指令，当朝向为北时，右转后朝向为东    
    TEST(ExecutorTest, should_return_facing_E_given_command_is_R_and_facing_is_N)
    {
        // given
        std::unique_ptr<Executor> executor(Executor::NewExecutor({0,0, 'N'}));

        // when
        executor->Execute("R");

        // then
        const Pose target({0,0, 'E'});
        ASSERT_EQ(target,executor->Query());
    }
    


}
