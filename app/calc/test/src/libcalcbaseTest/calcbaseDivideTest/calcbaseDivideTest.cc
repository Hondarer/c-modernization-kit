#include <testfw.h>
#include <climits>
#include <mock_stdio.h>
#include <calcbase/calcbase_spec.h>

class calcbaseDivideTest : public Test
{
};

// calcbase_divide(20, 4) が 5 を返すことの確認
TEST_F(calcbaseDivideTest, test_20_divide_4)
{
    // Arrange
    int result;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_divide(20, 4, &result); // [手順] - 20 と 4 を指定して calcbase_divide() を呼び出す。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - calcbase_divide() の戻り値が CALC_OK であること。
    EXPECT_EQ(5, result);           // [確認_正常系] - result が 5 であること。
}

// calcbase_divide(10, 3) が整数除算の 3 を返すことの確認
TEST_F(calcbaseDivideTest, test_10_divide_3)
{
    // Arrange
    int result;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_divide(10, 3, &result); // [手順] - 10 と 3 を指定して calcbase_divide() を呼び出す。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - calcbase_divide() の戻り値が CALC_OK であること。
    EXPECT_EQ(3, result);           // [確認_正常系] - result が 3 であること。
}

// ゼロ除算時に calcbase_divide が CALC_ERR_INVALID_ARGUMENT を返すことの確認
TEST_F(calcbaseDivideTest, test_divide_by_zero)
{
    // Arrange
    int result;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret =
        calcbase_divide(10, 0, &result); // [手順] - ゼロ除算となる 10 と 0 を指定して calcbase_divide() を呼び出す。

    // Assert
    // [確認_異常系] - calcbase_divide() の戻り値が CALC_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CALC_ERR_INVALID_ARGUMENT, actual_ret);
}

// calcbase_divide(-12, 4) が -3 を返すことの確認
TEST_F(calcbaseDivideTest, test_negative_divide)
{
    // Arrange
    int result;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_divide(-12, 4, &result); // [手順] - -12 と 4 を指定して calcbase_divide() を呼び出す。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - calcbase_divide() の戻り値が CALC_OK であること。
    EXPECT_EQ(-3, result);          // [確認_正常系] - result が -3 であること。
}

// result が NULL のとき calcbase_divide が CALC_ERR_INVALID_ARGUMENT を返すことの確認
TEST_F(calcbaseDivideTest, test_null_result)
{
    // Arrange
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret =
        calcbase_divide(20, 4, nullptr); // [手順] - 20 と 4、出力先に nullptr を指定して calcbase_divide() を呼び出す。

    // Assert
    // [確認_異常系] - calcbase_divide() の戻り値が CALC_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CALC_ERR_INVALID_ARGUMENT, actual_ret);
}

// INT_MIN を -1 で除算する場合に拒否し出力を変更しないことの確認
TEST_F(calcbaseDivideTest, min_divide_by_minus_one)
{
    // Arrange
    int result = 123;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret =
        calcbase_divide(INT_MIN, -1, &result); // [手順] - INT_MIN と -1 を指定して calcbase_divide() を呼び出す。

    // Assert
    EXPECT_EQ(CALC_ERR_INVALID_ARGUMENT, actual_ret); // [確認_異常系] - 引数エラーを返すこと。
    EXPECT_EQ(123, result);                           // [確認_異常系] - 出力値が変わらないこと。
}

// INT_MIN + 1 を -1 で除算した場合に INT_MAX を返すことの確認
TEST_F(calcbaseDivideTest, min_plus_one_divide_by_minus_one)
{
    // Arrange
    int result = 0;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_divide(INT_MIN + 1, -1, &result); // [手順] - 結果が INT_MAX となる除算を要求する。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - 除算に成功すること。
    EXPECT_EQ(INT_MAX, result);     // [確認_正常系] - result が INT_MAX であること。
}

// INT_MIN を 1 で除算した場合に INT_MIN を返すことの確認
TEST_F(calcbaseDivideTest, min_divide_by_one)
{
    // Arrange
    int result = 0;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_divide(INT_MIN, 1, &result); // [手順] - 結果が INT_MIN となる除算を要求する。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - 除算に成功すること。
    EXPECT_EQ(INT_MIN, result);     // [確認_正常系] - result が INT_MIN であること。
}
