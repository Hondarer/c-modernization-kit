#include <cplat/base/result.h>
#include <struct_meta/access/access.h>
#include <testfw.h>

#include "test_descriptors.h"

// 構造体記述子から指定した名前のフィールドを検索できることの確認
TEST(accessTest, finds_field_by_name)
{
    // Arrange
    const struct_meta_field *first = nullptr;
    const struct_meta_field *second = nullptr;

    // Pre-Assert

    // Act
    int actual_ret_first = struct_meta_descriptor_find_field(
        &kFieldsDescriptor, "first",
        &first); // [手順] - 先頭のフィールド名を指定して struct_meta_descriptor_find_field() を呼び出す。
    int actual_ret_second = struct_meta_descriptor_find_field(
        &kFieldsDescriptor, "second",
        &second); // [手順] - 末尾のフィールド名を指定して struct_meta_descriptor_find_field() を呼び出す。

    // Assert
    // [確認_正常系] - "first" を検索した struct_meta_descriptor_find_field() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, actual_ret_first);
    EXPECT_EQ(&kFields[0], first); // [確認_正常系] - first が &kFields[0] と一致すること。
    // [確認_正常系] - "second" を検索した struct_meta_descriptor_find_field() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, actual_ret_second);
    EXPECT_EQ(&kFields[1], second); // [確認_正常系] - second が &kFields[1] と一致すること。
}

// 存在しないフィールド名を検索した場合に CPLAT_ERR_NOT_FOUND が返り、出力先が NULL になることの確認
TEST(accessTest, returns_not_found_for_unknown_field)
{
    // Arrange
    const struct_meta_field *field = reinterpret_cast<const struct_meta_field *>(1);

    // Pre-Assert

    // Act
    int actual_ret = struct_meta_descriptor_find_field(
        &kFieldsDescriptor, "unknown",
        &field); // [手順] - 存在しないフィールド名を指定して struct_meta_descriptor_find_field() を呼び出す。

    // Assert
    // [確認_正常系] - struct_meta_descriptor_find_field() の戻り値が CPLAT_ERR_NOT_FOUND であること。
    EXPECT_EQ(CPLAT_ERR_NOT_FOUND, actual_ret);
    EXPECT_EQ(nullptr, field); // [確認_正常系] - field が nullptr であること。
}

// フィールド検索関数に NULL の記述子、名前、出力先を渡した場合に不正引数エラーとなることの確認
TEST(accessTest, rejects_invalid_arguments_for_find_field)
{
    // Arrange
    const struct_meta_field *field = nullptr;

    // Pre-Assert

    // Act
    int descriptor_ret = struct_meta_descriptor_find_field(
        nullptr, "first",
        &field); // [手順] - nullptr の記述子を指定して struct_meta_descriptor_find_field() を呼び出す。
    int name_ret = struct_meta_descriptor_find_field(
        &kFieldsDescriptor, nullptr,
        &field); // [手順] - nullptr のフィールド名を指定して struct_meta_descriptor_find_field() を呼び出す。
    int output_ret = struct_meta_descriptor_find_field(
        &kFieldsDescriptor, "first",
        nullptr); // [手順] - nullptr の出力先を指定して struct_meta_descriptor_find_field() を呼び出す。

    // Assert
    // [確認_異常系] - nullptr の記述子に対する struct_meta_descriptor_find_field() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, descriptor_ret);
    // [確認_異常系] - nullptr のフィールド名に対する struct_meta_descriptor_find_field() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, name_ret);
    // [確認_異常系] - nullptr の出力先に対する struct_meta_descriptor_find_field() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, output_ret);
}

// 構造体記述子から指定したキーの属性 (値あり・値なし) を検索できることの確認
TEST(accessTest, finds_descriptor_attributes)
{
    // Arrange
    const struct_meta_attribute *version = nullptr;
    const struct_meta_attribute *flag = nullptr;

    // Pre-Assert

    // Act
    int version_ret = struct_meta_descriptor_find_attribute(
        &kDescriptor, "schema.version",
        &version); // [手順] - 値ありの構造体属性を指定して struct_meta_descriptor_find_attribute() を呼び出す。
    int flag_ret = struct_meta_descriptor_find_attribute(
        &kDescriptor, "sample.flag",
        &flag); // [手順] - 値なしの構造体属性を指定して struct_meta_descriptor_find_attribute() を呼び出す。

    // Assert
    // [確認_正常系] - "schema.version" を検索した struct_meta_descriptor_find_attribute() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, version_ret);
    ASSERT_NE(nullptr, version);       // [確認_正常系] - version が nullptr 以外であること。
    EXPECT_STREQ("1", version->value); // [確認_正常系] - version->value が "1" であること。
    // [確認_正常系] - "sample.flag" を検索した struct_meta_descriptor_find_attribute() の戻り値が CPLAT_OK であること。
    ASSERT_EQ(CPLAT_OK, flag_ret);
    ASSERT_NE(nullptr, flag);        // [確認_正常系] - flag が nullptr 以外であること。
    EXPECT_EQ(nullptr, flag->value); // [確認_正常系] - flag->value が nullptr であること。
}

// 存在しない属性キーを検索した場合に CPLAT_ERR_NOT_FOUND が返り、出力先が NULL になることの確認
TEST(accessTest, returns_not_found_for_unknown_key)
{
    // Arrange
    const struct_meta_attribute *attribute = reinterpret_cast<const struct_meta_attribute *>(1);

    // Pre-Assert

    // Act
    int actual_ret = struct_meta_descriptor_find_attribute(
        &kDescriptor, "unknown",
        &attribute); // [手順] - 存在しない構造体属性を指定して struct_meta_descriptor_find_attribute() を呼び出す。

    // Assert
    // [確認_正常系] - struct_meta_descriptor_find_attribute() の戻り値が CPLAT_ERR_NOT_FOUND であること。
    EXPECT_EQ(CPLAT_ERR_NOT_FOUND, actual_ret);
    EXPECT_EQ(nullptr, attribute); // [確認_正常系] - attribute が nullptr であること。
}

// 属性検索関数に NULL の記述子、キー、出力先を渡した場合に不正引数エラーとなることの確認
TEST(accessTest, rejects_invalid_arguments)
{
    // Arrange
    const struct_meta_attribute *attribute = nullptr;

    // Pre-Assert

    // Act
    int descriptor_ret = struct_meta_descriptor_find_attribute(
        nullptr, "schema.version",
        &attribute); // [手順] - nullptr の記述子を指定して struct_meta_descriptor_find_attribute() を呼び出す。
    int key_ret = struct_meta_descriptor_find_attribute(
        &kDescriptor, nullptr,
        &attribute); // [手順] - nullptr の属性キーを指定して struct_meta_descriptor_find_attribute() を呼び出す。
    int output_ret = struct_meta_descriptor_find_attribute(
        &kDescriptor, "schema.version",
        nullptr); // [手順] - nullptr の出力先を指定して struct_meta_descriptor_find_attribute() を呼び出す。

    // Assert
    // [確認_異常系] - nullptr の記述子に対する struct_meta_descriptor_find_attribute() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, descriptor_ret);
    // [確認_異常系] - nullptr の属性キーに対する struct_meta_descriptor_find_attribute() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, key_ret);
    // [確認_異常系] - nullptr の出力先に対する struct_meta_descriptor_find_attribute() の戻り値が CPLAT_ERR_INVALID_ARGUMENT であること。
    EXPECT_EQ(CPLAT_ERR_INVALID_ARGUMENT, output_ret);
}
