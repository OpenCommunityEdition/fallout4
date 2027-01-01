#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiRefObject.h"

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
