#ifndef STRUCT_META_TEST_DESCRIPTORS_H
#define STRUCT_META_TEST_DESCRIPTORS_H

#include <struct_meta/meta/meta.h>

namespace
{
struct Sample
{
    int value;
};

const struct_meta_attribute kAttributes[] = {{"schema.version", "1"}, {"sample.flag", nullptr}};
const struct_meta_descriptor kDescriptor = {"Sample", sizeof(Sample), nullptr, 0, "サンプルです。", kAttributes, 2};

struct Fields
{
    int first;
    unsigned int second;
};

const struct_meta_field kFields[] = {
    {"first", STRUCT_META_FIELD_SIGNED_INTEGER, 0, offsetof(Fields, first), sizeof(int), 1, 0, nullptr, nullptr,
     nullptr, 0},
    {"second", STRUCT_META_FIELD_UNSIGNED_INTEGER, 0, offsetof(Fields, second), sizeof(unsigned int), 1, 0, nullptr,
     nullptr, nullptr, 0},
};
const struct_meta_descriptor kFieldsDescriptor = {"Fields", sizeof(Fields), kFields, 2, nullptr, nullptr, 0};
} // namespace

#endif
