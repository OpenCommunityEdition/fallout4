#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141c1ed10
// NiColorInterpolator::CopyMembers   nicolorinterpolator.cpp:230
namespace f4m_141c1ed20 {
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

class NiColorInterpolator;
struct NiColorData;

class NiKeyBasedInterpolator
{
public:
    void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiColorInterpolator*, NiCloningProcess&);

    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint32_t unknown024;
    NiPointer<NiColorData> m_spColorData;
    uint32_t m_uiLastIdx;
};

struct NiColorData : NiRefObject
{
};

// src: PC_PDB_2019 0x141c1ed20 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiColorInterpolator::CopyMembers(NiColorInterpolator* dest, NiCloningProcess& cloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::NiKeyBasedInterpolator_CopyMembers(dest, cloning);
    dest->unknown018 = this->unknown018;
    dest->unknown01c = this->unknown01c;
    dest->unknown020 = this->unknown020;
    dest->unknown024 = this->unknown024;
    dest->m_spColorData = this->m_spColorData;
    dest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace f4m_141c1ed20

// @f4 0x141c1ed80
// NiColorInterpolator::LoadBinary   nicolorinterpolator.cpp:246
namespace f4m_141c1ed90 {
// Reads a color interpolator: its base class's data, its constant color, then the link to its color data.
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

    // NiRefObject's reference count (src: CommonLibF4 NiRefObject.h).
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
    unsigned char unknown00C[0x4];
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = _ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

class NiStream
{
public:
    NiObject* NiStream_ResolveLinkID();   // the next linked object of the stream being loaded
};

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void NiColorA_LoadBinary(NiStream& stream);   // reads the color
    void NiColorA_SaveBinary(NiStream& stream);   // writes the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    void NiKeyBasedInterpolator_LoadBinary(NiStream& stream);   // NiKeyBasedInterpolator::LoadBinary, the base class's own
};

// src: RTTI (NiColorData)
class NiColorData : public NiObject
{
};

// src: RTTI (NiColorInterpolator); its fields as the NIF format names them (NifTools nif.xml).
class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    void NiColorInterpolator_LoadBinary(NiStream& stream);

    unsigned char unknown010[0x8];
    NiColorA value;
    NiPointer<NiColorData> data;
};

void NiColorInterpolator::NiColorInterpolator_LoadBinary(NiStream& stream)
{
    NiKeyBasedInterpolator::NiKeyBasedInterpolator_LoadBinary(stream);
    value.NiColorA_LoadBinary(stream);
    data = static_cast<NiColorData*>(stream.NiStream_ResolveLinkID());
}
}   // namespace f4m_141c1ed90

// @f4 0x141c1edf0
// NiColorInterpolator::LinkObject   nicolorinterpolator.cpp:254
namespace f4m_141c1ee00 {
void NiKeyBasedInterpolator_LinkObject();

void NiColorInterpolator_LinkObject(void)
{
    NiKeyBasedInterpolator_LinkObject();
    return;
}
}   // namespace f4m_141c1ee00

// @f4 0x141c1ee00
// NiColorInterpolator::RegisterStreamables   nicolorinterpolator.cpp:259
namespace f4m_141c1ee10 {
// Registers a color interpolator with the stream: its base class's objects, then its color data.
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

// src: RTTI (NiColorData)
class NiColorData : public NiObject
{
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    bool NiColorInterpolator_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x18];
    NiColorData* data;
};

