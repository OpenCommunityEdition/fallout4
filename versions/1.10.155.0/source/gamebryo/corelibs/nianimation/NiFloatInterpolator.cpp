#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x141c1dbe0
// NiFloatInterpolator::CopyMembers   nifloatinterpolator.cpp:230
namespace f4m_141c1dbf0 {
class NiCloningProcess;

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiFloatInterpolator;
struct NiFloatData;

class NiKeyBasedInterpolator
{
public:
    void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiFloatInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiFloatInterpolator*, NiCloningProcess&);

    uint32_t unknown018;
    uint8_t unknown01c[0x4];
    NiPointer<NiFloatData> m_spFloatData;
    uint32_t m_uiLastIdx;
};

struct NiFloatData : NiRefObject
{
};

// src: PC_PDB_2019 0x141c1dbf0 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiFloatInterpolator::CopyMembers(NiFloatInterpolator* dest, NiCloningProcess& cloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::NiKeyBasedInterpolator_CopyMembers(dest, cloning);
    dest->unknown018 = this->unknown018;
    dest->m_spFloatData = this->m_spFloatData;
    dest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace f4m_141c1dbf0

// @f4 0x141c1dc40
// NiFloatInterpolator::LoadBinary   nifloatinterpolator.cpp:245
namespace f4m_141c1dc50 {
uint64_t NiKeyBasedInterpolator_LoadBinary();
class DispatchInterface141c1dc50_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiStream_ResolveLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c1dc50_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiFloatInterpolator_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiKeyBasedInterpolator_LoadBinary();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult491 = reinterpret_cast<DispatchInterface141c1dc50_31*>(value261)->Invoke(arg1 + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value261 + 0x8) = (*reinterpret_cast<const uint64_t*>(value261 + 0x8) + callResult491);
    const uint64_t callResult591 = NiStream_ResolveLinkID(arg2);
    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value641 == callResult591) {
        return callResult591;
    } else {
        if (!(callResult591 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult591)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = callResult591;
        if (value641 == 0) {
            return callResult591;
        } else {
            const uint32_t atomicValue911 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value641)->value));
            if (atomicValue911 != 0) {
                return callResult591;
            } else {
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value641);
                const uint64_t callResult1001 = reinterpret_cast<DispatchInterface141c1dc50_64*>(value641)->Invoke();
                return callResult1001;
            }
        }
    }
}
}   // namespace f4m_141c1dc50

// @f4 0x141c1dcc0
// NiFloatInterpolator::LinkObject   nifloatinterpolator.cpp:253
namespace f4m_141c1dcd0 {
void NiKeyBasedInterpolator_LinkObject();

void NiFloatInterpolator_LinkObject(void)
{
    NiKeyBasedInterpolator_LinkObject();
    return;
}
}   // namespace f4m_141c1dcd0

// @f4 0x141c1dcd0
// NiFloatInterpolator::RegisterStreamables   nifloatinterpolator.cpp:258
namespace f4m_141c1dce0 {
// Registers a float interpolator with the stream: its base class's objects, then its float data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    bool NiKeyBasedInterpolator_RegisterStreamables(NiStream& stream);   // NiKeyBasedInterpolator::RegisterStreamables, the base class's own
};

// src: RTTI (NiFloatData)
class NiFloatData : public NiObject
{
};

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiKeyBasedInterpolator
{
public:
    bool NiFloatInterpolator_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x10];
    NiFloatData* data;
};

bool NiFloatInterpolator::NiFloatInterpolator_RegisterStreamables(NiStream& stream)
{
    if (!NiKeyBasedInterpolator::NiKeyBasedInterpolator_RegisterStreamables(stream))
        return false;
    if (data)
        data->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c1dce0

// @f4 0x141c1dd20
// NiFloatInterpolator::SaveBinary   nifloatinterpolator.cpp:271
namespace f4m_141c1dd30 {
struct BinaryStream_141c1dd30 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t Write(const void* data, uint32_t size);

    size_t position;
};

struct InterpolatorStream_141c1dd30 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void WriteInterpolatorData(const void* data);

    char unknown[0x398];
    BinaryStream_141c1dd30* binary;
};

