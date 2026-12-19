#include <testfw.h>

#include "sample_messages.h"
#include "sample_metrics.h"

#include <cplat/string_catalog/string_catalog.h>

class sampleMetricsTest : public Test
{
  protected:
    // [サブ手順 名前=sampleMetricsTest.SetUp]
    void SetUp() override
    {
        cplat_string_catalog_set_language(CPLAT_STRING_CATALOG_LANGUAGE_NEUTRAL);
    }
    // [サブ手順終了]
};

// 同一の翻訳単位から 2 つ目のカタログも利用できることの確認
// [サブ手順参照 名前=sampleMetricsTest.SetUp]
TEST_F(sampleMetricsTest, second_catalog_is_consistent)
{
    // Arrange
    int string_key = 0;
    cplat_string_catalog_language language = CPLAT_STRING_CATALOG_LANGUAGE_NEUTRAL;
    int actual_ret;

    // Pre-Assert

    // Act
    // [手順] - 2 つ目のカタログ全体を指定して cplat_string_catalog_verify() を呼び出す。
    actual_ret = cplat_string_catalog_verify(sample_metrics_catalog(), &string_key, &language);

    // Assert
    // [確認_正常系] - cplat_string_catalog_verify() の戻り値が CPLAT_OK であること。(2 つ目のカタログも書式と引数スキーマが整合していることの確認)
    EXPECT_EQ(CPLAT_OK, actual_ret);
}
