#include "f4_common.h"


// @f4 0x141df5610
// cleanupLoadedObjecthclBlendSomeVerticesOperatorBlendEntry   hclblendsomeverticesoperatorreflection.cpp:81
namespace f4m_141df5620 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBlendSomeVerticesOperatorBlendEntry_f()
{
}
}   // namespace f4m_141df5620

// @f4 0x141df5660
// cleanupLoadedObjecthclBlendSomeVerticesOperator   hclblendsomeverticesoperatorreflection.cpp:141
namespace f4m_141df5670 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBlendSomeVerticesOperator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df5670

// @f4 0x141df5670
// getVtablehclBlendSomeVerticesOperator   hclblendsomeverticesoperatorreflection.cpp:145
namespace f4m_141df5680 {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const DAT_142e858f8[];
extern const void* const DAT_142e85968[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet141df5680 {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclBlendSomeVerticesOperator_f()
{
    ConstraintSet141df5680 object;
    object.vftable = DAT_142e858f8;
    hkStringPtr_ctor(object.name, 0);
    return DAT_142e85968;
}
}   // namespace f4m_141df5680

// @f4 0x141df56e0
// hclBlendSomeVerticesOperator::hclBlendSomeVerticesOperator   hclblendsomeverticesoperator.h:128
namespace f4m_141df56f0 {
// The default constructor of hclBlendSomeVerticesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (10).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df56f0 {
    NameString_141df56f0() { hkStringPtr_ctor(); }

    void hkStringPtr_ctor();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString_141df56f0   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBlendSomeVerticesOperator : public hclOperator {
public:
    hclBlendSomeVerticesOperator();
    virtual ~hclBlendSomeVerticesOperator();
};

hclBlendSomeVerticesOperator::hclBlendSomeVerticesOperator()
{
    type = 10;
}
}   // namespace f4m_141df56f0

// @f4 0x141df5720
// hclOperator::hclOperator   hcloperator.h:79
namespace f4m_141df5730 {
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
extern void* DAT_142e858f8[];
void hkStringPtr_ctor(void* apThis);

Object* hclOperator_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142e858f8;
	hkStringPtr_ctor(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_141df5730

// @f4 0x141df57c0
// hclBlendSomeVerticesOperator::~hclBlendSomeVerticesOperator   hclblendsomeverticesoperator.h:35
namespace f4m_141df57d0 {
// src: RTTI vtables ??_7hclBlendSomeVerticesOperator@@6B@, ??_7hclOperator@@6B@, ??_7hkBaseObject@@6B@
extern const void* DAT_142e85968[];
extern const void* DAT_142e858f8[];
extern const void* DAT_142c4a7c0[];

// Container heap allocator (vtable ??_7Allocator@hkContainerHeapAllocator@@6B@).
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkStringPtr
{
    const char* stringAndFlag;

    // Releases the owned string.
    void hkStringPtr_dtor();
};

struct hkArrayEntries
{
    void* data;
    int size;
    int capacityAndFlags;

    void ReleaseMemory()
    {
        if (capacityAndFlags >= 0)
        {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * 8);
        }
    }
    void Destroy()
    {
        size = 0;
        ReleaseMemory();
        data = 0;
        capacityAndFlags = static_cast<int>(0x80000000);
    }
};

struct hclBlendSomeVerticesOperator
{
    const void* const* vtable;  // 00
    uint32_t memSizeAndFlags;   // 08
    uint32_t referenceCount;    // 0c
    hkStringPtr name;           // 10
    uint32_t operatorID;        // 18
    uint32_t type;              // 1c
    hkArrayEntries blendEntries; // 20

    void hclBlendSomeVerticesOperator_dtor();
};

// Destructor body: frees the blend entry array, then the operator name.
void hclBlendSomeVerticesOperator::hclBlendSomeVerticesOperator_dtor()
{
    vtable = DAT_142e85968;
    blendEntries.Destroy();
    vtable = DAT_142e858f8;
    name.hkStringPtr_dtor();
    vtable = DAT_142c4a7c0;
}
}   // namespace f4m_141df57d0

// @f4 0x141df5840
// hclOperator::~hclOperator   hcloperator.h:38
namespace f4m_141df5850 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_142e858f8[];
void hkStringPtr_dtor(void* apThis);
extern void* DAT_142c4a7c0[];

void hclOperator_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142e858f8;
	hkStringPtr_dtor(&apThis->k10);
	apThis->pVtable = DAT_142c4a7c0;
}
}   // namespace f4m_141df5850

// @f4 0x141df5930
// hclBlendSomeVerticesOperator::`scalar deleting destructor'
namespace f4m_141df5940 {
void hclBlendSomeVerticesOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBlendSomeVerticesOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBlendSomeVerticesOperator(void* object, uint32_t flags) {
    hclBlendSomeVerticesOperator_dtor(object);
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
}   // namespace f4m_141df5940

// @f4 0x141df5990
// hclOperator::`scalar deleting destructor'
namespace f4m_141df59a0 {
extern "C" {
    extern void* DAT_142e858f8;
    extern void* DAT_142c4a7c0;
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern void* __imp_TlsGetValue;
    void hkStringPtr_dtor(void* self);
}

struct hclOperator_141df59a0 {
    void* vtable;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

extern "C" void* hclOperator_scalar_deleting_destructor(hclOperator_141df59a0* self, uint32_t flags)
{
    self->vtable = &DAT_142e858f8;
    hkStringPtr_dtor(&self->unk10);
    self->vtable = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t v = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(self) + 0xa);
        uint32_t size = 0x20;
        if (v != 0xffff) {
            size = v;
        }
        void* tls = reinterpret_cast<void*(*)(uint32_t)>(__imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        void* mgr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        void** vt = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*, uint32_t)>(vt[2])(mgr, self, size);
    }
    return self;
}
}   // namespace f4m_141df59a0

// @f4 0x142b0b170
// `dynamic initializer for 'hclBlendSomeVerticesOperatorBlendEntryClass''   hclblendsomeverticesoperatorreflection.cpp:71
namespace f4m_142b0b180 {
struct hkClass;
struct hkClassEnum;
struct hkClassInterface;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass hclBlendSomeVerticesOperatorBlendEntryClass_f;
extern const hkClassMember hclBlendSomeVerticesOperator_BlendEntryClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int32_t objectSize, const hkClassInterface* interfaces, int32_t interfaceCount,
    const hkClassEnum* enums, int32_t enumCount, const hkClassMember* members,
    int32_t memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int32_t version);

void init_hclBlendSomeVerticesOperatorBlendEntryClass()
{
    hkClass_ctor(&hclBlendSomeVerticesOperatorBlendEntryClass_f, "hclBlendSomeVerticesOperatorBlendEntry",
        0, 8, 0, 0, 0, 0, hclBlendSomeVerticesOperator_BlendEntryClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b0b180

// @f4 0x142b0b1d0
// `dynamic initializer for 'hclBlendSomeVerticesOperatorClass''   hclblendsomeverticesoperatorreflection.cpp:125
namespace f4m_142b0b1e0 {
extern unsigned char hclBlendSomeVerticesOperatorEnums[];
extern unsigned char hclBlendSomeVerticesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclBlendSomeVerticesOperatorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBlendSomeVerticesOperatorClass()
{
    hkClass_ctor(hclBlendSomeVerticesOperatorClass_f, "hclBlendSomeVerticesOperator", hclOperatorClass, 64, 0, 0, hclBlendSomeVerticesOperatorEnums, 1, hclBlendSomeVerticesOperatorClass_Members, 7, 0, 0, 0, 1);
}
}   // namespace f4m_142b0b1e0

// @f4 0x142b0b240
// `dynamic initializer for 'hclBlendSomeVerticesOperatorTypeInfo''   hclblendsomeverticesoperatorreflection.cpp:167
namespace f4m_142b0b250 {
extern const char* hclBlendSomeVerticesOperatorTypeInfo_f;
extern const char* DAT_146570f38;
extern void* DAT_146570f40;
extern void* DAT_146570f48;
extern void* DAT_146570f50;
extern unsigned __int64 DAT_146570f58;
void* getVtablehclBlendSomeVerticesOperator_f();
void finishLoadedObjecthclBlendSomeVerticesOperator(void* apObject);
void cleanupLoadedObjecthclBlendSomeVerticesOperator_f(void* apObject);

void init_hclBlendSomeVerticesOperatorTypeInfo()
{
	void* pType = getVtablehclBlendSomeVerticesOperator_f();
	hclBlendSomeVerticesOperatorTypeInfo_f = "hclBlendSomeVerticesOperator";
	DAT_146570f38 = "!hclBlendSomeVerticesOperator";
	DAT_146570f40 = finishLoadedObjecthclBlendSomeVerticesOperator;
	DAT_146570f48 = cleanupLoadedObjecthclBlendSomeVerticesOperator_f;
	DAT_146570f50 = pType;
	DAT_146570f58 = 0x40;
}
}   // namespace f4m_142b0b250
