#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"

// @f4 0x141f68aa0
// BSIsActiveModifier::BSIsActiveModifier   bsisactivemodifier.cpp:32
namespace f4m_141f68ab0 {
struct BSIsActiveModifier;

struct BSIsActiveModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
    uint8_t m60;
    uint8_t m60_hi; // +0x60
    BSIsActiveModifier();
};

extern unsigned char DAT_142ea5198[];
void hkbNode_ctor(void*, int);

BSIsActiveModifier::BSIsActiveModifier()
{
    hkbNode_ctor(this, 0x71);
    this->m50 = 1;
    (&this->m0)[0] = DAT_142ea5198;
    (&this->m58)[0] = 0;
    this->m60 = 0x0; this->m60_hi = 0x0;
    (&this->m30)[0] |= 2;
}
}   // namespace f4m_141f68ab0

// @f4 0x141f68af0
// BSIsActiveModifier::BSIsActiveModifier   bsisactivemodifier.cpp:40
namespace f4m_141f68b00 {
// src: RTTI (??_7BSIsActiveModifier@@6B@ at DAT_142ea5198, the vtable installed here).
extern const void* const DAT_142ea5198;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct HavokFinishLoadingFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void hkbNode_ctor_2(HavokModifierBase* a_modifier, HavokFinishLoadingFlag a_flag);

// BSIsActiveModifier: the modifier with nothing of its own touched here.
struct IsActiveModifier_141f68b00 : HavokModifierBase
{
	IsActiveModifier_141f68b00* BSIsActiveModifier_ctor(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
IsActiveModifier_141f68b00* IsActiveModifier_141f68b00::BSIsActiveModifier_ctor(HavokFinishLoadingFlag a_flag)
{
	hkbNode_ctor_2(this, a_flag);
	m_flags |= 2;
	m_vtable = &DAT_142ea5198;
	if (a_flag.m_finishing)
		m_type = 0x71;
	return this;
}
}   // namespace f4m_141f68b00

// @f4 0x141f68b30
// BSIsActiveModifier::activate   bsisactivemodifier.cpp:69
namespace f4m_141f68b40 {
class Actor {
public:
    bool CheckCondition(uint8_t offset) const {
        return *(uint8_t*)((uint8_t*)this + offset) == 0;
    }
};

void BSIsActiveModifier_activate(Actor* actor)
{
    if (*(uint8_t*)((uint8_t*)actor + 0x50) != 0) {
        *(uint8_t*)((uint8_t*)actor + 0x58) = actor->CheckCondition(0x59);
        *(uint8_t*)((uint8_t*)actor + 0x5A) = actor->CheckCondition(0x5B);
        *(uint8_t*)((uint8_t*)actor + 0x5C) = actor->CheckCondition(0x5D);
        *(uint8_t*)((uint8_t*)actor + 0x5E) = actor->CheckCondition(0x5F);
        *(uint8_t*)((uint8_t*)actor + 0x60) = actor->CheckCondition(0x61);
    }
}
}   // namespace f4m_141f68b40

// @f4 0x141f68b70
// BSIsActiveModifier::update   bsisactivemodifier.cpp:84
namespace f4m_141f68b80 {
class Actor {
public:
    bool CheckCondition(uint8_t offset) const {
        return *(uint8_t*)((uint8_t*)this + offset) == 0;
    }
};

void BSIsActiveModifier_update(Actor* actor)
{
    if (*(uint8_t*)((uint8_t*)actor + 0x50) != 0) {
        *(uint8_t*)((uint8_t*)actor + 0x58) = actor->CheckCondition(0x59);
        *(uint8_t*)((uint8_t*)actor + 0x5A) = actor->CheckCondition(0x5B);
        *(uint8_t*)((uint8_t*)actor + 0x5C) = actor->CheckCondition(0x5D);
        *(uint8_t*)((uint8_t*)actor + 0x5E) = actor->CheckCondition(0x5F);
        *(uint8_t*)((uint8_t*)actor + 0x60) = actor->CheckCondition(0x61);
    }
}
}   // namespace f4m_141f68b80

// @f4 0x141f68bb0
// BSIsActiveModifier::deactivate   bsisactivemodifier.cpp:97
namespace f4m_141f68bc0 {
class BSIsActiveModifier;

// src: RTTI (slot 10 of BSIsActiveModifier's vtable); the function's name is not known. While the modifier is enabled
// (+0x50), copies each of its five "is active" inputs (+0x59, +0x5B, ...) into the output before it.
void BSIsActiveModifier_deactivate(BSIsActiveModifier* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (bytes[0x50]) {
        bytes[0x58] = bytes[0x59];
        bytes[0x5A] = bytes[0x5B];
        bytes[0x5C] = bytes[0x5D];
        bytes[0x5E] = bytes[0x5F];
        bytes[0x60] = bytes[0x61];
    }
}
}   // namespace f4m_141f68bc0

// @f4 0x141f68bf0
// BSIsActiveModifier::cloneNode   bsisactivemodifier.cpp:110
namespace f4m_141f68c00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSIsActiveModifier_ctor_2(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f68c00(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x68);
    return mem ? BSIsActiveModifier_ctor_2(mem, arg) : 0;
}
}   // namespace f4m_141f68c00

// @f4 0x141f68c40
// BSIsActiveModifier::isValid   bsisactivemodifier.cpp:118
namespace f4m_141f68c50 {
class BSIsActiveModifier;

bool BSIsActiveModifier_isValid(const BSIsActiveModifier*)
{
    return true;
}
}   // namespace f4m_141f68c50

// @f4 0x141f68c50
// BSIsActiveModifier::BSIsActiveModifier   bsisactivemodifier.cpp:63
namespace f4m_141f68c60 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	char pad38[0x18];
	unsigned char u50;
	char pad51[0x7];
	unsigned char u58;
	unsigned char u59;
	unsigned char u5a;
	unsigned char u5b;
	unsigned char u5c;
	unsigned char u5d;
	unsigned char u5e;
	unsigned char u5f;
	unsigned char u60;
	unsigned char u61;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	unsigned char u58;
	unsigned char u59;
	unsigned char u5a;
	unsigned char u5b;
	unsigned char u5c;
	unsigned char u5d;
	unsigned char u5e;
	unsigned char u5f;
	unsigned char u60;
	unsigned char u61;
};