struct NiFloatInterpolator {
    char unknown0[0x18];
    float value;
    char unknown1[4];
    const void* keyframeData;

    void NiFloatInterpolator_SaveBinary(InterpolatorStream_141c1dd30* stream);
};

void NiKeyBasedInterpolator_SaveBinary(NiFloatInterpolator* interpolator, InterpolatorStream_141c1dd30* stream);

void NiFloatInterpolator::NiFloatInterpolator_SaveBinary(InterpolatorStream_141c1dd30* stream)
{
    NiKeyBasedInterpolator_SaveBinary(this, stream);
    BinaryStream_141c1dd30* output = stream->binary;
    output->position += output->Write(&value, sizeof(value));
    stream->WriteInterpolatorData(keyframeData);
}
}   // namespace f4m_141c1dd30

// @f4 0x141c1de00
// NiFloatInterpolator::CreateObject   nifloatinterpolator.cpp:242
namespace f4m_141c1de10 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;
extern float NiInterpolator_INVALID_FLOAT;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class NiInterpolator_FUN_141c2cc50 {
public:
    NiInterpolator_FUN_141c2cc50() throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
};

struct Tail {
    void* data;
    uint32_t index;
    Tail() : data(0), index(0) {}
};

class NiFloatInterpolator : public NiInterpolator_FUN_141c2cc50 {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    NiFloatInterpolator() : value(NiInterpolator_INVALID_FLOAT) {}
    virtual ~NiFloatInterpolator() {}
    float value;   // +0x18
    uint32_t pad1c;
    Tail tail;     // +0x20
};

NiFloatInterpolator* NiFloatInterpolator_CreateObject()
{
    ContextSave context(0x74);
    NiFloatInterpolator* obj = new NiFloatInterpolator();
    context.Restore();
    return obj;
}
}   // namespace f4m_141c1de10

// @f4 0x141c1dec0
// NiFloatInterpolator::NiFloatInterpolator   nifloatinterpolator.cpp:25
namespace f4m_141c1ded0 {
// Interpolator's "no value yet" marker (-FLT_MAX).
extern float NiInterpolator_INVALID_FLOAT;

// src: RTTI vtable ??_7NiFloatInterpolator@@6B@
extern const void* DAT_142e1ced8[];

class NiFloatData
{
public:
    virtual ~NiFloatData();

    long refCount;  // 08
};

struct NiFloatDataPtr
{
    NiFloatData* object;
    void Set(NiFloatData* p)
    {
        object = p;
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
};

class NiFloatInterpolator
{
public:
    NiFloatInterpolator* NiFloatInterpolator_ctor(NiFloatData* data);

    // Base NiKeyBasedInterpolator constructor.
    void NiKeyBasedInterpolator_ctor();

    const void* const* vtable;  // 00
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    float value;                // 18
    NiFloatDataPtr floatData;   // 20
    uint32_t lastIndex;         // 28
};

// Constructs the interpolator over a float key set, holding a reference to it.
NiFloatInterpolator* NiFloatInterpolator::NiFloatInterpolator_ctor(NiFloatData* data)
{
    NiKeyBasedInterpolator_ctor();
    vtable = DAT_142e1ced8;
    value = NiInterpolator_INVALID_FLOAT;
    floatData.Set(data);
    lastIndex = 0;
    return this;
}
}   // namespace f4m_141c1ded0

// @f4 0x141c1df20
// NiFloatInterpolator::NiFloatInterpolator   nifloatinterpolator.cpp:30
namespace f4m_141c1df30 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	float f18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned int u28;
};

extern void* DAT_142e1ced8[];
void NiKeyBasedInterpolator_ctor();

