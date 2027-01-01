#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstddef>
#include <emmintrin.h>

// @f4 0x1414ff340
// hkClass::hkClass   hkclass.cpp:47
namespace f4m_1414ff350 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
	unsigned __int64 u18;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned int u30;
	char pad34[0x4];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
	unsigned int u4c;
};



Object* hkClass_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3, void*, unsigned int auiArg5, unsigned __int64 auiArg6, unsigned int auiArg7, unsigned __int64 auiArg8, unsigned int auiArg9, unsigned __int64 auiArg10, unsigned __int64 auiArg11, unsigned int auiArg12, unsigned int auiArg13)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	apThis->u14 = (unsigned int)auiArg5;
	apThis->u10 = (unsigned int)auiArg3;
	apThis->u18 = auiArg6;
	apThis->u20 = (unsigned int)auiArg7;
	apThis->u28 = auiArg8;
	apThis->u30 = (unsigned int)auiArg9;
	apThis->u38 = auiArg10;
	apThis->u40 = auiArg11;
	apThis->u48 = (unsigned int)auiArg12;
	apThis->u4c = (unsigned int)auiArg13;
	return apThis;
}
}   // namespace f4m_1414ff350

// @f4 0x1414ff3a0
// hkClass::getName   hkclass.cpp:63
namespace f4m_1414ff3b0 {
__int64 hkClass_getName(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1414ff3b0

// @f4 0x1414ff3b0
// hkClass::equals   hkclass.cpp:71
namespace f4m_1414ff3c0 {
class hkClass;
const char* hkClass_getName(const hkClass* descriptor);
int hkString_strCmp(const char* left, const char* right);

class hkClass
{
public:
    bool hkClass_equals(const hkClass* other) const;
};

bool hkClass::hkClass_equals(const hkClass* other) const
{
    if (!other)
        return false;
    return (this == other ||
        hkString_strCmp(hkClass_getName(this), hkClass_getName(other)) == 0) ? 1 : 0;
}
}   // namespace f4m_1414ff3c0

// @f4 0x1414ff410
// hkClass::getParent   hkclass.cpp:82
namespace f4m_1414ff420 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* hkClass_getParent(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1414ff420

// @f4 0x1414ff420
// hkClass::getParent   hkclass.cpp:87
namespace f4m_1414ff430 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* hkClass_getParent_2(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1414ff430

// @f4 0x1414ff430
// hkClass::getInheritanceDepth   hkclass.cpp:92
namespace f4m_1414ff440 {
struct Node_1414ff440
{
    void* pad00;
    Node_1414ff440* next;   // 0x08
};

int hkClass_getInheritanceDepth(Node_1414ff440* node)
{
    int count = 0;
    while (node)
    {
        node = node->next;
        ++count;
    }
    return count;
}
}   // namespace f4m_1414ff440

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

// @f4 0x1414ff4f0
// hkClass::getNumInterfaces   hkclass.cpp:129
namespace f4m_1414ff500 {
// src: reasoned layout: a chain of nodes linked at +8, each counting at +0x14
struct Node_1414ff500 {
    void* unk00;            // 00
    Node_1414ff500* next;   // 08
    int unk10;              // 10
    int count;              // 14
};

// src: reasoned; sums the +0x14 counts of the node and every node after it. Name unknown.
int hkClass_getNumInterfaces(const Node_1414ff500* node)
{
    const Node_1414ff500* n = node->next;
    int total = node->count;
    for (; n; n = n->next) {
        total += n->count;
    }
    return total;
}
}   // namespace f4m_1414ff500

// @f4 0x1414ff520
// hkClass::getDeclaredInterface   hkclass.cpp:139
namespace f4m_1414ff530 {
// src: reasoned; a stub that reports no value.
int hkClass_getDeclaredInterface()
{
    return 0;
}
}   // namespace f4m_1414ff530

// @f4 0x1414ff530
// hkClass::getNumDeclaredInterfaces   hkclass.cpp:144
namespace f4m_1414ff540 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
};
int hkClass_getNumDeclaredInterfaces(const UnknownRecord* record)
{
    return record->unk14;
}
}   // namespace f4m_1414ff540

// @f4 0x1414ff540
// hkClass::getEnum   hkclass.cpp:154
namespace f4m_1414ff550 {
// hkClass::getEnum - look up an enum by its index in the class hierarchy.
// Enum indices run from the most derived class down the parent chain, so the index is
// reduced by each class' declared-enum count until it lands inside one class' table.
// src: PC_PDB_2019 0x1414ff550

class hkClassEnum {
public:
    const char* m_name;
    const void* m_items;
    int m_numItems;
    void* m_attributes;
    unsigned int m_flags;
};

class hkClassMember;
class hkCustomAttributes;

class hkClass {
public:
    const char* m_name;
    const hkClass* m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    const hkClassEnum* m_declaredEnums;
    int m_numDeclaredEnums;
    const hkClassMember* m_declaredMembers;
    int m_numDeclaredMembers;
    const void* m_defaults;
    const hkCustomAttributes* m_attributes;
    unsigned int m_flags;
    int m_describedVersion;

    int getNumEnums() const;
    const hkClassEnum& getEnum(int enumIndex) const;
};

const hkClassEnum& hkClass::getEnum(int enumIndex) const {
    const hkClass* pClass = this;
    int iRemaining = enumIndex - getNumEnums();
    while (pClass != NULL) {
        iRemaining += pClass->m_numDeclaredEnums;
        if (iRemaining >= 0) {
            return pClass->m_declaredEnums[iRemaining];
        }
        pClass = pClass->m_parent;
    }
    return m_declaredEnums[0];
}
}   // namespace f4m_1414ff550

// @f4 0x1414ff5b0
// hkClass::getEnumByName   hkclass.cpp:173
namespace f4m_1414ff5c0 {
extern "C" int hkClass_getNumEnums(void* self);
extern "C" void* hkClass_getEnum(void* self, int index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" void* hkClass_getEnumByName(void* self, void* key)
{
    int index = 0;
    if (hkClass_getNumEnums(self) > 0) {
        do {
            void* elem = hkClass_getEnum(self, index);
            if (hkString_strCmp(*(void**)elem, key) == 0) {
                return elem;
            }
            ++index;
        } while (index < hkClass_getNumEnums(self));
    }
    return nullptr;
}
}   // namespace f4m_1414ff5c0

// @f4 0x1414ff630
// hkClass::getNumEnums   hkclass.cpp:149
namespace f4m_1414ff640 {
// src: reasoned layout: a chain of nodes linked at +8, each counting at +0x20
struct Node_1414ff640 {
    void* unk00;            // 00
    Node_1414ff640* next;   // 08
    void* unk10;            // 10
    void* unk18;            // 18
    int count;              // 20
};

// src: reasoned; sums the +0x20 counts of the node and every node after it. Name unknown.
int hkClass_getNumEnums(const Node_1414ff640* node)
{
    const Node_1414ff640* n = node->next;
    int total = node->count;
    for (; n; n = n->next) {
        total += n->count;
    }
    return total;
}
}   // namespace f4m_1414ff640

// @f4 0x1414ff660
// hkClass::getDeclaredEnum   hkclass.cpp:199
namespace f4m_1414ff670 {
// src: reasoned; a 40-byte element
struct Element_1414ff670 {
    void* unk[5];
};

// src: reasoned layout: an element array pointer at +0x18
struct Table_1414ff670 {
    void* unk00;                  // 00
    void* unk08;                  // 08
    void* unk10;                  // 10
    Element_1414ff670* elements;  // 18
};

// src: reasoned; address of element i. Name unknown.
Element_1414ff670* hkClass_getDeclaredEnum(const Table_1414ff670* table, int i)
{
    return &table->elements[i];
}
}   // namespace f4m_1414ff670

// @f4 0x1414ff680
// hkClass::getDeclaredEnumByName   hkclass.cpp:186
namespace f4m_1414ff690 {
extern "C" int hkClass_getNumDeclaredEnums(void* self);
extern "C" void* hkClass_getDeclaredEnum(void* self, int index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" void* hkClass_getDeclaredEnumByName(void* self, void* key)
{
    int index = 0;
    if (hkClass_getNumDeclaredEnums(self) > 0) {
        do {
            void* elem = hkClass_getDeclaredEnum(self, index);
            if (hkString_strCmp(*(void**)elem, key) == 0) {
                return elem;
            }
            ++index;
        } while (index < hkClass_getNumDeclaredEnums(self));
    }
    return nullptr;
}
}   // namespace f4m_1414ff690

// @f4 0x1414ff700
// hkClass::getNumDeclaredEnums   hkclass.cpp:205
namespace f4m_1414ff710 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
int hkClass_getNumDeclaredEnums(const UnknownRecord* record)
{
    return record->unk20;
}
}   // namespace f4m_1414ff710

// @f4 0x1414ff710
// hkClass::getMember   hkclass.cpp:215
namespace f4m_1414ff720 {
extern "C" int hkClass_getNumMembers(void* self);

struct Cls_1414ff720 {
    uint8_t unk00[8];
    Cls_1414ff720* unk08;
    uint8_t unk10[0x18];
    void* unk28;
    uint8_t unk30[0x8];
    int unk38;
};

extern "C" void* hkClass_getMember(Cls_1414ff720* self, int index)
{
    Cls_1414ff720* node = self;
    int diff = index - hkClass_getNumMembers(self);
    if (node != nullptr) {
        do {
            diff += *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(node) + 0x30);
            if (diff >= 0) {
                return static_cast<uint8_t*>(node->unk28) + static_cast<int64_t>(diff) * 40;
            }
            node = node->unk08;
        } while (node != nullptr);
    }
    return self->unk28;
}
}   // namespace f4m_1414ff720

// @f4 0x1414ff780
// hkClass::getMember   hkclass.cpp:234
namespace f4m_1414ff790 {
void hkClass_getMember();

void hkClass_getMember_2(void)
{
    hkClass_getMember();
    return;
}
}   // namespace f4m_1414ff790

// @f4 0x1414ff790
// hkClass::getMemberByName   hkclass.cpp:264
namespace f4m_1414ff7a0 {
extern "C" int hkClass_getNumMembers(void* self);
extern "C" void* hkClass_getMember(void* self, int index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" void* hkClass_getMemberByName(void* self, void* key)
{
    int index = 0;
    if (hkClass_getNumMembers(self) > 0) {
        do {
            void* elem = hkClass_getMember(self, index);
            if (hkString_strCmp(*(void**)elem, key) == 0) {
                return elem;
            }
            ++index;
        } while (index < hkClass_getNumMembers(self));
    }
    return nullptr;
}
}   // namespace f4m_1414ff7a0

// @f4 0x1414ff810
// hkClass::getMemberIndexByName   hkclass.cpp:277
namespace f4m_1414ff820 {
// Stand-in for the owning list and one of its 40-byte string entries. The entry's
// name pointer is the only field this lookup reads.
struct NameList;
struct NameListEntry {
    const char* name;
};

extern "C" int hkClass_getNumMembers(NameList* list);
extern "C" NameListEntry* hkClass_getMember(NameList* list, int index);
extern "C" int hkString_strCmp(const char* a, const char* b);

// Returns the first index whose entry name equals `name`, or -1 when none matches.
int hkClass_getMemberIndexByName(NameList* list, const char* name)
{
    int index = 0;
    int count = hkClass_getNumMembers(list);
    if (count > 0) {
        do {
            NameListEntry* entry = hkClass_getMember(list, index);
            if (hkString_strCmp(entry->name, name) == 0)
                return index;
            ++index;
            count = hkClass_getNumMembers(list);
        } while (index < count);
    }
    return -1;
}
}   // namespace f4m_1414ff820

// @f4 0x1414ff890
// hkClass::getMemberIndexByNameCaseInsensitive   hkclass.cpp:291
namespace f4m_1414ff8a0 {
extern "C" int hkClass_getNumMembers(void* self);
extern "C" void* hkClass_getMember(void* self, uint32_t index);
extern "C" int hkString_strCasecmp(void* a, void* b);

extern "C" int hkClass_getMemberIndexByNameCaseInsensitive(void* self, void* key)
{
    int32_t i = 0;
    int32_t count = hkClass_getNumMembers(self);
    if (count > 0) {
        do {
            void* elem = hkClass_getMember(self, (uint32_t)i);
            if (hkString_strCasecmp(*(void**)elem, key) == 0) {
                return i;
            }
            ++i;
        } while (i < hkClass_getNumMembers(self));
    }
    return -1;
}
}   // namespace f4m_1414ff8a0

// @f4 0x1414ff910
// hkClass::getNumMembers   hkclass.cpp:210
namespace f4m_1414ff920 {
// src: reasoned layout: a chain of nodes linked at +8, each counting at +0x30
struct Node_1414ff920 {
    void* unk00;            // 00
    Node_1414ff920* next;   // 08
    void* unk10;            // 10
    void* unk18;            // 18
    void* unk20;            // 20
    void* unk28;            // 28
    int count;              // 30
};

// src: reasoned; sums the +0x30 counts of the node and every node after it. Name unknown.
int hkClass_getNumMembers(const Node_1414ff920* node)
{
    const Node_1414ff920* n = node->next;
    int total = node->count;
    for (; n; n = n->next) {
        total += n->count;
    }
    return total;
}
}   // namespace f4m_1414ff920

// @f4 0x1414ff940
// hkClass::getDeclaredMember   hkclass.cpp:245
namespace f4m_1414ff950 {
// src: reasoned; a 40-byte element
struct Element_1414ff950 {
    void* unk[5];
};

// src: reasoned layout: an element array pointer at +0x28
struct Table_1414ff950 {
    void* unk00;                  // 00
    void* unk08;                  // 08
    void* unk10;                  // 10
    void* unk18;                  // 18
    void* unk20;                  // 20
    Element_1414ff950* elements;  // 28
};

// src: reasoned; address of element i. Name unknown.
Element_1414ff950* hkClass_getDeclaredMember(const Table_1414ff950* table, int i)
{
    return &table->elements[i];
}
}   // namespace f4m_1414ff950

// @f4 0x1414ff960
// hkClass::getDeclaredMemberByName   hkclass.cpp:251
namespace f4m_1414ff970 {
extern "C" int hkClass_getNumDeclaredMembers(void* self);
extern "C" void* hkClass_getDeclaredMember(void* self, int index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" void* hkClass_getDeclaredMemberByName(void* self, void* key)
{
    int index = 0;
    if (hkClass_getNumDeclaredMembers(self) > 0) {
        do {
            void* elem = hkClass_getDeclaredMember(self, index);
            if (hkString_strCmp(*(void**)elem, key) == 0) {
                return elem;
            }
            ++index;
        } while (index < hkClass_getNumDeclaredMembers(self));
    }
    return nullptr;
}
}   // namespace f4m_1414ff970

// @f4 0x1414ff9e0
// hkClass::getDeclaredMemberIndexByName   hkclass.cpp:304
namespace f4m_1414ff9f0 {
extern "C" int hkClass_getNumDeclaredMembers(void* self);
extern "C" void* hkClass_getDeclaredMember(void* self, uint32_t index);
extern "C" int hkString_strCmp(void* a, void* b);

extern "C" int hkClass_getDeclaredMemberIndexByName(void* self, void* key)
{
    int32_t i = 0;
    int32_t count = hkClass_getNumDeclaredMembers(self);
    if (count > 0) {
        do {
            void* elem = hkClass_getDeclaredMember(self, (uint32_t)i);
            if (hkString_strCmp(*(void**)elem, key) == 0) {
                return i;
            }
            ++i;
        } while (i < hkClass_getNumDeclaredMembers(self));
    }
    return -1;
}
}   // namespace f4m_1414ff9f0

// @f4 0x1414ffa60
// hkClass::getNumDeclaredMembers   hkclass.cpp:240
namespace f4m_1414ffa70 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int hkClass_getNumDeclaredMembers(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace f4m_1414ffa70

// @f4 0x1414ffa70
// hkClass::getObjectSize   hkclass.cpp:317
namespace f4m_1414ffa80 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int hkClass_getObjectSize(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_1414ffa80

// @f4 0x1414ffa80
// hkClass::setObjectSize   hkclass.cpp:322
namespace f4m_1414ffa90 {
struct Object_1414ffa90
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Sets the 32-bit field at offset 0x10.
void hkClass_setObjectSize(Object_1414ffa90* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_1414ffa90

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

// @f4 0x1414ffae0
// hkClass::hasDefault   hkclass.cpp:393
namespace f4m_1414ffaf0 {
struct Object;

struct Object
{
    int m0; // +0x0
};

Object* hkClass_retrieveMember(void*, void*, int, void*, void*);

unsigned int hkClass_hasDefault(void* apThis, int memberIndex)
{
    __int64 tmp;
    unsigned char tmp2[12];
    int tmp3;
    return ((hkClass_retrieveMember(apThis, &tmp3, memberIndex, tmp2, &tmp))->m0 == 0);
}
}   // namespace f4m_1414ffaf0

// @f4 0x1414ffb20
// hkClass::hasDeclaredDefault   hkclass.cpp:400
namespace f4m_1414ffb30 {
struct Owner_1414ffb30
{
    char pad00[0x38];
    uint32_t* values;       // 0x38

    int hkClass_hasDeclaredDefault(int index);
};

int Owner_1414ffb30::hkClass_hasDeclaredDefault(int index)
{
    if (values)
    {
        uint32_t v = values[index];
        if (((v + 0x80000000) & 0x80000000) != 0 || v == 0xfffffffe)
            return 1;
    }
    return 0;
}
}   // namespace f4m_1414ffb30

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

// @f4 0x1414ffde0
// hkClass::getDeclaredDefault   hkclass.cpp:491
namespace f4m_1414ffdf0 {
// src: PC_PDB_2019 0x1414ffdf0
// Havok/Common/Base/Reflection/hkClass.cpp (hkClass.obj)

extern "C" const char s_defaultClassBuffer_f[];   // s_defaultClassBuffer

const hkClassEnum& hkClassMember_getEnumClass(const hkClassMember* member);                   // hkClassMember::getEnumType
int hkClassMember_getEnumValue(const hkClassMember* member, const void* memberAddress);         // hkClassMember::getEnumValue
void hkString_memCpy(void* dst, const void* src, int nbytes);                       // hkString::memCpy

class hkTypedUnion
{
	public:
		struct ObjectVariant
		{
			void* m_object;
			const hkClass* m_class;
		};
		struct EnumVariant
		{
			int m_value;
			const hkClassEnum* m_enum;
		};
		union Storage
		{
			hkUint8 m_simple[64];
			ObjectVariant m_variant;
			EnumVariant m_enumVariant;
			hkQuadReal m_align;
		};

		inline hkResult setSimple(hkClassMember::Type type, const void* data);
		inline void setObject(void* object, const hkClass* klass);
		inline void setEnum(int value, const hkClassEnum* klass);

	private:
		hkEnum<hkClassMember::Type, hkInt32> m_type;
		Storage m_elem;
};

__forceinline hkResult hkTypedUnion::setSimple(hkClassMember::Type type, const void* data)
{
	const hkClassMember::TypeProperties& props = hkClassMember::getClassMemberTypeProperties(type);
	if( hkUint16(props.m_size) <= sizeof(m_elem.m_simple) )
	{
		m_type = type;
		hkString_memCpy( m_elem.m_simple, data, props.m_size );
		return HK_SUCCESS;
	}
	return HK_FAILURE;
}

inline void hkTypedUnion::setObject(void* object, const hkClass* klass)
{
	m_type = hkClassMember::TYPE_POINTER;
	m_elem.m_variant.m_object = object;
	m_elem.m_variant.m_class = klass;
}

inline void hkTypedUnion::setEnum(int value, const hkClassEnum* klass)
{
	m_type = hkClassMember::TYPE_ENUM;
	m_elem.m_enumVariant.m_value = value;
	m_elem.m_enumVariant.m_enum = klass;
}

class hkClass
{
	public:
		const hkClassMember& getDeclaredMember(int i) const { return m_declaredMembers[i]; }
		hkBool32 hasDeclaredDefault(int declaredIndex) const;
		const void* getDeclaredDefault(int declaredIndex) const;
		hkResult getDeclaredDefault(int declaredIndex, hkTypedUnion& value) const;

	protected:
		const char* m_name;
		const hkClass* m_parent;
		int m_objectSize;
		int m_numImplementedInterfaces;
		const class hkClassEnum* m_declaredEnums;
		int m_numDeclaredEnums;
		const class hkClassMember* m_declaredMembers;
		int m_numDeclaredMembers;
		const void* m_defaults;
		const hkCustomAttributes* m_attributes;
		hkUint32 m_flags;
		int m_describedVersion;
};

inline hkBool32 hkClass::hasDeclaredDefault(int declaredIndex) const
{
	if( m_defaults )
	{
		int offset = static_cast<const int*>(m_defaults)[declaredIndex];
		return offset >= 0 || offset == hkClassMember::HK_CLASS_ZERO_DEFAULT;
	}
	return false;
}

hkResult hkClass::getDeclaredDefault(int declaredIndex, hkTypedUnion& value) const
{
	if( hasDeclaredDefault(declaredIndex) )
	{
		hkResult result = HK_SUCCESS;
		int offset = static_cast<const int*>(m_defaults)[declaredIndex];
		const void* defaultPtr = offset == hkClassMember::HK_CLASS_ZERO_DEFAULT
			? static_cast<const void*>(s_defaultClassBuffer_f)
			: static_cast<const void*>(static_cast<const char*>(m_defaults) + offset);
		const hkClassMember& mem = getDeclaredMember(declaredIndex);
		if( mem.getType() == hkClassMember::TYPE_POINTER )
		{
			value.setObject( *static_cast<void* const*>(defaultPtr), mem.getClass() );
		}
		else if( mem.getType() == hkClassMember::TYPE_ENUM || mem.getType() == hkClassMember::TYPE_FLAGS )
		{
			const hkClassEnum& e = hkClassMember_getEnumClass(&mem);
			value.setEnum( hkClassMember_getEnumValue(&mem, defaultPtr), &e );
		}
		else
		{
			result = value.setSimple( mem.getType(), defaultPtr );
		}
		return result;
	}
	return HK_FAILURE;
}
}   // namespace f4m_1414ffdf0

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

// @f4 0x1414fffd0
// hkClass::getDescribedVersion   hkclass.cpp:354
namespace f4m_1414fffe0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
};
int hkClass_getDescribedVersion(const UnknownRecord* record)
{
    return record->unk4c;
}
}   // namespace f4m_1414fffe0

// @f4 0x141500270
// hkClass::getAttribute   hkclass.cpp:605
namespace f4m_141500280 {
struct Part;
int hkCustomAttributes_getAttribute(Part* part);

// An object with an optional part at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Part* part;

    int hkClass_getAttribute();
};

// Hands the part on when there is one.
int Owner::hkClass_getAttribute()
{
    if (part)
        return hkCustomAttributes_getAttribute(part);
    return 0;
}
}   // namespace f4m_141500280

// @f4 0x141500290
// hkClass::getFlags   hkclass.cpp:610
namespace f4m_1415002a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* hkClass_getFlags(UnkObject* self) {
    return &self->unk48;
}
}   // namespace f4m_1415002a0

// @f4 0x1415002a0
// hkClass::getFlags   hkclass.cpp:615
namespace f4m_1415002b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* hkClass_getFlags_2(UnkObject* self) {
    return &self->unk48;
}
}   // namespace f4m_1415002b0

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

// @f4 0x1415003d0
// hkCrc32StreamWriter::operator delete   hkcrcstreamwriter.h:36
namespace f4m_1415003e0 {
struct ScriptReference;

struct ScriptDispatcher
{
    virtual ~ScriptDispatcher();
    virtual void Reset();
    virtual void Resolve(ScriptReference* reference, uint32_t index);
};

struct ThreadScriptState
{
    uint64_t executionState[11];
    ScriptDispatcher* dispatcher;
};

struct ScriptReference
{
    void* type;
    uint16_t flags;
    uint16_t index;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long slot);

void hkCrc32StreamWriter_op_delete(ScriptReference* reference, uintptr_t fallbackIndex)
{
    const uint16_t index = reference->index;
    if (index != UINT16_MAX)
        fallbackIndex = index;

    ThreadScriptState* thread = static_cast<ThreadScriptState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    thread->dispatcher->Resolve(reference, static_cast<uint32_t>(fallbackIndex));
}
}   // namespace f4m_1415003e0

// @f4 0x141500440
// hkCrcStreamWriter<unsigned int,3988292384>::`scalar deleting destructor'
namespace f4m_141500450 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkCrcStreamWriterUnsignedInt3988292384; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkCrcStreamWriterUnsignedInt3988292384(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141500450

// @f4 0x1415004a0
// hkCrc32StreamWriter::`scalar deleting destructor'
namespace f4m_1415004b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1415004b0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1415004b0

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

// @f4 0x141500660
// hkCrcStreamWriter<unsigned int,3988292384>::isOk   hkcrcstreamwriter.h:20
namespace f4m_141500670 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// src: Havok 2014.1 SDK, Common/Base/System/Io/Writer/hkStreamWriter.h and Crc/hkCrcStreamWriter.h/.inl
class hkStreamWriter : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual int write(const void* buf, int nbytes) = 0;
};

template<typename T, T poly>
class hkCrcStreamWriter : public hkStreamWriter
{
public:
    virtual hkBool isOk() const;
    virtual int write(const void* ptr, int nbytes);
    static inline T calcPermute(T p);
protected:
    T m_crc;
};

template<typename T, T poly>
hkBool hkCrcStreamWriter<T, poly>::isOk() const
{
    return true;
}

template<typename T, T poly>
T hkCrcStreamWriter<T, poly>::calcPermute(T p)
{
    for (int i = 0; i < 8; ++i)
    {
        if (p & 1)
        {
            p = poly ^ (p >> 1);
        }
        else
        {
            p = p >> 1;
        }
    }
    return p;
}

template<typename T, T poly>
int hkCrcStreamWriter<T, poly>::write(const void* ptr, int nbytes)
{
    const hkUint8* buf = static_cast<const hkUint8*>(ptr);
    T crc = m_crc;
    for (int n = 0; n < nbytes; ++n)
    {
        T permute = calcPermute((crc ^ buf[n]) & 0xff);
        crc = permute ^ (crc >> 8);
    }
    m_crc = crc;
    return nbytes;
}

template class hkCrcStreamWriter<hkUint32, 0xedb88320>;
}   // namespace f4m_141500670

// @f4 0x141500670
// hkTypedUnion::setEnum   hktypedunion.inl:161
namespace f4m_141500680 {
// src: reasoned layout: a tagged value (kind 0x18 holds a 32-bit value)
struct Tagged_141500680 {
    unsigned int kind;   // 00
    unsigned int unk04;  // 04
    void* unk08;         // 08
    int value;           // 10
    unsigned int unk14;  // 14
    void* extra;         // 18
};

// src: reasoned; sets kind 0x18 with a 32-bit value and the extra pointer. Name unknown.
void hkTypedUnion_setEnum(Tagged_141500680* tagged, int value, void* extra)
{
    tagged->kind = 0x18;
    tagged->value = value;
    tagged->extra = extra;
}
}   // namespace f4m_141500680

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

// @f4 0x141500700
// hkCrcStreamWriter<unsigned int,3988292384>::write   hkcrcstreamwriter.inl:34
namespace f4m_141500710 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// src: Havok 2014.1 SDK, Common/Base/System/Io/Writer/hkStreamWriter.h and Crc/hkCrcStreamWriter.h/.inl
class hkStreamWriter : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual int write(const void* buf, int nbytes) = 0;
};

template<typename T, T poly>
class hkCrcStreamWriter : public hkStreamWriter
{
public:
    virtual hkBool isOk() const;
    virtual int write(const void* ptr, int nbytes);
    static inline T calcPermute(T p);
protected:
    T m_crc;
};

template<typename T, T poly>
hkBool hkCrcStreamWriter<T, poly>::isOk() const
{
    return true;
}

template<typename T, T poly>
T hkCrcStreamWriter<T, poly>::calcPermute(T p)
{
    for (int i = 0; i < 8; ++i)
    {
        if (p & 1)
        {
            p = poly ^ (p >> 1);
        }
        else
        {
            p = p >> 1;
        }
    }
    return p;
}

template<typename T, T poly>
int hkCrcStreamWriter<T, poly>::write(const void* ptr, int nbytes)
{
    const hkUint8* buf = static_cast<const hkUint8*>(ptr);
    T crc = m_crc;
    for (int n = 0; n < nbytes; ++n)
    {
        T permute = calcPermute((crc ^ buf[n]) & 0xff);
        crc = permute ^ (crc >> 8);
    }
    m_crc = crc;
    return nbytes;
}

template class hkCrcStreamWriter<hkUint32, 0xedb88320>;
}   // namespace f4m_141500710
