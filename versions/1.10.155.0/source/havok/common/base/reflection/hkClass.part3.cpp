#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstddef>
#include <emmintrin.h>

// @f4 0x1414ff460
// hkClass::isSuperClass   hkclass.cpp:104
namespace f4m_1414ff470 {
extern "C" void* hkClass_getName(void* self);
extern "C" int hkString_strCmp(void* a, void* b);
extern "C" void* hkClass_getParent(void* self);

extern "C" uint8_t* hkClass_isSuperClass(void* a, uint8_t* out, void* b)
{
    void* rbx = b;
    if (rbx != nullptr) {
        do {
            void* rdi = hkClass_getName(a);
            void* rax = hkClass_getName(rbx);
            if (hkString_strCmp(rax, rdi) == 0) {
                *out = 1;
                return out;
            }
            rbx = hkClass_getParent(rbx);
        } while (rbx != nullptr);
    }
    *out = 0;
    return out;
}
}   // namespace f4m_1414ff470

// @f4 0x1414ffa90
// hkClass::hasVtable   hkclass.cpp:327
namespace f4m_1414ffaa0 {
extern "C" void* hkClass_getParent(void* self);

struct Node_1414ffaa0 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint8_t* hkClass_hasVtable(Node_1414ffaa0* self, uint8_t* out)
{
    Node_1414ffaa0* node = reinterpret_cast<Node_1414ffaa0*>(hkClass_getParent(self));
    if (node != nullptr) {
        do {
            self = node;
            node = reinterpret_cast<Node_1414ffaa0*>(hkClass_getParent(node));
        } while (node != nullptr);
    }
    *out = (self->unk14 != 0) ? 1 : 0;
    return out;
}
}   // namespace f4m_1414ffaa0

// @f4 0x1414ffb50
// hkClass::getDefault   hkclass.cpp:419
namespace f4m_1414ffb60 {
class Sink_1414ffb60
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void Put(void* object, uint32_t value);     // 0x28
};

void hkClass_retrieveMember(void* self, int* result, uint32_t arg, void** first, void** second);
uint32_t hkClassMember_getSizeInBytes(void* object);

int* hkClass_getDefault(void* self, int* result, uint32_t arg, Sink_1414ffb60* sink)
{
    void* first = 0;
    void* second = 0;
    hkClass_retrieveMember(self, result, arg, &first, &second);
    if (*result == 0)
        sink->Put(first, hkClassMember_getSizeInBytes(second));
    return result;
}
}   // namespace f4m_1414ffb60

// @f4 0x1414ffbc0
// hkClass::getDefault   hkclass.cpp:407
namespace f4m_1414ffbd0 {
struct MemberDescriptor;
struct MemberTable;

enum LookupStatus
{
    MemberFound,
    MemberMissing
};

LookupStatus* hkClass_retrieveMember(MemberTable* table, LookupStatus* status, int32_t index,
                          const char** name, const MemberDescriptor** descriptor);

const char* hkClass_getDefault_2(MemberTable* table, int32_t index)
{
    LookupStatus status;
    const char* name = 0;
    const MemberDescriptor* descriptor;
    hkClass_retrieveMember(table, &status, index, &name, &descriptor);
    return status == MemberFound ? name : 0;
}
}   // namespace f4m_1414ffbd0

// @f4 0x1414ffc10
// hkClass::getDeclaredDefault   hkclass.cpp:432
namespace f4m_1414ffc20 {
extern const uint8_t s_defaultClassBuffer_f[];

// Field description, 0x28 bytes each.
struct FieldInfo
{
    uint8_t data[0x28];
};

uint32_t hkClassMember_getSizeInBytes(FieldInfo* field);

// Receives field values; slot 5 takes the value's data and its size.
struct FieldVisitor
{
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Function04();
    virtual void VisitField(const void* data, uint32_t size);
};

// Outcome of an operation: 0 on success.
struct OpResult
{
    int code;

