#include <testfw.h>
#include <subfolder-sample.h>
#include <string.h>
#include <errno.h>

class subfolder_sampleATest : public Test
{
};

// func_a() が 1 を返すことの確認
TEST_F(subfolder_sampleATest, test_func_a)
{
    // Arrange

    // Pre-Assert

    // Act
    int actual_ret = func_a(); // [手順] - func_a() を呼び出す。

    // Assert
    EXPECT_EQ(1, actual_ret); // [確認_正常系] - func_a() の戻り値が 1 であること。
}