Object* NiFloatInterpolator_ctor_2(Object* apThis, float afArg1)
{
	NiKeyBasedInterpolator_ctor();
	apThis->pVtable = DAT_142e1ced8;
	apThis->f18 = afArg1;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_141c1df30

// @f4 0x141c1e020
// NiFloatInterpolator::IsFloatValueSupported   nifloatinterpolator.cpp:34
namespace f4m_141c1e030 {
// Always true (a trivial override).
bool NiFloatInterpolator_IsFloatValueSupported()
{
    return true;
}
}   // namespace f4m_141c1e030

// @f4 0x141c1e030
// NiFloatInterpolator::SetPoseValue   nifloatinterpolator.cpp:157
namespace f4m_141c1e040 {
class RefCountedObject
{
public:
    virtual void unk00();
    virtual void unk08();

    int32_t refCount;
};

class FloatHolder_141c1e040
{
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t unk10;
    float value;
    RefCountedObject* object;
};

void NiFloatInterpolator_SetPoseValue(FloatHolder_141c1e040* self, float value)
{
    RefCountedObject* object = self->object;
    if (object)
    {
        self->object = 0;
        if (_InterlockedDecrement((long*)&object->refCount) == 0)
            object->unk08();
    }
    self->value = value;
}
}   // namespace f4m_141c1e040

// @f4 0x141c1e080
// NiFloatInterpolator::GetKeyChannelCount   nifloatinterpolator.cpp:39
namespace f4m_141c1e090 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int NiFloatInterpolator_GetKeyChannelCount()
{
    return 1;
}
}   // namespace f4m_141c1e090

// @f4 0x141c1e090
// NiFloatInterpolator::GetKeyCount   nifloatinterpolator.cpp:44
namespace f4m_141c1e0a0 {
// Returns the number of keys of the float interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiFloatData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiFloatData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiObject
{
public:
    uint32_t NiFloatInterpolator_GetKeyCount(uint16_t channel) const;

    unsigned char unknown010[0x10];
    NiFloatData* data;
};

uint32_t NiFloatInterpolator::NiFloatInterpolator_GetKeyCount(uint16_t channel) const
{
    if (data == NULL)
        return 0;
    return data->numKeys;
}
}   // namespace f4m_141c1e0a0

// @f4 0x141c1e0b0
// NiFloatInterpolator::GetKeyType   nifloatinterpolator.cpp:54
namespace f4m_141c1e0c0 {
// Returns the key type of the float interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiFloatData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiFloatData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiObject
{
public:
    uint32_t NiFloatInterpolator_GetKeyType(uint16_t channel) const;

    unsigned char unknown010[0x10];
    NiFloatData* data;
};

uint32_t NiFloatInterpolator::NiFloatInterpolator_GetKeyType(uint16_t channel) const
{
    if (data == NULL)
        return 0;
    return data->interpolation;
}
}   // namespace f4m_141c1e0c0

// @f4 0x141c1e0d0
// NiFloatInterpolator::GetKeyContent   nifloatinterpolator.cpp:68
namespace f4m_141c1e0e0 {
// Virtual function slot 63 of the NiFloatInterpolator vtable (RTTI): returns zero.
int NiFloatInterpolator_GetKeyContent()
{
    return 0;
}
}   // namespace f4m_141c1e0e0

// @f4 0x141c1e0e0
// NiFloatInterpolator::GetKeyArray   nifloatinterpolator.cpp:75
namespace f4m_141c1e0f0 {
// Returns the key array of the float interpolator's data (any channel), or null when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiFloatData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiFloatData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiObject
{
public:
    void* NiFloatInterpolator_GetKeyArray(uint16_t channel) const;

    unsigned char unknown010[0x10];
    NiFloatData* data;
};

void* NiFloatInterpolator::NiFloatInterpolator_GetKeyArray(uint16_t channel) const
{
    if (data == NULL)
        return NULL;
    return data->keys;
}
}   // namespace f4m_141c1e0f0

// @f4 0x141c1e100
// NiFloatInterpolator::GetKeyStride   nifloatinterpolator.cpp:90
namespace f4m_141c1e110 {
// Returns the size of one key of the float interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiFloatData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiFloatData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiObject
{
public:
    uint8_t NiFloatInterpolator_GetKeyStride(uint16_t channel) const;

    unsigned char unknown010[0x10];
    NiFloatData* data;
};

uint8_t NiFloatInterpolator::NiFloatInterpolator_GetKeyStride(uint16_t channel) const
{
    if (data == NULL)
        return 0;
    return data->keySize;
}
}   // namespace f4m_141c1e110