    explicit OpResult(int code) : code(code) {}
};

struct FieldBlock
{
    uint8_t pad00[0x28];
    FieldInfo* fields;   // 0x28
    uint8_t pad30[8];
    int32_t* offsets;    // 0x38: per-field byte offsets from this table; -2 means default value

    OpResult hkClass_getDeclaredDefault(int index, FieldVisitor* visitor);
};

// Hands one field's data to the visitor; fails when the field has no stored value.
OpResult FieldBlock::hkClass_getDeclaredDefault(int index, FieldVisitor* visitor)
{
    if (offsets)
    {
        int32_t offset = offsets[index];
        if (offset >= 0 || offset == -2)
        {
            const void* data = offset == -2 ? (const void*)s_defaultClassBuffer_f : (const uint8_t*)offsets + offset;
            visitor->VisitField(data, hkClassMember_getSizeInBytes(&fields[index]));
            return OpResult(0);
        }
    }
    return OpResult(1);
}
}   // namespace f4m_1414ffc20

// @f4 0x1414ffcc0
// hkClass::getDefault   hkclass.cpp:451
namespace f4m_1414ffcd0 {
struct Node_1414ffcd0 {
    uint8_t unk00[0x18];                
    uint8_t type;                       
};

union OutputValue_1414ffcd0 {
    uint64_t handle;
    uint32_t number;
};

struct Output_1414ffcd0 {
    uint32_t type;                      
    uint8_t unk04[0x0c];                
    OutputValue_1414ffcd0 value;        
    uint64_t result;                    
};

struct Object_1414ffcd0 {
    uint8_t unk00[0x10];                
    uint16_t size;                      
};

extern "C" void hkClass_retrieveMember(void* context, int* status, void* source, uint64_t* outValue, Node_1414ffcd0** outObject);
extern "C" uint64_t hkClassMember_getClass(Node_1414ffcd0* node);
extern "C" uint64_t hkClassMember_getEnumClass(Node_1414ffcd0* node);
extern "C" uint32_t hkClassMember_getEnumValue(Node_1414ffcd0* node, uint64_t value);
extern "C" Object_1414ffcd0* hkClassMember_getClassMemberTypeProperties(uint32_t code);
extern "C" void hkString_memCpy(void* out, uint64_t value, int32_t size);

int* hkClass_getDefault_3(void* context, int* status, void* source, Output_1414ffcd0* out)
{
    uint64_t value = 0;
    Node_1414ffcd0* objectOut = 0;
    int error = 0;

    hkClass_retrieveMember(context, status, source, &value, &objectOut);

    if (*status != error)
        return status;

    Node_1414ffcd0* object = objectOut;
    uint8_t kind = object->type;
    if (kind == 0x14) {
        uint64_t result = hkClassMember_getClass(object);
        out->type = 0x14;
        out->value.handle = value;
        out->result = result;
    } else if (kind == 0x18) {
        uint64_t stored = hkClassMember_getEnumClass(object);
        uint32_t number = hkClassMember_getEnumValue(object, value);
        out->type = 0x18;
        out->value.number = number;
        out->result = stored;
    } else {
        uint32_t code = kind;
        Object_1414ffcd0* entry = hkClassMember_getClassMemberTypeProperties(code);
        if (entry->size <= 0x40) {
            out->type = code;
            hkString_memCpy(&out->value, value, (int16_t)entry->size);
        } else {
            error = 1;
        }
        *status = error;
    }

    return status;
}
}   // namespace f4m_1414ffcd0

// @f4 0x1414ffda0
// hkClass::getDeclaredDefault   hkclass.cpp:477
namespace f4m_1414ffdb0 {
struct LookupTable38_1414ffdb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    int32_t* entries;
};

extern uint8_t s_defaultClassBuffer_f;

void* hkClass_getDeclaredDefault_2(LookupTable38_1414ffdb0* table, int index) {
    if (table->entries != 0) {
        int value = table->entries[index];
        if (value >= 0 || value == -2) {
            if (value == -2)
                return &s_defaultClassBuffer_f;
            return reinterpret_cast<char*>(table->entries) + value;
        }
    }
    return 0;
}
}   // namespace f4m_1414ffdb0

