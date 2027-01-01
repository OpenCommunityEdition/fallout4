#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02550
// cleanupLoadedObjecthclStandardLinkConstraintSetMxBatch   hclstandardlinkconstraintsetmxreflection.cpp:72
namespace f4m_141e02560 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclStandardLinkConstraintSetMxBatch_f()
{
}
}   // namespace f4m_141e02560

// @f4 0x141e02560
// cleanupLoadedObjecthclStandardLinkConstraintSetMxSingle   hclstandardlinkconstraintsetmxreflection.cpp:121
namespace f4m_141e02570 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclStandardLinkConstraintSetMxSingle_f()
{
}
}   // namespace f4m_141e02570

// @f4 0x141e025b0
// cleanupLoadedObjecthclStandardLinkConstraintSetMx   hclstandardlinkconstraintsetmxreflection.cpp:176
namespace f4m_141e025c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclStandardLinkConstraintSetMx_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e025c0

// @f4 0x141e025c0
// getVtablehclStandardLinkConstraintSetMx   hclstandardlinkconstraintsetmxreflection.cpp:180
namespace f4m_141e025d0 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e842b8[];
extern const void* const DAT_142e8d148[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141e025d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclStandardLinkConstraintSetMx_f()
{
    ConstraintSet141e025d0 object;
    object.vftable = DAT_142e842b8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e8d148;
}
}   // namespace f4m_141e025d0

// @f4 0x141e02650
// hclStandardLinkConstraintSetMx::hclStandardLinkConstraintSetMx   hclstandardlinkconstraintsetmx.h:99
namespace f4m_141e02660 {
// The default constructor of hclStandardLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (13).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02660 {
    NameString_141e02660() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString_141e02660   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSetMx : public hclConstraintSet {
public:
    hclStandardLinkConstraintSetMx();
    virtual ~hclStandardLinkConstraintSetMx();
};

hclStandardLinkConstraintSetMx::hclStandardLinkConstraintSetMx()
{
    type = 13;
}
}   // namespace f4m_141e02660

// @f4 0x141e02860
// hclStandardLinkConstraintSetMx::`scalar deleting destructor'
namespace f4m_141e02870 {
void hclStandardLinkConstraintSetMx_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclStandardLinkConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclStandardLinkConstraintSetMx(void* object, uint32_t flags) {
    hclStandardLinkConstraintSetMx_dtor(object);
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
}   // namespace f4m_141e02870

// @f4 0x142b0ed90
// `dynamic initializer for 'hclStandardLinkConstraintSetMxBatchClass''   hclstandardlinkconstraintsetmxreflection.cpp:62
namespace f4m_142b0eda0 {
extern unsigned char hclStandardLinkConstraintSetMx_BatchClass_Members[];
extern unsigned char hclStandardLinkConstraintSetMxBatchClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStandardLinkConstraintSetMxBatchClass()
{
    hkClass_ctor(hclStandardLinkConstraintSetMxBatchClass_f, "hclStandardLinkConstraintSetMxBatch", 0, 256, 0, 0, 0, 0, hclStandardLinkConstraintSetMx_BatchClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace f4m_142b0eda0

// @f4 0x142b0edf0
// `dynamic initializer for 'hclStandardLinkConstraintSetMxClass''   hclstandardlinkconstraintsetmxreflection.cpp:160
namespace f4m_142b0ee00 {
extern unsigned char hclStandardLinkConstraintSetMxClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclStandardLinkConstraintSetMxClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStandardLinkConstraintSetMxClass()
{
    hkClass_ctor(hclStandardLinkConstraintSetMxClass_f, "hclStandardLinkConstraintSetMx", hclConstraintSetClass, 64, 0, 0, 0, 0, hclStandardLinkConstraintSetMxClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0ee00

// @f4 0x142b0ee60
// `dynamic initializer for 'hclStandardLinkConstraintSetMxSingleClass''   hclstandardlinkconstraintsetmxreflection.cpp:111
namespace f4m_142b0ee70 {
extern "C" {
    extern char hclStandardLinkConstraintSetMxSingleClass_f;
    extern char hclStandardLinkConstraintSetMx_SingleClass_Members;
    void hkClass_ctor(void* dst, const char* name, void* p, int a,
                       unsigned long long a5, unsigned int a6,
                       unsigned long long a7, unsigned int a8,
                       void* a9, unsigned int a10,
                       unsigned long long a11, unsigned long long a12,
                       unsigned int a13, unsigned int a14);
}

void init_hclStandardLinkConstraintSetMxSingleClass()
{
    hkClass_ctor(&hclStandardLinkConstraintSetMxSingleClass_f, "hclStandardLinkConstraintSetMxSingle", 0, 0x10,
                  0ULL, 0U, 0ULL, 0U, &hclStandardLinkConstraintSetMx_SingleClass_Members, 5U, 0ULL, 0ULL, 0U, 0U);
}
}   // namespace f4m_142b0ee70

// @f4 0x142b0eec0
// `dynamic initializer for 'hclStandardLinkConstraintSetMxTypeInfo''   hclstandardlinkconstraintsetmxreflection.cpp:202
namespace f4m_142b0eed0 {
extern const char* hclStandardLinkConstraintSetMxTypeInfo_f;
extern const char* DAT_146573748;
extern void* DAT_146573750;
extern void* DAT_146573758;
extern void* DAT_146573760;
extern unsigned __int64 DAT_146573768;
void* getVtablehclStandardLinkConstraintSetMx_f();
void finishLoadedObjecthclStandardLinkConstraintSetMx(void* apObject);
void cleanupLoadedObjecthclStandardLinkConstraintSetMx_f(void* apObject);

void init_hclStandardLinkConstraintSetMxTypeInfo()
{
	void* pType = getVtablehclStandardLinkConstraintSetMx_f();
	hclStandardLinkConstraintSetMxTypeInfo_f = "hclStandardLinkConstraintSetMx";
	DAT_146573748 = "!hclStandardLinkConstraintSetMx";
	DAT_146573750 = finishLoadedObjecthclStandardLinkConstraintSetMx;
	DAT_146573758 = cleanupLoadedObjecthclStandardLinkConstraintSetMx_f;
	DAT_146573760 = pType;
	DAT_146573768 = 0x40;
}
}   // namespace f4m_142b0eed0
