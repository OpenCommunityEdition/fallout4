#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f75410
// BSRootTwistModifier::BSRootTwistModifier   bsroottwistmodifier.cpp:25
namespace f4m_141f75420 {
// src: PC_PDB_2019 0x141f75420 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

extern char DAT_142ea6a28[];

extern __m128 DAT_143828480;
extern __m128 DAT_143828650;
void* hkbNode_ctor(void* self, hkbNodeType);

class BSRootTwistModifier
{
public:
    BSRootTwistModifier();

    uint8_t base00[0x50];   // hkbNode (constructor 0x1418bb520)
    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
    float m_rootTwistAngle;   // 58
    struct { uint8_t unk00; uint8_t pad01[0x3]; } m_twistType;   // 5C hkEnum<enum BSRootTwistModifier::SetTwistMethod,signed char>
    struct { __m128 unk00; __m128 unk10; __m128 unk20; } m_calculatedRotation;   // 60 hkQsTransformf
};

BSRootTwistModifier::BSRootTwistModifier()
{
    hkbNode_ctor(this, (hkbNodeType)0x79);
    unk50 = (uint8_t)0x1;
    m_rootTwistAngle = 0.0f;
    ((void**)this)[0] = (void*)DAT_142ea6a28;
    m_twistType.unk00 = 0;
    m_calculatedRotation.unk00 = _mm_setzero_ps();
    m_calculatedRotation.unk10 = DAT_143828650;
    m_calculatedRotation.unk20 = DAT_143828480;
}
}   // namespace f4m_141f75420

// @f4 0x141f75470
// BSRootTwistModifier::BSRootTwistModifier   bsroottwistmodifier.cpp:33
namespace f4m_141f75480 {
// src: PC_PDB_2019 0x141f75480

extern const __m128 DAT_143828650;
extern const __m128 DAT_143828480;

class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
};

class hkbNode {
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    uint8_t unk08[0x43 - 0x08];
    uint8_t m_type;
    uint8_t unk44[0x58 - 0x44];
};

// A translation, rotation and scale.
class hkQsTransformf {
public:
    void setIdentity()
    {
        m_translation = _mm_setzero_ps();
        m_rotation = DAT_143828650;
        m_scale = DAT_143828480;
    }

    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;
};

class BSRootTwistModifier : public hkbNode {
public:
    BSRootTwistModifier(hkFinishLoadedObjectFlag aFlag);
    virtual ~BSRootTwistModifier();

    float m_rootTwistAngle;
    signed char m_twistType;
    hkQsTransformf m_calculatedRotation;
};

// Rebuilds the runtime state of a loaded modifier: the twist starts at identity.
BSRootTwistModifier::BSRootTwistModifier(hkFinishLoadedObjectFlag aFlag) : hkbNode(aFlag)
{
    m_calculatedRotation.setIdentity();
    if (aFlag.m_finishing)
        m_type = 0x79;
}
}   // namespace f4m_141f75480

// @f4 0x141f754d0
// BSRootTwistModifier::cloneNode   bsroottwistmodifier.cpp:53
namespace f4m_141f754e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSRootTwistModifier_ctor(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141f754e0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x90);
    return mem ? BSRootTwistModifier_ctor(mem, arg) : 0;
}
}   // namespace f4m_141f754e0

// @f4 0x141f75520
// BSRootTwistModifier::update   bsroottwistmodifier.cpp:60
namespace f4m_141f75530 {
class hkbContext;
class hkbModifier
{
public:
    virtual void update(const hkbContext&, float);
private:
    unsigned char modifierState[0x50];
};

class BSRootTwistModifier : public hkbModifier
{
public:
    enum SetTwistMethod { Degrees, Normalized };
    float m_rootTwistAngle;
    hkEnum<SetTwistMethod, signed char> m_twistType;
    hkQsTransformf m_calculatedRotation;
    virtual void update(const hkbContext&, float);
};

// src: PC_PDB_2019 0x141f75530
void BSRootTwistModifier::update(const hkbContext&, float)
{
    const float pi = 3.14159265358979323846f;
    const float pitch = m_twistType == Degrees ? m_rootTwistAngle * (pi / 180.0f)
                                               : (m_rootTwistAngle * -2.0f) * pi;
    m_calculatedRotation.m_rotation.setFromEulerAngles(0.0f, pitch, 0.0f);
}
}   // namespace f4m_141f75530

