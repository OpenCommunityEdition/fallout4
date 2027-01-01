#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e032c0
// cleanupLoadedObjecthclStretchLinkConstraintSetMxBatch   hclstretchlinkconstraintsetmxreflection.cpp:71
namespace f4m_141e032d0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclStretchLinkConstraintSetMxBatch_f()
{
}
}   // namespace f4m_141e032d0

// @f4 0x141e032d0
// cleanupLoadedObjecthclStretchLinkConstraintSetMxSingle   hclstretchlinkconstraintsetmxreflection.cpp:119
namespace f4m_141e032e0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclStretchLinkConstraintSetMxSingle_f()
{
}
}   // namespace f4m_141e032e0

// @f4 0x141e032e0
// finishLoadedObjecthclStretchLinkConstraintSetMx   hclstretchlinkconstraintsetmxreflection.cpp:168
namespace f4m_141e032f0 {
extern "C" void hkStringPtr_ctor(void* p);

// src: RTTI (vtable of the cloth constraint-set base)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual void update() {}
    uint64_t m_padding;
};

// src: RTTI (secondary base of the stretch-link constraint set)
class EmptyBase {
public:
    EmptyBase() { hkStringPtr_ctor(this); }
    uint64_t m_padding;
};

// src: RTTI (stretch-link constraint set with per-link maximums)
class hclStretchLinkConstraintSetMx : public hclConstraintSet, public EmptyBase {
public:
    hclStretchLinkConstraintSetMx();
    virtual void update() {}
    uint32_t m_linkCount;
};

hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx() {
    m_linkCount = 15;
}

// src: RTTI (in-place construction of an hclStretchLinkConstraintSetMx)
void finishLoadedObjecthclStretchLinkConstraintSetMx_f(hclStretchLinkConstraintSetMx* p) {
    if (!p) return;
    new (p) hclStretchLinkConstraintSetMx();
}
}   // namespace f4m_141e032f0

// @f4 0x141e03320
// cleanupLoadedObjecthclStretchLinkConstraintSetMx   hclstretchlinkconstraintsetmxreflection.cpp:174
namespace f4m_141e03330 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclStretchLinkConstraintSetMx_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e03330

// @f4 0x141e03330
// getVtablehclStretchLinkConstraintSetMx   hclstretchlinkconstraintsetmxreflection.cpp:178
namespace f4m_141e03340 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e8e3a8[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141e03340 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclStretchLinkConstraintSetMx_f()
{
    ConstraintSet141e03340 object;
    object.vftable = DAT_142e842b8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e8e3a8;
}
}   // namespace f4m_141e03340

// @f4 0x141e033c0
// hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx   hclstretchlinkconstraintsetmx.h:96
namespace f4m_141e033d0 {
// The default constructor of hclStretchLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (15).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e033d0 {
    NameString_141e033d0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e033d0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclStretchLinkConstraintSetMx : public hclConstraintSet {
public:
    hclStretchLinkConstraintSetMx();
    virtual ~hclStretchLinkConstraintSetMx();
};

hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx()
{
    type = 15;
}
}   // namespace f4m_141e033d0

// @f4 0x141e035d0
// hclStretchLinkConstraintSetMx::`scalar deleting destructor'
namespace f4m_141e035e0 {
void hclStretchLinkConstraintSetMx_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclStretchLinkConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclStretchLinkConstraintSetMx(void* object, uint32_t flags) {
    hclStretchLinkConstraintSetMx_dtor(object);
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
}   // namespace f4m_141e035e0

// @f4 0x142b0f420
// `dynamic initializer for 'hclStretchLinkConstraintSetMxBatchClass''   hclstretchlinkconstraintsetmxreflection.cpp:61
namespace f4m_142b0f430 {
extern unsigned char hclStretchLinkConstraintSetMx_BatchClass_Members[];
extern unsigned char hclStretchLinkConstraintSetMxBatchClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStretchLinkConstraintSetMxBatchClass()
{
    hkClass_ctor(hclStretchLinkConstraintSetMxBatchClass_f, "hclStretchLinkConstraintSetMxBatch", 0, 192, 0, 0, 0, 0, hclStretchLinkConstraintSetMx_BatchClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f430

// @f4 0x142b0f480
// `dynamic initializer for 'hclStretchLinkConstraintSetMxClass''   hclstretchlinkconstraintsetmxreflection.cpp:158
namespace f4m_142b0f490 {
extern unsigned char hclStretchLinkConstraintSetMxClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclStretchLinkConstraintSetMxClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStretchLinkConstraintSetMxClass()
{
    hkClass_ctor(hclStretchLinkConstraintSetMxClass_f, "hclStretchLinkConstraintSetMx", hclConstraintSetClass, 64, 0, 0, 0, 0, hclStretchLinkConstraintSetMxClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f490

// @f4 0x142b0f4f0
// `dynamic initializer for 'hclStretchLinkConstraintSetMxSingleClass''   hclstretchlinkconstraintsetmxreflection.cpp:109
namespace f4m_142b0f500 {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;

extern hkClass hclStretchLinkConstraintSetMxSingleClass_f;
extern const hkClassMember hclStretchLinkConstraintSetMx_SingleClass_Members[];

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, int describedVersion);

// Constructs the reflection class of hclStretchLinkConstraintSetMxSingle at startup.
void init_hclStretchLinkConstraintSetMxSingleClass()
{
    hkClass_ctor(&hclStretchLinkConstraintSetMxSingleClass_f, "hclStretchLinkConstraintSetMxSingle", 0, 0x10, 0, 0, 0, 0, hclStretchLinkConstraintSetMx_SingleClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b0f500

// @f4 0x142b0f550
// `dynamic initializer for 'hclStretchLinkConstraintSetMxTypeInfo''   hclstretchlinkconstraintsetmxreflection.cpp:200
namespace f4m_142b0f560 {
extern const char* hclStretchLinkConstraintSetMxTypeInfo_f;
extern const char* DAT_146573b88;
extern void* DAT_146573b90;
extern void* DAT_146573b98;
extern void* DAT_146573ba0;
extern unsigned __int64 DAT_146573ba8;
void* getVtablehclStretchLinkConstraintSetMx_f();
void finishLoadedObjecthclStretchLinkConstraintSetMx_f(void* apObject);
void cleanupLoadedObjecthclStretchLinkConstraintSetMx_f(void* apObject);

void init_hclStretchLinkConstraintSetMxTypeInfo()
{
	void* pType = getVtablehclStretchLinkConstraintSetMx_f();
	hclStretchLinkConstraintSetMxTypeInfo_f = "hclStretchLinkConstraintSetMx";
	DAT_146573b88 = "!hclStretchLinkConstraintSetMx";
	DAT_146573b90 = finishLoadedObjecthclStretchLinkConstraintSetMx_f;
	DAT_146573b98 = cleanupLoadedObjecthclStretchLinkConstraintSetMx_f;
	DAT_146573ba0 = pType;
	DAT_146573ba8 = 0x40;
}
}   // namespace f4m_142b0f560
