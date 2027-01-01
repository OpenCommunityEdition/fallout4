#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"

// @f4 0x141f67ce0
// BSIStateManagerModifier::BSIStateManagerModifier   bsistatemanagermodifier.cpp:25
namespace f4m_141f67cf0 {
// src: RTTI (BSIStateManagerModifier : hkbModifier, BSIStateManagerModifier::BSIStateManagerStateListener) and
// Havok's class shape. Constructor: the node part for node type 0x72, modifier enabled, state 0, an empty state
// array, the embedded state listener pointing back at this modifier, and bits 0-1 of the node flags at +0x30 set.

class hkbNode;
void hkbNode_ctor(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { hkbNode_ctor(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(int nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// The state-manager interface part (no virtual functions of its own in this layout).
struct BSIStateManagerData141f67cf0
{
    BSIStateManagerData141f67cf0() : stateID(0) {}

    int32_t stateID;   // 00
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray141f67cf0
{
    hkArray141f67cf0() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkReferencedObject)
class __declspec(novtable) hkReferencedObject141f67cf0
{
public:
    hkReferencedObject141f67cf0() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject141f67cf0();

    uint32_t m_memSizeAndRefCount;   // 08
};

class BSIStateManagerModifier;

// src: RTTI (BSIStateManagerModifier)
class BSIStateManagerModifier : public hkbModifier, public BSIStateManagerData141f67cf0
{
public:
    // src: RTTI (BSIStateManagerModifier::BSIStateManagerStateListener)
    class BSIStateManagerStateListener : public hkReferencedObject141f67cf0
    {
    public:
        BSIStateManagerStateListener() {}
        virtual ~BSIStateManagerStateListener();

        BSIStateManagerModifier* modifier;   // 10
    };

    BSIStateManagerModifier();
    virtual ~BSIStateManagerModifier();

    hkArray141f67cf0<void*> states;              // 60
    BSIStateManagerStateListener listener;       // 70
};

BSIStateManagerModifier::BSIStateManagerModifier() : hkbModifier(0x72)
{
    flags |= 3;
    listener.modifier = this;
}
}   // namespace f4m_141f67cf0

// @f4 0x141f67d50
// BSIStateManagerModifier::BSIStateManagerModifier   bsistatemanagermodifier.cpp:35
namespace f4m_141f67d60 {
// src: RTTI (BSIStateManagerModifier, BSIStateManagerModifier::BSIStateManagerStateListener) and Havok's
// serialization shape: the hkFinishLoadedObjectFlag constructor. Rebuilds the node part (hkbNode_ctor_2), the
// embedded state listener pointing back at this modifier, sets bits 0-1 of the node flags (+0x30), and when the
// object is being finished, the node type 0x72 (+0x43).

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

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x43 - 0x38];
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

// The state-manager interface part (no virtual functions of its own in this layout).
struct BSIStateManagerData141f67d60
{
    BSIStateManagerData141f67d60(hkFinishLoadedObjectFlag flag) {}

    int32_t stateID;   // 00
};

// src: Havok (hkArray<T>; the finish constructor leaves it as loaded)
template <class T>
struct hkArray141f67d60
{
    hkArray141f67d60(hkFinishLoadedObjectFlag flag) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkReferencedObject)
class __declspec(novtable) hkReferencedObject141f67d60
{
public:
    hkReferencedObject141f67d60() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject141f67d60();

    uint32_t m_memSizeAndRefCount;   // 08
};

class BSIStateManagerModifier;

// src: RTTI (BSIStateManagerModifier)
class BSIStateManagerModifier : public hkbModifier, public BSIStateManagerData141f67d60
{
public:
    // src: RTTI (BSIStateManagerModifier::BSIStateManagerStateListener)
    class BSIStateManagerStateListener : public hkReferencedObject141f67d60
    {
    public:
        BSIStateManagerStateListener() : modifier(0) {}
        virtual ~BSIStateManagerStateListener();

        BSIStateManagerModifier* modifier;   // 10
    };

    BSIStateManagerModifier(hkFinishLoadedObjectFlag flag);
    virtual ~BSIStateManagerModifier();

    hkArray141f67d60<void*> states;              // 60
    BSIStateManagerStateListener listener;       // 70
};

BSIStateManagerModifier::BSIStateManagerModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag), BSIStateManagerData141f67d60(flag), states(flag)
{
    flags |= 3;
    listener.modifier = this;
    if (flag.m_finishing)
        m_type = 0x72;
}
}   // namespace f4m_141f67d60

// @f4 0x141f67e20
// BSIStateManagerModifier::cloneNode   bsistatemanagermodifier.cpp:64
namespace f4m_141f67e30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSIStateManagerModifier_ctor(void* mem, void* arg);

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
void* AllocAndConstruct_141f67e30(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x88);
    return mem ? BSIStateManagerModifier_ctor(mem, arg) : 0;
}
}   // namespace f4m_141f67e30

// @f4 0x141f67fd0
// BSIStateManagerModifier::BSIStateManagerStateListener::clone   bsistatemanagermodifier.cpp:133
namespace f4m_141f67fe0 {
void* BSIStateManagerModifier_BSIStateManagerStateListener_clone(void* value)
{
    return value;
}
}   // namespace f4m_141f67fe0

// @f4 0x141f67fe0
// BSIStateManagerModifier::BSIStateManagerStateListener::onEnterImplementation   bsistatemanagermodifier.cpp:141
namespace f4m_141f67ff0 {
extern "C" void* hkbBehaviorGraph_getNodeClone(void* a, void* b);
extern "C" void BSIStateManagerModifier_OnStateEntry(void* self, void* a, void* b);

struct Cls_141f67ff0 {
    uint8_t unk00[0x10];
    void* ptr10;
};

struct Cls_141f67ff0_b {
    void* ptr00;
    void* ptr08;
};

extern "C" void BSIStateManagerModifier_BSIStateManagerStateListener_onEnterImplementation(Cls_141f67ff0* self, Cls_141f67ff0_b* b, void* d)
{
    void* rcx = b->ptr08;
    if (rcx == nullptr) {
        rcx = *reinterpret_cast<void**>(static_cast<uint8_t*>(b->ptr00) + 0x80);
    }
    void* rdx = self->ptr10;
    if (rdx != nullptr && rcx != nullptr) {
        void* rax = hkbBehaviorGraph_getNodeClone(rcx, rdx);
        if (rax != nullptr && *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(rax) + 0x42) == 2) {
            BSIStateManagerModifier_OnStateEntry(rax, b, d);
        }
    }
}
}   // namespace f4m_141f67ff0

