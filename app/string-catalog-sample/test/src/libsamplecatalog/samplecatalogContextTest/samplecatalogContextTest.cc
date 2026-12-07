#include <testfw.h>

#include <cstdint>

#include <samplecatalog/samplecatalog_context.h>

// app が定義するコンテキスト引数として渡す、巡回する連番の確認
class samplecatalogContextTest : public Test
{
};

// 呼び出すたびに 1 ずつ増えることの確認
TEST_F(samplecatalogContextTest, advances_by_one_on_each_call)
{
    // Arrange
    const int32_t first = samplecatalog_next_sequence_number(); // [状態] - 基準となる 1 つ目の番号を取得する。

    // Pre-Assert

    // Act
    const int32_t second =
        samplecatalog_next_sequence_number(); // [手順] - 続けて 2 回目の samplecatalog_next_sequence_number() を呼び出す。

    // Assert
    ASSERT_GE(first, 1); // [確認_正常系] - 1 回目の samplecatalog_next_sequence_number() の戻り値が 1 以上であること。
    ASSERT_LE(
        first,
        SAMPLECATALOG_SEQUENCE_NUMBER_MAX); // [確認_正常系] - 1 回目の samplecatalog_next_sequence_number() の戻り値が SAMPLECATALOG_SEQUENCE_NUMBER_MAX 以下であること。
    const int32_t expected = (first == SAMPLECATALOG_SEQUENCE_NUMBER_MAX) ? 1 : (first + 1);
    EXPECT_EQ(
        expected,
        second); // [確認_正常系] - 2 回目の samplecatalog_next_sequence_number() の戻り値が expected と一致すること。(1 つ増えた番号になり、上限では 1 へ戻ったことの確認)
}

// 上限の回数だけ呼び出すと、同じ番号へ戻ることの確認
TEST_F(samplecatalogContextTest, wraps_around_after_the_maximum)
{
    // Arrange
    const int32_t start = samplecatalog_next_sequence_number(); // [状態] - 周期の起点となる番号を取得する。
    int32_t last = start;

    // Pre-Assert

    // Act
    for (int count = 0; count < SAMPLECATALOG_SEQUENCE_NUMBER_MAX; count++)
    {
        last =
            samplecatalog_next_sequence_number(); // [手順] - 上限の回数だけ samplecatalog_next_sequence_number() を呼び出す。
    }

    // Assert
    ASSERT_GE(start,
              1); // [確認_正常系] - 起点取得時の samplecatalog_next_sequence_number() の戻り値が 1 以上であること。
    EXPECT_EQ(
        start,
        last); // [確認_正常系] - 1 周後の samplecatalog_next_sequence_number() の戻り値が起点取得時の samplecatalog_next_sequence_number() の戻り値と一致すること。(上限の回数で 1 周し、起点と同じ番号へ戻ったことの確認)
}

// 番号が上限を超えないことの確認
TEST_F(samplecatalogContextTest, stays_within_the_range)
{
    // Arrange
    bool in_range = true;

    // Act
    for (int count = 0; count < (SAMPLECATALOG_SEQUENCE_NUMBER_MAX * 2); count++)
    {
        const int32_t value =
            samplecatalog_next_sequence_number(); // [手順] - 2 周分の回数だけ samplecatalog_next_sequence_number() を呼び出す。
        if ((value < 1) || (value > SAMPLECATALOG_SEQUENCE_NUMBER_MAX))
        {
            in_range = false;
            break;
        }
    }

    // Assert
    EXPECT_TRUE(
        in_range); // [確認_正常系] - in_range が true であること。(すべての番号が 1 から SAMPLECATALOG_SEQUENCE_NUMBER_MAX までに収まることの確認)
}
