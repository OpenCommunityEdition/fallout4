#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <string.h>
#include <new>

// @f4 0x1423ac1e0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNode<Sca   sf_hash.h:202
namespace f4m_1423ac1f0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        __forceinline void Clear()
        {
            if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
        }

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    namespace Render
    {
        namespace Text
        {
            struct Style;
        }
    }

    namespace GFx
    {
        namespace Text
        {
            struct StyleKey
            {
                int Type;
                StringLH Value;
                UPInt HashValue;
            };

            template <class C>
            class StyleHashFunc
            {
            };
        }
    }

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        C Value;
    };

    typedef HashNode<GFx::Text::StyleKey, Render::Text::Style*, GFx::Text::StyleHashFunc<GFx::Text::StyleKey> > NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::Text::StyleKey, 325>, HashsetNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1423ac1f0
    template <>
    HashT::~HashSetBase()
    {
        Clear();
    }
}
}   // namespace f4m_1423ac1f0

// @f4 0x1423ac980
// Scaleform::GFx::AS3::UnboxArgV2<long,double,double>::~UnboxArgV2<long,double,double>
namespace f4m_1423ac990 {
// Scaleform-style value: SetInt sets the kind (2 = int) and stores the int in the 16-byte data union.
union ValueData_1423ac990
{
    ValueData_1423ac990() {}
    ValueData_1423ac990(int32_t v) : intValue(v) {}
    int32_t intValue;
    uint64_t words[2];
};
struct Value_1423ac990
{
    void SetKind(uint32_t k) { flags = (flags & ~0x1fu) | k; }
    void SetInt(int32_t v) { SetKind(2); data = ValueData_1423ac990(v); }
    uint32_t flags;
    uint32_t pad04;
    uint64_t pad08;
    ValueData_1423ac990 data;
};

struct Machine_1423ac990
{
    char pad00[0xa8];
    bool locked;                // 0xA8
};

struct SetIntArgs_1423ac990
{
    Machine_1423ac990* machine;
    Value_1423ac990* result;
    int32_t value;
};
void AS3_UnboxArgV2_dtor(SetIntArgs_1423ac990* args)
{
    if (!args->machine->locked)
    {
        Value_1423ac990* result = args->result;
        result->SetInt(args->value);
    }
}
}   // namespace f4m_1423ac990

// @f4 0x1423aca10
// Scaleform::GFx::AS3::UnboxArgV2<bool,long,long>::~UnboxArgV2<bool,long,long>
namespace f4m_1423aca20 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423aca20
{
    union
    {
        bool b;
        long long i;
    };
    long long extra;
};

struct ValueSlot
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    ValuePayload_1423aca20 payload;
};

struct SetBoolContext_1423aca20
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423aca20 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV2_dtor_3(SetBoolContext_1423aca20* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423aca20

// @f4 0x1423aca80
// Scaleform::GFx::AS3::UnboxArgV3<long,long,Scaleform::GFx::ASString const &,bool>::~UnboxArgV3<long,long,Scaleform::GFx::ASString const &,bool>
namespace f4m_1423aca90 {
namespace Scaleform {
namespace GFx {
struct ASStringNode {
    const char* text;
    void* manager;
    ASStringNode* lowerCase;
    unsigned references;
};

namespace AS3 {
struct VM {
    void* state[21];
    bool exceptionPending;
};

union ValueData {
    long integer;
    uint64_t words[2];
};

struct Value {
    unsigned flags;
    uint64_t metadata;
    ValueData data;

};

struct UnboxedArguments {
    VM* vm;
    Value* result;
    long integer;
    long argument;
    void* stringReference;
    ASStringNode* stringNode;

    ~UnboxedArguments();
};
}
}
}

extern "C" void GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* node);

Scaleform::GFx::AS3::UnboxedArguments::~UnboxedArguments()
{
    ASStringNode* node = stringNode;
    if (--node->references == 0)
        GFx_ASStringNode_ReleaseNode(node);

    if (!vm->exceptionPending)
    {
        Value* destination = result;
        unsigned flags = destination->flags;
        long resultInteger = integer;
        destination->flags = (flags & ~0x1Du) | 2;
        ValueData output;
        output.integer = resultInteger;
        destination->data = output;
    }
}
}   // namespace f4m_1423aca90

// @f4 0x1423acad0
// Scaleform::GFx::AS3::UnboxArgV3<double,double,double,double>::~UnboxArgV3<double,double,double,double>
namespace f4m_1423acae0 {
struct TimeSpan {
    double start;
    double length;
};

struct TimerState {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    TimeSpan span;
};

struct TimerOwner {
    uint8_t unk00[0xa8];
    bool paused;
};

struct TimerStart {
    void AS3_UnboxArgV3_dtor();

    TimerOwner* owner;
    TimerState* timer;
    double time;
};

// Starts the timer at time unless the owner is paused.
void TimerStart::AS3_UnboxArgV3_dtor() {
    if (!owner->paused) {
        TimerState* state = timer;
        TimeSpan span;
        span.start = time;
        state->flags = (state->flags & ~0x1b) | 4;
        state->span = span;
    }
}
}   // namespace f4m_1423acae0

// @f4 0x1423addf0
// Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >::`scalar deleting destructor'
namespace f4m_1423ade00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;
void op_delete(Object*);

Object* Scaleform_HashNode_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m8) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1423ade00

// @f4 0x1423af3d0
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNod   sf_hash.h:1209
namespace f4m_1423af3e0 {
struct Block_1423af3e0
{
    char pad00[8];
    volatile long refCount;     // 0x08
};

class Pool_1423af3e0
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Release(Block_1423af3e0* block);   // slot 12
};

extern Pool_1423af3e0* Scaleform_Memory_pGlobalHeap;

struct Handle_1423af3e0
{
    int64_t id;                 // 0x00
    char pad08[8];
    uint64_t taggedBlock;       // 0x10

    void Scaleform_HashsetNodeEntry_Clear();
};

void Handle_1423af3e0::Scaleform_HashsetNodeEntry_Clear()
{
    Block_1423af3e0* block = (Block_1423af3e0*)(taggedBlock & ~3ull);
    if (_InterlockedDecrement(&block->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->Release(block);
    id = -2;
}
}   // namespace f4m_1423af3e0

// @f4 0x1423afb90
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNod   sf_hash.h:1215
namespace f4m_1423afba0 {
class DispatchInterface1423afba0_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetNodeEntry_Free(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value1 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
    if (!(atomicValue2 != 0)) {
        const uint64_t value3 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
        reinterpret_cast<DispatchInterface1423afba0_21*>(value3)->Invoke((value1 & 0xfffffffffffffffcULL));
        *reinterpret_cast<uint64_t*>(arg1) = 0xfffffffffffffffeULL;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0xfffffffffffffffeULL;
    return;
}
}   // namespace f4m_1423afba0
