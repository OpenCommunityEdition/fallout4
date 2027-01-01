#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141f62150
// BSBoneSwitchGeneratorBoneData::collectBindables   bsboneswitchgeneratorbonedata.cpp:56
namespace f4m_141f62160 {
struct Target_141f62160 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

extern "C" void BSBoneSwitchGeneratorBoneData_collectBindables(Target_141f62160* self, void** obj)
{
    void** vtable = reinterpret_cast<void**>(*obj);
    typedef void (*Func0)(void*, void*);
    reinterpret_cast<Func0>(vtable[0])(obj, self);

    void* sub = self->unk38;
    if (sub != nullptr) {
        void** subVtable = reinterpret_cast<void**>(*reinterpret_cast<void**>(sub));
        typedef void (*Func20)(void*, void*);
        reinterpret_cast<Func20>(subVtable[4])(sub, obj);
    }
}
}   // namespace f4m_141f62160

// @f4 0x141f62190
// BSBoneSwitchGeneratorBoneData::BSBoneSwitchGeneratorBoneData   bsboneswitchgeneratorbonedata.cpp:28
namespace f4m_141f621a0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
};
extern void* DAT_142ea4108[];

Object* BSBoneSwitchGeneratorBoneData_ctor(Object* apThis)
{
	apThis->u24 = 0x80000000;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->pVtable = DAT_142ea4108;
	return apThis;
}
}   // namespace f4m_141f621a0

// @f4 0x141f62450
// BSBoneSwitchGeneratorBoneData::`scalar deleting destructor'
namespace f4m_141f62460 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

struct SharedObject_141f62460 {
    void** methods;
    union {
        volatile long count;
        struct { uint16_t refs, allocationFlags; };
    };

    void Release() {
        if (!allocationFlags)
            return;
        long expected;
        long updated;
        do {
            expected = count;
            updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
        } while (_InterlockedCompareExchange(&count, updated, expected) != expected);
        if ((updated & 0xffff) == 0) {
            typedef void (*Destroy)(SharedObject_141f62460*);
            reinterpret_cast<Destroy>(methods[3])(this);
        }
    }
};

class Base_FUN_1418baaa0
{
public:
    virtual ~Base_FUN_1418baaa0() throw();
    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};

class BSBoneSwitchGeneratorBoneData : public Base_FUN_1418baaa0
{
public:
    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        BSBoneSwitchGeneratorBoneData* object = static_cast<BSBoneSwitchGeneratorBoneData*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* BSBoneSwitchGeneratorBoneData_scalar_deleting_destructor(uint32_t flags);

    char pad10[0x38 - 0x10];
    SharedObject_141f62460* member;     // 0x38
};

void* BSBoneSwitchGeneratorBoneData::BSBoneSwitchGeneratorBoneData_scalar_deleting_destructor(uint32_t flags)
{
    if (member)
        member->Release();
    member = 0;
    this->Base_FUN_1418baaa0::~Base_FUN_1418baaa0();
    if (flags & 1)
        operator delete(this, 0x40);
    return this;
}
}   // namespace f4m_141f62460
