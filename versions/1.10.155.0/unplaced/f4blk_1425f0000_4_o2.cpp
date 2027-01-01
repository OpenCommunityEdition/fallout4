#include "f4_common.h"
#include <new>
#include <utility>
#include <memory>
#include <type_traits>
#include <windows.h>


// 1.10.163: 0x1425f4390
namespace f4m_1425f4390 {
struct FUN_1425f4390_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f4390(FUN_1425f4390_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace f4m_1425f4390

// 1.10.163: 0x1425f43b0
namespace f4m_1425f43b0 {
struct FUN_1425f4390_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f43b0(FUN_1425f4390_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace f4m_1425f43b0

// 1.10.163: 0x1425f43d0
namespace f4m_1425f43d0 {
struct FUN_1425f4390_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f43d0(FUN_1425f4390_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace f4m_1425f43d0

// 1.10.163: 0x1425f43f0
namespace f4m_1425f43f0 {
struct FUN_1425f4390_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f43f0(FUN_1425f4390_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace f4m_1425f43f0

// 1.10.163: 0x1425f4410
namespace f4m_1425f4410 {
struct FUN_1425f4410_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f4410(FUN_1425f4410_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);

    rax <<= 6;
    rax += 0x10;
    rax += reinterpret_cast<uintptr_t>(self);

    return rax;
}
}   // namespace f4m_1425f4410

// 1.10.163: 0x1425f4430
namespace f4m_1425f4430 {
struct FUN_1425f4410_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f4430(FUN_1425f4410_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);

    rax <<= 6;
    rax += 0x10;
    rax += reinterpret_cast<uintptr_t>(self);

    return rax;
}
}   // namespace f4m_1425f4430

// 1.10.163: 0x1425f4450
namespace f4m_1425f4450 {
struct FUN_1425f4410_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f4450(FUN_1425f4410_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);

    rax <<= 6;
    rax += 0x10;
    rax += reinterpret_cast<uintptr_t>(self);

    return rax;
}
}   // namespace f4m_1425f4450

// 1.10.163: 0x1425f4470
namespace f4m_1425f4470 {
struct BufferSlot
{
    uint8_t bytes[64];
};

struct DoubleBuffer
{
    uint64_t sequence;
    int32_t activeSlot;
    int32_t reserved;
    BufferSlot slots[2];

    BufferSlot* FUN_1425f4470();
};

BufferSlot* DoubleBuffer::FUN_1425f4470()
{
    const ptrdiff_t inactiveSlot = static_cast<ptrdiff_t>(activeSlot) ^ 1;
    return &slots[inactiveSlot];
}
}   // namespace f4m_1425f4470

// 1.10.163: 0x1425f4490
namespace f4m_1425f4490 {
struct Object_1425f4490
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1425f4490(const Object_1425f4490* object)
{
    return object->value;
}
}   // namespace f4m_1425f4490

// 1.10.163: 0x1425f44a0
namespace f4m_1425f44a0 {
// bnet::Optional<std::chrono::milliseconds, 1>  // src: PDB 1.10.155
struct HttpRequestTimeout
{
    __int64 value;
    bool present;
};

// bnet::BNetOption  // src: PDB 1.10.155
struct BNetOption
{
    char pad[0x1f8];
    HttpRequestTimeout m_timeout;
};

// Scratch storage for the value copy.  // src: reasoned
struct LocalState
{
    volatile int state;
    char unused[12];
};

// bnet::BNetOption::GetHttpRequestTimeout  // src: PDB 1.10.155
HttpRequestTimeout* FUN_1425f44a0(BNetOption* option, HttpRequestTimeout* out)
{
    LocalState local;
    local.state = 0;
    out->present = option->m_timeout.present;
    if (option->m_timeout.present)
        out->value = option->m_timeout.value;
    return out;
}
}   // namespace f4m_1425f44a0

// 1.10.163: 0x1425f4570
namespace f4m_1425f4570 {
class FUN_1425f4570_Main
{
public:
    virtual void Unk000();
    uint8_t unk08[0x170];
};

class FUN_1425f4570_Interface
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Run(); // 0x18
};

class FUN_1425f4570_Impl : public FUN_1425f4570_Main, public FUN_1425f4570_Interface
{
};

// Reasoned: runs the implementation (0x1a5a0) through its interface base.
struct FUN_1425f4570_Owner
{
    void FUN_1425f4570();

    uint8_t             unk00[0x1a5a0];
    FUN_1425f4570_Impl* impl; // 0x1a5a0
};

void FUN_1425f4570_Owner::FUN_1425f4570()
{
    FUN_1425f4570_Interface* iface = impl;
    iface->Run();
}
}   // namespace f4m_1425f4570

// 1.10.163: 0x1425f45a0
namespace f4m_1425f45a0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1425f45a0(Obj* self) { return (Obj*)((char*)self + 0x1cc); }
}   // namespace f4m_1425f45a0

// 1.10.163: 0x1425f45b0
namespace f4m_1425f45b0 {
struct FUN_1425f45b0_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f45b0(FUN_1425f45b0_Context* self)
{
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val);
    result <<= 6;
    result += 0x10;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace f4m_1425f45b0

// 1.10.163: 0x1425f45c0
namespace f4m_1425f45c0 {
struct FUN_1425f45b0_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t FUN_1425f45c0(FUN_1425f45b0_Context* self)
{
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val);
    result <<= 6;
    result += 0x10;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace f4m_1425f45c0

// 1.10.163: 0x1425f4650
namespace f4m_1425f4650 {
struct Record_1425f4650
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    double value;
};
double FUN_1425f4650(const Record_1425f4650* record)
{
    return record->value;
}
}   // namespace f4m_1425f4650

// 1.10.163: 0x1425f4660
namespace f4m_1425f4660 {
struct Record_1425f4660
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    unsigned __int64 unk1b0;
    unsigned __int64 unk1b8;
    unsigned __int64 unk1c0;
    unsigned __int64 unk1c8;
    unsigned __int64 unk1d0;
    unsigned __int64 unk1d8;
    unsigned __int64 unk1e0;
    unsigned __int64 unk1e8;
    unsigned __int64 unk1f0;
    unsigned __int64 unk1f8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2a0;
    unsigned __int64 unk2a8;
    unsigned __int64 unk2b0;
    unsigned __int64 unk2b8;
    unsigned __int64 unk2c0;
    unsigned __int64 unk2c8;
    unsigned __int64 unk2d0;
    unsigned __int64 unk2d8;
    unsigned __int64 unk2e0;
    unsigned __int64 unk2e8;
    unsigned __int64 unk2f0;
    unsigned __int64 unk2f8;
    unsigned __int64 unk300;
    unsigned __int64 unk308;
    unsigned __int64 unk310;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    double value;
};
double FUN_1425f4660(const Record_1425f4660* record)
{
    return record->value;
}
}   // namespace f4m_1425f4660

// 1.10.163: 0x1425f4670
namespace f4m_1425f4670 {
void FUN_1425ddfd0(CRITICAL_SECTION* apCriticalSection);
void FUN_1425ddfe0(CRITICAL_SECTION* apCriticalSection);

namespace bnet
{
namespace _impl
{
// src: RTTI (V?$StdAllocator@X@_impl@bnet@@ in FUN_1425ef4c0 / FUN_1425ef5a0).
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
};

// src: RTTI (U?$MemoryDeleter@$$CBU_SECURITY_FUNCTION_TABLE_A@@@_impl@bnet@@ in FUN_1425ef4c0).
template <class T>
struct MemoryDeleter
{
    void operator()(T*) const {}
};
}  // namespace _impl

class Network;

typedef std::aligned_storage<0xf0, 8>::type SecurityFunctionTableStorage;

// Stand-in for std::shared_ptr<HMODULE> matching VS2012 _Ptr_base layout and calling FUN_1425ef5a0 (_Resetp).
class SecurityModulePtr
{
public:
    SecurityModulePtr() : m_pModule(0), m_pRep(0) {}
    SecurityModulePtr(std::nullptr_t, _impl::MemoryDeleter<HMODULE> akDeleter, _impl::StdAllocator<void> akAllocator)
        : m_pModule(0), m_pRep(0)
    {
        FUN_1425ef5a0(0, akDeleter, akAllocator);
    }
    SecurityModulePtr(SecurityModulePtr&& arOther) throw() : m_pModule(0), m_pRep(0)
    {
        if (this != &arOther)
            Swap(arOther);
    }
    SecurityModulePtr& operator=(SecurityModulePtr&& arOther) throw()
    {
        SecurityModulePtr(static_cast<SecurityModulePtr&&>(arOther)).Swap(*this);
        return *this;
    }
    ~SecurityModulePtr() throw()
    {
        if (m_pRep)
            m_pRep->_Decref();
    }
    void Swap(SecurityModulePtr& arOther)
    {
        std::swap(m_pRep, arOther.m_pRep);
        std::swap(m_pModule, arOther.m_pModule);
    }
    HMODULE* get() const { return m_pModule; }

    void FUN_1425ef5a0(HMODULE* apModule, _impl::MemoryDeleter<HMODULE> akDeleter, _impl::StdAllocator<void> akAllocator);

    HMODULE* m_pModule;
    std::_Ref_count_base* m_pRep;
};

// Stand-in for std::weak_ptr<HMODULE> matching VS2012 _Ptr_base layout and calling FUN_1425f7d50 (lock).
class SecurityModuleWeakPtr
{
public:
    SecurityModulePtr FUN_1425f7d50() const;
    bool expired() const { return !m_pRep || m_pRep->_Expired(); }
    SecurityModuleWeakPtr& operator=(const SecurityModulePtr& arModule)
    {
        if (arModule.m_pRep)
            arModule.m_pRep->_Incwref();
        if (m_pRep)
            m_pRep->_Decwref();
        m_pRep = arModule.m_pRep;
        m_pModule = arModule.m_pModule;
        return *this;
    }

    HMODULE* m_pModule;
    std::_Ref_count_base* m_pRep;
};

// Stand-in for std::shared_ptr<const SecurityFunctionTableA> calling FUN_1425ef4c0 (_Resetp) and FUN_1425f6c50 (_Reset0).
class SecurityTablePtr
{
public:
    SecurityTablePtr(std::nullptr_t, _impl::MemoryDeleter<const SecurityFunctionTableStorage> akDeleter,
                     _impl::StdAllocator<void> akAllocator)
        : m_pTable(0), m_pRep(0)
    {
        FUN_1425ef4c0(0, akDeleter, akAllocator);
    }
    SecurityTablePtr(const SecurityModulePtr& arOwner, const SecurityFunctionTableStorage* apTable)
        : m_pTable(0), m_pRep(0)
    {
        if (arOwner.m_pRep)
            arOwner.m_pRep->_Incref();
        FUN_1425f6c50(apTable, arOwner.m_pRep);
    }
    ~SecurityTablePtr() throw()
    {
        if (m_pRep)
            m_pRep->_Decref();
    }

private:
    void FUN_1425ef4c0(const SecurityFunctionTableStorage* apTable,
                       _impl::MemoryDeleter<const SecurityFunctionTableStorage> akDeleter,
                       _impl::StdAllocator<void> akAllocator);
    void FUN_1425f6c50(const SecurityFunctionTableStorage* apTable, std::_Ref_count_base* apRep);

    const SecurityFunctionTableStorage* m_pTable;
    std::_Ref_count_base* m_pRep;
};

// Closure for the lambda FUN_1425f2d40 that loads or locks the cached Security.dll module.
struct SecurityModuleLoader
{
    SecurityModulePtr FUN_1425f2d40() const;

    Network* m_pSelf;
};

// RAII lock over a CRITICAL_SECTION, calling FUN_1425ddfd0 (EnterCriticalSection) and FUN_1425ddfe0 (LeaveCriticalSection).
class CriticalSectionLock
{
public:
    explicit CriticalSectionLock(CRITICAL_SECTION* apSection) : m_pSection(apSection)
    {
        if (m_pSection)
            FUN_1425ddfd0(m_pSection);
    }
    ~CriticalSectionLock() throw()
    {
        if (m_pSection)
            FUN_1425ddfe0(m_pSection);
    }

private:
    CRITICAL_SECTION* m_pSection;
};

// src: RTTI (??_7Network@bnet@@6B... and ??1Network@bnet@@QEAA@XZ, which destroys the mutex at +0x1a920 and weak_ptr at +0x1a820).
class Network
{
public:
    SecurityTablePtr GetSecurityFunctionTable();
    SecurityModulePtr FUN_1425f4cd0();

    std::aligned_storage<0x1a820, 8>::type unk000;
    SecurityModuleWeakPtr m_kSecurityModule;
    SecurityFunctionTableStorage m_kSecurityTable;
    CRITICAL_SECTION m_kSecurityModuleMutex;
};

// Returns the cached Security.dll module handle, loading it under m_kSecurityModuleMutex if expired.
// Q14: defined in this file as FUN_1425f2d40 and moving through kModule on every return path so the compiler sees the
// hidden return slot does not escape, keeping kModule.m_pRep in rbx across FUN_1425f6c50 as the original lambda does.
SecurityModulePtr SecurityModuleLoader::FUN_1425f2d40() const
{
    SecurityModulePtr kModule = m_pSelf->m_kSecurityModule.FUN_1425f7d50();
    if (kModule.get())
        return static_cast<SecurityModulePtr&&>(kModule);
    CriticalSectionLock kLock(&m_pSelf->m_kSecurityModuleMutex);
    if (!m_pSelf->m_kSecurityModule.expired())
    {
        kModule = m_pSelf->m_kSecurityModule.FUN_1425f7d50();
        return static_cast<SecurityModulePtr&&>(kModule);
    }
    kModule = m_pSelf->FUN_1425f4cd0();
    if (!kModule.get())
    {
        kModule = SecurityModulePtr(nullptr, _impl::MemoryDeleter<HMODULE>(), _impl::StdAllocator<void>());
        return static_cast<SecurityModulePtr&&>(kModule);
    }
    m_pSelf->m_kSecurityModule = kModule;
    return static_cast<SecurityModulePtr&&>(kModule);
}

// src: reasoned name (bnet::Network from RTTI; returns aliasing shared_ptr<const SecurityFunctionTableA> kept alive by
// the Security.dll HMODULE loaded via InitSecurityInterfaceA in FUN_1425f4cd0).
SecurityTablePtr Network::GetSecurityFunctionTable()
{
    const SecurityModuleLoader kLoader = { this };
    SecurityModulePtr kModule = kLoader.FUN_1425f2d40();
    if (!kModule.get())
        return SecurityTablePtr(nullptr, _impl::MemoryDeleter<const SecurityFunctionTableStorage>(),
                                _impl::StdAllocator<void>());
    return SecurityTablePtr(kModule, &m_kSecurityTable);
}
}  // namespace bnet
}   // namespace f4m_1425f4670

// 1.10.163: 0x1425f4740
namespace f4m_1425f4740 {
class FUN_1425f4740_Main
{
public:
    virtual void Unk000();
    uint8_t unk08[0x170];
};

class FUN_1425f4740_Interface
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Run(); // 0x10
};

class FUN_1425f4740_Impl : public FUN_1425f4740_Main, public FUN_1425f4740_Interface
{
};

// Reasoned: runs the implementation (0x1a5a0) through its interface base.
struct FUN_1425f4740_Owner
{
    void FUN_1425f4740();

    uint8_t             unk00[0x1a5a0];
    FUN_1425f4740_Impl* impl; // 0x1a5a0
};

void FUN_1425f4740_Owner::FUN_1425f4740()
{
    FUN_1425f4740_Interface* iface = impl;
    iface->Run();
}
}   // namespace f4m_1425f4740

// 1.10.163: 0x1425f4770
namespace f4m_1425f4770 {
struct Obj {
    char m_pad_0x0[0xd448];
    int m_value;
};

int FUN_1425f4770(Obj* self) { return self->m_value; }
}   // namespace f4m_1425f4770

// 1.10.163: 0x1425f4780
namespace f4m_1425f4780 {
// The node whose 32-bit field at offset 0x14 this accessor addresses.
struct LinkedNode {
    void* unk00;
    void* unk08;
    int unk10;
    int unk14;
};

// Returns the address of the node's field at offset 0x14.
int* FUN_1425f4780(LinkedNode* self)
{
    return &self->unk14;
}
}   // namespace f4m_1425f4780

// 1.10.163: 0x1425f4a80
namespace f4m_1425f4a80 {
class FUN_1425f4a80_Main
{
public:
    virtual void Unk000();
    uint8_t unk08[0x170];
};

class FUN_1425f4a80_Interface
{
public:
    virtual void Run(); // 0x00
};

class FUN_1425f4a80_Impl : public FUN_1425f4a80_Main, public FUN_1425f4a80_Interface
{
};

// Reasoned: runs the implementation (0x1a5a0) through its interface base.
struct FUN_1425f4a80_Owner
{
    void FUN_1425f4a80();