bool NiColorInterpolator::NiColorInterpolator_RegisterStreamables(NiStream& stream)
{
    if (!NiKeyBasedInterpolator::NiKeyBasedInterpolator_RegisterStreamables(stream))
        return false;
    if (data)
        data->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c1ee10

// @f4 0x141c1ee50
// NiColorInterpolator::SaveBinary   nicolorinterpolator.cpp:272
namespace f4m_141c1ee60 {
// Writes a color interpolator: its base class's data, its constant color, then a link to its color data.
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

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void NiColorA_LoadBinary(NiStream& stream);   // reads the color
    void NiColorA_SaveBinary(NiStream& stream);   // writes the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    void NiKeyBasedInterpolator_SaveBinary(NiStream& stream);   // NiKeyBasedInterpolator::SaveBinary, the base class's own
};

// src: RTTI (NiColorData)
class NiColorData : public NiObject
{
};

// src: RTTI (NiColorInterpolator); its fields as the NIF format names them (NifTools nif.xml).
class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    void NiColorInterpolator_SaveBinary(NiStream& stream);

    unsigned char unknown010[0x8];
    NiColorA value;
    NiColorData* data;
};

void NiColorInterpolator::NiColorInterpolator_SaveBinary(NiStream& stream)
{
    NiKeyBasedInterpolator::NiKeyBasedInterpolator_SaveBinary(stream);
    value.NiColorA_SaveBinary(stream);
    stream.SaveLinkID(data);
}
}   // namespace f4m_141c1ee60

// @f4 0x141c1ef30
// NiColorInterpolator::CreateObject   nicolorinterpolator.cpp:242
namespace f4m_141c1ef40 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kColorInterpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    char interpolatorState[8];
};

static_assert(sizeof(NiKeyBasedInterpolator) == 24, "layout");

struct NiColorA
{
    float r, g, b, a;
};

extern const NiColorA NiInterpolator_INVALID_COLORA;

class NiColorData;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    NiPointer(T* ptr) : m_ptr(ptr) {}

private:
    T* m_ptr;
};

class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();

private:
    __forceinline __declspec(nothrow) NiColorInterpolator()
        : m_kColorValue(NiInterpolator_INVALID_COLORA), m_spColorData(nullptr), m_uiLastIdx(0)
    {
    }

    NiColorA m_kColorValue;
    NiPointer<NiColorData> m_spColorData;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiColorInterpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c1ef40
NiObject* NiColorInterpolator::CreateObject()
{
    AutoMemContext context(kColorInterpolator);
    return new NiColorInterpolator;
}
}   // namespace f4m_141c1ef40

// @f4 0x141c1f010
// NiColorInterpolator::NiColorInterpolator   nicolorinterpolator.cpp:26
namespace f4m_141c1f020 {
extern uint8_t DAT_142e1d128[];
extern uint32_t NiInterpolator_INVALID_COLORA;
extern uint32_t DAT_14384aa74;
extern uint32_t DAT_14384aa78;
extern uint32_t DAT_14384aa7c;
void NiKeyBasedInterpolator_ctor();

uint64_t * NiColorInterpolator_ctor(uint64_t *argument1,int64_t argument2)

{
  NiKeyBasedInterpolator_ctor();
  *argument1 = (uint64_t)DAT_142e1d128;
  *(uint32_t *)(argument1 + 3) = NiInterpolator_INVALID_COLORA;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = DAT_14384aa74;
  *(uint32_t *)(argument1 + 4) = DAT_14384aa78;
  *(uint32_t *)((int64_t)argument1 + 0x24) = DAT_14384aa7c;
  argument1[5] = argument2;
  if (argument2 != 0) {
        _InterlockedIncrement((long *)((int *)(argument2 + 8)));
  }
  *(uint32_t *)(argument1 + 6) = 0;
  return argument1;
}
}   // namespace f4m_141c1f020

