#include <testfw.h>
#include <mock_calc.h>

TEST(mockCalcTest, without_mock)
{
    // Arrange
    int result = -1; // [状態] - 出力先を -1 で初期化する。

    // Pre-Assert

    // Act
    int rc = calc_handler(CALC_KIND_ADD, 8, 2, &result); // [手順] - 8 と 2 の加算を要求する。

    // Assert
    EXPECT_EQ(0, rc);      // [確認_正常系] - 戻り値が 0 であること。
    EXPECT_EQ(-1, result); // [確認_正常系] - 出力先が変わらないこと。
}

TEST(mockCalcTest, with_default_action)
{
    // Arrange
    NiceMock<Mock_calc> mock; // [状態] - Mock_calc を登録する。
    int result = -1;          // [状態] - 出力先を -1 で初期化する。

    // Pre-Assert

    // Act
    int rc = calc_handler(CALC_KIND_ADD, 8, 2, &result); // [手順] - 8 と 2 の加算を要求する。

    // Assert
    EXPECT_EQ(CALC_OK, rc); // [確認_正常系] - 戻り値が CALC_OK であること。
    EXPECT_EQ(-1, result);  // [確認_正常系] - 出力先が変わらないこと。
}

TEST(mockCalcTest, overrides_result)
{
    // Arrange
    NiceMock<Mock_calc> mock; // [状態] - Mock_calc を登録する。
    int result = -1;          // [状態] - 出力先を -1 で初期化する。

    // Pre-Assert
    // [Pre-Assert確認_正常系] - 加算の指定と 8 と 2、指定した出力先で 1 回呼ばれること。
    // [Pre-Assert手順] - CALC_ERR_UNKNOWN を返す。
    EXPECT_CALL(mock, calc_handler(CALC_KIND_ADD, 8, 2, &result)).WillOnce(Return(CALC_ERR_UNKNOWN));

    // Act
    int rc = calc_handler(CALC_KIND_ADD, 8, 2, &result); // [手順] - 8 と 2 の加算を要求する。

    // Assert
    EXPECT_EQ(CALC_ERR_UNKNOWN, rc); // [確認_正常系] - 戻り値が CALC_ERR_UNKNOWN であること。
    EXPECT_EQ(-1, result);           // [確認_正常系] - 出力先が変わらないこと。
}
