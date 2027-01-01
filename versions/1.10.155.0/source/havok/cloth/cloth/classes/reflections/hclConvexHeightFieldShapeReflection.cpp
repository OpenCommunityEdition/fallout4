#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dfb0b0
// hclConvexHeightFieldShape::staticClass   hclconvexheightfieldshapereflection.cpp:69
namespace f4m_141dfb0c0 {
extern char hclConvexHeightFieldShapeClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hclConvexHeightFieldShape_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclConvexHeightFieldShape_staticClass() const
{
    return &hclConvexHeightFieldShapeClass_f;
}
}   // namespace f4m_141dfb0c0

// @f4 0x141dfb0c0
// finishLoadedObjecthclConvexHeightFieldShape   hclconvexheightfieldshapereflection.cpp:76
namespace f4m_141dfb0d0 {
extern void* DAT_142e880c8[]; // ??_7hclConvexHeightFieldShape@@6B@

// src: RTTI (hclConvexHeightFieldShape, finished in place after loading: the type and the vtable)
struct hclConvexHeightFieldShape_141dfb0d0
{
    void**   vtable; // 0x00
    uint64_t unk08;
    uint32_t type;   // 0x10
};

void finishLoadedObjecthclConvexHeightFieldShape_f(hclConvexHeightFieldShape_141dfb0d0* shape)
{
    if (shape)
    {
        shape->type = 5;
        shape->vtable = DAT_142e880c8;
    }
}
}   // namespace f4m_141dfb0d0

// @f4 0x141dfb0e0
// cleanupLoadedObjecthclConvexHeightFieldShape   hclconvexheightfieldshapereflection.cpp:82
namespace f4m_141dfb0f0 {
// Tail call through the object's vtable: the first virtual slot is invoked
// with a single zeroed integer argument.  src: instruction bytes at 0x141dfb0f0
struct DispatchHost {
    virtual void primary(int arg);

    void cleanupLoadedObjecthclConvexHeightFieldShape_f();
};

void DispatchHost::cleanupLoadedObjecthclConvexHeightFieldShape_f() {
    primary(0);
}
}   // namespace f4m_141dfb0f0

// @f4 0x141dfb0f0
// getVtablehclConvexHeightFieldShape   hclconvexheightfieldshapereflection.cpp:86
namespace f4m_141dfb100 {
// src: reasoned name

extern unsigned char DAT_142e880c8[];

void* getVtablehclConvexHeightFieldShape_f()
{
    return DAT_142e880c8;
}
}   // namespace f4m_141dfb100

// @f4 0x141dfb100
// hclConvexHeightFieldShape::hclConvexHeightFieldShape   hclconvexheightfieldshape.h:138
namespace f4m_141dfb110 {
// src: RTTI
class hclShape
{
public:
    hclShape(int32_t t) : type(t) {}
    virtual ~hclShape();

    uint64_t unk08;
    int32_t  type; // 0x10
};

// src: RTTI
class hclConvexHeightFieldShape : public hclShape
{
public:
    hclConvexHeightFieldShape();
    virtual ~hclConvexHeightFieldShape();
};

// Constructor: shape type 5.
hclConvexHeightFieldShape::hclConvexHeightFieldShape() : hclShape(5)
{
}
}   // namespace f4m_141dfb110

// @f4 0x141dfb120
// hclConvexHeightFieldShape::operator new   hclconvexheightfieldshape.h:27
namespace f4m_141dfb130 {
void* hclConvexHeightFieldShape_op_new(const void* context, void* value)
{
    return value;
}
}   // namespace f4m_141dfb130

