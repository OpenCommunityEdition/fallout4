#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141a99340
// hkxAttributeGroup::getBoolValue   hkxattributegroup.cpp:24
namespace f4m_141a99350 {
struct MessageBuilder_141a99a30;

struct AttributeGroup_141a99350;

struct BoolAttribute_141a99350 {
    uint64_t unk00; 
    uint64_t unk08; 
    bool* value; 
};

struct IntegerAttribute_141a99350 {
    uint64_t unk00; 
    uint64_t unk08; 
    int* value; 
};

BoolAttribute_141a99350* hkxAttributeGroup_findBoolAttributeByName(AttributeGroup_141a99350* group, const char* name);
IntegerAttribute_141a99350* hkxAttributeGroup_findIntAttributeByName(AttributeGroup_141a99350* group, const char* name);
void hkErrStream_ctor(MessageBuilder_141a99a30*, char*, uint32_t);
void* hkOstream_op_shift_left(void*, const char*);
MessageBuilder_141a99a30* hkOstream_op_shift_left_2(MessageBuilder_141a99a30*, void*);
void hkError_messageWarning(uint32_t, const char*, const char*, uint32_t);
void hkErrStream_dtor(MessageBuilder_141a99a30*);

int* hkxAttributeGroup_getBoolValue(AttributeGroup_141a99350* group, int* status, const char* name, bool reportError, bool* result)
{
    BoolAttribute_141a99350* boolAttribute = hkxAttributeGroup_findBoolAttributeByName(group, name);
    if (boolAttribute != 0)
    {
        bool* boolValue = boolAttribute->value;
        *status = 0;
        *result = *boolValue;
        return status;
    }

    IntegerAttribute_141a99350* intAttribute = hkxAttributeGroup_findIntAttributeByName(group, name);
    if (intAttribute != 0)
    {
        int* intValue = intAttribute->value;
        *status = 0;
        *result = *intValue != 0;
        return status;
    }

    if (reportError)
    {
        char message[0x20];
        char textBuffer[0x200];
        hkErrStream_ctor(reinterpret_cast<MessageBuilder_141a99a30*>(message), textBuffer, 0x200);
        char* text = reinterpret_cast<char*>(hkOstream_op_shift_left(message, "Bool attribute "));
        text = reinterpret_cast<char*>(hkOstream_op_shift_left(text, name));
        text = reinterpret_cast<char*>(hkOstream_op_shift_left(text, " not found in "));
        text = reinterpret_cast<char*>(hkOstream_op_shift_left_2(reinterpret_cast<MessageBuilder_141a99a30*>(text), group));
        text = reinterpret_cast<char*>(hkOstream_op_shift_left(text, " attribute group"));
        hkError_messageWarning(0xabbaab81, reinterpret_cast<const char*>(textBuffer), "Attributes\\hkxAttributeGroup.cpp", 47);
        hkErrStream_dtor(reinterpret_cast<MessageBuilder_141a99a30*>(message));
    }

    *status = 1;
    return status;
}
}   // namespace f4m_141a99350

// @f4 0x141a995b0
// hkxAttributeGroup::getIntValue   hkxattributegroup.cpp:94
namespace f4m_141a995c0 {
struct hkResult {
  int m_enum;
};

// src: PC_PDB_2019 0x141a995c0
struct hkxAttributeGroup {
  void* unk00;
  void* unk08;
  void* unk10;
  hkResult getIntValue(char const* name, bool warnIfNotFound, unsigned int& intOut) const;
};

extern "C" hkResult hkxAttributeGroup_getIntValue(hkxAttributeGroup const* a_group, hkResult* a_result, char const* a_name, bool a_warn, unsigned int& a_out);

hkResult hkxAttributeGroup::getIntValue(char const* name, bool warnIfNotFound, unsigned int& intOut) const
{
  hkResult result;
  hkxAttributeGroup_getIntValue(this, &result, name, warnIfNotFound, intOut);
  return result;
}
}   // namespace f4m_141a995c0

// @f4 0x141a99a20
// hkxAttributeGroup::getMatrixValue   hkxattributegroup.cpp:183
namespace f4m_141a99a30 {
struct FoundAttribute_141a99a30
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    void* unk10;                        
};

struct MessageBuilder_141a99a30
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
};

struct LocalFrame_141a99a30
{
    MessageBuilder_141a99a30 message;   
    char buffer[0x200];                 
};

extern const char DAT_142e04d80[];
extern const char DAT_142e04cd0[];
extern const char DAT_142e04ce0[];
extern const char DAT_142e04cf8[];

FoundAttribute_141a99a30* hkxAttributeGroup_findMatrixAttributeByName(void* group, const char* name);
void hkMatrix4f_set4x4ColumnMajor(void* context, void* value);
void hkErrStream_ctor(MessageBuilder_141a99a30* builder, char* buffer, uint32_t size);
void* hkOstream_op_shift_left(void*, const char*);
MessageBuilder_141a99a30* hkOstream_op_shift_left_2(MessageBuilder_141a99a30* builder, void* group);
void hkError_messageWarning(uint32_t code, const char* message, const char* file, uint32_t line);
void hkErrStream_dtor(MessageBuilder_141a99a30* builder);

int* hkxAttributeGroup_getMatrixValue(void* group, int* result, const char* name, bool warn, void* context)
{
    FoundAttribute_141a99a30* found = hkxAttributeGroup_findMatrixAttributeByName(group, name);
    if (found != 0)
    {
        hkMatrix4f_set4x4ColumnMajor(context, found->unk10);
        *result = 0;
    }
    else
    {
        if (warn)
        {
            LocalFrame_141a99a30 frame;
            hkErrStream_ctor(&frame.message, frame.buffer, 0x200);

            MessageBuilder_141a99a30* builder = reinterpret_cast<MessageBuilder_141a99a30*>(hkOstream_op_shift_left(&frame.message, DAT_142e04d80));
            builder = reinterpret_cast<MessageBuilder_141a99a30*>(hkOstream_op_shift_left(builder, name));
            builder = reinterpret_cast<MessageBuilder_141a99a30*>(hkOstream_op_shift_left(builder, DAT_142e04cd0));
            builder = hkOstream_op_shift_left_2(builder, group);
            reinterpret_cast<MessageBuilder_141a99a30*>(hkOstream_op_shift_left(builder, DAT_142e04ce0));

            hkError_messageWarning(0xabbaab81, frame.buffer, DAT_142e04cf8, 0xc1);
            hkErrStream_dtor(&frame.message);
        }
        *result = 1;
    }
    return result;
}
}   // namespace f4m_141a99a30

// @f4 0x141a99c20
// hkxAttributeGroup::findAttributeIndexByName   hkxattributegroup.cpp:200
namespace f4m_141a99c30 {
extern uint64_t hkString_strCasecmp(uint64_t, uint64_t);

int hkxAttributeGroup_findAttributeIndexByName(int64_t argument1,uint64_t argument2)
{
  int value1;
  int value2;
  int64_t value3;

  value2 = 0;
  if (0 < *(int *)(argument1 + 0x10)) {
    value3 = 0;
    do {
      value1 = (int)hkString_strCasecmp((uint64_t)(*(uint64_t *)(value3 + *(int64_t *)(argument1 + 8)) & 0xfffffffffffffffe), (uint64_t)(argument2));
      if (value1 == 0) {
        return value2;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x10;
    } while (value2 < *(int *)(argument1 + 0x10));
  }
  return -1;
}
}   // namespace f4m_141a99c30
