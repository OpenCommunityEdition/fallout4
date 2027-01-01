#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <atomic>
#include <windows.h>
#include "BSSpinLock.h"

// @f4 0x141b96440
// NiExtraData::RegisterStreamables   niextradata.cpp:334
namespace f4m_141b96450 {
// Registers extra data with the stream: its base object, then its name as a fixed string.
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
class NiBinaryStream;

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

    bool NiObject_RegisterStreamables(NiStream& stream);   // NiObject::RegisterStreamables, called directly

    unsigned char unknown008[0x8];
};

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
    virtual uint8_t RegisterFixedString(const BSFixedString& string);   // CommonLibF4 declares bool; the callers test a byte
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

};

// src: RTTI (NiExtraData); name after CommonLibF4 NiExtraData.h.
class NiExtraData : public NiObject
{
public:
    bool NiExtraData_RegisterStreamables(NiStream& stream);

    BSFixedString name;
};

bool NiExtraData::NiExtraData_RegisterStreamables(NiStream& stream)
{
    if (!NiObject::NiObject_RegisterStreamables(stream))
        return false;
    return stream.RegisterFixedString(name) != 0;
}
}   // namespace f4m_141b96450

// @f4 0x141b964d0
// NiExtraData::IsEqual   niextradata.cpp:355
namespace f4m_141b964e0 {
// Equal when the base comparison holds and the names match.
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

    bool NiObject_IsEqual(NiObject* object);   // NiObject::IsEqual, called directly

    unsigned char unknown008[0x8];
};

class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return _data == other._data; }
    bool operator!=(const BSFixedString& other) const { return _data != other._data; }

    const char* _data;
};

// src: RTTI (NiExtraData); name after CommonLibF4 NiExtraData.h.
class NiExtraData : public NiObject
{
public:
    bool NiExtraData_IsEqual(NiObject* object);

    BSFixedString name;
};

bool NiExtraData::NiExtraData_IsEqual(NiObject* object)
{
    if (!NiObject::NiObject_IsEqual(object))
        return false;
    if (name != static_cast<NiExtraData*>(object)->name)
        return false;
    return true;
}
}   // namespace f4m_141b964e0

// @f4 0x141b966e0
// NiExtraData::ClearName   niextradata.cpp:303
namespace f4m_141b966f0 {
void NiExtraData_ClearName(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_141b966f0

// @f4 0x141b96900
// NiExtraDataContainer::ProcessClone   niextradata.cpp:66
namespace f4m_141b96910 {
class Argument;
class Element;

class ElementArray
{
public:
    void NiExtraDataContainer_ProcessClone(Argument* source);

    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100(Argument* source);
};

void ElementArray::NiExtraDataContainer_ProcessClone(Argument* source)
{
    Element** begin = count == 0 ? 0 : items;
    Element** end = count == 0 ? 0 : items + count;
    for (; begin != end; ++begin)
    {
        Element* element = *begin;
        if (element != 0)
            element->unknown100(source);
    }
}
}   // namespace f4m_141b96910

// @f4 0x141b96bc0
// NiExtraDataContainer::RegisterStreamables   niextradata.cpp:183
namespace f4m_141b96bd0 {
class MessageListener {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void Apply(void* message);
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual bool IsActive();
};

struct BSReadWriteLock {
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

struct WriteLockScope {
    BSReadWriteLock* lock;

    void Unlock() {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
};

struct MessageListenerArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        MessageListener** ptr;
        iterator(MessageListener** p) : ptr(p) {}
        MessageListener*& operator*() const { return *ptr; }
        iterator& operator++() {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };
    iterator begin() {
        MessageListener** first = 0;
        if (size)
            first = static_cast<MessageListener**>(data);
        return iterator(first);
    }
    iterator end() {
        MessageListener** last = 0;
        if (size)
            last = static_cast<MessageListener**>(data) + size;
        return iterator(last);
    }
};

struct MessageListenerRegistry {
    MessageListenerArray listeners;
    BSReadWriteLock lock;

    void NiExtraDataContainer_RegisterStreamables(void* message);
};

// Passes the message to every active listener under the write lock.
void MessageListenerRegistry::NiExtraDataContainer_RegisterStreamables(void* message) {
    WriteLockScope scope = {&lock};
    scope.lock->BSReadWriteLock_LockForRead();
    for (MessageListener*& listener : listeners) {
        if (listener && listener->IsActive())
            listener->Apply(message);
    }
    scope.Unlock();

}
}   // namespace f4m_141b96bd0

// @f4 0x142aee9c0
// `dynamic initializer for 'NiExtraData::ms_RTTI''   niextradata.cpp:21
namespace f4m_142aee9d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiExtraData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiExtraData type by name.  src: STRING "NiExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiExtraData_ms_RTTI, "NiExtraData", &NiObject_ms_RTTI);
}
}   // namespace f4m_142aee9d0