extern void* DAT_142def588[];
extern void* DAT_142ea5198[];
void hkbNode_ctor_3();

Object* BSIsActiveModifier_ctor_2(Object* apThis, Arg1* apArg1)
{
	hkbNode_ctor_3();
	apThis->pVtable = DAT_142def588;
	apThis->u50 = (unsigned char)apArg1->u50;
	apThis->pVtable = DAT_142ea5198;
	apThis->u58 = (unsigned char)apArg1->u58;
	apThis->u59 = (unsigned char)apArg1->u59;
	apThis->u5a = (unsigned char)apArg1->u5a;
	apThis->u5b = (unsigned char)apArg1->u5b;
	apThis->u5c = (unsigned char)apArg1->u5c;
	apThis->u5d = (unsigned char)apArg1->u5d;
	apThis->u5e = (unsigned char)apArg1->u5e;
	apThis->u5f = (unsigned char)apArg1->u5f;
	apThis->u60 = (unsigned char)apArg1->u60;
	unsigned char v0 = apArg1->u61;
	apThis->u30 = apThis->u30 | 2;
	apThis->u61 = (unsigned char)v0;
	return apThis;
}
}   // namespace f4m_141f68c60

// @f4 0x141f68cf0
// BSIsActiveModifier::operator new   bsisactivemodifier.h:29
namespace f4m_141f68d00 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSIsActiveModifier_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f68d00

// @f4 0x141f68d20
// BSIsActiveModifier::operator delete   bsisactivemodifier.h:29
namespace f4m_141f68d30 {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSIsActiveModifier_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f68d30

// @f4 0x141f68d70
// BSIsActiveModifier::`scalar deleting destructor'
namespace f4m_141f68d80 {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSIsActiveModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSIsActiveModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 104 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f68d80