// @f4 0x141c1f080
// NiColorInterpolator::NiColorInterpolator   nicolorinterpolator.cpp:32
namespace f4m_141c1f090 {
// Vtable stamped into a fresh color interpolator.  src: RTTI (??_7NiColorInterpolator@@6B@)
extern "C" char DAT_142e1d128;

extern "C" void NiKeyBasedInterpolator_ctor(void* self, void* arg);

// src: RTTI (NiColorInterpolator). Source descriptor for the four color keys.
struct NiColorSource {
    uint32_t keys[4];       // 0x00
};

// src: RTTI (NiColorInterpolator). 0x08..0x17 is owned by the interpolator base.
struct NiColorInterpolator {
    void* vtable;           // 0x00
    uint8_t base[0x10];     // 0x08
    uint32_t keys[4];       // 0x18
    uint64_t z28;           // 0x28
    uint32_t z30;           // 0x30
};

// Constructs a color interpolator from a source descriptor.  src: RTTI
void* NiColorInterpolatorCtor(void* self, NiColorSource* src)
{
    NiColorInterpolator* obj = (NiColorInterpolator*)self;
    NiKeyBasedInterpolator_ctor(self, src);
    obj->vtable = &DAT_142e1d128;
    obj->keys[0] = src->keys[0];
    obj->keys[1] = src->keys[1];
    obj->keys[2] = src->keys[2];
    obj->keys[3] = src->keys[3];
    obj->z28 = 0;
    obj->z30 = 0;
    return self;
}
}   // namespace f4m_141c1f090

// @f4 0x141c1f240
// NiColorInterpolator::IsColorAValueSupported   nicolorinterpolator.cpp:36
namespace f4m_141c1f250 {
// Always true (a trivial override).
bool NiColorInterpolator_IsColorAValueSupported()
{
    return true;
}
}   // namespace f4m_141c1f250

// @f4 0x141c1f250
// NiColorInterpolator::SetPoseValue   nicolorinterpolator.cpp:158
namespace f4m_141c1f260 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c1f260_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t NiColorInterpolator_SetPoseValue(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0;
        const uint32_t atomicValue331 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue331 != 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface141c1f260_2a*>(value131)->Invoke();
        }
    }
    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value451;
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value501;
    const uint32_t value561 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value561;
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value621;
    return value621;
}
}   // namespace f4m_141c1f260

// @f4 0x141c1f2b0
// NiColorInterpolator::GetKeyChannelCount   nicolorinterpolator.cpp:41
namespace f4m_141c1f2c0 {
// NiColorInterpolator is not yet in the shared headers; declare only what this
// function needs. RTTI places this member at virtual slot 60.
class NiColorInterpolator {
public:
    virtual int NiColorInterpolator_GetKeyChannelCount();
};

// Constant predicate: always reports true.
int NiColorInterpolator::NiColorInterpolator_GetKeyChannelCount()
{
    return 1;
}
}   // namespace f4m_141c1f2c0

