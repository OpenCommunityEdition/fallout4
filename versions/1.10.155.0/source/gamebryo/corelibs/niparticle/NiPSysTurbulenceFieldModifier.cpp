#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <float.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x141c7ad00
// NiPSysTurbulenceFieldModifier::CreateClone   nipsysturbulencefieldmodifier.cpp:197
namespace f4m_141c7ad10 {
// NiPSysTurbulenceFieldModifier::CreateClone (vtable slot 26): makes a new
// modifier on the game heap (memory context 0x3E), copies the base members,
// then copies the frequency and works out the frequency timer from it.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysFieldModifier_ctor(void* self) throw();
void NiPSysFieldModifier_CopyMembers(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern const float DAT_142c4caf0;
extern const float DAT_142c48d60;
extern void* DAT_142e2ca58;  // NiPSysTurbulenceFieldModifier vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c7ad10
{
	explicit ContextSave_FUN_141c7ad10(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysTurbulenceFieldModifier
{
	void* vtbl;
	char pad08[0x48];
	float frequency;       // +0x50
	float frequencyTimer;  // +0x54
	float lastUpdateTime;  // +0x58
	uint32_t pad5C;
};

NiObject* NiPSysTurbulenceFieldModifier_CreateClone(NiPSysTurbulenceFieldModifier* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c7ad10 save(0x3E);
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(NiPSysTurbulenceFieldModifier), 0, false);
	NiPSysTurbulenceFieldModifier* clone;
	if (memory) {
		NiPSysFieldModifier_ctor(memory);
		clone = (NiPSysTurbulenceFieldModifier*)memory;
		clone->frequency = 0.0f;
		clone->vtbl = &DAT_142e2ca58;
		clone->lastUpdateTime = -3.402823466e+38f;
		clone->frequencyTimer = 10000.0f;
	} else
		clone = 0;
	NiPSysFieldModifier_CopyMembers(self, clone, cloning);
	float frequency = self->frequency;
	if (!(frequency >= DAT_142c4caf0)) {
		clone->frequency = frequency;
		clone->frequencyTimer = 10000.0f;
	} else {
		clone->frequency = frequency;
		clone->frequencyTimer = DAT_142c48d60 / frequency;
	}
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c7ad10

// @f4 0x141c7ae70
// NiPSysTurbulenceFieldModifier::LoadBinary   nipsysturbulencefieldmodifier.cpp:239
namespace f4m_141c7ae80 {
// NiPSysTurbulenceFieldModifier::LoadBinary (vtable slot 27): reads the base
// field-modifier data, then the frequency, and works out the frequency timer.

struct NiBinaryStream
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual size_t DoRead(void* buffer, size_t bytes);
    size_t absolutePos;
};

struct NiStream
{
    char pad000[0x398];
    NiBinaryStream* istr;
};

struct NiPSysTurbulenceFieldModifier
{
    char pad00[0x50];
    float frequency;       // +0x50
    float frequencyTimer;  // +0x54
};

void NiPSysFieldModifier_LoadBinary(NiPSysTurbulenceFieldModifier* self, NiStream* stream);

extern const float DAT_142c4caf0;
extern const float DAT_142c48d60;

inline void StreamRead(NiStream* stream, float* value)
{
    NiBinaryStream* s = stream->istr;
    s->absolutePos += s->DoRead(value, 4);
}

void NiPSysTurbulenceFieldModifier_LoadBinary(NiPSysTurbulenceFieldModifier* self, NiStream* stream)
{
    NiPSysFieldModifier_LoadBinary(self, stream);
    StreamRead(stream, &self->frequency);
    float frequency = self->frequency;
    if (!(frequency >= DAT_142c4caf0))
        self->frequencyTimer = 10000.0f;
    else
        self->frequencyTimer = DAT_142c48d60 / frequency;
}
}   // namespace f4m_141c7ae80

// @f4 0x141c7af00
// NiPSysTurbulenceFieldModifier::LinkObject   nipsysturbulencefieldmodifier.cpp:258
namespace f4m_141c7af10 {
void NiPSysFieldModifier_LinkObject();

void NiPSysTurbulenceFieldModifier_LinkObject(void)
{
    NiPSysFieldModifier_LinkObject();
    return;
}
}   // namespace f4m_141c7af10

// @f4 0x141c7af10
// NiPSysTurbulenceFieldModifier::RegisterStreamables   nipsysturbulencefieldmodifier.cpp:263
namespace f4m_141c7af20 {
void NiPSysFieldModifier_RegisterStreamables();

void NiPSysTurbulenceFieldModifier_RegisterStreamables(void)
{
    NiPSysFieldModifier_RegisterStreamables();
    return;
}
}   // namespace f4m_141c7af20

// @f4 0x141c7af20
// NiPSysTurbulenceFieldModifier::SaveBinary   nipsysturbulencefieldmodifier.cpp:268
namespace f4m_141c7af30 {
struct BinaryStream
{
    virtual void Destroy();
    virtual bool IsValid() const;
    virtual void Seek(int32_t distance);
    virtual size_t Position() const;
    virtual void SetEndianSwap(bool enabled);
    virtual size_t Read(void* data, size_t size);
    virtual size_t Write(const void* data, size_t size);

    size_t bytesTransferred;
};

struct NiStream
{
    BinaryStream* Output() const
    {
        const size_t outputOffset = 0x3a0;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<BinaryStream* const*>(storage + outputOffset);
    }
};

struct NiPSysTurbulenceFieldModifier
{
    const float& Frequency() const
    {
        const size_t frequencyOffset = 0x50;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const float*>(storage + frequencyOffset);
    }

    void NiPSysTurbulenceFieldModifier_SaveBinary(NiStream* stream);
};

void NiPSysFieldModifier_SaveBinary(NiPSysTurbulenceFieldModifier* modifier, NiStream* stream);

void NiPSysTurbulenceFieldModifier::NiPSysTurbulenceFieldModifier_SaveBinary(NiStream* stream)
{
    NiPSysFieldModifier_SaveBinary(this, stream);
    BinaryStream* output = stream->Output();
    output->bytesTransferred += output->Write(&Frequency(), sizeof(float));
}
}   // namespace f4m_141c7af30

// @f4 0x141c7afc0
// NiPSysTurbulenceFieldModifier::CreateObject   nipsysturbulencefieldmodifier.cpp:236
namespace f4m_141c7afd0 {
extern __declspec(thread) uint32_t etMemContextS;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern const void* DAT_142e2ca58[];

struct SavedContext
{
    uint32_t value;
};

// Particle-system turbulence field modifier (RTTI NiPSysTurbulenceFieldModifier).
struct NiPSysTurbulenceFieldModifier
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    float unk54;
    float unk58;
    uint32_t unk5C;

    NiPSysTurbulenceFieldModifier* NiPSysFieldModifier_ctor();
};

// Creates a turbulence field modifier in the particle-system memory context.
NiPSysTurbulenceFieldModifier* NiPSysTurbulenceFieldModifier_CreateObject()
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x3e;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(0x60, 0, false);
    NiPSysTurbulenceFieldModifier* object = static_cast<NiPSysTurbulenceFieldModifier*>(memory);
    if (object)
    {
        object->NiPSysFieldModifier_ctor();
        object->unk50 = 0;
        object->vtable = DAT_142e2ca58;
        object->unk58 = -FLT_MAX;
        object->unk54 = 10000.0f;
    }
    etMemContextS = saved.value;
    return object;
}
}   // namespace f4m_141c7afd0

// @f4 0x141c7b080
// NiPSysTurbulenceFieldModifier::NiPSysTurbulenceFieldModifier   nipsysturbulencefieldmodifier.cpp:29
namespace f4m_141c7b090 {
uint64_t NiPSysFieldModifier_ctor_2(float, uint64_t, uint64_t, uint64_t, float, uint8_t, float);

extern unsigned char DAT_142e2ca58[];

uint64_t NiPSysTurbulenceFieldModifier_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, float arg5, uint64_t arg6, float arg7, float arg8)
{
    NiPSysFieldModifier_ctor_2(arg5, arg2, arg3, arg4, arg5, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg6))), arg7);
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = 0xff7fffffu;
    const float value731 = 9.99999975e-05f;
    *reinterpret_cast<float*>(arg1 + 0x50) = arg8;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e2ca58);
    if (!(arg8 >= value731)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x54) = 0x461c4000;
    } else {
        const float value1061 = 1.0f;
        *reinterpret_cast<float*>(arg1 + 0x54) = (value1061 / arg8);
    }
    return arg1;
}
}   // namespace f4m_141c7b090

