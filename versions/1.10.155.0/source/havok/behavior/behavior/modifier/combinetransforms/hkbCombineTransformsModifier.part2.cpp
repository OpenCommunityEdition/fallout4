#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141ecde60
// hkbCombineTransformsModifier::hkbCombineTransformsModifier   hkbcombinetransformsmodifier.cpp:24
namespace f4m_141ecde70 {
class hkBool
{
public:
	hkBool() {}
	hkBool(bool b) : m_bool(static_cast<char>(b)) {}

	char m_bool;
};

enum hkbNodeType
{
	HKB_NODE_TYPE_COMBINE_TRANSFORMS_MODIFIER = 0x43
};

class __declspec(novtable) hkbNode
{
public:
	hkbNode(hkbNodeType nodeType);
	virtual ~hkbNode();

	unsigned char pad08[0x50 - 8];
};

class __declspec(novtable) hkbModifier : public hkbNode
{
public:
	hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}

	hkBool m_enable;
	unsigned char pad51[0x58 - 0x51];
};

class hkVector4f
{
public:
	hkVector4f() {}
	hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {}
	void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

	__m128 m_quad;
};

class hkQuaternionf
{
public:
	hkQuaternionf() {}
	hkQuaternionf(const hkVector4f& v) : m_vec(v) {}

	hkVector4f m_vec;
};

// Havok's vector constants (g_vectorfConstants entries, no symbols yet): zero, and (0, 0, 0, 1).
extern const hkVector4f g_143828470;
extern const hkVector4f g_143828650;

class hkbCombineTransformsModifier : public hkbModifier
{
public:
	hkbCombineTransformsModifier();

	hkVector4f m_translationOut;
	hkQuaternionf m_rotationOut;
	hkVector4f m_leftTranslation;
	hkQuaternionf m_leftRotation;
	hkVector4f m_rightTranslation;
	hkQuaternionf m_rightRotation;
	hkBool m_invertLeftTransform;
	hkBool m_invertRightTransform;
	hkBool m_invertResult;
};

// src: PC_PDB_2019 0x141ecde70
hkbCombineTransformsModifier::hkbCombineTransformsModifier() :
	hkbModifier(HKB_NODE_TYPE_COMBINE_TRANSFORMS_MODIFIER),
	m_translationOut(g_143828470),
	m_rotationOut(g_143828650),
	m_leftTranslation(g_143828470),
	m_leftRotation(g_143828650),
	m_rightTranslation(g_143828470),
	m_rightRotation(g_143828650),
	m_invertLeftTransform(false),
	m_invertRightTransform(false),
	m_invertResult(false)
{
}
}   // namespace f4m_141ecde70

// @f4 0x141ecdfb0
// hkbCombineTransformsModifier::activate   hkbcombinetransformsmodifier.cpp:51
namespace f4m_141ecdfc0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbContext;

extern __m128 DAT_143828650;

struct hkbCombineTransformsModifier
{
    uint8_t unknown000[0x60];
    __m128 unknown060;
    __m128 unknown070;
};

void hkbCombineTransformsModifier_activate(hkbCombineTransformsModifier* object, const hkbContext& context)
{
    object->unknown060 = _mm_setzero_ps();
    object->unknown070 = DAT_143828650;
}
}   // namespace f4m_141ecdfc0

// @f4 0x141ece030
// hkbCombineTransformsModifier::hkbCombineTransformsModifier   hkbcombinetransformsmodifier.cpp:43
namespace f4m_141ece040 {
// src: PC_PDB_2019 141ece040 hkbCombineTransformsModifier::hkbCombineTransformsModifier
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
class hkbCombineTransformsModifier : public hkbModifier {
public:
  virtual ~hkbCombineTransformsModifier();
  hkbCombineTransformsModifier(hkFinishLoadedObjectFlag f);
};
hkbCombineTransformsModifier::hkbCombineTransformsModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x43;
}
}   // namespace f4m_141ece040

// @f4 0x141ece0f0
// hkbCombineTransformsModifier::`scalar deleting destructor'
namespace f4m_141ece100 {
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

hkObj* target_141ece100(hkObj* self, uint32_t flags) {
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ece100
