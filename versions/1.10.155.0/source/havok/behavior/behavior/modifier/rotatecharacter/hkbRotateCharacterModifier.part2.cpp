#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>

// @f4 0x141ef26a0
// hkbRotateCharacterModifier::hkbRotateCharacterModifier   hkbrotatecharactermodifier.cpp:22
namespace f4m_141ef26b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    int m58; // +0x58
    int m5c; // +0x5c
    __m128 m60; // +0x60
    int m70; // +0x70
};


extern __m128 DAT_142c68f30;
extern unsigned char DAT_142ea06e8[];
void hkbNode_ctor(void*, int);

void* hkbRotateCharacterModifier_ctor(Object* __restrict apArg1)
{
    hkbNode_ctor(apArg1, 0x57);
    apArg1->m50 = 1;
    apArg1->m0 = DAT_142ea06e8;
    (&apArg1->m58)[0] = 0x42b40000;
    (&apArg1->m5c)[0] = 0x3f800000;
    apArg1->m60 = DAT_142c68f30;
    (&apArg1->m70)[0] = 0;
    return apArg1;
}
}   // namespace f4m_141ef26b0

// @f4 0x141ef27e0
// hkbRotateCharacterModifier::modify   hkbrotatecharactermodifier.cpp:63
namespace f4m_141ef27f0 {
class hkVector4f { public: float v[4]; };
class hkQsTransformf { public: float v[12]; };

struct OffsetBlock
{
    char pad00[0x14];
    int16_t offset;                     // 0x14: data lives at (this + offset)
};

struct PoseHolder
{
    char pad00[0x40];
    char* pose;                         // 0x40
};

struct hkbCharacter
{
    char pad00[0x30];
    OffsetBlock** ppRootTransform;      // 0x30
    char pad38[0x78 - 0x38];
    PoseHolder* poseHolder;             // 0x78
};

struct hkbContext
{
    hkbCharacter* m_character;
};

struct hkbGeneratorOutput
{
    OffsetBlock* m_tracks;
};

class hkbRotateCharacterModifier;

class hkbRotateCharacterModifierUtils
{
public:
    static void modifyInternal(hkbRotateCharacterModifier& modifier, const hkQsTransformf& worldFromModel, const hkVector4f& axis, hkQsTransformf& out, float deltaTime);
};

class hkbModifier
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);   // 0xb8
};

class hkbRotateCharacterModifier : public hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
};

// src: PC_PDB_2019 0x141ef27f0
void hkbRotateCharacterModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkbCharacter* character = context.m_character;
    OffsetBlock* tracks = inOut.m_tracks;
    OffsetBlock* root = *character->ppRootTransform;
    hkQsTransformf& out = *(hkQsTransformf*)((char*)tracks + tracks->offset);
    const hkQsTransformf& transform = *(const hkQsTransformf*)((char*)root + root->offset);
    const hkVector4f& axis = *(const hkVector4f*)(character->poseHolder->pose + 0x40);
    hkbRotateCharacterModifierUtils::modifyInternal(*this, transform, axis, out, 0.0f);
}
}   // namespace f4m_141ef27f0

// @f4 0x141ef2830
// hkbRotateCharacterModifier::predictiveModify   hkbrotatecharactermodifier.cpp:54
namespace f4m_141ef2840 {
extern "C" void hkbRotateCharacterModifierUtils_modifyInternal(void*, void*, void*, void*, float);

struct Ctx { void* character; };
struct Out { void* data; };
struct Helper { char pad[0x14]; short off; };
struct Char { char pad[0x30]; void* p30; char pad2[0x40]; void* p78; };
struct Mod { char pad[0x60]; float axis[4]; void predictiveModify(const Ctx&, Out&, float); };

// src: PC_PDB_2019 0x141ef2840
void Mod::predictiveModify(const Ctx& ctx, Out& out, float t)
{
    Char* ch = (Char*)ctx.character;
    Helper* h1 = (Helper*)out.data;
    float tsave = t;
    short o1 = h1->off;
    void** pp = *(void***)((char*)ch + 0x30);
    Helper* h2 = (Helper*)*pp;
    void* p78 = *(void**)((char*)ch + 0x78);
    void* p9 = (char*)h1 + o1;
    void* p8base = *(void**)((char*)p78 + 0x40);
    short o2 = h2->off;
    void* p8 = (char*)p8base + 0x40;
    void* pdx = (char*)h2 + o2;
    hkbRotateCharacterModifierUtils_modifyInternal(this, pdx, p8, p9, tsave);
}
}   // namespace f4m_141ef2840

// @f4 0x141ef2880
// hkbRotateCharacterModifier::hkbRotateCharacterModifier   hkbrotatecharactermodifier.cpp:36
namespace f4m_141ef2890 {
// src: PC_PDB_2019 141ef2890 hkbRotateCharacterModifier::hkbRotateCharacterModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbRotateCharacterModifier : public hkbModifier {
public:
  virtual ~hkbRotateCharacterModifier();
  hkbRotateCharacterModifier(hkFinishLoadedObjectFlag f);
};
hkbRotateCharacterModifier::hkbRotateCharacterModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x57;
}
}   // namespace f4m_141ef2890

// @f4 0x141ef2940
// hkbRotateCharacterModifier::`scalar deleting destructor'
namespace f4m_141ef2950 {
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

hkObj* target_141ef2950(hkObj* self, uint32_t flags) {
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef2950
