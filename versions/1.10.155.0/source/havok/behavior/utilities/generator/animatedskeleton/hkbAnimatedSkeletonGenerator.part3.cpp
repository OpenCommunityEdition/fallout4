#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141f42f10
// hkbAnimatedSkeletonGenerator::hkbAnimatedSkeletonGenerator   hkbanimatedskeletongenerator.cpp:28
namespace f4m_141f42f20 {
class hkReferencedObject_1418a9a40
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a

    void addReference() throw()
    {
        if (m_memSizeAndFlags)
        {
            long old, desired;
            do
            {
                old = *(long*)&m_referenceCount;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, desired, old) != old);
        }
    }
};

class hkbNode_FUN_1418bb5a0
{
public:
    hkbNode_FUN_1418bb5a0(const hkbNode_FUN_1418bb5a0& other) throw();
    virtual void Update();

    uint8_t pad08[0x30 - 0x08];
    void* m_variableBindingSet;     // 0x30
    uint8_t pad38[0x50 - 0x38];
};

class hkbGeneratorPartitionInfo_FUN_141872490
{
public:
    hkbGeneratorPartitionInfo_FUN_141872490() throw();
    unsigned char info[0x28];
    void* m_partition78;    // 0x78
    unsigned char tail[0x8];
};

// src: RTTI.
class hkbGenerator : public hkbNode_FUN_1418bb5a0
{
public:
    hkbGenerator(const hkbGenerator& other) throw() : hkbNode_FUN_1418bb5a0(other) { m_partitionInfo.m_partition78 = 0; }
    virtual void Update();
public:
    hkbGeneratorPartitionInfo_FUN_141872490 m_partitionInfo;    // 0x50
};

// src: RTTI.
class hkbAnimatedSkeletonGenerator : public hkbGenerator
{
public:
    hkbAnimatedSkeletonGenerator(const hkbAnimatedSkeletonGenerator& gen) throw();
    virtual void Update();

    hkReferencedObject_1418a9a40* m_animatedSkeleton;   // 0x88
};

// src: PC_PDB_2019 0x141f42f20
hkbAnimatedSkeletonGenerator::hkbAnimatedSkeletonGenerator(const hkbAnimatedSkeletonGenerator& gen) throw()
    : hkbGenerator(gen)
{
    if (gen.m_animatedSkeleton)
        gen.m_animatedSkeleton->addReference();
    m_animatedSkeleton = gen.m_animatedSkeleton;
}
}   // namespace f4m_141f42f20

// @f4 0x141f42fb0
// hkbAnimatedSkeletonGenerator::update   hkbanimatedskeletongenerator.cpp:41
namespace f4m_141f42fc0 {
// src: PC_PDB_2019 0x141f42fc0
// hkbAnimatedSkeletonGenerator::update

extern "C" DWORD hkMonitorStream_m_instance;
extern "C" const char DAT_142c630d0[];

struct TimerEntry
{
    const char* m_name;
    unsigned int m_low;
    unsigned int m_pad;
};

struct TimerBuf
{
    char pad0[8];
    TimerEntry* m_cur;
    char pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timer_begin(TimerBuf* tls, const char* name)
{
    TimerEntry* cur = tls->m_cur;
    if (cur < tls->m_end)
    {
        cur->m_name = name;
        unsigned long long stamp = __rdtsc();
        cur->m_low = (unsigned int)stamp;
        tls->m_cur = cur + 1;
    }
}

// src: PC_PDB_2019 0x141f42fc0
// hkbAnimatedSkeletonGenerator::update
struct hkbContext { int m_dummy; };
struct hkbAnimatedSkeletonGenerator
{
    virtual void update(hkbContext const& context, float timestep);
    char pad[0x80];
    void* m_animatedSkeleton;
};
void hkbAnimatedSkeletonGenerator::update(hkbContext const& context, float timestep)
{
    (void)context; (void)timestep;
    TimerBuf* tls = (TimerBuf*)TlsGetValue(hkMonitorStream_m_instance);
    timer_begin(tls, "TthkbAnimatedSkeletonGenerator::update");
    void* skel = m_animatedSkeleton;
    typedef void (*VirtualFn)(void*, float);
    VirtualFn fn = ((VirtualFn*) * (void***)skel)[4];
    fn(skel, timestep);
    tls = (TimerBuf*)TlsGetValue(hkMonitorStream_m_instance);
    timer_begin(tls, DAT_142c630d0);
}
}   // namespace f4m_141f42fc0

// @f4 0x141f433c0
// hkbAnimatedSkeletonGenerator::setAnimatedSkeleton   hkbanimatedskeletongenerator.cpp:97
namespace f4m_141f433d0 {
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld + 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
        }
    }
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
template <class T>
class hkRefPtr {
public:
    __forceinline hkRefPtr& operator=(T* e) {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    T* m_pntr;
};
class hkaAnimatedSkeleton : public hkReferencedObject {};
class hkbAnimatedSkeletonGenerator {
public:
    void setAnimatedSkeleton(hkaAnimatedSkeleton* animatedSkeleton);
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    hkRefPtr<hkaAnimatedSkeleton> m_animatedSkeleton;   // 88
};

// src: PC_PDB_2019 0x141f433d0
void hkbAnimatedSkeletonGenerator::setAnimatedSkeleton(hkaAnimatedSkeleton* animatedSkeleton) {
    m_animatedSkeleton = animatedSkeleton;
}
}   // namespace f4m_141f433d0

// @f4 0x141f43450
// hkbAnimatedSkeletonGenerator::hkbAnimatedSkeletonGenerator   hkbanimatedskeletongenerator.cpp:33
namespace f4m_141f43460 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode_FUN_1418bb890
{
public:
    hkbNode_FUN_1418bb890(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x50 - 8];
};

class hkbGeneratorPartitionInfo_FUN_141872490
{
public:
    hkbGeneratorPartitionInfo_FUN_141872490() throw();
    unsigned char info[0x38];
};

// src: RTTI.
class hkbGenerator : public hkbNode_FUN_1418bb890
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag) throw() : hkbNode_FUN_1418bb890(flag) {}
    virtual void Update();
protected:
    hkbGeneratorPartitionInfo_FUN_141872490 m_partitionInfo;    // 0x50
};

// src: RTTI.
class hkbAnimatedSkeletonGenerator : public hkbGenerator
{
public:
    hkbAnimatedSkeletonGenerator(hkFinishLoadedObjectFlag flag) throw();
    virtual void Update();
    void* m_animatedSkeleton;   // 0x88
};

// src: PC_PDB_2019 0x141f43460
hkbAnimatedSkeletonGenerator::hkbAnimatedSkeletonGenerator(hkFinishLoadedObjectFlag flag) throw()
    : hkbGenerator(flag), m_animatedSkeleton(0)
{
    if (flag.m_finishing)
        nodeState[0x3b] = 0xe;
}
}   // namespace f4m_141f43460
