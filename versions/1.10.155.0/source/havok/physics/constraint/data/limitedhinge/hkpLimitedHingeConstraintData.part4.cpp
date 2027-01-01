#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14192af30
// hkEnum<enum hkpConstraintAtom::AtomType,unsigned short>::hkEnum<enum hkpConstraintAtom::AtomType,unsigned short>   hkbasetypes.h:753
namespace f4m_14192af40 {
// Writes a 16-bit value through the given pointer and returns the pointer.
uint16_t* hkEnum_ctor(uint16_t* dst, uint16_t value)
{
    *dst = value;
    return dst;
}
}   // namespace f4m_14192af40

// @f4 0x14192af40
// hkEnum<enum hkpConstraintAtom::AtomType,unsigned short>::hkEnum<enum hkpConstraintAtom::AtomType,unsigned short>   hkbasetypes.h:749
namespace f4m_14192af50 {
// src: PC_PDB_2019 0x14192af50  hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char>::hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char>()
struct hkEnum_ctor_2
{
    hkEnum_ctor_2();
};

hkEnum_ctor_2::hkEnum_ctor_2()
{
}
}   // namespace f4m_14192af50

// @f4 0x14192af50
// hkEnum<enum hkpConstraintAtom::SolvingMethod,unsigned char>::hkEnum<enum hkpConstraintAtom::SolvingMethod,unsigned char>   hkbasetypes.h:753
namespace f4m_14192af60 {
struct Obj_14192af60 { unsigned char f; Obj_14192af60(int e); };
Obj_14192af60::Obj_14192af60(int e) { f = (unsigned char)e; }
}   // namespace f4m_14192af60

// @f4 0x14192af60
// hkEnum<enum hkpConstraintAtom::SolvingMethod,unsigned char>::hkEnum<enum hkpConstraintAtom::SolvingMethod,unsigned char>   hkbasetypes.h:749
namespace f4m_14192af70 {
// src: PC_PDB_2019 0x14192af70  hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char>::hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char>()
struct hkEnum_ctor_3
{
    hkEnum_ctor_3();
};

hkEnum_ctor_3::hkEnum_ctor_3()
{
}
}   // namespace f4m_14192af70

// @f4 0x14192b220
// hkpConstraintData::operator delete   hkpconstraintdata.h:93
namespace f4m_14192b230 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkpConstraintData : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x14192b230 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkpConstraintData::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace f4m_14192b230

// @f4 0x14192b270
// hkpLimitedHingeConstraintData::operator delete   hkplimitedhingeconstraintdata.h:87
namespace f4m_14192b280 {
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

void hkpLimitedHingeConstraintData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14192b280

// @f4 0x14192b340
// hkpLimitedHingeConstraintData::`scalar deleting destructor'
namespace f4m_14192b350 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkpLimitedHingeConstraintData_dtor(void* self);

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

hkObj* target_14192b350(hkObj* self, uint32_t flags) {
    hkpLimitedHingeConstraintData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x130 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14192b350