// @f4 0x141c7b480
// NiPSysTurbulenceFieldModifier::ProcessClone   nipsysturbulencefieldmodifier.cpp:208
namespace f4m_141c7b490 {
// NiPSysTurbulenceFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysModifier_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysTurbulenceFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysTurbulenceFieldModifier_ProcessClone(NiPSysTurbulenceFieldModifier* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysTurbulenceFieldModifier* dest = (NiPSysTurbulenceFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace f4m_141c7b490

// @f4 0x141c7b590
// NiPSysTurbulenceFieldModifier::NiPSysTurbulenceFieldModifier   nipsysturbulencefieldmodifier.cpp:46
namespace f4m_141c7b5a0 {
struct NiPSysTurbulenceFieldModifier;

void NiPSysFieldModifier_ctor(NiPSysTurbulenceFieldModifier* modifier); // base class constructor

// src: RTTI
struct NiPSysTurbulenceFieldModifier
{
    // The base class constructor has no name to call it by yet, so this constructor only installs the vtable.
    NiPSysTurbulenceFieldModifier() {}
    virtual void unk00();

    NiPSysTurbulenceFieldModifier* NiPSysTurbulenceFieldModifier_ctor_2();

    uint8_t unk08[0x48];
    float   frequency;      // 0x50
    float   updateInterval; // 0x54
    float   lastUpdate;     // 0x58
};

// Constructor, written out by hand: base class, vtable, then the members.
NiPSysTurbulenceFieldModifier* NiPSysTurbulenceFieldModifier::NiPSysTurbulenceFieldModifier_ctor_2()
{
    NiPSysFieldModifier_ctor(this);
    this->NiPSysTurbulenceFieldModifier::NiPSysTurbulenceFieldModifier();
    frequency = 0.0f;
    lastUpdate = -FLT_MAX;
    updateInterval = 10000.0f;
    return this;
}
}   // namespace f4m_141c7b5a0

// @f4 0x141c7b6d0
// NiPSysTurbulenceFieldModifier::UpateNoAttenuation   nipsysturbulencefieldmodifier.cpp:159
namespace f4m_141c7b6e0 {
extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
  NiPoint3 displacementTo(NiPoint3 point) const {
    return NiPoint3(point.x - x, point.y - y, point.z - z);
  }
  NiPoint3 operator+(const NiPoint3 &other) const {
    return NiPoint3(x + other.x, y + other.y, z + other.z);
  }

  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  float lengthSquared() const { return x * x + y * y + z * z; }
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
};

struct __declspec(align(16)) PackedVector {
  float cells[4];
  PackedVector(__m128 v) { _mm_store_ps(cells, v); }
  operator __m128() const { return _mm_load_ps(cells); }
  PackedVector &operator+=(PackedVector rhs) {
    _mm_store_ps(cells, _mm_add_ps(*this, rhs));
    return *this;
  }
};

struct NiMatrix3 {
  struct Row {
    float cells[4];
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];