// @f4 0x1414fff50
// hkClass::getSignature   hkclass.cpp:340
namespace f4m_1414fff60 {
extern "C" void* DAT_142dbc708;
extern "C" void hkClass_writeSignature(void* self, void* state);
extern "C" void* hkClass_getParent(void* self);

struct Cls_1414fff60 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct State_1414fff60 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" uint32_t hkClass_getSignature(Cls_1414fff60* self, uint32_t flags)
{
    uint8_t recurse = static_cast<uint8_t>(~flags) & 1;
    State_1414fff60 state;
    state.unk08 = 0xffff0001U;
    state.unk10 = 0xffffffffU;
    state.vtable = &DAT_142dbc708;
    if (self != nullptr) {
        do {
            hkClass_writeSignature(self, &state);
            if (recurse == 0) {
                break;
            }
            self = static_cast<Cls_1414fff60*>(hkClass_getParent(self));
        } while (self != nullptr);
    }
    return ~state.unk10;
}
}   // namespace f4m_1414fff60

// @f4 0x1415002b0
// hkClass::retrieveMember   hkclass.cpp:365
#pragma push_macro("HK_CLASS_ZERO_DEFAULT")
namespace f4m_1415002c0 {
// src: Havok SDK (hkResult)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

#define HK_CLASS_ZERO_DEFAULT -2

extern const char s_defaultClassBuffer_f[];   // hkClass zero-default storage

class hkClassEnum;
class hkCustomAttributes;

// src: PC_PDB_2019 (hkClassMember, 40 bytes)
class hkClassMember
{
public:
    const char* m_name;                    // 00
    const class hkClass* m_class;          // 08
    const hkClassEnum* m_enum;             // 10
    unsigned char m_type;                  // 18
    unsigned char m_subtype;               // 19
    short m_cArraySize;                    // 1a
    unsigned short m_flags;                // 1c
    unsigned short m_offset;               // 1e
    const hkCustomAttributes* m_attributes;   // 20
};

// src: PC_PDB_2019 (hkClass, 80 bytes)
class hkClass
{
public:
    int getNumMembers() const;
    hkResult retrieveMember(int memberIndex, const void*& defaultOut, const hkClassMember*& memberOut) const;

    const char* m_name;                       // 00
    const hkClass* m_parent;                  // 08
    int m_objectSize;                         // 10
    int m_numImplementedInterfaces;           // 14
    const hkClassEnum* m_declaredEnums;       // 18
    int m_numDeclaredEnums;                   // 20
    const hkClassMember* m_declaredMembers;   // 28
    int m_numDeclaredMembers;                 // 30
    const void* m_defaults;                   // 38
    const hkCustomAttributes* m_attributes;   // 40
    unsigned int m_flags;                     // 48
    int m_describedVersion;                   // 4c
};

static inline const void* getDefaultPtr(const void* defaults, int offset)
{
    if (offset == HK_CLASS_ZERO_DEFAULT)
        return s_defaultClassBuffer_f;
    return static_cast<const char*>(defaults) + offset;
}

// src: PC_PDB_2019 0x1415002c0
hkResult hkClass::retrieveMember(int memberIndex, const void*& defaultOut, const hkClassMember*& memberOut) const
{
    int localIndex = memberIndex - getNumMembers();
    const hkClass* c = this;
    while (c)
    {
        localIndex += c->m_numDeclaredMembers;
        if (localIndex >= 0)
        {
            if (c->m_defaults)
            {
                int defaultOffset = static_cast<const int*>(c->m_defaults)[localIndex];
                if (defaultOffset >= 0 || defaultOffset == HK_CLASS_ZERO_DEFAULT)
                {
                    defaultOut = getDefaultPtr(c->m_defaults, defaultOffset);
                    memberOut = &c->m_declaredMembers[localIndex];
                    return HK_SUCCESS;
                }
            }
            return HK_FAILURE;
        }
        c = c->m_parent;
    }
    return HK_FAILURE;
}
}   // namespace f4m_1415002c0
#pragma pop_macro("HK_CLASS_ZERO_DEFAULT")

