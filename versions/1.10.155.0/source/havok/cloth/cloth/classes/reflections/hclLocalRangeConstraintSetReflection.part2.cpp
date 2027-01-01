#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <limits.h>
#include <stdint.h>

// @f4 0x141dfbfc0
// cleanupLoadedObjecthclLocalRangeConstraintSetLocalConstraint   hcllocalrangeconstraintsetreflection.cpp:95
namespace f4m_141dfbfd0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclLocalRangeConstraintSetLocalConstraint_f()
{
}
}   // namespace f4m_141dfbfd0

// @f4 0x141dfbfd0
// finishLoadedObjecthclLocalRangeConstraintSet   hcllocalrangeconstraintsetreflection.cpp:147
namespace f4m_141dfbfe0 {
struct Sub10 { int unk00; int unk04; }; // +0x10 subobject
extern "C" void hkStringPtr_ctor(Sub10* p);

// hclConstraintSet: Havok constraint container base (// src: RTTI ??_R0?AVhclConstraintSet@@@8)
struct hclConstraintSet
{
    virtual void vf();
    int unk08;
    int unk0c;
    Sub10 sub10; // +0x10
    hclConstraintSet() { hkStringPtr_ctor(&sub10); }
};

// hclLocalRangeConstraintSet: local-range constraint set (// src: RTTI ??_R0?AVhclLocalRangeConstraintSet@@@8)
struct hclLocalRangeConstraintSet : hclConstraintSet
{
    int field18; // +0x18
    hclLocalRangeConstraintSet() : field18(5) {}
};

void finishLoadedObjecthclLocalRangeConstraintSet_f(hclLocalRangeConstraintSet* p)
{
    if (p)
        new (p) hclLocalRangeConstraintSet();
}
}   // namespace f4m_141dfbfe0

// @f4 0x141dfc010
// cleanupLoadedObjecthclLocalRangeConstraintSet   hcllocalrangeconstraintsetreflection.cpp:153
namespace f4m_141dfc020 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclLocalRangeConstraintSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfc020

// @f4 0x141dfc020
// getVtablehclLocalRangeConstraintSet   hcllocalrangeconstraintsetreflection.cpp:157
namespace f4m_141dfc030 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e88af8[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfc030 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclLocalRangeConstraintSet_f()
{
    ConstraintSet141dfc030 object;
    object.vftable = DAT_142e842b8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e88af8;
}
}   // namespace f4m_141dfc030

// @f4 0x141dfc090
// hclLocalRangeConstraintSet::hclLocalRangeConstraintSet   hcllocalrangeconstraintset.h:137
namespace f4m_141dfc0a0 {
// The default constructor of hclLocalRangeConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (5).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc0a0 {
    NameString_141dfc0a0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141dfc0a0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclLocalRangeConstraintSet : public hclConstraintSet {
public:
    hclLocalRangeConstraintSet();
    virtual ~hclLocalRangeConstraintSet();
};

hclLocalRangeConstraintSet::hclLocalRangeConstraintSet()
{
    type = 5;
}
}   // namespace f4m_141dfc0a0

// @f4 0x141dfc1a0
// hclLocalRangeConstraintSet::`scalar deleting destructor'
namespace f4m_141dfc1b0 {
void hclLocalRangeConstraintSet_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclLocalRangeConstraintSet; REASONED destroys the object and conditionally releases its storage.
void* DeletehclLocalRangeConstraintSet(void* object, uint32_t flags) {
    hclLocalRangeConstraintSet_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 64 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfc1b0

// @f4 0x142b0c8f0
// `dynamic initializer for 'hclLocalRangeConstraintSetClass''   hcllocalrangeconstraintsetreflection.cpp:137
namespace f4m_142b0c900 {
extern unsigned char hclLocalRangeConstraintSetEnums[];
extern unsigned char hclLocalRangeConstraintSetClass_Members_f[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclLocalRangeConstraintSetClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclLocalRangeConstraintSetClass()
{
    hkClass_ctor(hclLocalRangeConstraintSetClass_f, "hclLocalRangeConstraintSet", hclConstraintSetClass, 64, 0, 0, hclLocalRangeConstraintSetEnums, 2, hclLocalRangeConstraintSetClass_Members_f, 5, 0, 0, 0, 3);
}
}   // namespace f4m_142b0c900

// @f4 0x142b0c960
// `dynamic initializer for 'hclLocalRangeConstraintSetClass_Members''   hcllocalrangeconstraintsetreflection.cpp:119
namespace f4m_142b0c970 {
extern uint64_t hclLocalRangeConstraintSetShapeTypeEnum;
extern uint64_t DAT_143860608;

// src: REASONED; Copies the static scalar value.
void init_hclLocalRangeConstraintSetClass_Members() {
    DAT_143860608 = hclLocalRangeConstraintSetShapeTypeEnum;
}
}   // namespace f4m_142b0c970

// @f4 0x142b0c970
// `dynamic initializer for 'hclLocalRangeConstraintSetLocalConstraintClass''   hcllocalrangeconstraintsetreflection.cpp:85
namespace f4m_142b0c980 {
extern unsigned char hclLocalRangeConstraintSet_LocalConstraintClass_Members[];
extern unsigned char hclLocalRangeConstraintSetLocalConstraintClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclLocalRangeConstraintSetLocalConstraintClass()
{
    hkClass_ctor(hclLocalRangeConstraintSetLocalConstraintClass_f, "hclLocalRangeConstraintSetLocalConstraint", 0, 16, 0, 0, 0, 0, hclLocalRangeConstraintSet_LocalConstraintClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c980

// @f4 0x142b0c9d0
// `dynamic initializer for 'hclLocalRangeConstraintSetTypeInfo''   hcllocalrangeconstraintsetreflection.cpp:179
namespace f4m_142b0c9e0 {
typedef void (*FinishObject)(void*, int);
typedef void (*CleanupObject)(void*);

struct ClothTypeInfo
{
    const char* name;
    const char* scopedName;
    FinishObject finish;
    CleanupObject cleanup;
    const void* vtable;
    size_t size;

    void Initialize(const char* typeName, const char* scopedTypeName, FinishObject finishObject,
                    CleanupObject cleanupObject, const void* virtualTable, size_t objectSize)
    {
        name = typeName;
        scopedName = scopedTypeName;
        finish = finishObject;
        cleanup = cleanupObject;
        vtable = virtualTable;
        size = objectSize;
    }
};

extern ClothTypeInfo hclLocalRangeConstraintSetTypeInfo_f;
void finishLoadedObjecthclLocalRangeConstraintSet_f(void* object, int finishing);
void cleanupLoadedObjecthclLocalRangeConstraintSet_2(void* object);
const void* getVtablehclLocalRangeConstraintSet_f();

void init_hclLocalRangeConstraintSetTypeInfo()
{
    hclLocalRangeConstraintSetTypeInfo_f.Initialize("hclLocalRangeConstraintSet", "!hclLocalRangeConstraintSet",
                             finishLoadedObjecthclLocalRangeConstraintSet_f, cleanupLoadedObjecthclLocalRangeConstraintSet_2, getVtablehclLocalRangeConstraintSet_f(), 0x40);
}
}   // namespace f4m_142b0c9e0