// @f4 0x141c1e230
// NiFloatInterpolator::GuaranteeTimeRange   nifloatinterpolator.cpp:164
namespace f4m_141c1e240 {
// Makes the interpolator's data cover a time range, when it has data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiFloatData); its key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys,
// Interpolation, Keys).
class NiFloatData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
};

// Makes a float data's keys cover a time range.
void NiFloatData_GuaranteeKeysAtStartAndEnd(NiFloatData* data, float start, float end);

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools)).
class NiFloatInterpolator : public NiObject
{
public:
    void NiFloatInterpolator_GuaranteeTimeRange(float start, float end);

    unsigned char unknown010[0x10];
    NiFloatData* data;
};

void NiFloatInterpolator::NiFloatInterpolator_GuaranteeTimeRange(float start, float end)
{
    if (data)
        NiFloatData_GuaranteeKeysAtStartAndEnd(data, start, end);
}
}   // namespace f4m_141c1e240

// @f4 0x141c1e250
// NiFloatInterpolator::GetSequenceInterpolator   nifloatinterpolator.cpp:177
namespace f4m_141c1e260 {
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long count0 = _InterlockedDecrement(&m_uiRefCount);
        if (count0 == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer_141c1e260 {
public:
    NiPointer_141c1e260() : m_pObject(0) {}
    ~NiPointer_141c1e260()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer_141c1e260& operator=(const NiPointer_141c1e260& ptr)
    {
        T* pObject = ptr.m_pObject;
        T* old = m_pObject;
        if (old != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    operator bool() const { return m_pObject != 0; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiFloatData_c1e260 : public NiObject {
public:
    void GetSequenceData(float aStartTime, float aEndTime, NiPointer_141c1e260<NiFloatData_c1e260>& spnewFloatData) throw();
};

class NiInterpolator : public NiObject {
public:
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime) throw();
    float m_fLastTime;
};

class NiFloatInterpolator : public NiInterpolator {
public:
    virtual NiInterpolator* GetSequenceInterpolator(float aStartTime, float aEndTime) throw();
    float m_fFloatValue;
    NiPointer_141c1e260<NiFloatData_c1e260> m_spFloatData;
    unsigned int m_uiLastIdx;
};

void NiFloatData_GetSequenceData(NiFloatData_c1e260* data, float aStartTime, float aEndTime, NiPointer_141c1e260<NiFloatData_c1e260>* spnewFloatData) throw();

// src: PC_PDB_2019 0x141c1e260
NiInterpolator* NiFloatInterpolator::GetSequenceInterpolator(float aStartTime, float aEndTime) throw()
{
    NiFloatInterpolator* interp = static_cast<NiFloatInterpolator*>(NiInterpolator::GetSequenceInterpolator(aStartTime, aEndTime));
    if (m_spFloatData && interp) {
        NiPointer_141c1e260<NiFloatData_c1e260> spnewFloatData;
        NiFloatData_GetSequenceData(m_spFloatData.operator->(), aStartTime, aEndTime, &spnewFloatData);
        interp->m_spFloatData = spnewFloatData;
        interp->m_uiLastIdx = 0;
    }
    return interp;
}
}   // namespace f4m_141c1e260

// @f4 0x141c1e310
// CreateNS_NiFloatInterpolator::Create   nifloatinterpolator.cpp:242
namespace f4m_141c1e320 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiFloatInterpolator_CreateObject();

void CreateNS_NiFloatInterpolator_Create(void)
{
    NiFloatInterpolator_CreateObject();
    return;
}
}   // namespace f4m_141c1e320

// @f4 0x141c1e320
// NiFloatInterpolator::~NiFloatInterpolator
namespace f4m_141c1e330 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiKeyBasedInterpolator_dtor(void* apThis);

void NiFloatInterpolator_dtor(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x20);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	NiKeyBasedInterpolator_dtor(apThis);
}
}   // namespace f4m_141c1e330

// @f4 0x141c1e350
// NiPointer<NiFloatData>::operator=   nismartpointer.h:155
namespace f4m_141c1e360 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c1e360

// @f4 0x141c1e3a0
// NiFloatInterpolator::`scalar deleting destructor'
namespace f4m_141c1e3b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiKeyBasedInterpolator;

void NiKeyBasedInterpolator_dtor(NiKeyBasedInterpolator* object);  // NiKeyBasedInterpolator's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiFloatInterpolatorMemberRef {
public:
    virtual ~NiFloatInterpolatorMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiFloatInterpolator@@); the reference it holds at +0x20