// @f4 0x141500590
// hkCustomAttributes::getAttribute   hkcustomattributes.h:24
namespace f4m_1415005a0 {
struct Entry_1415005a0 {
    uint64_t key;        
    uint64_t unk08;      
    uint64_t unk10;      
};

struct EntryArray_1415005a0 {
    Entry_1415005a0* items; 
    int32_t count;          
};

int hkString_strCmp(uint64_t key, void* context);

Entry_1415005a0* hkCustomAttributes_getAttribute(EntryArray_1415005a0* array, void* context)
{
    int index = 0;
    if (array->count > 0)
    {
        do
        {
            uint64_t itemOffset = (uint64_t)index * sizeof(Entry_1415005a0);
            char* itemBase = (char*)array->items;
            if (hkString_strCmp(*(uint64_t*)(itemBase + itemOffset), context) == 0)
                return (Entry_1415005a0*)((char*)&array->items[index] + 8);
            ++index;
        } while (index < array->count);
    }
    return 0;
}
}   // namespace f4m_1415005a0

// @f4 0x141500680
// hkTypedUnion::setObject   hktypedunion.inl:154
namespace f4m_141500690 {
// src: reasoned layout: a tagged value (kind 0x14 holds a 64-bit value)
struct Tagged_141500690 {
    unsigned int kind;   // 00
    unsigned int unk04;  // 04
    void* unk08;         // 08
    void* value;         // 10
    void* extra;         // 18
};

// src: reasoned; sets kind 0x14 with a pointer-sized value and the extra pointer. Name unknown.
void hkTypedUnion_setObject(Tagged_141500690* tagged, void* value, void* extra)
{
    tagged->kind = 0x14;
    tagged->value = value;
    tagged->extra = extra;
}
}   // namespace f4m_141500690

// @f4 0x141500690
// hkTypedUnion::setSimple   hktypedunion.inl:168
namespace f4m_1415006a0 {
// Havok 2014 class-member support types (hkClass.obj).

enum hkResultEnum  // src: PDB 1.10.155
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult  // src: PDB 1.10.155
{
    hkResultEnum m_enum;
};

// Storage large enough for the widest class member type (16 ints = 64 bytes).
union hkTypedUnionStorage  // src: PDB 1.10.155
{
    bool m_bool;
    char m_char;
    int m_int32;
    unsigned int m_uint32;
    __int64 m_int64;
    unsigned __int64 m_uint64;
    float m_float;
    float m_float4[4];
    float m_float12[12];
    float m_float16[16];
    int m_maxSize[16];
};

struct hkTypedUnion  // src: PDB 1.10.155
{
    hkResult* setSimple(hkResult* result, const void* orig, int type);

    int m_type;
    __declspec(align(16)) hkTypedUnionStorage m_elem;
};

struct hkClassMemberTypeProperties  // src: PDB 1.10.155
{
    unsigned char m_type;
    char m_pad[7];
    const char* m_name;
    __int16 m_size;
    __int16 m_align;
};

hkClassMemberTypeProperties* hkClassMember_getClassMemberTypeProperties(int type);  // hkClassMember::getClassMemberTypeProperties  // src: PDB 1.10.155
void* hkString_memCpy(void* dst, const void* src, int size);  // hkString::memCpy  // src: PDB 1.10.155

// hkTypedUnion::setSimple
hkResult* hkTypedUnion::setSimple(hkResult* result, const void* orig, int type)
{
    const hkClassMemberTypeProperties* properties = hkClassMember_getClassMemberTypeProperties(type);

    if (properties->m_size <= 0x40u)
    {
        m_type = type;
        hkString_memCpy(&m_elem, orig, properties->m_size);
        result->m_enum = HK_SUCCESS;
    }
    else
    {
        result->m_enum = HK_FAILURE;
    }
    return result;
}
}   // namespace f4m_1415006a0
