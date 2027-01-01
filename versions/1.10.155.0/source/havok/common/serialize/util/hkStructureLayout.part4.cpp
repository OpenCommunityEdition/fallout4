#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417fa090
// hkStructureLayout::hkStructureLayout   hkstructurelayout.cpp:77
namespace f4m_1417fa0a0 {
struct Object;

struct Object
{
    int m0; // +0x0
};

extern int hkStructureLayout_HostLayoutRules;

Object* hkStructureLayout_ctor(Object* apArg1)
{
    apArg1->m0 = hkStructureLayout_HostLayoutRules;
    return apArg1;
}
}   // namespace f4m_1417fa0a0

// @f4 0x1417fa0b0
// hkStructureLayout::hkStructureLayout   hkstructurelayout.cpp:120
namespace f4m_1417fa0c0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


Object2* hkStructureLayout_ctor_2(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    return apArg1;
}
}   // namespace f4m_1417fa0c0

// @f4 0x1417fa0c0
// hkStructureLayout::computeMemberOffsetsInplace   hkstructurelayout.cpp:436
namespace f4m_1417fa0d0 {
// src: PC_PDB_2019 0x1417fa0d0 (declaration types; members are read and written at byte offsets)

uint8_t* hkMapBase_findKey(uint8_t*, uint64_t);
void retargetClassInplace(uint8_t*, uint8_t*, uint8_t*, uint32_t);

void hkStructureLayout_computeMemberOffsetsInplace(uint8_t* self, uint8_t* a1, uint8_t* a2, uint32_t a3)
{
    uint8_t* r0;
    r0 = hkMapBase_findKey(a2, (uint64_t)a1);
    if (((int32_t)r0 > (int32_t)*(uint32_t*)(a2 + 0xc))) {
        retargetClassInplace(a1, self, a2, a3);
    }
}
}   // namespace f4m_1417fa0d0

// @f4 0x1417fa320
// getLayoutAlignment   hkstructurelayout.cpp:219
namespace f4m_1417fa330 {
// src: Havok SDK (hkClass.h)
class hkClass {
public:
    int getNumMembers() const;
    const hkClassMember& getMember(int memberIndex) const;
};

const hkClass& hkClassMember_getStructClass(const hkClassMember& member);   // hkClassMember::getStructClass

// The alignment a member needs in a layout whose pointers are bytesInPointer bytes wide.
// src: PC_PDB_2019 0x1417fa330
int getLayoutAlignment(const hkClassMember& member, hkClassMember::Type memType, int bytesInPointer)
{
    int align = -1;
    switch (memType) {
    case hkClassMember::TYPE_VOID:
    case hkClassMember::TYPE_BOOL:
    case hkClassMember::TYPE_CHAR:
    case hkClassMember::TYPE_INT8:
    case hkClassMember::TYPE_UINT8:
    case hkClassMember::TYPE_INT16:
    case hkClassMember::TYPE_UINT16:
    case hkClassMember::TYPE_INT32:
    case hkClassMember::TYPE_UINT32:
    case hkClassMember::TYPE_INT64:
    case hkClassMember::TYPE_UINT64:
    case hkClassMember::TYPE_REAL:
    case hkClassMember::TYPE_VECTOR4:
    case hkClassMember::TYPE_QUATERNION:
    case hkClassMember::TYPE_MATRIX3:
    case hkClassMember::TYPE_ROTATION:
    case hkClassMember::TYPE_QSTRANSFORM:
    case hkClassMember::TYPE_MATRIX4:
    case hkClassMember::TYPE_TRANSFORM:
    case hkClassMember::TYPE_ENUM:
    case hkClassMember::TYPE_FLAGS:
    case hkClassMember::TYPE_HALF:
    case hkClassMember::TYPE_RELARRAY:
        align = member.getAlignment();
        break;
    case hkClassMember::TYPE_POINTER:
    case hkClassMember::TYPE_FUNCTIONPOINTER:
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_SIMPLEARRAY:
    case hkClassMember::TYPE_HOMOGENEOUSARRAY:
    case hkClassMember::TYPE_VARIANT:
    case hkClassMember::TYPE_CSTRING:
    case hkClassMember::TYPE_ULONG:
    case hkClassMember::TYPE_STRINGPTR:
        align = bytesInPointer;
        break;
    case hkClassMember::TYPE_ZERO:
        align = getLayoutAlignment(member, member.getSubType(), bytesInPointer);
        break;
    case hkClassMember::TYPE_STRUCT: {
        align = 1;
        const hkClass& k = hkClassMember_getStructClass(member);
        for (int i = 0; i < k.getNumMembers(); ++i) {
            const hkClassMember& m = k.getMember(i);
            int a = getLayoutAlignment(m, m.getType(), bytesInPointer);
            if (a > align)
                align = a;
        }
        break;
    }
    case hkClassMember::TYPE_INPLACEARRAY:
    default:
        break;
    }

    int forced = member.getFlags().get(hkClassMember::ALIGN_8 | hkClassMember::ALIGN_16 | hkClassMember::ALIGN_32);
    if (forced) {
        int a = forced == hkClassMember::ALIGN_32 ? 32 : (forced == hkClassMember::ALIGN_16 ? 16 : 8);
        if (a > align)
            align = a;
    }
    return align;
}
}   // namespace f4m_1417fa330

// @f4 0x1417fa490
// s_setOffset   hkstructurelayout.cpp:305
namespace f4m_1417fa4a0 {
struct Obj_1417fa4a0
{
    char pad[30];
    short f;
};

void s_setOffset_f(Obj_1417fa4a0* p, short v)
{
    p->f = v;
}
}   // namespace f4m_1417fa4a0

// @f4 0x1417fa980
// hkArrayBase<hkClass *>::_insertAt   hkarray.inl:436
namespace f4m_1417fa990 {
// src: PC_PDB_2019 0x1417fa990
// hkArrayBase<hkClass*>::_insertAt
// Inserts one element at the given index by forwarding to the counted overload.

class hkMemoryAllocator
{
};

class hkClass;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const& t);
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const& t)
{
	_insertAt(alloc, i, &t, 1);
}

template void hkArrayBase<hkClass*>::_insertAt(hkMemoryAllocator& alloc, int i, hkClass* const& t);
}   // namespace f4m_1417fa990

// @f4 0x142ae1e60
// `dynamic initializer for 'hkStructureLayout::HostLayoutRules''   hkstructurelayout.cpp:70
namespace f4m_142ae1e70 {
extern int32_t endianChecker;
extern bool    DAT_143830bfd;

// Static initialiser: whether the configured mode is 1.
void init_HostLayoutRules()
{
    DAT_143830bfd = endianChecker == 1;
}
}   // namespace f4m_142ae1e70