// @f4 0x141dfb130
// hclConvexHeightFieldShape::operator delete   hclconvexheightfieldshape.h:27
namespace f4m_141dfb140 {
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
void hclConvexHeightFieldShape_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dfb140

// @f4 0x141dfb180
// hclConvexHeightFieldShape::`scalar deleting destructor'
namespace f4m_141dfb190 {
void hclConvexHeightFieldShape_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclConvexHeightFieldShape; REASONED destroys the object and conditionally releases its storage.
void* DeletehclConvexHeightFieldShape(void* object, uint32_t flags) {
    hclConvexHeightFieldShape_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 176 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dfb190

// @f4 0x141dfb1e0
// hclConvexHeightFieldShape::createTransformedShapeVirtual   hclconvexheightfieldshape.h:85
namespace f4m_141dfb1f0 {
void hclConvexHeightFieldShape_createTransformedShape();

void hclConvexHeightFieldShape_createTransformedShapeVirtual(void)
{
    hclConvexHeightFieldShape_createTransformedShape();
    return;
}
}   // namespace f4m_141dfb1f0

// @f4 0x141dfb1f0
// hclConvexHeightFieldShape::getClosestPoint4Virtual   hclconvexheightfieldshape.h:85
namespace f4m_141dfb200 {
void hclConvexHeightFieldShape_getClosestPoint4();

void hclConvexHeightFieldShape_getClosestPoint4Virtual(void)
{
    hclConvexHeightFieldShape_getClosestPoint4();
    return;
}
}   // namespace f4m_141dfb200

// @f4 0x141dfb200
// hclConvexHeightFieldShape::getClosestPointVirtual   hclconvexheightfieldshape.h:85
namespace f4m_141dfb210 {
void hclConvexHeightFieldShape_getClosestPoint();

void hclConvexHeightFieldShape_getClosestPointVirtual(void)
{
    hclConvexHeightFieldShape_getClosestPoint();
    return;
}
}   // namespace f4m_141dfb210

// @f4 0x142b0c3b0
// `dynamic initializer for 'hclConvexHeightFieldShapeClass''   hclconvexheightfieldshapereflection.cpp:66
namespace f4m_142b0c3c0 {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

extern hkClass hclConvexHeightFieldShapeClass_f;
extern hkClass hclShapeClass;
extern const hkClassMember hclConvexHeightFieldShape_Members[];

// hkClass constructor: name, parent, object size, interfaces, enums, members, defaults, attributes, flags, version.
hkClass* hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSize,
    const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
    int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int describedVersion);

// Static initializer: registers the reflection class of hclConvexHeightFieldShape.
void init_hclConvexHeightFieldShapeClass()
{
    hkClass_ctor(&hclConvexHeightFieldShapeClass_f, "hclConvexHeightFieldShape", &hclShapeClass, 0xb0, 0, 0, 0, 0,
        hclConvexHeightFieldShape_Members, 7, 0, 0, 0, 1);
}
}   // namespace f4m_142b0c3c0

// @f4 0x142b0c420
// `dynamic initializer for 'hclConvexHeightFieldShapeTypeInfo''   hclconvexheightfieldshapereflection.cpp:108
namespace f4m_142b0c430 {
const void* getVtablehclConvexHeightFieldShape_f();
void finishLoadedObjecthclConvexHeightFieldShape_f(void* object, int32_t finishing);
void cleanupLoadedObjecthclConvexHeightFieldShape_f(void* object);

extern const char* hclConvexHeightFieldShapeTypeInfo_f;
extern const char* DAT_146571a98;
extern void (*DAT_146571aa0)(void*, int32_t);
extern void (*DAT_146571aa8)(void*);
extern const void* DAT_146571ab0;
extern size_t DAT_146571ab8;

void init_hclConvexHeightFieldShapeTypeInfo()
{
    const void* vtable = getVtablehclConvexHeightFieldShape_f();
    hclConvexHeightFieldShapeTypeInfo_f = "hclConvexHeightFieldShape";
    DAT_146571a98 = "!hclConvexHeightFieldShape";
    DAT_146571aa0 = finishLoadedObjecthclConvexHeightFieldShape_f;
    DAT_146571aa8 = cleanupLoadedObjecthclConvexHeightFieldShape_f;
    DAT_146571ab0 = vtable;
    DAT_146571ab8 = 0xb0;
}
}   // namespace f4m_142b0c430
