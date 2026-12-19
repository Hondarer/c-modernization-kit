#include <testfw.h>

#include "sample_trace.h"

// トレース カタログの書式が引数スキーマと整合していることの確認
TEST(sampleTraceTest, catalog_is_consistent)
{
    // Arrange
    int string_key = 0;
    cplat_string_catalog_language language = CPLAT_STRING_CATALOG_LANGUAGE_NEUTRAL;

    // Pre-Assert

    // Act
    // [手順] - sample_trace_catalog() から取得したカタログを指定して cplat_string_catalog_verify() を呼び出す。
    const int actual_ret = cplat_string_catalog_verify(sample_trace_catalog(), &string_key, &language);

    // Assert
    // [確認_正常系] - cplat_string_catalog_verify() の戻り値が CPLAT_OK であること。
    EXPECT_EQ(CPLAT_OK, actual_ret);
}
