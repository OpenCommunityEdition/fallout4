#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include <utility>
#include <xutility>

// @f4 0x142593900
// bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char> >::`scalar deleting destructor'
namespace f4m_142593910 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Container_142593910 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" Container_142593910* impl_FixedString_scalar_deleting_destructor(Container_142593910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(Container_142593910*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142593910

// @f4 0x142593980
// bnet::_impl::FixedString<32,1,1,bnet::_impl::StdAllocator<char> >::`scalar deleting destructor'
namespace f4m_142593990 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Container_142593910 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" Container_142593910* impl_FixedString_scalar_deleting_destructor_2(Container_142593910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(Container_142593910*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142593990

// @f4 0x142593a00
// bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >::`scalar deleting destructor'
namespace f4m_142593a10 {
extern void (__cdecl* DAT_1465a34c0)(void* pBlock);   // allocator's deallocate entry
extern unsigned char DAT_1438cc980[];                 // memory manager instance
extern unsigned DAT_1438cce00;                        // memory manager init fence

void MemoryManager_Deallocate(void* pManager, void* pBlock, bool bFree);
void MemoryManager_UpdateInitState(void* pManager, unsigned* pFence);

namespace std {

// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};

}  // namespace std

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
struct DynamicBuffer : std::_Container_base0
{
    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

// src: PDB 1.10.155
template <unsigned int Size, unsigned int FlagA, unsigned int FlagB, class Allocator>
class FixedString
{
public:
    DynamicBuffer m_dynamicBuffer;

    FixedString* impl_FixedString_scalar_deleting_destructor_3(int a2);
};

}  // namespace _impl
}  // namespace bnet

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator> FixedString64;

// bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char> >::`scalar deleting destructor'
FixedString64* FixedString64::impl_FixedString_scalar_deleting_destructor_3(int a2)
{
    if (m_dynamicBuffer._Myfirst != nullptr)
    {
        m_dynamicBuffer._Orphan_all();
        DAT_1465a34c0(m_dynamicBuffer._Myfirst);
        m_dynamicBuffer._Myfirst = nullptr;
        m_dynamicBuffer._Mylast = nullptr;
        m_dynamicBuffer._Myend = nullptr;
    }
    if ((a2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142593a10

// @f4 0x142593a80
// bnet::_impl::FixedString<128,1,1,bnet::_impl::StdAllocator<char> >::`scalar deleting destructor'
namespace f4m_142593a90 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Container_142593910 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" Container_142593910* impl_FixedString_scalar_deleting_destructor_4(Container_142593910* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(Container_142593910*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142593a90