// @f4 0x141c1f2c0
// NiColorInterpolator::GetKeyCount   nicolorinterpolator.cpp:46
namespace f4m_141c1f2d0 {
// Returns the key count of the interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiColorData); its key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys,
// Interpolation, Keys).
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools)).
class NiColorInterpolator : public NiObject
{
public:
    uint32_t NiColorInterpolator_GetKeyCount(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

uint32_t NiColorInterpolator::NiColorInterpolator_GetKeyCount(uint16_t channel) const
{
    if (data == NULL)
        return 0;
    return data->numKeys;
}
}   // namespace f4m_141c1f2d0

// @f4 0x141c1f2e0
// NiColorInterpolator::GetKeyType   nicolorinterpolator.cpp:56
namespace f4m_141c1f2f0 {
// Returns the key type of the color interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiColorData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiColorInterpolator : public NiObject
{
public:
    uint32_t NiColorInterpolator_GetKeyType(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

uint32_t NiColorInterpolator::NiColorInterpolator_GetKeyType(uint16_t channel) const
{
    if (data == NULL)
        return 0;
    return data->interpolation;
}
}   // namespace f4m_141c1f2f0

// @f4 0x141c1f300
// NiColorInterpolator::GetKeyContent   nicolorinterpolator.cpp:70
namespace f4m_141c1f310 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int NiColorInterpolator_GetKeyContent()
{
    return 3;
}
}   // namespace f4m_141c1f310

// @f4 0x141c1f310
// NiColorInterpolator::GetKeyArray   nicolorinterpolator.cpp:77
namespace f4m_141c1f320 {
// Returns the key array of the interpolator's data (any channel), or null when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiColorData); its key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys,
// Interpolation, Keys).
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools)).
class NiColorInterpolator : public NiObject
{
public:
    void* NiColorInterpolator_GetKeyArray(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

void* NiColorInterpolator::NiColorInterpolator_GetKeyArray(uint16_t channel) const
{
    if (data == NULL)
        return NULL;
    return data->keys;
}
}   // namespace f4m_141c1f320

// @f4 0x141c1f330
// NiColorInterpolator::GetKeyStride   nicolorinterpolator.cpp:92
namespace f4m_141c1f340 {
// Returns the size of one key of the color interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiColorData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiColorInterpolator : public NiObject
{
public:
    uint8_t NiColorInterpolator_GetKeyStride(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

uint8_t NiColorInterpolator::NiColorInterpolator_GetKeyStride(uint16_t channel) const
{
    if (data == NULL)
        return 0;
    return data->keySize;
}
}   // namespace f4m_141c1f340

// @f4 0x141c1f500
// NiColorInterpolator::GuaranteeTimeRange   nicolorinterpolator.cpp:165
namespace f4m_141c1f510 {
// Makes the interpolator's data cover a time range, when it has data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiColorData); its key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys,
// Interpolation, Keys).
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    void* keys;
    uint32_t interpolation;
};

// Makes a color data's keys cover a time range.
void NiColorData_GuaranteeKeysAtStartAndEnd(NiColorData* data, float start, float end);

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools)).
class NiColorInterpolator : public NiObject
{
public:
    void NiColorInterpolator_GuaranteeTimeRange(float start, float end);

    unsigned char unknown010[0x18];
    NiColorData* data;
};

void NiColorInterpolator::NiColorInterpolator_GuaranteeTimeRange(float start, float end)
{
    if (data)
        NiColorData_GuaranteeKeysAtStartAndEnd(data, start, end);
}
}   // namespace f4m_141c1f510

// @f4 0x141c1f5e0
// CreateNS_NiColorInterpolator::Create   nicolorinterpolator.cpp:242
namespace f4m_141c1f5f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiColorInterpolator_CreateObject();

void CreateNS_NiColorInterpolator_Create(void)
{
    NiColorInterpolator_CreateObject();
    return;
}
}   // namespace f4m_141c1f5f0

// @f4 0x141c1f5f0
// NiColorInterpolator::~NiColorInterpolator
namespace f4m_141c1f600 {
// A ref-counted object whose second virtual slot runs when the count hits zero.
struct RefCounted {
    virtual void reserveSlot() {}
    virtual void onReleased() {}
    volatile long refCount;  // offset 8: vptr(8) then refCount(8)
};

// The owning object stores the ref-counted pointer at offset 0x28.
struct RefOwner {
    unsigned char pad[0x28];
    RefCounted* ref;
};

extern "C" void NiKeyBasedInterpolator_dtor(void* owner);

void NiColorInterpolator_dtor(RefOwner* self)
{
    RefCounted* ref = self->ref;
    if (ref != nullptr && _InterlockedDecrement(&ref->refCount) == 0) {
        ref->onReleased();
    }
    NiKeyBasedInterpolator_dtor(self);
}
}   // namespace f4m_141c1f600

// @f4 0x141c1f620
// NiPointer<NiColorData>::operator=   nismartpointer.h:155
namespace f4m_141c1f630 {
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
}   // namespace f4m_141c1f630

// @f4 0x141c1f670
// NiColorInterpolator::`scalar deleting destructor'
namespace f4m_141c1f680 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiKeyBasedInterpolator;

void NiKeyBasedInterpolator_dtor(NiKeyBasedInterpolator* object);  // NiKeyBasedInterpolator's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiColorInterpolatorMemberRef {
public:
    virtual ~NiColorInterpolatorMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiColorInterpolator@@); the reference it holds at +0x28
