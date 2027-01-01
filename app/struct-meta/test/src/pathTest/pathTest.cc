#include <cplat/base/result.h>
#include <struct_meta/access/access.h>
#include <testfw.h>

#include "test_descriptors.h"

#include <cstring>

// フィールドの出力を省略してもパスから値へ到達できることの確認
TEST(pathTest, path_resolves_without_field_output)
{
    // Arrange
    Fields instance = {7, 8};
    void *mutable_value = nullptr;
    const void *const_value = nullptr;

    // Pre-Assert

    // Act
    int mutable_ret = struct_meta_path_resolve(&kFieldsDescriptor, &instance, "first", nullptr,
                                               &mutable_value); // [手順] - 変更可能版でフィールド出力を省略する。
    int const_ret = struct_meta_path_resolve_const(&kFieldsDescriptor, &instance, "second", nullptr,
                                                   &const_value); // [手順] - const 版でフィールド出力を省略する。

    // Assert
    EXPECT_EQ(CPLAT_OK, mutable_ret);          // [確認_正常系] - 変更可能版が成功すること。
    EXPECT_EQ(CPLAT_OK, const_ret);            // [確認_正常系] - const 版が成功すること。
    EXPECT_EQ(&instance.first, mutable_value); // [確認_正常系] - 変更可能な値のアドレスが一致すること。
    EXPECT_EQ(&instance.second, const_value);  // [確認_正常系] - const 値のアドレスが一致すること。
}

// float/double の大小両方の幅不一致を直下、配列、ネストで拒否することの確認
TEST(pathTest, rejects_mismatched_floating_widths)
{
    // Arrange
    const struct_meta_field_kind kinds[] = {STRUCT_META_FIELD_FLOAT, STRUCT_META_FIELD_DOUBLE};
    const size_t widths[] = {sizeof(float), sizeof(double)};
    unsigned char storage[128];
    memset(storage, 0x5a, sizeof(storage));

    // Pre-Assert

    for (size_t type = 0; type < 2U; type++)
    {
        for (size_t delta = 0; delta < 2U; delta++)
        {
            for (size_t count = 1; count <= 2U; count++)
            {
                for (size_t nested = 0; nested < 2U; nested++)
                {
                    // Arrange
                    const size_t bad_widths[] = {widths[type] - 1U, widths[type] + 1U};
                    const struct_meta_field field = {"value", kinds[type], 0,       0, bad_widths[delta], count, 0,
                                                     nullptr, nullptr,     nullptr, 0};
                    const struct_meta_descriptor child = {"Child", 32, &field, 1, nullptr, nullptr, 0};
                    const struct_meta_field parent_field = {
                        "nested", STRUCT_META_FIELD_STRUCT, 0, 0, 32, 1, 0, &child, nullptr, nullptr, 0};
                    const struct_meta_descriptor descriptors[] = {
                        child, {"Parent", sizeof(storage), &parent_field, 1, nullptr, nullptr, 0}};
                    const struct_meta_descriptor *descriptor = &descriptors[nested];
                    const struct_meta_field *found = nullptr;
                    const void *value = nullptr;
                    void *mutable_value = nullptr;
                    const char *paths[] = {"value[0]", "nested.value[0]"};

                    // Pre-Assert

                    // Act
                    // [手順] - 不正幅の共通検証と const 版、可変版のパス解決を行う (各 16 回)。
                    int validation_ret = struct_meta_descriptor_validate(descriptor);
                    int ret = struct_meta_path_resolve_const(descriptor, storage, paths[nested], &found, &value);
                    int mutable_ret =
                        struct_meta_path_resolve(descriptor, storage, paths[nested], &found, &mutable_value);

                    // Assert
                    // [確認_異常系 回数=2*2*2*2] - 共通の検証で幅不一致を拒否すること (16 件)。
                    EXPECT_EQ(CPLAT_ERR_CORRUPT_DESCRIPTOR, validation_ret);
                    // [確認_異常系 回数=2*2*2*2] - const 版が不正幅を拒否すること (16 件)。
                    EXPECT_EQ(CPLAT_ERR_CORRUPT_DESCRIPTOR, ret);
                    // [確認_異常系 回数=2*2*2*2] - 可変版が不正幅を拒否すること (16 件)。
                    EXPECT_EQ(CPLAT_ERR_CORRUPT_DESCRIPTOR, mutable_ret);
                    EXPECT_EQ(nullptr, value); // [確認_異常系 回数=2*2*2*2] - 値のアドレスを返さないこと (16 件)。
                    // [確認_異常系 回数=2*2*2*2] - 可変値のアドレスを返さないこと (16 件)。
                    EXPECT_EQ(nullptr, mutable_value);
                }
            }
        }
    }
}

// 正しい幅の float と double を処理できることの確認
TEST(pathTest, accepts_matching_floating_widths)
{
    // Arrange
    struct FloatingValues
    {
        float single;
        char pad[4]; /* 明示的アラインメント。0 を指定する。 */
        double wide;
    } sample = {1.5F, {}, 2.5};
    const struct_meta_field fields[] = {
        {"single", STRUCT_META_FIELD_FLOAT, 0, offsetof(FloatingValues, single), sizeof(float), 1, 0, nullptr, nullptr,
         nullptr, 0},
        {"wide", STRUCT_META_FIELD_DOUBLE, 0, offsetof(FloatingValues, wide), sizeof(double), 1, 0, nullptr, nullptr,
         nullptr, 0},
    };
    const struct_meta_descriptor descriptor = {"FloatingValues", sizeof(sample), fields, 2, nullptr, nullptr, 0};
    const void *single = nullptr;
    void *wide = nullptr;

    // Pre-Assert

    // Act
    int validation_ret = struct_meta_descriptor_validate(&descriptor); // [手順] - 正しい幅を検証する。

    // [手順] - const 版で float のアドレスを取得する。
    int single_ret = struct_meta_path_resolve_const(&descriptor, &sample, "single", nullptr, &single);

    // [手順] - 可変版で double のアドレスを取得する。
    int wide_ret = struct_meta_path_resolve(&descriptor, &sample, "wide", nullptr, &wide);

    // Assert
    EXPECT_EQ(CPLAT_OK, validation_ret); // [確認_正常系] - 共通検証に成功すること。
    EXPECT_EQ(CPLAT_OK, single_ret);     // [確認_正常系] - float のパス解決に成功すること。
    EXPECT_EQ(CPLAT_OK, wide_ret);       // [確認_正常系] - double のパス解決に成功すること。
    EXPECT_EQ(&sample.single, single);   // [確認_正常系] - float のアドレスが一致すること。
    EXPECT_EQ(&sample.wide, wide);       // [確認_正常系] - double のアドレスが一致すること。
}
