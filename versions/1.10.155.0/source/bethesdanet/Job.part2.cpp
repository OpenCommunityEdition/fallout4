#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <cassert>

// @f4 0x1426427a0
// ??_GJob@bnet@@UEAAPEAXI@Z
namespace f4m_1426427b0 {
extern const void* const DAT_143057b50[];
void op_delete(void* storage);

// src: RTTI bnetJob; REASONED destroys the object and conditionally releases its storage.
void* DeletebnetJob(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143057b50;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_1426427b0

// @f4 0x1426427d0
// ?Abort@Job@bnet@@QEAAXXZ
namespace f4m_1426427e0 {
// Reasoned: runs the start (virtual 0x18) only the first time.
class FUN_1426427e0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();    virtual void Start(); // 0x18

    void bnet_Job_Abort();

    uint32_t      unk08;
    uint32_t      unk0C;
    uint32_t      unk10;
    volatile long started; // 0x14
};

void FUN_1426427e0_Object::bnet_Job_Abort()
{
    if (_InterlockedExchange(&started, 1) == 0)
        Start();
}
}   // namespace f4m_1426427e0

// @f4 0x1426427f0
// ?DoAbort@Job@bnet@@MEAAXXZ
namespace f4m_142642800 {
// Does nothing (an empty override or callback).
void bnet_Job_DoAbort()
{
}
}   // namespace f4m_142642800

// @f4 0x142642800
// ?DoIsCompleted@Job@bnet@@MEBA_NXZ
namespace f4m_142642810 {
struct Tag {};

struct Object {
    uint8_t pad0[0x10];
    volatile long value1;
    volatile long value2;
};

bool bnet_Job_DoIsCompleted(Object* obj, Tag)
{
    if (_InterlockedOr(&obj->value1, 0) == 0 && _InterlockedOr(&obj->value2, 0) == 0) {
        return false;
    }
    return true;
}
}   // namespace f4m_142642810

// @f4 0x142642840
// ?DoPump@Job@bnet@@MEAAXXZ
namespace f4m_142642850 {
// Does nothing (an empty override or callback).
void bnet_Job_DoPump()
{
}
}   // namespace f4m_142642850

// @f4 0x142642850
// ?DoSetError@Job@bnet@@MEAAX_K@Z
namespace f4m_142642860 {
// Reasoned: claims the slot (0x08) for the owner once and starts (virtual at 0x18) if not already started (0x14).
class FUN_142642860_Task
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Start(); // 0x18

    void bnet_Job_DoSetError(void* owner);

    void* volatile owner;   // 0x08
    uint32_t       unk10;
    volatile long  started; // 0x14
};

void FUN_142642860_Task::bnet_Job_DoSetError(void* newOwner)
{
    if (_InterlockedCompareExchangePointer(&owner, newOwner, NULL) == NULL && _InterlockedExchange(&started, 1) == 0)
        Start();
}
}   // namespace f4m_142642860

// @f4 0x142642870
// ?DoStart@Job@bnet@@MEAAXXZ
namespace f4m_142642880 {
// Does nothing (an empty override or callback).
void bnet_Job_DoStart()
{
}
}   // namespace f4m_142642880

// @f4 0x142642880
// ?Pump@Job@bnet@@QEAA_NXZ
namespace f4m_142642890 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4x();
    virtual unsigned char vf5();
    uint8_t pad8[0x8];
    long m10;
};

void bnet_Job_Pump(Object* apArg1)
{
    if (apArg1->vf5() == 0)
    {
        long oldVal = _InterlockedOr(&apArg1->m10, 0);
        if (oldVal == 0)
        {
            apArg1->vf1();
            _InterlockedExchange(&apArg1->m10, 1);
        }
        apArg1->vf2();
    }
    apArg1->vf5();
}
}   // namespace f4m_142642890

// @f4 0x1426428e0
// ?SetIfNoError@Job@bnet@@IEAA_N_K@Z
namespace f4m_1426428f0 {
class DispatchInterface1426428f0_1d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};

uint8_t bnet_Job_SetIfNoError(uint64_t arg1, uint64_t arg2)
{
    uint64_t atomicValue1 = static_cast<uint64_t>(0);
    const bool atomicSuccess2 = reinterpret_cast<std::atomic<uint64_t>*>(arg1 + 0x8)->compare_exchange_strong(atomicValue1, arg2);
    if (!(!atomicSuccess2)) {
        const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arg1 + 0x14)->exchange(1));
        if (!(atomicValue3 != 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
            reinterpret_cast<DispatchInterface1426428f0_1d*>(arg1)->Invoke();
            return 1;
        }
        return 1;
    }
    return 0;
}
}   // namespace f4m_1426428f0

