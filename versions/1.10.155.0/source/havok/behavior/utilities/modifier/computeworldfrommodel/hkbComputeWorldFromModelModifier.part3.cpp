#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f49810
// hkbComputeWorldFromModelModifier::hkbComputeWorldFromModelModifier   hkbcomputeworldfrommodelmodifier.cpp:34
namespace f4m_141f49820 {
// src: PC_PDB_2019 0x141f49820

// The finish-loaded-object flag Havok passes to constructors when an object
// is built from a packfile.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

// A behavior graph node. Only the layout and the constructor are needed here.
class hkbNode
{
public:
    virtual ~hkbNode();

    hkbNode(hkFinishLoadedObjectFlag flag);

    int    m_unk08;
    int    m_unk0C;
    void*  m_unk10;
    void*  m_unk18;
    int    m_unk20;
    int    m_unk24;
    short  m_unk28;
    short  m_unk2A;
    int    m_unk2C;
    void*  m_unk30;
    void*  m_name;       // 0x38
    short  m_unk40;
    char   m_unk42;
    char   m_nodeType;   // 0x43
    int    m_unk44;
    void*  m_unk48;
};

// A behavior modifier (hkbNode plus the enable flag).
class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    char m_enable;       // 0x50
    int  m_unk54;
};

// The computed-world modifier: the indices of the bones used for pose
// matching, all filled in when the object is loaded.
class hkbComputeWorldFromModelModifier : public hkbModifier
{
public:
    hkbComputeWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

    short m_poseMatchingRootBoneIndex;      // 0x58
    short m_poseMatchingOtherBoneIndex;     // 0x5A
    short m_poseMatchingAnotherBoneIndex;   // 0x5C
};

hkbComputeWorldFromModelModifier::hkbComputeWorldFromModelModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    if (flag.m_finishing)
        m_nodeType = 0x67;
}
}   // namespace f4m_141f49820

// @f4 0x141f498a0
// hkbComputeWorldFromModelModifier::`scalar deleting destructor'
namespace f4m_141f498b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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

hkObj* target_141f498b0(hkObj* self, uint32_t flags) {
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f498b0
