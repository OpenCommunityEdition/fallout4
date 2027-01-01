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

// @f4 0x141a99b20
// hkxAttributeGroup::findBoolAttributeByName   hkxattributegroup.cpp:233
namespace f4m_141a99b30 {
extern unsigned char hkxSparselyAnimatedBoolClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findBoolAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxSparselyAnimatedBoolClass);
}
}   // namespace f4m_141a99b30

// @f4 0x141a99b40
// hkxAttributeGroup::findIntAttributeByName   hkxattributegroup.cpp:239
namespace f4m_141a99b50 {
extern unsigned char hkxSparselyAnimatedIntClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findIntAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxSparselyAnimatedIntClass);
}
}   // namespace f4m_141a99b50

// @f4 0x141a99b60
// hkxAttributeGroup::findEnumAttributeByName   hkxattributegroup.cpp:245
namespace f4m_141a99b70 {
extern unsigned char hkxSparselyAnimatedEnumClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findEnumAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxSparselyAnimatedEnumClass);
}
}   // namespace f4m_141a99b70

// @f4 0x141a99b80
// hkxAttributeGroup::findStringAttributeByName   hkxattributegroup.cpp:251
namespace f4m_141a99b90 {
extern unsigned char hkxSparselyAnimatedStringClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findStringAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxSparselyAnimatedStringClass);
}
}   // namespace f4m_141a99b90

// @f4 0x141a99ba0
// hkxAttributeGroup::findFloatAttributeByName   hkxattributegroup.cpp:257
namespace f4m_141a99bb0 {
extern unsigned char hkxAnimatedFloatClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findFloatAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxAnimatedFloatClass);
}
}   // namespace f4m_141a99bb0

// @f4 0x141a99bc0
// hkxAttributeGroup::findVectorAttributeByName   hkxattributegroup.cpp:263
namespace f4m_141a99bd0 {
extern unsigned char hkxAnimatedVectorClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findVectorAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxAnimatedVectorClass);
}
}   // namespace f4m_141a99bd0

// @f4 0x141a99be0
// hkxAttributeGroup::findQuaternionAttributeByName   hkxattributegroup.cpp:268
namespace f4m_141a99bf0 {
extern unsigned char hkxAnimatedQuaternionClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findQuaternionAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxAnimatedQuaternionClass);
}
}   // namespace f4m_141a99bf0

// @f4 0x141a99c00
// hkxAttributeGroup::findMatrixAttributeByName   hkxattributegroup.cpp:274
namespace f4m_141a99c10 {
extern unsigned char hkxAnimatedMatrixClass[];
void hkxAttributeGroup_findAttributeObjectByName(void*, void*, void*);

void hkxAttributeGroup_findMatrixAttributeByName(void* apArg1, void* apArg2)
{
    hkxAttributeGroup_findAttributeObjectByName(apArg1, apArg2, hkxAnimatedMatrixClass);
}
}   // namespace f4m_141a99c10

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

// @f4 0x141a99ee0
// hkArrayUtil::construct<hkxAttribute>   hkarrayutil.inl:15
namespace f4m_141a99ef0 {
struct Item16_141a99ef0
{
    uint8_t unk00[0x10];
};

void hkxAttribute_ctor(Item16_141a99ef0* item);

void hkArrayUtil_construct(Item16_141a99ef0* items, int count)
{
    if (count <= 0)
        return;

    uint64_t remaining = (uint32_t)count;
    Item16_141a99ef0* current = items;
    do
    {
        if (current != 0)
            hkxAttribute_ctor(current);
        current = (Item16_141a99ef0*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141a99ef0

// @f4 0x141a99fb0
// hkxAttribute::hkxAttribute
namespace f4m_141a99fc0 {
struct RefTarget_141a99fc0
{
    uint32_t unk00;                 
    uint32_t unk04;                 
    union
    {
        uint32_t refCount;          
        struct
        {
            uint16_t unk08;         
            uint16_t flag;          
        };
    };
    uint16_t unk0c;                 
    uint16_t unk0e;                 
};

struct Source_141a99fc0
{
    uint64_t unk00;                 
    RefTarget_141a99fc0* target;    
};

struct Result_141a99fc0
{
    uint64_t unk00;                 
    RefTarget_141a99fc0* target;    
};

void hkStringPtr_ctor(Result_141a99fc0* result);

Result_141a99fc0* hkxAttribute_ctor_2(Result_141a99fc0* result, Source_141a99fc0* source)
{
    hkStringPtr_ctor(result);

    RefTarget_141a99fc0* target = source->target;
    if (target != 0 && target->flag != 0)
    {
        for (;;)
        {
            uint32_t old = target->refCount;
            uint32_t next = old + 1;
            uint32_t delta = (next ^ old) & 0xffff;
            uint32_t desired = delta ^ old;
            if (_InterlockedCompareExchange((long*)&target->refCount, (long)desired, (long)old) == (long)old)
                break;
        }
    }

    result->target = source->target;
    return result;
}
}   // namespace f4m_141a99fc0

// @f4 0x141a9a030
// hkArrayBase<hkxAttribute>::_insertAt   hkarray.inl:400
namespace f4m_141a9a040 {
// src: PC_PDB_2019 0x141a9a040
// hkArrayBase<hkxAttribute>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

struct hkxAttribute
{
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count)
{
	_spliceInto(alloc, i, 0, t, count);
}

template void hkArrayBase<hkxAttribute>::_insertAt(hkMemoryAllocator& alloc, int i, hkxAttribute const* t, int count);
}   // namespace f4m_141a9a040

// @f4 0x141a9a050
// hkArrayBase<hkxAttribute>::_reserve   hkarray.inl:76
namespace f4m_141a9a060 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141a9a060 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a9a060
template <>
hkResult hkArrayBase<Elem_141a9a060>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141a9a060)));
    }
    return hkResult(0);
}
}   // namespace f4m_141a9a060

// @f4 0x141a9a380
// hkArray<hkxAttribute,hkContainerHeapAllocator>::insertAt   hkarray.h:355
namespace f4m_141a9a390 {
// src: PC_PDB_2019 0x141a9a390
// hkArray<hkxAttribute, hkContainerHeapAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};

struct hkContainerHeapAllocator
{
};

struct hkxAttribute
{
};

// The engine's allocator instances.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* t, int count)
{
	_insertAt(hkContainerHeapAllocator_s_alloc, i, t, count);
}

template void hkArray<hkxAttribute, hkContainerHeapAllocator>::insertAt(int i, hkxAttribute const* t, int count);
}   // namespace f4m_141a9a390
