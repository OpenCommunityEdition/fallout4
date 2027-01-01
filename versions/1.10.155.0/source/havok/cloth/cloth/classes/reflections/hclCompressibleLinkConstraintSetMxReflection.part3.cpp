#include "f4_common.h"
#include <stdint.h>
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141dfa770
// cleanupLoadedObjecthclCompressibleLinkConstraintSetMxBatch   hclcompressiblelinkconstraintsetmxreflection.cpp:73
namespace f4m_141dfa780 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclCompressibleLinkConstraintSetMxBatch_f()
{
}
}   // namespace f4m_141dfa780

// @f4 0x141dfa780
// cleanupLoadedObjecthclCompressibleLinkConstraintSetMxSingle   hclcompressiblelinkconstraintsetmxreflection.cpp:123
namespace f4m_141dfa790 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclCompressibleLinkConstraintSetMxSingle_f()
{
}
}   // namespace f4m_141dfa790

// @f4 0x141dfa7d0
// cleanupLoadedObjecthclCompressibleLinkConstraintSetMx   hclcompressiblelinkconstraintsetmxreflection.cpp:178
namespace f4m_141dfa7e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclCompressibleLinkConstraintSetMx_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfa7e0

// @f4 0x141dfa7e0
// getVtablehclCompressibleLinkConstraintSetMx   hclcompressiblelinkconstraintsetmxreflection.cpp:182
namespace f4m_141dfa7f0 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e879c8[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141dfa7f0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclCompressibleLinkConstraintSetMx_f()
{
    ConstraintSet141dfa7f0 object;
    object.vftable = DAT_142e842b8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e879c8;
}
}   // namespace f4m_141dfa7f0

// @f4 0x141dfa870
// hclCompressibleLinkConstraintSetMx::hclCompressibleLinkConstraintSetMx   hclcompressiblelinkconstraintsetmx.h:101
namespace f4m_141dfa880 {
// The default constructor of hclCompressibleLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (21).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfa880 {
    NameString_141dfa880() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141dfa880   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSetMx : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSetMx();
    virtual ~hclCompressibleLinkConstraintSetMx();
};

hclCompressibleLinkConstraintSetMx::hclCompressibleLinkConstraintSetMx()
{
    type = 21;
}
}   // namespace f4m_141dfa880

// @f4 0x141dfaa80
// hclCompressibleLinkConstraintSetMx::`scalar deleting destructor'
namespace f4m_141dfaa90 {
void hclCompressibleLinkConstraintSetMx_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclCompressibleLinkConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclCompressibleLinkConstraintSetMx(void* object, uint32_t flags) {
    hclCompressibleLinkConstraintSetMx_dtor(object);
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
}   // namespace f4m_141dfaa90

// @f4 0x142b0c150
// `dynamic initializer for 'hclCompressibleLinkConstraintSetMxBatchClass''   hclcompressiblelinkconstraintsetmxreflection.cpp:63
namespace f4m_142b0c160 {
extern unsigned char hclCompressibleLinkConstraintSetMx_BatchClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetMxBatchClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetMxBatchClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetMxBatchClass_f, "hclCompressibleLinkConstraintSetMxBatch", 0, 320, 0, 0, 0, 0, hclCompressibleLinkConstraintSetMx_BatchClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c160

// @f4 0x142b0c1b0
// `dynamic initializer for 'hclCompressibleLinkConstraintSetMxClass''   hclcompressiblelinkconstraintsetmxreflection.cpp:162
namespace f4m_142b0c1c0 {
extern unsigned char hclCompressibleLinkConstraintSetMxClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclCompressibleLinkConstraintSetMxClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetMxClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetMxClass_f, "hclCompressibleLinkConstraintSetMx", hclConstraintSetClass, 64, 0, 0, 0, 0, hclCompressibleLinkConstraintSetMxClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c1c0

// @f4 0x142b0c220
// `dynamic initializer for 'hclCompressibleLinkConstraintSetMxSingleClass''   hclcompressiblelinkconstraintsetmxreflection.cpp:113
namespace f4m_142b0c230 {
extern unsigned char hclCompressibleLinkConstraintSetMx_SingleClass_Members[];
extern unsigned char hclCompressibleLinkConstraintSetMxSingleClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCompressibleLinkConstraintSetMxSingleClass()
{
    hkClass_ctor(hclCompressibleLinkConstraintSetMxSingleClass_f, "hclCompressibleLinkConstraintSetMxSingle", 0, 20, 0, 0, 0, 0, hclCompressibleLinkConstraintSetMx_SingleClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142b0c230

// @f4 0x142b0c280
// `dynamic initializer for 'hclCompressibleLinkConstraintSetMxTypeInfo''   hclcompressiblelinkconstraintsetmxreflection.cpp:204
namespace f4m_142b0c290 {
extern const char* hclCompressibleLinkConstraintSetMxTypeInfo_f;
extern const char* DAT_146571998;
extern void* DAT_1465719a0;
extern void* DAT_1465719a8;
extern void* DAT_1465719b0;
extern unsigned __int64 DAT_1465719b8;
void* getVtablehclCompressibleLinkConstraintSetMx_f();
void finishLoadedObjecthclCompressibleLinkConstraintSetMx(void* apObject);
void cleanupLoadedObjecthclCompressibleLinkConstraintSetMx_f(void* apObject);

void init_hclCompressibleLinkConstraintSetMxTypeInfo()
{
	void* pType = getVtablehclCompressibleLinkConstraintSetMx_f();
	hclCompressibleLinkConstraintSetMxTypeInfo_f = "hclCompressibleLinkConstraintSetMx";
	DAT_146571998 = "!hclCompressibleLinkConstraintSetMx";
	DAT_1465719a0 = finishLoadedObjecthclCompressibleLinkConstraintSetMx;
	DAT_1465719a8 = cleanupLoadedObjecthclCompressibleLinkConstraintSetMx_f;
	DAT_1465719b0 = pType;
	DAT_1465719b8 = 0x40;
}
}   // namespace f4m_142b0c290