// @f4 0x141f68050
// BSIStateManagerModifier::OnStateEntry   bsistatemanagermodifier.cpp:112
namespace f4m_141f68060 {
class hkbNode;
class hkbBehaviorGraph
{
public:
    hkbNode* getNodeTemplate(const hkbNode* apNode) const;
};

class hkbCharacter
{
public:
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;      // 80
};

class hkbContext
{
public:
    hkbCharacter* m_character;              // 00
    hkbBehaviorGraph* m_rootBehavior;       // 08
};

class hkbStateMachine
{
public:
    struct ActiveTransitionInfo
    {
        char pad00[0x20];
        int m_toStateId;                    // 20
        int pad24;
    };
    char pad00[0xc0];
    int m_currentStateId;                   // c0
    char padc4[0xf0 - 0xc4];
    hkArray<ActiveTransitionInfo, hkContainerHeapAllocator> m_activeTransitions;   // f0
};

class BSIStateManagerModifier
{
public:
    struct BSiStateData
    {
        hkbNode* m_pStateMachine;           // 00
        int m_iStateID;                     // 08
        int m_iStateManagerIndex;           // 0c
    };
    char pad00[0x30];
    unsigned __int64 m_flags;               // 30
    char pad38[0x58 - 0x38];
    int m_iStateVar;                        // 58
    hkArray<BSiStateData, hkContainerHeapAllocator> m_stateData;  // 60
protected:
    void OnStateEntry(const hkbContext& arContext, hkbStateMachine& arStateMachine);
};

// src: PC_PDB_2019 0x141f68060
void BSIStateManagerModifier::OnStateEntry(const hkbContext& arContext, hkbStateMachine& arStateMachine)
{
    hkbBehaviorGraph* pGraph = arContext.m_rootBehavior;
    if (!pGraph)
        pGraph = arContext.m_character->m_behaviorGraph;

    int iStateID;
    if (arStateMachine.m_activeTransitions.getSize() > 0)
        iStateID = arStateMachine.m_activeTransitions[(int)((unsigned)arStateMachine.m_activeTransitions.getSize() - 1)].m_toStateId;
    else
        iStateID = arStateMachine.m_currentStateId;

    m_flags &= ~1ull;

    hkBool bFound = false;
    for (int i = 0; !bFound && pGraph && i < m_stateData.getSize(); ++i)
    {
        hkbNode* pTemplate = pGraph->getNodeTemplate((const hkbNode*)&arStateMachine);
        if (pTemplate == m_stateData[i].m_pStateMachine && iStateID == m_stateData[i].m_iStateID)
        {
            m_iStateVar = m_stateData[i].m_iStateManagerIndex;
            bFound = true;
        }
    }
}
}   // namespace f4m_141f68060

// @f4 0x141f68390
// BSIStateManagerModifier::operator new   bsistatemanagermodifier.h:35
namespace f4m_141f683a0 {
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
void* BSIStateManagerModifier_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141f683a0

// @f4 0x141f683c0
// BSIStateManagerModifier::operator delete   bsistatemanagermodifier.h:35
namespace f4m_141f683d0 {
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
void BSIStateManagerModifier_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141f683d0

// @f4 0x141f68520
// BSIStateManagerModifier::`scalar deleting destructor'
namespace f4m_141f68530 {
void BSIStateManagerModifier_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSIStateManagerModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSIStateManagerModifier(void* object, uint32_t flags) {
    BSIStateManagerModifier_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 136 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f68530