// @f4 0x141f75570
// BSRootTwistModifier::modify   bsroottwistmodifier.cpp:74
namespace f4m_141f75580 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  char pad[7];
};
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    hkInt16 m_capacity;
    hkInt16 m_numData;
    hkInt16 m_dataOffset;
    hkInt16 m_elementSizeBytes;
    float m_onFraction;
    hkInt8 m_flags;
    hkInt8 m_type;
    __forceinline int getNumData() const { return m_numData; }
  };
  struct Tracks {
    hkInt32 m_numBytes;
    hkInt32 m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
  };
  Tracks *m_tracks;
  enum StandardTracks { TRACK_WORLD_FROM_MODEL, TRACK_EXTRACTED_MOTION, TRACK_POSE };
  __forceinline bool trackExists(int trackId) const { return m_tracks->m_numTracks > trackId; }
  __forceinline int getNumPoseLocal() const {
    if (trackExists(TRACK_POSE)) {
      return m_tracks->m_trackHeaders[TRACK_POSE].m_numData;
    }
    return 0;
  }
  __forceinline hkQsTransformf *getTrackData(int trackId) const {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) +
                                              m_tracks->m_trackHeaders[trackId].m_dataOffset);
  }
};
class hkbCharacter {
public:
  char m_characterData[0x30];
  hkbGeneratorOutput *m_generatorOutput;
};
class hkbContext {
public:
  hkbCharacter *m_character;
};
class BSRootTwistModifier : public hkbModifier {
public:
  float m_rootTwistAngle;
  hkEnum<int, hkInt8> m_twistType;
  hkQsTransformf m_calculatedRotation;
  virtual void modify(const hkbContext &arContext, hkbGeneratorOutput &arInOut);
};

// src: PC_PDB_2019 0x141f75580
void BSRootTwistModifier::modify(const hkbContext &arContext, hkbGeneratorOutput &arInOut) {
  hkQsTransformf &motion = *arInOut.getTrackData(0);
  hkQsTransformf frameMotionDelta;
  frameMotionDelta.setMulInverseMul(*arContext.m_character->m_generatorOutput->getTrackData(0), motion);
  hkQsTransformf rotatedMotionDelta = frameMotionDelta;
  rotatedMotionDelta.m_translation.setTransformedPos(m_calculatedRotation, frameMotionDelta.m_translation);
  motion.setMul(*arContext.m_character->m_generatorOutput->getTrackData(0), rotatedMotionDelta);
  if (arInOut.trackExists(hkbGeneratorOutput::TRACK_POSE) && !(arInOut.m_tracks->m_trackHeaders[hkbGeneratorOutput::TRACK_POSE].m_flags & 0x10) && arInOut.getNumPoseLocal() > 0) {
    hkQsTransformf *pose = arInOut.getTrackData(hkbGeneratorOutput::TRACK_POSE);
    pose[0].setMul(pose[0], m_calculatedRotation);
  }
}
}   // namespace f4m_141f75580

// @f4 0x141f75990
// BSRootTwistModifier::predictiveModify   bsroottwistmodifier.cpp:101
namespace f4m_141f759a0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
};


void BSRootTwistModifier_predictiveModify(Object* apArg1)
{
    apArg1->vf23();
}
}   // namespace f4m_141f759a0

// @f4 0x141f759a0
// BSRootTwistModifier::BSRootTwistModifier   bsroottwistmodifier.cpp:47
namespace f4m_141f759b0 {
void hkbNode_ctor_2(void* self, const void* source);

extern const uint8_t DAT_142def588[8];
extern const uint8_t DAT_142ea6a28[8];
extern const __m128 DAT_143828650;
extern const __m128 DAT_143828480;

class hkbModifier {
public:
	void* vtable;
	uint8_t data[72];
	uint8_t field50;
	uint8_t pad51[7];
	hkbModifier(const hkbModifier& other);
};

inline hkbModifier::hkbModifier(const hkbModifier& other)
{
	hkbNode_ctor_2(this, &other);
	vtable = (void*)DAT_142def588;
	field50 = other.field50;
	vtable = (void*)DAT_142ea6a28;
}

class BSRootTwistModifier : public hkbModifier {
public:
	BSRootTwistModifier(const BSRootTwistModifier& arCopy);
	float m_rootTwistAngle;
	int8_t m_twistType;
	uint8_t pad5D[3];
	__m128 m_calculatedRotation[3];
};

// src: PC_PDB_2019 0x141f759b0
BSRootTwistModifier::BSRootTwistModifier(const BSRootTwistModifier& arCopy)
	: hkbModifier((const hkbModifier&)arCopy)
{
	m_rootTwistAngle = arCopy.m_rootTwistAngle;
	m_twistType = arCopy.m_twistType;
	m_calculatedRotation[0] = _mm_setzero_ps();
	m_calculatedRotation[1] = DAT_143828650;
	m_calculatedRotation[2] = DAT_143828480;
}
}   // namespace f4m_141f759b0

// @f4 0x141f75ad0
// BSRootTwistModifier::`scalar deleting destructor'
namespace f4m_141f75ae0 {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSRootTwistModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSRootTwistModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 144 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141f75ae0
