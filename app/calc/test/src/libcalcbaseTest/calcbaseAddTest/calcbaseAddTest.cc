#include <testfw.h>
#include <climits>
#include <mock_stdio.h>
#include <calcbase/calcbase_spec.h>

class calcbaseAddTest : public Test
{
};

// calcbase_add(1, 2) が 3 を返すことの確認
TEST_F(calcbaseAddTest, test_1_add_2)
{
    // Arrange
    int result;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_add(1, 2, &result); // [手順] - 1 と 2 を指定して calcbase_add() を呼び出す。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - calcbase_add() の戻り値が CALC_OK であること。
    EXPECT_EQ(3, result);           // [確認_正常系] - result が 3 であること。
}

// calcbase_add(2, 1) が 3 を返すことの確認
TEST_F(calcbaseAddTest, test_2_add_1)
{
    // Arrange
    int result;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_add(2, 1, &result); // [手順] - 2 と 1 を指定して calcbase_add() を呼び出す。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - calcbase_add() の戻り値が CALC_OK であること。
    EXPECT_EQ(3, result);           // [確認_正常系] - result が 3 であること。
}

// result が NULL のとき calcbase_add が CALC_ERR_INVALID_ARGUMENT を返すことの確認
TEST_F(calcbaseAddTest, test_null_result)
{
    // Arrange
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret =
        calcbase_add(1, 2, nullptr); // [手順] - 1 と 2、出力先に nullptr を指定して calcbase_add() を呼び出す。

    // Assert
    // [確認_異常系] - calcbase_add() の戻り値が CALC_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CALC_ERR_INVALID_ARGUMENT, actual_ret);
}

// 範囲外の正の和を加算前に拒否し出力を変更しないことの確認
TEST_F(calcbaseAddTest, positive_overflow)
{
    // Arrange
    int result = 123;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_add(INT_MAX, 1, &result); // [手順] - 範囲外となる加算を要求する。

    // Assert
    EXPECT_EQ(CALC_ERR_INVALID_ARGUMENT, actual_ret); // [確認_異常系] - 引数エラーを返すこと。
    EXPECT_EQ(123, result);                           // [確認_異常系] - 出力値が変わらないこと。
}

// 範囲外の負の和を加算前に拒否し出力を変更しないことの確認
TEST_F(calcbaseAddTest, negative_overflow)
{
    // Arrange
    int result = 123;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_add(INT_MIN, -1, &result); // [手順] - 範囲外となる加算を要求する。

    // Assert
    EXPECT_EQ(CALC_ERR_INVALID_ARGUMENT, actual_ret); // [確認_異常系] - 引数エラーを返すこと。
    EXPECT_EQ(123, result);                           // [確認_異常系] - 出力値が変わらないこと。
}

// INT_MAX ちょうどになる加算が成功することの確認
TEST_F(calcbaseAddTest, max_boundary)
{
    // Arrange
    int result = 0;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_add(INT_MAX - 1, 1, &result); // [手順] - 結果が INT_MAX となる加算を要求する。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - 加算に成功すること。
    EXPECT_EQ(INT_MAX, result);     // [確認_正常系] - result が INT_MAX であること。
}

// INT_MIN ちょうどになる加算が成功することの確認
TEST_F(calcbaseAddTest, min_boundary)
{
    // Arrange
    int result = 0;
    int actual_ret;

    // Pre-Assert

    // Act
    actual_ret = calcbase_add(INT_MIN + 1, -1, &result); // [手順] - 結果が INT_MIN となる加算を要求する。

    // Assert
    EXPECT_EQ(CALC_OK, actual_ret); // [確認_正常系] - 加算に成功すること。
    EXPECT_EQ(INT_MIN, result);     // [確認_正常系] - result が INT_MIN であること。
}
