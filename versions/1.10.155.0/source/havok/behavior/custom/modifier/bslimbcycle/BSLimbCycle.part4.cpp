#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141f68dd0
// BSLimbCycleModifier::BSLimbCycleModifier   bslimbcycle.cpp:27
namespace f4m_141f68de0 {
// src: RTTI (BSLimbCycleModifier : hkbModifier : hkbNode) and Havok's class shape. Constructor: the node part for
// node type 0x7f, modifier enabled, then an empty pointer, three empty events (id -1), an empty array
// and a cleared flag word.

class hkbNode;
void hkbNode_ctor(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { hkbNode_ctor(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x50 - 0x08];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(int nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray
{
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkbEventProperty)
struct hkbEventProperty141f68de0
{
    hkbEventProperty141f68de0() : m_id(-1), m_payload(0) {}

    int32_t m_id;        // 00
    void* m_payload;     // 08
};

// src: RTTI (BSLimbCycleModifier)
class BSLimbCycleModifier : public hkbModifier
{
public:
    BSLimbCycleModifier();
    virtual ~BSLimbCycleModifier();

    void* unk58;                             // 58
    hkbEventProperty141f68de0 startEvent;    // 60
    hkbEventProperty141f68de0 middleEvent;   // 70
    hkbEventProperty141f68de0 endEvent;      // 80
    hkArray<float> cycles;         // 90
    uint16_t flags;                // a0
};

BSLimbCycleModifier::BSLimbCycleModifier() : hkbModifier(0x7f), unk58(0), flags(0)
{
}
}   // namespace f4m_141f68de0

// @f4 0x141f68e50
// BSLimbCycleModifier::BSLimbCycleModifier   bslimbcycle.cpp:35
namespace f4m_141f68e60 {
// src: RTTI (BSLimbCycleModifier : hkbModifier : hkbNode) and Havok's serialization shape: the
// hkFinishLoadedObjectFlag constructor. Rebuilds the node part (hkbNode_ctor_2), resets the runtime array (+0x90)
// and flag word (+0xa0), and when the object is being finished, sets the node type 0x7f (+0x43).

// src: Havok (hkFinishLoadedObjectFlag)
struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

class hkbNode;
void hkbNode_ctor_2(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { hkbNode_ctor_2(this, flag); }
    virtual ~hkbNode();

    char unk08[0x43 - 0x08];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool m_enable;   // 50
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray141f68e60
{
    hkArray141f68e60() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkbEventProperty; the finish constructor leaves it as loaded)
struct hkbEventProperty141f68e60
{
    hkbEventProperty141f68e60(hkFinishLoadedObjectFlag flag) {}

    int32_t m_id;        // 00
    void* m_payload;     // 08
};

// src: RTTI (BSLimbCycleModifier)
class BSLimbCycleModifier : public hkbModifier
{
public:
    BSLimbCycleModifier(hkFinishLoadedObjectFlag flag);
    virtual ~BSLimbCycleModifier();

    void* unk58;                             // 58
    hkbEventProperty141f68e60 startEvent;    // 60
    hkbEventProperty141f68e60 middleEvent;   // 70
    hkbEventProperty141f68e60 endEvent;      // 80
    hkArray141f68e60<float> cycles;          // 90
    uint16_t flags;                          // a0
};

BSLimbCycleModifier::BSLimbCycleModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag), startEvent(flag), middleEvent(flag), endEvent(flag), flags(0)
{
    if (flag.m_finishing)
        m_type = 0x7f;
}
}   // namespace f4m_141f68e60

// @f4 0x141f69840
// BSLimbCycleModifier::handleEvent   bslimbcycle.cpp:134
namespace f4m_141f69850 {
// src: modding community (hkbEvent: the event id first)
struct hkbEvent {
    int32_t id;
};

// src: modding community (hkbEventProperty: an event id and its payload, 16 bytes)
struct hkbEventProperty {
    int32_t id;
    int32_t unk04;
    void* payload;
};

// src: reasoned layout. The behavior context field the handlers flag.
struct hkbContext {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint8_t flags;  // 40
};

// src: reasoned layout. The limb list the modifier cycles through.
struct LimbList {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    int32_t count;  // 38
};

extern uint8_t hkbContextConstants_cEventChangedNodeStateFlagC;  // the flag a handled event sets in the context

// src: RTTI (.?AVBSLimbCycleModifier@@); fields from this function
class BSLimbCycleModifier {
public:
    virtual ~BSLimbCycleModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    LimbList* limbs;                    // 58
    hkbEventProperty previousEvent;     // 60
    hkbEventProperty nextEvent;         // 70
    hkbEventProperty resetEvent;        // 80
    void* unk90;
    void* unk98;
    int16_t currentLimb;                // A0
};

// src: modding community (hkbNode::handleEvent, slot 9) and RTTI. With more than one limb, the previous, next and
// reset events step the current limb back, forward (both wrapping round) or to the first one.
void handleEvent(BSLimbCycleModifier* modifier, hkbContext& context, const hkbEvent& event)
{
    if (modifier->limbs && modifier->limbs->count > 1) {
        int32_t id = event.id;
        if (id == modifier->previousEvent.id) {
            context.flags |= hkbContextConstants_cEventChangedNodeStateFlagC;
            int32_t limb = modifier->currentLimb - 1;
            if (limb < 0) {
                limb = (int16_t)modifier->limbs->count - 1;
            }
            modifier->currentLimb = (int16_t)limb;
        } else if (id == modifier->nextEvent.id) {
            context.flags |= hkbContextConstants_cEventChangedNodeStateFlagC;
            int32_t limb = modifier->currentLimb + 1;
            int32_t next = 0;
            if (limb < modifier->limbs->count) {
                next = limb;
            }
            modifier->currentLimb = (int16_t)next;
        } else if (id == modifier->resetEvent.id) {
            context.flags |= hkbContextConstants_cEventChangedNodeStateFlagC;
            modifier->currentLimb = 0;
        }
    }
}
}   // namespace f4m_141f69850

// @f4 0x141f698e0
// BSLimbCycleModifier::cloneNode   bslimbcycle.cpp:154
namespace f4m_141f698f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSLimbCycleModifier_ctor(void* mem, void* arg);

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
void* AllocAndConstruct_141f698f0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xa8);
    return mem ? BSLimbCycleModifier_ctor(mem, arg) : 0;
}
}   // namespace f4m_141f698f0