// @f4 0x142642910
// ?_Atomic_compare_exchange_strong_8@std@@YAHPEC_KPEA_K_KW4memory_order@1@3@Z
namespace f4m_142642920 {
extern const std::memory_order DAT_143057980[6][6];

static inline std::memory_order UpperBound(std::memory_order o1, std::memory_order o2)
{
    if ((o1 < 0) || (o1 >= 6) || (o2 < 0) || (o2 >= 6))
        return std::memory_order_seq_cst;
    return DAT_143057980[o1][o2];
}

int std_Atomic_compare_exchange_strong_8(volatile unsigned long long* _Tgt, unsigned long long* _Exp,
    unsigned long long _Value, std::memory_order _Order1, std::memory_order _Order2)
{
    switch (UpperBound(_Order1, _Order2))
    {
    case std::memory_order_relaxed:
        return std::_Compare_exchange_relaxed_8(_Tgt, _Exp, _Value);
    case std::memory_order_consume:
    case std::memory_order_acquire:
        return std::_Compare_exchange_acquire_8(_Tgt, _Exp, _Value);
    case std::memory_order_release:
        return std::_Compare_exchange_release_8(_Tgt, _Exp, _Value);
    case std::memory_order_acq_rel:
    case std::memory_order_seq_cst:
        return std::_Compare_exchange_seq_cst_8(_Tgt, _Exp, _Value);
    default:
        return 0;
    }
}
}   // namespace f4m_142642920

// @f4 0x142642ac0
// ?atomic_compare_exchange_strong_explicit@std@@YA_NPEAUatomic_ullong@1@PEA_K_KW4memory_order@1@3@Z
namespace f4m_142642ad0 {
extern const wchar_t DAT_143057a10[];

extern const std::memory_order DAT_143057980[6][6];

bool std_atomic_compare_exchange_strong_explicit(std::atomic_llong* target, long long* expected, long long desired,
                   std::memory_order successOrder, std::memory_order failureOrder)
{
    if (failureOrder == std::memory_order_release)
        _wassert(L"_Order2 != memory_order_release", DAT_143057a10, 785);
    if (failureOrder == std::memory_order_acq_rel)
        _wassert(L"_Order2 != memory_order_acq_rel", DAT_143057a10, 786);
    if (failureOrder > successOrder)
        _wassert(L"_Order2 <= _Order1", DAT_143057a10, 787);

    unsigned long long observed = *expected;
    std::memory_order order;
    if (successOrder < 0 || successOrder > std::memory_order_seq_cst ||
        failureOrder < 0 || failureOrder > std::memory_order_seq_cst)
        order = std::memory_order_seq_cst;
    else
        order = DAT_143057980[successOrder][failureOrder];

    unsigned long long* storage = reinterpret_cast<unsigned long long*>(&target->_My_val);
    int exchanged;
    switch (order) {
    case std::memory_order_relaxed:
        exchanged = std::_Compare_exchange_relaxed_8(storage, &observed, desired);
        break;
    case std::memory_order_consume:
    case std::memory_order_acquire:
        exchanged = std::_Compare_exchange_acquire_8(storage, &observed, desired);
        break;
    case std::memory_order_release:
        exchanged = std::_Compare_exchange_release_8(storage, &observed, desired);
        break;
    case std::memory_order_acq_rel:
    case std::memory_order_seq_cst:
        exchanged = std::_Compare_exchange_seq_cst_8(storage, &observed, desired);
        break;
    default:
        exchanged = 0;
    }

    *expected = static_cast<long long>(observed);
    return exchanged ? true : false;
}
}   // namespace f4m_142642ad0

// @f4 0x142642c20
// ?compare_exchange_strong@atomic_ullong@std@@QEAA_NAEA_K_KW4memory_order@2@@Z
namespace f4m_142642c30 {
void std_atomic_compare_exchange_strong_explicit(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void std_atomic_ullong_compare_exchange_strong(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	std_atomic_compare_exchange_strong_explicit(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg3);
}
}   // namespace f4m_142642c30