struct NiColorInterpolatorDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    NiColorInterpolatorMemberRef* member;  // 28
};

// src: RTTI (slot 0 of NiColorInterpolator's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x28 (an NiPointer), runs NiKeyBasedInterpolator's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiColorInterpolatorDtorView* object, unsigned int flags)
{
    NiColorInterpolatorMemberRef* member = object->member;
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
}   // namespace f4m_141c1f680

// @f4 0x141c1f740
// NiColorInterpolator::GetRTTI   nicolorinterpolator.h:27
namespace f4m_141c1f750 {
struct NiRTTI;
extern const NiRTTI NiColorInterpolator_ms_RTTI;

class NiColorInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiColorInterpolator::GetRTTI() const
{
    return &NiColorInterpolator_ms_RTTI;
}
}   // namespace f4m_141c1f750

// @f4 0x141c1f750
// NiColorInterpolator::SetColorData   nicolorinterpolator.inl:22
namespace f4m_141c1f760 {
struct RefObject_141c1f760 {
    void* vtable;
    long refCount;
};

struct RefHolder_141c1f760 {
    uint8_t unk00[0x28];
    RefObject_141c1f760* object;
};

void NiColorInterpolator_SetColorData(RefHolder_141c1f760* holder, RefObject_141c1f760* incoming)
{
    RefObject_141c1f760* previous = holder->object;
    if (previous != incoming) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0) {
            void* vtable = previous->vtable;
            ((void(__fastcall*)(RefObject_141c1f760*))((*(void***)((char*)vtable + 8))))(previous);
        }
    }
}
}   // namespace f4m_141c1f760

// @f4 0x141c1f780
// NiColorInterpolator::Update   nicolorinterpolator.h:76
namespace f4m_141c1f790 {
extern "C" bool NiInterpolator_Update(void* self, float time, void* target, float& value);
// src: PC_PDB_2019 0x141c1f790
bool NiColorInterpolator_Update(void* self, float time, void* target, float& value) { return NiInterpolator_Update(self, time, target, value); }
}   // namespace f4m_141c1f790

// @f4 0x141c1f790
// NiColorInterpolator::Update   nicolorinterpolator.h:75
namespace f4m_141c1f7a0 {
void NiInterpolator_Update_2();

void NiColorInterpolator_Update_2(void)
{
    NiInterpolator_Update_2();
    return;
}
}   // namespace f4m_141c1f7a0

// @f4 0x141c1f7a0
// NiColorInterpolator::Update   nicolorinterpolator.h:74
namespace f4m_141c1f7b0 {
void NiInterpolator_Update_3();

void NiColorInterpolator_Update_3(void)
{
    NiInterpolator_Update_3();
    return;
}
}   // namespace f4m_141c1f7b0

// @f4 0x141c1f7b0
// NiColorInterpolator::Update   nicolorinterpolator.h:77
namespace f4m_141c1f7c0 {
void NiInterpolator_Update_4();

void NiColorInterpolator_Update_4(void)
{
    NiInterpolator_Update_4();
    return;
}
}   // namespace f4m_141c1f7c0

// @f4 0x141c1f7c0
// NiColorInterpolator::Update   nicolorinterpolator.h:73
namespace f4m_141c1f7d0 {
void NiInterpolator_Update_5();

void NiColorInterpolator_Update_5(void)
{
    NiInterpolator_Update_5();
    return;
}
}   // namespace f4m_141c1f7d0

// @f4 0x142af0a70
// `dynamic initializer for 'NiColorInterpolator::ms_RTTI''   nicolorinterpolator.cpp:20
namespace f4m_142af0a80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiColorInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorInterpolator type by name.  src: STRING "NiColorInterpolator"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiColorInterpolator_ms_RTTI, "NiColorInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
}   // namespace f4m_142af0a80