// @f4 0x141f69d40
// hkLocalArray<hkQsTransformf>::hkLocalArray<hkQsTransformf>   hklocalarray.h:35
namespace f4m_141f69d50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hkQsTransformf {
    uint8_t data[0x30];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkQsTransformf>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkQsTransformf>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141f69d50

// @f4 0x141f69fe0
// BSLimbCycleModifier::~BSLimbCycleModifier
namespace f4m_141f69ff0 {
// src: checked FO4 packed ownership release reference; target reverse inner-array destruction, four member refs and base binding recovered independently.
struct Allocator{virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Ref{virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteThis();union Count{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;}count;void RemoveReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
struct RefPtr{Ref* value;void Reset(){if(value)value->RemoveReference();value=0;}~RefPtr(){Reset();}};
template<class T>struct Array{T* data;int count;unsigned capacity;void Clear(Allocator& allocator){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)allocator.Free(data,(cap&0x3fffffffu)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Object{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;RefPtr reference58;void* field60;RefPtr reference68;void* field70;RefPtr reference78;void* field80;RefPtr reference88;Array<Array<unsigned short> > arrays;void hkbNode_dtor();void BSLimbCycleModifier_dtor();};
void Object::BSLimbCycleModifier_dtor(){Array<unsigned short>* data=arrays.data;for(int i=arrays.count-1;i>=0;--i)data[i].Clear(hkContainerHeapAllocator_s_alloc);arrays.Clear(hkContainerHeapAllocator_s_alloc);reference88.Reset();reference78.Reset();reference68.Reset();reference58.Reset();hkbNode_dtor();}
}   // namespace f4m_141f69ff0

// @f4 0x141f6a1d0
// BSLimbCycleModifier::operator new   bslimbcycle.h:31
namespace f4m_141f6a1e0 {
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
void* BSLimbCycleModifier_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f6a1e0

// @f4 0x141f6a240
// BSLimbCycleModifier::operator delete   bslimbcycle.h:31
namespace f4m_141f6a250 {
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
void BSLimbCycleModifier_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f6a250

// @f4 0x141f6a320
// BSLimbCycleModifier::`scalar deleting destructor'
namespace f4m_141f6a330 {
void BSLimbCycleModifier_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSLimbCycleModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSLimbCycleModifier(void* object, uint32_t flags) {
    BSLimbCycleModifier_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 168 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f6a330