struct NiFloatInterpolatorDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    NiFloatInterpolatorMemberRef* member;  // 20
};

// src: RTTI (slot 0 of NiFloatInterpolator's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x20 (an NiPointer), runs NiKeyBasedInterpolator's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiFloatInterpolatorDtorView* object, unsigned int flags)
{
    NiFloatInterpolatorMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    NiKeyBasedInterpolator_dtor(reinterpret_cast<NiKeyBasedInterpolator*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141c1e3b0

// @f4 0x141c1e470
// NiFloatInterpolator::GetRTTI   nifloatinterpolator.h:27
namespace f4m_141c1e480 {
struct NiRTTI;
extern const NiRTTI NiFloatInterpolator_ms_RTTI;

class NiFloatInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatInterpolator::GetRTTI() const
{
    return &NiFloatInterpolator_ms_RTTI;
}
}   // namespace f4m_141c1e480

// @f4 0x141c1e480
// NiInterpolator::IsNiBoolInterpolator   niinterpolator.h:98
namespace f4m_141c1e490 {
// NiFloatInterpolator virtual slot 58: returns zero.
int NiInterpolator_IsNiBoolInterpolator()
{
    return 0;
}
}   // namespace f4m_141c1e490

// @f4 0x141c1e490
// NiFloatInterpolator::SetFloatData   nifloatinterpolator.inl:22
namespace f4m_141c1e4a0 {
extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Holder
{
    uint8_t unknown000[0x20];
    RefCounted* object;
};

void NiFloatInterpolator_SetFloatData(Holder* holder, RefCounted* object)
{
    RefCounted* oldObject = holder->object;
    if (oldObject != object)
    {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        holder->object = object;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
                oldObject->unknown008();
        }
    }
}
}   // namespace f4m_141c1e4a0

// @f4 0x141c1e4d0
// NiFloatInterpolator::Update   nifloatinterpolator.h:85
namespace f4m_141c1e4e0 {
void NiInterpolator_Update();

void NiFloatInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}
}   // namespace f4m_141c1e4e0

// @f4 0x141c1e4e0
// NiFloatInterpolator::Update   nifloatinterpolator.h:84
namespace f4m_141c1e4f0 {
void NiInterpolator_Update_2();

void NiFloatInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c1e4f0

// @f4 0x141c1e4f0
// NiFloatInterpolator::Update   nifloatinterpolator.h:86
namespace f4m_141c1e500 {
void NiInterpolator_Update_3();

void NiFloatInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c1e500

// @f4 0x141c1e500
// NiFloatInterpolator::Update   nifloatinterpolator.h:83
namespace f4m_141c1e510 {
void NiInterpolator_Update_4();

void NiFloatInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c1e510

// @f4 0x141c1e510
// NiFloatInterpolator::Update   nifloatinterpolator.h:82
namespace f4m_141c1e520 {
void NiInterpolator_Update_5();

void NiFloatInterpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c1e520

// @f4 0x142af0a30
// `dynamic initializer for 'NiFloatInterpolator::ms_RTTI''   nifloatinterpolator.cpp:20
namespace f4m_142af0a40 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatInterpolator type by name.  src: STRING "NiFloatInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatInterpolator_ms_RTTI, "NiFloatInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
}   // namespace f4m_142af0a40
