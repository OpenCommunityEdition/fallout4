#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df4780
// cleanupLoadedObjecthclBendLinkConstraintSetMxBatch   hclbendlinkconstraintsetmxreflection.cpp:75
namespace f4m_141df4790 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBendLinkConstraintSetMxBatch_f()
{
}
}   // namespace f4m_141df4790

// @f4 0x141df4790
// cleanupLoadedObjecthclBendLinkConstraintSetMxSingle   hclbendlinkconstraintsetmxreflection.cpp:127
namespace f4m_141df47a0 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBendLinkConstraintSetMxSingle_f()
{
}
}   // namespace f4m_141df47a0

// @f4 0x141df47e0
// cleanupLoadedObjecthclBendLinkConstraintSetMx   hclbendlinkconstraintsetmxreflection.cpp:182
namespace f4m_141df47f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBendLinkConstraintSetMx_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df47f0

// @f4 0x141df47f0
// getVtablehclBendLinkConstraintSetMx   hclbendlinkconstraintsetmxreflection.cpp:186
namespace f4m_141df4800 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e84b88[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141df4800 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclBendLinkConstraintSetMx_f()
{
    ConstraintSet141df4800 object;
    object.vftable = DAT_142e842b8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e84b88;
}
}   // namespace f4m_141df4800

// @f4 0x141df4880
// hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx   hclbendlinkconstraintsetmx.h:107
namespace f4m_141df4890 {
// The default constructor of hclBendLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (14).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df4890 {
    NameString_141df4890() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141df4890   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendLinkConstraintSetMx : public hclConstraintSet {
public:
    hclBendLinkConstraintSetMx();
    virtual ~hclBendLinkConstraintSetMx();
};

hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx()
{
    type = 14;
}
}   // namespace f4m_141df4890

// @f4 0x141df4ab0
// hclBendLinkConstraintSetMx::`scalar deleting destructor'
namespace f4m_141df4ac0 {
void hclBendLinkConstraintSetMx_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBendLinkConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBendLinkConstraintSetMx(void* object, uint32_t flags) {
    hclBendLinkConstraintSetMx_dtor(object);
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
}   // namespace f4m_141df4ac0

// @f4 0x142b0ad10
// `dynamic initializer for 'hclBendLinkConstraintSetMxBatchClass''   hclbendlinkconstraintsetmxreflection.cpp:65
namespace f4m_142b0ad20 {
extern unsigned char hclBendLinkConstraintSetMx_BatchClass_Members[];
extern unsigned char hclBendLinkConstraintSetMxBatchClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBendLinkConstraintSetMxBatchClass()
{
    hkClass_ctor(hclBendLinkConstraintSetMxBatchClass_f, "hclBendLinkConstraintSetMxBatch", 0, 448, 0, 0, 0, 0, hclBendLinkConstraintSetMx_BatchClass_Members, 8, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ad20

// @f4 0x142b0ad70
// `dynamic initializer for 'hclBendLinkConstraintSetMxClass''   hclbendlinkconstraintsetmxreflection.cpp:166
namespace f4m_142b0ad80 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass hclBendLinkConstraintSetMxClass_f;                // hclBendLinkConstraintSetMxClass
extern hkClass hclConstraintSetClass;                // its parent class
extern const hkClassMember hclBendLinkConstraintSetMxClass_Members[]; // its member table

// src: STRING "hclBendLinkConstraintSetMx" (static construction of its reflection class)
void InitHclBendLinkConstraintSetMxClass()
{
    hkClass_ctor(&hclBendLinkConstraintSetMxClass_f, "hclBendLinkConstraintSetMx", &hclConstraintSetClass, 0x40, 0, 0, 0, 0, hclBendLinkConstraintSetMxClass_Members, 2, 0,
                  0, 0, 0);
}
}   // namespace f4m_142b0ad80

// @f4 0x142b0ade0
// `dynamic initializer for 'hclBendLinkConstraintSetMxSingleClass''   hclbendlinkconstraintsetmxreflection.cpp:117
namespace f4m_142b0adf0 {
extern unsigned char hclBendLinkConstraintSetMx_SingleClass_Members[];
extern unsigned char hclBendLinkConstraintSetMxSingleClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBendLinkConstraintSetMxSingleClass()
{
    hkClass_ctor(hclBendLinkConstraintSetMxSingleClass_f, "hclBendLinkConstraintSetMxSingle", 0, 28, 0, 0, 0, 0, hclBendLinkConstraintSetMx_SingleClass_Members, 8, 0, 0, 0, 0);
}
}   // namespace f4m_142b0adf0

// @f4 0x142b0ae40
// `dynamic initializer for 'hclBendLinkConstraintSetMxTypeInfo''   hclbendlinkconstraintsetmxreflection.cpp:208
namespace f4m_142b0ae50 {
// src: modding community (Havok hkTypeInfo)
struct hkTypeInfo_142b0ae50
{
    const char* typeName;       // 0x00
    const char* scopedName;     // 0x08
    void (*finishLoaded)();     // 0x10
    void (*cleanupLoaded)();    // 0x18
    const void* vtable;         // 0x20
    uint64_t    size;           // 0x28
};

extern hkTypeInfo_142b0ae50 hclBendLinkConstraintSetMxTypeInfo_f;

const void* getVtablehclBendLinkConstraintSetMx_f(); // the class's vtable
void        finishLoadedObjecthclBendLinkConstraintSetMx(); // finishes a loaded object
void        cleanupLoadedObjecthclBendLinkConstraintSetMx_2(); // cleans up a loaded object

// Static initialiser: the type info of hclBendLinkConstraintSetMx.
void init_hclBendLinkConstraintSetMxTypeInfo()
{
    const void* vtable = getVtablehclBendLinkConstraintSetMx_f();
    hclBendLinkConstraintSetMxTypeInfo_f.typeName = "hclBendLinkConstraintSetMx";
    hclBendLinkConstraintSetMxTypeInfo_f.scopedName = "!hclBendLinkConstraintSetMx";
    hclBendLinkConstraintSetMxTypeInfo_f.finishLoaded = finishLoadedObjecthclBendLinkConstraintSetMx;
    hclBendLinkConstraintSetMxTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthclBendLinkConstraintSetMx_2;
    hclBendLinkConstraintSetMxTypeInfo_f.vtable = vtable;
    hclBendLinkConstraintSetMxTypeInfo_f.size = 0x40;
}
}   // namespace f4m_142b0ae50
