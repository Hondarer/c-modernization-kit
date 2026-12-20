#include <testfw.h>
#include <mock_calcbase.h>

TEST(mockCalcbaseTest, without_mock)
{
    // Arrange
    int result = -1; // [状態] - 出力先を -1 で初期化する。

    // Pre-Assert

    // Act
    int rc = calcbase_add(8, 2, &result);        // [手順] - 8 と 2 の加算を要求する。
    int sub = calcbase_subtract(8, 2, &result);  // [手順] - 同じ出力先で減算を要求する。
    int mul = calcbase_multiply(8, 2, &result);  // [手順] - 同じ出力先で乗算を要求する。
    int div_rc = calcbase_divide(8, 2, &result); // [手順] - 同じ出力先で除算を要求する。

    // Assert
    EXPECT_EQ(0, rc);      // [確認_正常系] - 戻り値が 0 であること。
    EXPECT_EQ(0, sub);     // [確認_正常系] - 減算が 0 を返すこと。
    EXPECT_EQ(0, mul);     // [確認_正常系] - 乗算が 0 を返すこと。
    EXPECT_EQ(0, div_rc);  // [確認_正常系] - 除算が 0 を返すこと。
    EXPECT_EQ(-1, result); // [確認_正常系] - 出力先が変わらないこと。
}

TEST(mockCalcbaseTest, with_default_action)
{
    // Arrange
    NiceMock<Mock_calcbase> mock; // [状態] - Mock_calcbase を登録する。
    int result = -1;              // [状態] - 出力先を -1 で初期化する。

    // Pre-Assert

    // Act
    int rc = calcbase_add(8, 2, &result);        // [手順] - 8 と 2 の加算を要求する。
    int sub = calcbase_subtract(8, 2, &result);  // [手順] - 同じ出力先で減算を要求する。
    int mul = calcbase_multiply(8, 2, &result);  // [手順] - 同じ出力先で乗算を要求する。
    int div_rc = calcbase_divide(8, 2, &result); // [手順] - 同じ出力先で除算を要求する。

    // Assert
    EXPECT_EQ(CALC_OK, rc);     // [確認_正常系] - 戻り値が CALC_OK であること。
    EXPECT_EQ(CALC_OK, sub);    // [確認_正常系] - 減算が CALC_OK を返すこと。
    EXPECT_EQ(CALC_OK, mul);    // [確認_正常系] - 乗算が CALC_OK を返すこと。
    EXPECT_EQ(CALC_OK, div_rc); // [確認_正常系] - 除算が CALC_OK を返すこと。
    EXPECT_EQ(10, result);      // [確認_正常系] - 加算結果が残ること。
}

TEST(mockCalcbaseTest, overrides_result)
{
    // Arrange
    NiceMock<Mock_calcbase> mock; // [状態] - Mock_calcbase を登録する。
    int result = -1;              // [状態] - 出力先を -1 で初期化する。

    // Pre-Assert
    // [Pre-Assert確認_正常系] - 8 と 2、指定した出力先で 1 回呼ばれること。
    // [Pre-Assert手順] - CALC_ERR_UNKNOWN を返す。
    EXPECT_CALL(mock, calcbase_add(8, 2, &result)).WillOnce(Return(CALC_ERR_UNKNOWN));

    // Act
    int rc = calcbase_add(8, 2, &result); // [手順] - 8 と 2 の加算を要求する。

    // Assert
    EXPECT_EQ(CALC_ERR_UNKNOWN, rc); // [確認_正常系] - 戻り値が CALC_ERR_UNKNOWN であること。
    EXPECT_EQ(-1, result);           // [確認_正常系] - 出力先が変わらないこと。
}
