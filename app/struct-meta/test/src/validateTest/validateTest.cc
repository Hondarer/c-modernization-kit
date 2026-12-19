#include <cplat/base/result.h>
#include <testfw.h>

#include "test_descriptors.h"

// 重複する属性キーを持つ構造体記述子の検証時に記述子破損エラーとなることの確認
TEST(validateTest, rejects_duplicate_descriptor_attributes)
{
    // Arrange
    const struct_meta_attribute duplicate_attributes[] = {{"duplicate", "1"}, {"duplicate", "2"}};
    const struct_meta_descriptor descriptor = {"Sample", sizeof(Sample), nullptr, 0, nullptr, duplicate_attributes, 2};

    // Pre-Assert

    // Act
    int actual_ret = struct_meta_descriptor_validate(
        &descriptor); // [手順] - 重複する構造体属性を持つ記述子を指定して struct_meta_descriptor_validate() を呼び出す。

    // Assert
    // [確認_異常系] - struct_meta_descriptor_validate() の戻り値が CPLAT_ERR_CORRUPT_DESCRIPTOR であること。
    EXPECT_EQ(CPLAT_ERR_CORRUPT_DESCRIPTOR, actual_ret);
}

// 検索に使う属性と整数フィールドの記述子が検証に成功することの確認
TEST(validateTest, accepts_search_descriptors)
{
    // Arrange

    // Pre-Assert

    // Act
    // [手順] - 異なるキーの属性を持つ記述子を検証する。
    int actual_ret_attributes = struct_meta_descriptor_validate(&kDescriptor);
    // [手順] - 符号付き整数と符号なし整数のフィールドを持つ記述子を検証する。
    int actual_ret_fields = struct_meta_descriptor_validate(&kFieldsDescriptor);

    // Assert
    EXPECT_EQ(CPLAT_OK, actual_ret_attributes); // [確認_正常系] - 属性の検証に成功すること。
    EXPECT_EQ(CPLAT_OK, actual_ret_fields);     // [確認_正常系] - 整数フィールドの検証に成功すること。
}

// ネストした配列の要素幅が float、double の型に合う場合だけ検証に成功することの確認
TEST(validateTest, validates_nested_floating_widths)
{
    // Arrange
    const struct_meta_field_kind kinds[] = {STRUCT_META_FIELD_FLOAT, STRUCT_META_FIELD_DOUBLE};
    const size_t widths[] = {sizeof(float), sizeof(double)};

    // Pre-Assert

    for (size_t type = 0; type < 2U; type++)
    {
        // Arrange
        struct_meta_field field = {"value", kinds[type], 0, 0, widths[type], 2, 0, nullptr, nullptr, nullptr, 0};
        const struct_meta_descriptor child = {"Child", 32, &field, 1, nullptr, nullptr, 0};
        const struct_meta_field nested = {
            "nested", STRUCT_META_FIELD_STRUCT, 0, 0, child.size, 1, 0, &child, nullptr, nullptr, 0};
        const struct_meta_descriptor parent = {"Parent", child.size, &nested, 1, nullptr, nullptr, 0};

        // Pre-Assert

        // Act
        // [手順] - float と double の配列を正しい要素幅で検証する。
        int actual_ret_valid = struct_meta_descriptor_validate(&parent);
        // [手順] - 要素幅を 1 バイト短くして親の記述子を再検証する。
        field.element_size = widths[type] - 1U;
        int actual_ret_invalid = struct_meta_descriptor_validate(&parent);

        // Assert
        // [確認_正常系 回数=2] - 正しい要素幅の配列を受け入れること。
        EXPECT_EQ(CPLAT_OK, actual_ret_valid);
        // [確認_異常系 回数=2] - 子の要素幅が不足すると親の記述子を破損と判定すること。
        EXPECT_EQ(CPLAT_ERR_CORRUPT_DESCRIPTOR, actual_ret_invalid);
    }
}
