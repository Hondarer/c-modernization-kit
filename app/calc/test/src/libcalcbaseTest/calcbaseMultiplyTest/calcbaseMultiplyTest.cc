#include <testfw.h>
#include <climits>
#include <mock_stdio.h>
#include <calcbase/calcbase_spec.h>

class calcbaseMultiplyTest : public Test
{
};

// calcbase_multiply(5, 4) が 20 を返すことの確認
TEST_F(calcbaseMultiplyTest, test_5_multiply_4)
{
    // Arrange
    int result;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_multiply(5, 4, &result); // [手順] - 5 と 4 を指定して calcbase_multiply() を呼び出す。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - calcbase_multiply() の戻り値が CALC_OK であること。
    EXPECT_EQ(20, result);          // [確認_正常系] - result が 20 であること。
}

// calcbase_multiply(3, 0) が 0 を返すことの確認
TEST_F(calcbaseMultiplyTest, test_3_multiply_0)
{
    // Arrange
    int result;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_multiply(3, 0, &result); // [手順] - 3 と 0 を指定して calcbase_multiply() を呼び出す。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - calcbase_multiply() の戻り値が CALC_OK であること。
    EXPECT_EQ(0, result);           // [確認_正常系] - result が 0 であること。
}

// calcbase_multiply(-3, 4) が -12 を返すことの確認
TEST_F(calcbaseMultiplyTest, test_negative_multiply)
{
    // Arrange
    int result;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_multiply(-3, 4, &result); // [手順] - -3 と 4 を指定して calcbase_multiply() を呼び出す。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - calcbase_multiply() の戻り値が CALC_OK であること。
    EXPECT_EQ(-12, result);         // [確認_正常系] - result が -12 であること。
}

// result が NULL のとき calcbase_multiply が CALC_ERR_INVALID_ARGUMENT を返すことの確認
TEST_F(calcbaseMultiplyTest, test_null_result)
{
    // Arrange
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_multiply(
        5, 4, nullptr); // [手順] - 5 と 4、出力先に nullptr を指定して calcbase_multiply() を呼び出す。

    // Assert
    // [確認_異常系] - calcbase_multiply() の戻り値が CALC_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CALC_ERR_INVALID_ARGUMENT, actual_ret);
}

// 正同士の積が範囲外となる場合に拒否し出力を変更しないことの確認
TEST_F(calcbaseMultiplyTest, positive_positive_overflow)
{
    // Arrange
    int result = 123;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_multiply(INT_MAX, 2, &result); // [手順] - 範囲外となる正同士の乗算を要求する。

    // Assert
    EXPECT_EQ(CALC_ERR_INVALID_ARGUMENT, actual_ret); // [確認_異常系] - 引数エラーを返すこと。
    EXPECT_EQ(123, result);                           // [確認_異常系] - 出力値が変わらないこと。
}

// 正と負の積が範囲外となる場合に拒否し出力を変更しないことの確認
TEST_F(calcbaseMultiplyTest, positive_negative_overflow)
{
    // Arrange
    int result = 123;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_multiply(2, INT_MIN, &result); // [手順] - 範囲外となる正と負の乗算を要求する。

    // Assert
    EXPECT_EQ(CALC_ERR_INVALID_ARGUMENT, actual_ret); // [確認_異常系] - 引数エラーを返すこと。
    EXPECT_EQ(123, result);                           // [確認_異常系] - 出力値が変わらないこと。
}

// 負と正の積が範囲外となる場合に拒否し出力を変更しないことの確認
TEST_F(calcbaseMultiplyTest, negative_positive_overflow)
{
    // Arrange
    int result = 123;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_multiply(INT_MIN, 2, &result); // [手順] - 範囲外となる負と正の乗算を要求する。

    // Assert
    EXPECT_EQ(CALC_ERR_INVALID_ARGUMENT, actual_ret); // [確認_異常系] - 引数エラーを返すこと。
    EXPECT_EQ(123, result);                           // [確認_異常系] - 出力値が変わらないこと。
}

// 負同士の積が範囲外となる場合に拒否し出力を変更しないことの確認
TEST_F(calcbaseMultiplyTest, negative_negative_overflow)
{
    // Arrange
    int result = 123;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_multiply(INT_MIN, -1, &result); // [手順] - 範囲外となる負同士の乗算を要求する。

    // Assert
    EXPECT_EQ(CALC_ERR_INVALID_ARGUMENT, actual_ret); // [確認_異常系] - 引数エラーを返すこと。
    EXPECT_EQ(123, result);                           // [確認_異常系] - 出力値が変わらないこと。
}

// INT_MAX ちょうどになる乗算が成功することの確認
TEST_F(calcbaseMultiplyTest, max_boundary)
{
    // Arrange
    int result = 0;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_multiply(INT_MAX, 1, &result); // [手順] - 結果が INT_MAX となる乗算を要求する。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - 乗算に成功すること。
    EXPECT_EQ(INT_MAX, result);     // [確認_正常系] - result が INT_MAX であること。
}

// INT_MIN ちょうどになる乗算が成功することの確認
TEST_F(calcbaseMultiplyTest, min_boundary)
{
    // Arrange
    int result = 0;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_multiply(INT_MIN, 1, &result); // [手順] - 結果が INT_MIN となる乗算を要求する。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - 乗算に成功すること。
    EXPECT_EQ(INT_MIN, result);     // [確認_正常系] - result が INT_MIN であること。
}

// 負同士の積が INT_MAX ちょうどになる乗算が成功することの確認
TEST_F(calcbaseMultiplyTest, negative_negative_max_boundary)
{
    // Arrange
    int result = 0;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_multiply(-INT_MAX, -1, &result); // [手順] - 結果が INT_MAX となる負同士の乗算を要求する。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - 乗算に成功すること。
    EXPECT_EQ(INT_MAX, result);     // [確認_正常系] - result が INT_MAX であること。
}
