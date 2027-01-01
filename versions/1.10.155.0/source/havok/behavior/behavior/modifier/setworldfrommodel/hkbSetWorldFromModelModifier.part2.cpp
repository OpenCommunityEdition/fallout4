#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ef5d10
// hkbSetWorldFromModelModifier::hkbSetWorldFromModelModifier   hkbsetworldfrommodelmodifier.cpp:19
namespace f4m_141ef5d20 {
class hkbNode_FUN_1418bb520 {
public:
    explicit hkbNode_FUN_1418bb520(int nodeType) throw();
    virtual void Update();
private:
    unsigned char nodeState[0x48];
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = (char)b; }
    hkBool& operator=(bool b) { m_bool = (char)b; return *this; }
    char m_bool;
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

extern const hkVector4f DAT_143828650;     // g_vectorfConstants[HK_QUADREAL_0001]
extern const hkVector4f DAT_143828470;     // g_vectorfConstants[HK_QUADREAL_0]

// src: RTTI.
class hkbModifier : public hkbNode_FUN_1418bb520 {
public:
    hkbModifier() throw() : hkbNode_FUN_1418bb520(0x58), enabled(true) {}
    virtual void Update();
protected:
    hkBool enabled;               // 0x50
    char pad51[15];
};

// src: RTTI.
class hkbSetWorldFromModelModifier : public hkbModifier {
public:
    hkbSetWorldFromModelModifier() throw();
    virtual void Update();
private:
    hkVector4f m_translation;       // 0x60
    hkQuaternionf m_rotation;       // 0x70
    hkBool m_setTranslation;        // 0x80
    hkBool m_setRotation;           // 0x81
};

// src: PC_PDB_2019 0x141ef5d20
hkbSetWorldFromModelModifier::hkbSetWorldFromModelModifier() throw()
{
    m_translation = DAT_143828470;
    m_rotation.m_vec = DAT_143828650;
    m_setTranslation = true;
    m_setRotation = true;
}
}   // namespace f4m_141ef5d20

// @f4 0x141ef5e10
// hkbSetWorldFromModelModifier::modify   hkbsetworldfrommodelmodifier.cpp:43
namespace f4m_141ef5e20 {
struct Object_141ef5e20
{
    char pad00[0x60];
    __m128 unk60;   
    __m128 unk70;   
    uint8_t flag80;        
    uint8_t flag81;        
};

struct Target_141ef5e20
{
    char pad00[0x14];
    int16_t offset;   
};

void hkbSetWorldFromModelModifier_modify(Object_141ef5e20* obj, void* unused, Target_141ef5e20** targetPtr)
{
    if (obj->flag80 != 0)
    {
        Target_141ef5e20* target = *targetPtr;
        __m128 value = obj->unk60;
        *(__m128*)((uint8_t*)target + target->offset) = value;
    }

    if (obj->flag81 != 0)
    {
        Target_141ef5e20* target = *targetPtr;
        __m128 value = obj->unk70;
        *(__m128*)((uint8_t*)target + target->offset + 0x10) = value;
    }
}
}   // namespace f4m_141ef5e20

// @f4 0x141ef5e60
// hkbSetWorldFromModelModifier::hkbSetWorldFromModelModifier   hkbsetworldfrommodelmodifier.cpp:30
namespace f4m_141ef5e70 {
// src: PC_PDB_2019 0x141ef5e70

// Passed by value to constructors of Havok objects that are being read from a
// file, so that they can tell loading from ordinary construction.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_SET_WORLD_FROM_MODEL = 0x58
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

protected:
    char m_reserved[0x3B];
    unsigned char m_nodeType;   // +0x43
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class hkbSetWorldFromModelModifier : public hkbModifier
{
public:
    hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag flag);
    virtual void nodeUpdate();

private:
    char m_reserved[8];                 // 0x58
    float m_translation[4];             // 0x60
    float m_rotation[4];                // 0x70
    bool m_setTranslation;              // 0x80
    bool m_setRotation;                 // 0x81
};

hkbSetWorldFromModelModifier::hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    // A loaded modifier has to be tagged with its type again.
    if (flag.m_finishing)
    {
        m_nodeType = HKB_NODE_TYPE_SET_WORLD_FROM_MODEL;
    }
}
}   // namespace f4m_141ef5e70

// @f4 0x141ef5f20
// hkbSetWorldFromModelModifier::`scalar deleting destructor'
namespace f4m_141ef5f30 {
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

hkObj* target_141ef5f30(hkObj* self, uint32_t flags) {
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ef5f30
