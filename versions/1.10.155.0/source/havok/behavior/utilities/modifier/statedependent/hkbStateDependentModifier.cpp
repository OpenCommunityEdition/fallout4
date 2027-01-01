#include "f4_common.h"
#include <Windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>

// @f4 0x141f54760
// hkbStateDependentModifier::hkbStateDependentModifier   hkbstatedependentmodifier.cpp:21
namespace f4m_141f54770 {
// src: PC_PDB_2019 0x141f54770 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};
class hkbStateMachine;

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType c0) : hkbNode(c0), unk50((uint8_t)0x1) {}

    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
};

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

struct hkArray_int_hkContainerHeapAllocator
{
    hkArray_int_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkRefPtr_hkbModifier
{
    hkRefPtr_hkbModifier() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkBool_78
{
    hkBool_78() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

class hkbStateDependentModifier : public hkbModifier
{
public:
    hkbStateDependentModifier();

    hkBool m_applyModifierDuringTransition;   // 58 hkBool
    hkArray_int_hkContainerHeapAllocator m_stateIds;   // 60 hkArray<int,hkContainerHeapAllocator>
    hkRefPtr_hkbModifier m_modifier;   // 70 hkRefPtr<hkbModifier>
    hkBool_78 m_isActive;   // 78 hkBool
    hkbStateMachine* m_stateMachine;   // 80
};

hkbStateDependentModifier::hkbStateDependentModifier()
    : hkbModifier((hkbNodeType)0x67), m_applyModifierDuringTransition(), m_stateIds(), m_modifier(), m_isActive(), m_stateMachine(0)
{
}
}   // namespace f4m_141f54770

// @f4 0x141f54910
// hkbStateDependentModifier::getMaxNumChildren   hkbstatedependentmodifier.cpp:57
namespace f4m_141f54920 {
// src: PC_PDB_2019 0x141f54920 (Havok/Behavior/Utilities/Modifier/StateDependent/hkbStateDependentModifier.cpp)

// src: PC_PDB_2019 (hkBool: a bool stored in one byte)
class hkBool
{
public:
    operator bool() const { return m_bool != 0; }
    hkBool& operator=(bool b) { m_bool = static_cast<char>(b); return *this; }

    char m_bool;
};

// src: PC_PDB_2019 (hkArray<T>, reduced)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// src: PC_PDB_2019 (hkbStateMachine, reduced to what the modifier reads)
class hkbStateMachine
{
public:
    // A transition being played (40 bytes).
    struct ActiveTransitionInfo
    {
        void* m_transitionEffect;                    // 00
        void* m_transitionEffectInternalStateInfo;   // 08
        char m_transitionInfoReference[0xC];         // 10
        int m_fromStateId;                           // 1C
        int m_toStateId;                             // 20
        hkBool m_isReturnToPreviousState;            // 24
    };

    // The state being left, or the current state when no transition plays.
    int getFromStateId() const
    {
        int numTransitions = m_activeTransitions.getSize();
        if (numTransitions > 0)
            return m_activeTransitions[(int)((unsigned)numTransitions - 1)].m_fromStateId;
        return m_currentStateId;
    }

    // The state being entered, or the current state when no transition plays.
    int getToStateId() const
    {
        int numTransitions = m_activeTransitions.getSize();
        if (numTransitions > 0)
            return m_activeTransitions[(int)((unsigned)numTransitions - 1)].m_toStateId;
        return m_currentStateId;
    }

    char m_base[0xC0];                                  // 000 hkbGenerator
    int m_currentStateId;                               // 0C0
    char m_pad0C4[0xF0 - 0xC4];
    hkArray<ActiveTransitionInfo> m_activeTransitions;  // 0F0
};

// src: PC_PDB_2019 (hkbNode::GetChildrenFlagBits)
enum GetChildrenFlagBits
{
    FLAG_ACTIVE_ONLY = 1,
    FLAG_GENERATORS_ONLY = 4
};

// src: PC_PDB_2019 (hkbStateDependentModifier)
class hkbStateDependentModifier
{
public:
    virtual int getMaxNumChildren(int flags);

    char m_base08[0x50 - 0x08];                 // 08 hkbModifier
    hkBool m_enable;                            // 50 hkbModifier
    char m_pad51[0x58 - 0x51];
    hkBool m_applyModifierDuringTransition;     // 58
    hkArray<int> m_stateIds;                    // 60
    void* m_modifier;                           // 70 hkRefPtr<hkbModifier>
    hkBool m_isActive;                          // 78
    hkbStateMachine* m_stateMachine;            // 80
};

int hkbStateDependentModifier::getMaxNumChildren(int flags)
{
    m_isActive = false;

    if (m_applyModifierDuringTransition || m_stateMachine->m_activeTransitions.getSize() <= 0)
    {
        for (int i = 0; i < m_stateIds.getSize(); i++)
        {
            if (m_stateMachine->getFromStateId() == m_stateIds[i] || m_stateMachine->getToStateId() == m_stateIds[i])
            {
                m_isActive = true;
                break;
            }
        }
    }

    if (!(flags & FLAG_GENERATORS_ONLY) && (!(flags & FLAG_ACTIVE_ONLY) || m_isActive) && m_enable)
        return 1;
    return 0;
}
}   // namespace f4m_141f54920

// @f4 0x141f54a00
// hkbStateDependentModifier::getChildren   hkbstatedependentmodifier.cpp:91
namespace f4m_141f54a10 {
extern "C" {
extern void* hkContainerHeapAllocator_s_alloc;
void __fastcall hkArrayUtil_reserve(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo_141f54a10 {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo_141f54a10() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct_141f54a10(ChildInfo_141f54a10* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo_141f54a10();
    }
}

struct ChildInfoArray_141f54a10 {
    ChildInfo_141f54a10* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            hkArrayUtil_reserve(&res, &hkContainerHeapAllocator_s_alloc, this, newCap, (int)sizeof(ChildInfo_141f54a10));
        }
        construct_141f54a10(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo_141f54a10 {
    ChildInfoArray_141f54a10* m_childInfos;
};

struct Node_141f54a10 {
    uint8_t pad00[0x50];
    uint8_t m_enable;
    uint8_t pad51[0x1f];
    void* m_modifier;
    uint8_t m_isActive;

    void getChildren(int flags, ChildrenInfo_141f54a10& childrenInfo);
};

// Populates the child info list with the state-dependent modifier's wrapped modifier.
// src: PC_PDB_2019 0x141f54a10
void Node_141f54a10::getChildren(int flags, ChildrenInfo_141f54a10& childrenInfo) {
    if ((flags & 4) == 0) {
        if (((flags & 1) == 0 || m_isActive != 0) && m_enable != 0) {
            childrenInfo.m_childInfos->setSize(1);
            childrenInfo.m_childInfos->m_data[0].m_node = m_modifier;
        }
    }
}
}   // namespace f4m_141f54a10

// @f4 0x141f54ae0
// hkbStateDependentModifier::cloneNode   hkbstatedependentmodifier.cpp:102
namespace f4m_141f54af0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbStateDependentModifier_ctor(uint64_t, uint64_t);

void hkbStateDependentModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x88));
  if (value1 == 0) {
    return;
  }
  hkbStateDependentModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141f54af0

// @f4 0x141f54b30
// hkbStateDependentModifier::modify   hkbstatedependentmodifier.cpp:115
namespace f4m_141f54b40 {
// src: PC_PDB_2019 0x141f54b40

class hkbContext;
class hkbModifier;
class hkbGeneratorOutput;

struct hkbModifierUtils
{
    static void modify(const hkbContext& context, hkbModifier& modifier, hkbGeneratorOutput& output,
                       float timeOffset);
};

class hkbStateDependentModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);

    unsigned char m_reserved00[0x68];
    hkbModifier*  m_pModifier;                        // +0x70
    bool          m_bEnabled;                         // +0x78
};

void hkbStateDependentModifier::modify(const hkbContext& context, hkbGeneratorOutput& output)
{
    if (m_bEnabled && m_pModifier)
        hkbModifierUtils::modify(context, *m_pModifier, output, 0.0f);
}
}   // namespace f4m_141f54b40

// @f4 0x141f54b60
// hkbStateDependentModifier::predictiveModify   hkbstatedependentmodifier.cpp:107
namespace f4m_141f54b70 {
struct Holder_141f54b70 {
    uint8_t unk00[0x70];
    void* ptr;      
    uint8_t flag;   
};

void hkbModifierUtils_modify(void* dest, void* src);

void hkbStateDependentModifier_predictiveModify(Holder_141f54b70* holder, void* dest) {
    if (holder->flag != 0 && holder->ptr != 0)
        hkbModifierUtils_modify(dest, holder->ptr);
}
}   // namespace f4m_141f54b70

// @f4 0x141f54b90
// hkbStateDependentModifier::setModifier   hkbstatedependentmodifier.cpp:46
namespace f4m_141f54ba0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkbModifier : public hkReferencedObject
{
};

class hkbStateDependentModifier : public hkReferencedObject
{
public:
    void setModifier(hkbModifier* modifier);

    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    hkRefPtr<hkbModifier> m_modifier;
};

// src: PC_PDB_2019 0x141f54ba0
void hkbStateDependentModifier::setModifier(hkbModifier* modifier)
{
    m_modifier = modifier;
}
}   // namespace f4m_141f54ba0

