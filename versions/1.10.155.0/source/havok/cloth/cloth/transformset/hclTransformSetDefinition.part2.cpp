#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>

// @f4 0x141f8f1f0
// hclTransformSetDefinition::hclTransformSetDefinition   hcltransformsetdefinition.cpp:18
namespace f4m_141f8f200 {
// src: RTTI (??_7hclTransformSetDefinition@@6B@ at 0x142e8ec08)
extern "C" void hkStringPtr_ctor(void* string, const char* text);

class hclTransformSetDefinition {
public:
    hclTransformSetDefinition();
    virtual void UnknownVirtual();

    int32_t flags;
    uint64_t name;
    void* link;
};

hclTransformSetDefinition::hclTransformSetDefinition()
{
    flags = -65535;
    hkStringPtr_ctor(&name, "Unnamed");
    memset(&link, 0, sizeof(link));
}
}   // namespace f4m_141f8f200

// @f4 0x141f8f230
// hclTransformSetDefinition::checkTransformSetValidity   hcltransformsetdefinition.cpp:23
namespace f4m_141f8f240 {
struct hkOstream_141f8f240
{
    char reserved[0x20];
};

void hkErrStream_ctor(hkOstream_141f8f240* stream, char* buffer, int size) throw();
hkOstream_141f8f240* hkOstream_op_shift_left(hkOstream_141f8f240* stream, const char* text) throw();
hkOstream_141f8f240* hkOstream_op_shift_left_2(hkOstream_141f8f240* stream, int value) throw();
void hkError_messageWarning(uint32_t id, const char* message, const char* file, int line) throw();
void hkErrStream_dtor(hkOstream_141f8f240* stream) throw();

struct TransformInput_141f8f240
{
    char pad[0x18];
    int32_t count;                      // 0x18
};

struct hkBool
{
    char m_bool;
    hkBool(bool b) { m_bool = (char)b; }
};

struct hclTransformSetDefinition
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual hkBool hclTransformSetDefinition_checkTransformSetValidity(const TransformInput_141f8f240* input);

    char pad08[0x14];
    int32_t numTransforms;              // 0x1c
};

hkBool hclTransformSetDefinition::hclTransformSetDefinition_checkTransformSetValidity(const TransformInput_141f8f240* input)
{
    int32_t actual = input->count;
    hkBool result = true;
    if (actual != numTransforms)
    {
        char buffer[0x200];
        hkOstream_141f8f240 stream;
        hkErrStream_ctor(&stream, buffer, 0x200);
        hkOstream_op_shift_left(hkOstream_op_shift_left_2(hkOstream_op_shift_left(hkOstream_op_shift_left_2(hkOstream_op_shift_left(&stream, "Invalid number of transforms ("), actual),
                                    "). Expected "), numTransforms), " transforms.");
        hkError_messageWarning(0xc1014116, buffer, "TransformSet\\hclTransformSetDefinition.cpp", 0x1e);
        hkErrStream_dtor(&stream);
        result = false;
    }
    return result;
}
}   // namespace f4m_141f8f240
