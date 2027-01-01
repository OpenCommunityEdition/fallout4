#include "f4_common.h"


// @f4 0x141df5b10
// cleanupLoadedObjecthclBonePlanesConstraintSetBonePlane   hclboneplanesconstraintsetreflection.cpp:70
namespace f4m_141df5b20 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBonePlanesConstraintSetBonePlane_f()
{
}
}   // namespace f4m_141df5b20

// @f4 0x141df5b60
// cleanupLoadedObjecthclBonePlanesConstraintSet   hclboneplanesconstraintsetreflection.cpp:125
namespace f4m_141df5b70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBonePlanesConstraintSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df5b70

// @f4 0x141df5b70
// getVtablehclBonePlanesConstraintSet   hclboneplanesconstraintsetreflection.cpp:129
namespace f4m_141df5b80 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e85b18[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141df5b80 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclBonePlanesConstraintSet_f()
{
    ConstraintSet141df5b80 object;
    object.vftable = DAT_142e842b8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e85b18;
}
}   // namespace f4m_141df5b80

// @f4 0x141df5bd0
// hclBonePlanesConstraintSet::hclBonePlanesConstraintSet   hclboneplanesconstraintset.h:96
namespace f4m_141df5be0 {
// The default constructor of hclBonePlanesConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (10).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df5be0 {
    NameString_141df5be0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df5be0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBonePlanesConstraintSet : public hclConstraintSet {
public:
    hclBonePlanesConstraintSet();
    virtual ~hclBonePlanesConstraintSet();
};

hclBonePlanesConstraintSet::hclBonePlanesConstraintSet()
{
    type = 10;
}
}   // namespace f4m_141df5be0

// @f4 0x141df5ce0
// hclBonePlanesConstraintSet::`scalar deleting destructor'
namespace f4m_141df5cf0 {
void hclBonePlanesConstraintSet_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBonePlanesConstraintSet; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBonePlanesConstraintSet(void* object, uint32_t flags) {
    hclBonePlanesConstraintSet_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 56 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df5cf0

// @f4 0x142b0b2a0
// `dynamic initializer for 'hclBonePlanesConstraintSetBonePlaneClass''   hclboneplanesconstraintsetreflection.cpp:60
namespace f4m_142b0b2b0 {
extern unsigned char hclBonePlanesConstraintSet_BonePlaneClass_Members[];
extern unsigned char hclBonePlanesConstraintSetBonePlaneClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBonePlanesConstraintSetBonePlaneClass()
{
    hkClass_ctor(hclBonePlanesConstraintSetBonePlaneClass_f, "hclBonePlanesConstraintSetBonePlane", 0, 32, 0, 0, 0, 0, hclBonePlanesConstraintSet_BonePlaneClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0b2b0

// @f4 0x142b0b300
// `dynamic initializer for 'hclBonePlanesConstraintSetClass''   hclboneplanesconstraintsetreflection.cpp:109
namespace f4m_142b0b310 {
extern unsigned char hclBonePlanesConstraintSetClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclBonePlanesConstraintSetClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBonePlanesConstraintSetClass()
{
    hkClass_ctor(hclBonePlanesConstraintSetClass_f, "hclBonePlanesConstraintSet", hclConstraintSetClass, 56, 0, 0, 0, 0, hclBonePlanesConstraintSetClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0b310

// @f4 0x142b0b370
// `dynamic initializer for 'hclBonePlanesConstraintSetTypeInfo''   hclboneplanesconstraintsetreflection.cpp:151
namespace f4m_142b0b380 {
extern const void* hclBonePlanesConstraintSetTypeInfo_f;
extern const void* DAT_146571008;
extern void (*DAT_146571010)();
extern void (*DAT_146571018)();
extern void* DAT_146571020;
extern unsigned __int64 DAT_146571028;
extern char DAT_142ddfad0[];
extern char DAT_142e85b90[];
void* getVtablehclBonePlanesConstraintSet_f();
void finishLoadedObjecthclBonePlanesConstraintSet();
void cleanupLoadedObjecthclBonePlanesConstraintSet_f();

void init_hclBonePlanesConstraintSetTypeInfo()
{
	void* pResult = getVtablehclBonePlanesConstraintSet_f();
	hclBonePlanesConstraintSetTypeInfo_f = DAT_142ddfad0;
	DAT_146571008 = DAT_142e85b90;
	DAT_146571010 = finishLoadedObjecthclBonePlanesConstraintSet;
	DAT_146571018 = cleanupLoadedObjecthclBonePlanesConstraintSet_f;
	DAT_146571020 = pResult;
	DAT_146571028 = 0x38;
}
}   // namespace f4m_142b0b380