  NiMatrix3 transpose() const {
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    PackedVector ab = _mm_shuffle_ps(row[0], row[1], 0x44);
    PackedVector abHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
    PackedVector cd = _mm_shuffle_ps(row[2], fourth, 0x44);
    PackedVector cdHigh = _mm_shuffle_ps(row[2], fourth, 0xee);
    NiMatrix3 result;
    result.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
    result.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
    result.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
    return result;
  }

  PackedVector rotate(__m128 v) const {
    NiMatrix3 weighted;
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(static_cast<__m128>(weighted.row[0]),
                                 static_cast<__m128>(weighted.row[1])),
                      static_cast<__m128>(weighted.row[2]));
  }
};

struct AffineMatrix {
  NiMatrix3 rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
  AffineMatrix inverse() const {
    AffineMatrix result;
    result.rotation = rotation.transpose();
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), vector());
    __m128 reciprocal =
        _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(vector(), vector(), 0xff));
    __m128 offset = result.rotation.rotate(negative);
    offset = _mm_mul_ps(offset, reciprocal);
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
    return result;
  }

  AffineMatrix operator*(const AffineMatrix &rhs) const {
    AffineMatrix result;
    result.rotation.row[0] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[0]));
    result.rotation.row[1] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[1]));
    result.rotation.row[2] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[2]));
    PackedVector x(_mm_mul_ps(static_cast<__m128>(rotation.row[0]),
                              _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0)));
    PackedVector z(
        _mm_mul_ps(static_cast<__m128>(rotation.row[2]),
                   _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa)));
    PackedVector y(
        _mm_mul_ps(static_cast<__m128>(rotation.row[1]),
                   _mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55)));
    x += y;
    z += x;
    __m128 rotated = z;
    __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
    __m128 translation = _mm_and_ps(vector(), DirectX_g_XMMask3);
    __m128 w = _mm_and_ps(rhs.vector(), DirectX_g_XMMaskW);
    __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
    __m128 composed = _mm_or_ps(w, xyz);
    result.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
    return result;
  }
};

struct NiTransform {
  NiMatrix3 rotation;
  union {
    float packed[4];
    struct {
      NiPoint3 translation;
      float scale;
    };
  };

  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }

  NiTransform() : scale(1.0f) {}

  NiTransform &operator=(const NiTransform &src) {
    rotation.row[0] = static_cast<__m128>(src.rotation.row[0]);
    rotation.row[1] = static_cast<__m128>(src.rotation.row[1]);
    rotation.row[2] = static_cast<__m128>(src.rotation.row[2]);
    setVector(src.vector());
    return *this;
  }
  NiTransform(const NiTransform &src) { *this = src; }
  AffineMatrix load() const {
    AffineMatrix value;
    value.rotation = rotation;
    value.setVector(vector());
    return value;
  }
  void store(const AffineMatrix &value) {
    rotation = value.rotation;
    setVector(value.vector());
  }
  NiTransform inverse() const {
    NiTransform result;
    result.store(load().inverse());
    return result;
  }
  NiTransform operator*(const NiTransform &rhs) const {
    NiTransform result;
    result.store(load() * rhs.load());
    return result;
  }
};

