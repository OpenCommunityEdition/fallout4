#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1420
// cleanupLoadedObjectBSIStateManagerModifierBSiStateData   bsistatemanagermodifierreflection.cpp:124
namespace f4m_141df1430 {
// Does nothing (an empty override or callback).
void cleanupLoadedObjectBSIStateManagerModifierBSiStateData_f()
{
}
}   // namespace f4m_141df1430

// @f4 0x141df1430
// finishLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener   bsistatemanagermodifierreflection.cpp:171
namespace f4m_141df1440 {
extern unsigned char DAT_142e78188[];

void finishLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e78188);
    }
}
}   // namespace f4m_141df1440

// @f4 0x141df1450
// cleanupLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener   bsistatemanagermodifierreflection.cpp:177
namespace f4m_141df1460 {
struct Object_141df1460
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener_f();
};

// Calls virtual function 0 with 0.
void Object_141df1460::cleanupLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener_f()
{
    Call(0);
}
}   // namespace f4m_141df1460

// @f4 0x141df1460
// getVtableBSIStateManagerModifierBSIStateManagerStateListener   bsistatemanagermodifierreflection.cpp:181
namespace f4m_141df1470 {
// src: reasoned name

extern unsigned char DAT_142e78188[];

void* getVtableBSIStateManagerModifierBSIStateManagerStateListener_f()
{
    return DAT_142e78188;
}
}   // namespace f4m_141df1470

// @f4 0x141df1470
// finishLoadedObjectBSIStateManagerModifier   bsistatemanagermodifierreflection.cpp:285
namespace f4m_141df1480 {
void BSIStateManagerModifier_ctor(void* apThis);

void finishLoadedObjectBSIStateManagerModifier_f(void* apThis)
{
	if (apThis)
		BSIStateManagerModifier_ctor(apThis);
}
}   // namespace f4m_141df1480

// @f4 0x141df1490
// cleanupLoadedObjectBSIStateManagerModifier   bsistatemanagermodifierreflection.cpp:291
namespace f4m_141df14a0 {
struct Object_141df14a0
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjectBSIStateManagerModifier_f();
};

// Calls virtual function 0 with 0.
void Object_141df14a0::cleanupLoadedObjectBSIStateManagerModifier_f()
{
    Call(0);
}
}   // namespace f4m_141df14a0

// @f4 0x141df14a0
// getVtableBSIStateManagerModifier   bsistatemanagermodifierreflection.cpp:295
namespace f4m_141df14b0 {
// Stack workspace BSIStateManagerModifier_ctor initialises in place; 0x98 bytes, first slot holds the
// object's vtable pointer after construction.  src: layout from the constructor's stores.
struct StateManagerModifier {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
};

extern void BSIStateManagerModifier_ctor(StateManagerModifier* object, int flag);

// Builds a zero-flagged modifier on the stack and yields its first slot.
void* getVtableBSIStateManagerModifier_f()
{
    StateManagerModifier modifier;
    BSIStateManagerModifier_ctor(&modifier, 0);
    return modifier.field00;
}
}   // namespace f4m_141df14b0