// @f4 0x141f54c30
// hkbStateDependentModifier::addStateId   hkbstatedependentmodifier.cpp:123
namespace f4m_141f54c40 {
struct IntArray_141f59770;

struct IntArray_141f54c40 {
    int32_t* data;      
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct IntArrayOwner_141f54c40 {
    uint8_t unk00[0x60];   
    IntArray_141f54c40 array; 
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray_141f59770*,uint32_t);

void hkbStateDependentModifier_addStateId(IntArrayOwner_141f54c40* owner, int32_t value)
{
    IntArray_141f54c40* array = &owner->array;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray_141f59770*)array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace f4m_141f54c40

// @f4 0x141f54c80
// hkbStateDependentModifier::hkbStateDependentModifier   hkbstatedependentmodifier.cpp:38
namespace f4m_141f54c90 {
// src: PC_PDB_2019 0x141f54c90

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_STATE_DEPENDENT_MODIFIER = 0x67
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

protected:
    char m_reserved[0x3B];
    hkbNodeType m_nodeType;   // +0x43
};

class hkbStateDependentModifier : public hkbNode
{
public:
    hkbStateDependentModifier(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

private:
    char m_body[0x44];
};

hkbStateDependentModifier::hkbStateDependentModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag)
{
    if (flag.m_finishing)
    {
        m_nodeType = HKB_NODE_TYPE_STATE_DEPENDENT_MODIFIER;
    }
}
}   // namespace f4m_141f54c90

// @f4 0x141f54d50
// hkbStateDependentModifier::operator new   hkbstatedependentmodifier.h:23
namespace f4m_141f54d60 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbStateDependentModifier_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f54d60

// @f4 0x141f54d80
// hkbStateDependentModifier::operator delete   hkbstatedependentmodifier.h:23
namespace f4m_141f54d90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbStateDependentModifier_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f54d90

// @f4 0x141f54dd0
// hkbStateDependentModifier::`scalar deleting destructor'
namespace f4m_141f54de0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbStateDependentModifier_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f54de0(hkObj* self, uint32_t flags) {
    hkbStateDependentModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x88 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f54de0
