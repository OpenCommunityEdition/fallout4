#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df3ee0
// cleanupLoadedObjecthclAntiPinchConstraintSetPerParticle   hclantipinchconstraintsetreflection.cpp:70
namespace f4m_141df3ef0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclAntiPinchConstraintSetPerParticle_f()
{
}
}   // namespace f4m_141df3ef0

// @f4 0x141df3f30
// cleanupLoadedObjecthclAntiPinchConstraintSet   hclantipinchconstraintsetreflection.cpp:127
namespace f4m_141df3f40 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclAntiPinchConstraintSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df3f40

// @f4 0x141df3f40
// getVtablehclAntiPinchConstraintSet   hclantipinchconstraintsetreflection.cpp:131
namespace f4m_141df3f50 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e84318[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141df3f50 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclAntiPinchConstraintSet_f()
{
    ConstraintSet141df3f50 object;
    object.vftable = DAT_142e842b8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e84318;
}
}   // namespace f4m_141df3f50

// @f4 0x141df3fb0
// hclAntiPinchConstraintSet::hclAntiPinchConstraintSet   hclantipinchconstraintset.h:159
namespace f4m_141df3fc0 {
// The default constructor of hclAntiPinchConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (19).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df3fc0 {
    NameString_141df3fc0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df3fc0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    hclAntiPinchConstraintSet();
    virtual ~hclAntiPinchConstraintSet();
};

hclAntiPinchConstraintSet::hclAntiPinchConstraintSet()
{
    type = 19;
}
}   // namespace f4m_141df3fc0

// @f4 0x141df3ff0
// hclConstraintSet::hclConstraintSet   hclconstraintset.h:133
namespace f4m_141df4000 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
	unsigned int u18;
};
extern void* DAT_142e842b8[];
void hkStringPtr_ctor(void* apThis);

Object* hclConstraintSet_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142e842b8;
	hkStringPtr_ctor(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141df4000

// @f4 0x141df4150
// hclAntiPinchConstraintSet::`scalar deleting destructor'
namespace f4m_141df4160 {
void hclAntiPinchConstraintSet_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclAntiPinchConstraintSet; REASONED destroys the object and conditionally releases its storage.
void* DeletehclAntiPinchConstraintSet(void* object, uint32_t flags) {
    hclAntiPinchConstraintSet_dtor(object);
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
}   // namespace f4m_141df4160

// @f4 0x142b0a9d0
// `dynamic initializer for 'hclAntiPinchConstraintSetClass''   hclantipinchconstraintsetreflection.cpp:111
namespace f4m_142b0a9e0 {
extern unsigned char hclAntiPinchConstraintSetClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclAntiPinchConstraintSetClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclAntiPinchConstraintSetClass()
{
    hkClass_ctor(hclAntiPinchConstraintSetClass_f, "hclAntiPinchConstraintSet", hclConstraintSetClass, 64, 0, 0, 0, 0, hclAntiPinchConstraintSetClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace f4m_142b0a9e0

// @f4 0x142b0aa40
// `dynamic initializer for 'hclAntiPinchConstraintSetPerParticleClass''   hclantipinchconstraintsetreflection.cpp:60
namespace f4m_142b0aa50 {
extern unsigned char hclAntiPinchConstraintSet_PerParticleClass_Members[];
extern unsigned char hclAntiPinchConstraintSetPerParticleClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclAntiPinchConstraintSetPerParticleClass()
{
    hkClass_ctor(hclAntiPinchConstraintSetPerParticleClass_f, "hclAntiPinchConstraintSetPerParticle", 0, 4, 0, 0, 0, 0, hclAntiPinchConstraintSet_PerParticleClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0aa50

// @f4 0x142b0aab0
// `dynamic initializer for 'hclAntiPinchConstraintSetTypeInfo''   hclantipinchconstraintsetreflection.cpp:153
namespace f4m_142b0aac0 {
extern const char* hclAntiPinchConstraintSetTypeInfo_f;
extern const char* DAT_1465709e8;
extern void* DAT_1465709f0;
extern void* DAT_1465709f8;
extern void* DAT_146570a00;
extern unsigned __int64 DAT_146570a08;
void* getVtablehclAntiPinchConstraintSet_f();
void finishLoadedObjecthclAntiPinchConstraintSet(void* apObject);
void cleanupLoadedObjecthclAntiPinchConstraintSet_f(void* apObject);

void init_hclAntiPinchConstraintSetTypeInfo()
{
	void* pType = getVtablehclAntiPinchConstraintSet_f();
	hclAntiPinchConstraintSetTypeInfo_f = "hclAntiPinchConstraintSet";
	DAT_1465709e8 = "!hclAntiPinchConstraintSet";
	DAT_1465709f0 = finishLoadedObjecthclAntiPinchConstraintSet;
	DAT_1465709f8 = cleanupLoadedObjecthclAntiPinchConstraintSet_f;
	DAT_146570a00 = pType;
	DAT_146570a08 = 0x40;
}
}   // namespace f4m_142b0aac0