// @f4 0x141df1510
// BSIStateManagerModifier::BSIStateManagerStateListener::operator delete   bsistatemanagermodifier.h:77
namespace f4m_141df1520 {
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
void BSIStateManagerModifier_BSIStateManagerStateListener_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141df1520

// @f4 0x141df1560
// BSIStateManagerModifier::BSIStateManagerStateListener::`scalar deleting destructor'
namespace f4m_141df1570 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSIStateManagerModifierBSIStateManagerStateListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSIStateManagerModifierBSIStateManagerStateListener(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141df1570

// @f4 0x142b07290
// `dynamic initializer for 'BSIStateManagerModifierBSIStateManagerStateListenerClass''   bsistatemanagermodifierreflection.cpp:161
namespace f4m_142b072a0 {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;

extern hkClass BSIStateManagerModifierBSIStateManagerStateListenerClass_f;
extern hkClass hkbStateListenerClass;
extern const char DAT_142e78218[];
extern const hkClassMember BSIStateManagerModifier_BSIStateManagerStateListener_Members[];

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, int describedVersion);

// Constructs the reflection class of BSIStateManagerModifier at startup.
void init_BSIStateManagerModifierBSIStateManagerStateListenerClass()
{
    hkClass_ctor(&BSIStateManagerModifierBSIStateManagerStateListenerClass_f, DAT_142e78218, &hkbStateListenerClass, 0x18, 0, 0, 0, 0, BSIStateManagerModifier_BSIStateManagerStateListener_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b072a0

// @f4 0x142b07300
// `dynamic initializer for 'BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo''   bsistatemanagermodifierreflection.cpp:203
namespace f4m_142b07310 {
extern const char* BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo_f;
extern const char* DAT_14656e578;
extern void* DAT_14656e580;
extern void* DAT_14656e588;
extern void* DAT_14656e590;
extern unsigned __int64 DAT_14656e598;
void* getVtableBSIStateManagerModifierBSIStateManagerStateListener_f();
void finishLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener_f(void* apObject);
void cleanupLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener_f(void* apObject);

void init_BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo()
{
	void* pType = getVtableBSIStateManagerModifierBSIStateManagerStateListener_f();
	BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo_f = "BSIStateManagerModifierBSIStateManagerStateListener";
	DAT_14656e578 = "!BSIStateManagerModifier::BSIStateManagerStateListener";
	DAT_14656e580 = finishLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener_f;
	DAT_14656e588 = cleanupLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener_f;
	DAT_14656e590 = pType;
	DAT_14656e598 = 0x18;
}
}   // namespace f4m_142b07310

// @f4 0x142b07360
// `dynamic initializer for 'BSIStateManagerModifierBSiStateDataClass''   bsistatemanagermodifierreflection.cpp:114
namespace f4m_142b07370 {
extern unsigned char BSIStateManagerModifier_BSiStateDataClass_Members[];
extern unsigned char BSIStateManagerModifierBSiStateData_Default[];
extern unsigned char BSIStateManagerModifierBSiStateDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_BSIStateManagerModifierBSiStateDataClass()
{
    hkClass_ctor(BSIStateManagerModifierBSiStateDataClass_f, "BSIStateManagerModifierBSiStateData", 0, 16, 0, 0, 0, 0, BSIStateManagerModifier_BSiStateDataClass_Members, 3, BSIStateManagerModifierBSiStateData_Default, 0, 0, 0);
}
}   // namespace f4m_142b07370

// @f4 0x142b073d0
// `dynamic initializer for 'BSIStateManagerModifierClass''   bsistatemanagermodifierreflection.cpp:275
namespace f4m_142b073e0 {
extern unsigned char BSIStateManagerModifier_Default[];
extern unsigned char BSIStateManagerModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSIStateManagerModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSIStateManagerModifierClass()
{
    hkClass_ctor(BSIStateManagerModifierClass_f, "BSIStateManagerModifier", hkbModifierClass, 136, 0, 0, 0, 0, BSIStateManagerModifier_Members, 3, BSIStateManagerModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142b073e0

// @f4 0x142b07440
// `dynamic initializer for 'BSIStateManagerModifierTypeInfo''   bsistatemanagermodifierreflection.cpp:317
namespace f4m_142b07450 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo BSIStateManagerModifierTypeInfo_f;
void finishLoadedObjectBSIStateManagerModifier_f(void* object, int finishing);
void cleanupLoadedObjectBSIStateManagerModifier_f(void* object);
const void* getVtableBSIStateManagerModifier_f();

void init_BSIStateManagerModifierTypeInfo()
{
    const void* modifierVtable = getVtableBSIStateManagerModifier_f();
    BSIStateManagerModifierTypeInfo_f.name = "BSIStateManagerModifier";
    BSIStateManagerModifierTypeInfo_f.scopedName = "!BSIStateManagerModifier";
    BSIStateManagerModifierTypeInfo_f.finish = finishLoadedObjectBSIStateManagerModifier_f;
    BSIStateManagerModifierTypeInfo_f.cleanup = cleanupLoadedObjectBSIStateManagerModifier_f;
    BSIStateManagerModifierTypeInfo_f.vtable = modifierVtable;
    BSIStateManagerModifierTypeInfo_f.objectSize = 0x88;
}
}   // namespace f4m_142b07450