struct SceneObject {
  unsigned char objectState[0x30];
  NiTransform local;
  NiTransform world;
};

struct NiPSysTurbulenceFieldModifier {
  unsigned char modifierState[0x20];
  SceneObject *target;
  unsigned char modifierFlags[8];
  SceneObject *field;
  float magnitude;
  float attenuation;
  unsigned int fieldFlags;
  float maximumDistance;
  float maximumDistanceSquared;
};

struct Particle {
  NiPoint3 velocity;
  float age;
  float lifespan;
  float lastUpdate;
  unsigned char particleState[8];
};

struct NiPSysData {
  unsigned char geometryState[0x14];
  unsigned short activeCount;
  unsigned char particleState[0x7a];
  Particle *particles;
};

extern float BSRandom_Float(float minimum, float maximum);
// src: RTTI identifies the turbulence field modifier that calls this routine.
void ApplyTurbulenceWithinRadius(const NiPSysTurbulenceFieldModifier &modifier,
                                 float time, NiPSysData &data,
                                 const NiPoint3 *positions) {
  NiTransform field = modifier.field->world;
  const NiTransform &target = modifier.target->world;
  NiTransform inverse;
  inverse = target.inverse();
  NiTransform relative;
  relative = inverse * field;
  for (unsigned short i = 0; i < data.activeCount; ++i) {
    Particle &particle = data.particles[i];
    if (relative.translation.displacementTo(positions[i]).lengthSquared() >
        modifier.maximumDistanceSquared)
      continue;
    NiPoint3 direction;
    direction.x = BSRandom_Float(-1.0f, 1.0f);
    direction.y = BSRandom_Float(-1.0f, 1.0f);
    direction.z = BSRandom_Float(-1.0f, 1.0f);
    particle.velocity = particle.velocity + direction * modifier.magnitude;
  }
}
}   // namespace f4m_141c7b6e0

// @f4 0x141c7ba20
// CreateNS_NiPSysTurbulenceFieldModifier::Create   nipsysturbulencefieldmodifier.cpp:236
namespace f4m_141c7ba30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysTurbulenceFieldModifier_CreateObject();

void CreateNS_NiPSysTurbulenceFieldModifier_Create(void)
{
    NiPSysTurbulenceFieldModifier_CreateObject();
    return;
}
}   // namespace f4m_141c7ba30

// @f4 0x141c7ba40
// NiPSysTurbulenceFieldModifier::`scalar deleting destructor'
namespace f4m_141c7ba50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysTurbulenceFieldModifier_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c7ba50

// @f4 0x141c7baa0
// NiPSysTurbulenceFieldModifier::GetRTTI   nipsysturbulencefieldmodifier.h:29
namespace f4m_141c7bab0 {
struct NiRTTI;
extern const NiRTTI NiPSysTurbulenceFieldModifier_ms_RTTI;

class NiPSysTurbulenceFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysTurbulenceFieldModifier::GetRTTI() const
{
    return &NiPSysTurbulenceFieldModifier_ms_RTTI;
}
}   // namespace f4m_141c7bab0

// @f4 0x141c7bab0
// NiPSysTurbulenceFieldModifier::SetFrequency   nipsysturbulencefieldmodifier.inl:21
namespace f4m_141c7bac0 {
void NiPSysTurbulenceFieldModifier_SetFrequency(uint64_t arg1, float arg2)
{
    const float value1 = 9.99999975e-05f;
    *reinterpret_cast<float*>(arg1 + 0x50) = arg2;
    if (!(arg2 >= value1)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x54) = 0x461c4000;
    } else {
        const float value221 = 1.0f;
        *reinterpret_cast<float*>(arg1 + 0x54) = (value221 / arg2);
    }
}
}   // namespace f4m_141c7bac0

// @f4 0x142af3e00
// `dynamic initializer for 'NiPSysTurbulenceFieldModifier::ms_RTTI''   nipsysturbulencefieldmodifier.cpp:21
namespace f4m_142af3e10 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysTurbulenceFieldModifier_ms_RTTI;
extern TypeInfo NiPSysFieldModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysTurbulenceFieldModifier type by name.  src: STRING "NiPSysTurbulenceFieldModifier"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysTurbulenceFieldModifier_ms_RTTI, "NiPSysTurbulenceFieldModifier", &NiPSysFieldModifier_ms_RTTI);
}
}   // namespace f4m_142af3e10