    uint8_t             unk00[0x1a5a0];
    FUN_1425f4a80_Impl* impl; // 0x1a5a0
};

void FUN_1425f4a80_Owner::FUN_1425f4a80()
{
    FUN_1425f4a80_Interface* iface = impl;
    iface->Run();
}
}   // namespace f4m_1425f4a80

// 1.10.163: 0x1425f4aa0
namespace f4m_1425f4aa0 {
// Always false (a trivial override).
bool FUN_1425f4aa0()
{
    return false;
}
}   // namespace f4m_1425f4aa0

// 1.10.163: 0x1425f4ab0
namespace f4m_1425f4ab0 {
class TESForm {
public:
    bool FUN_1425f4ab0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1425f4ab0()
{
    return vtable != unk08;
}
}   // namespace f4m_1425f4ab0

// 1.10.163: 0x1425f4ac0
namespace f4m_1425f4ac0 {
class TESForm {
public:
    bool FUN_1425f4ac0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1425f4ac0()
{
    return vtable != unk08;
}
}   // namespace f4m_1425f4ac0

// 1.10.163: 0x1425f4ad0
namespace f4m_1425f4ad0 {
class TESForm {
public:
    bool FUN_1425f4ad0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1425f4ad0()
{
    return vtable != unk08;
}
}   // namespace f4m_1425f4ad0
