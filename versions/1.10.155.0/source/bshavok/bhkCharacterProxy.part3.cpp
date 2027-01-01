#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e1ce50
// bhkCharacterProxy::~bhkCharacterProxy   bhkcharacterproxy.cpp:58
namespace f4m_141e1ce60 {
// Base of the engine's reference-counted objects; the destructor keeps the
// live-object count.  src: shared symbol map (??_7NiRefObject@@6B@)
extern uint32_t NiRefObject_ms_uiObjects;
extern "C" long _InterlockedDecrement(long volatile* value);
extern "C" long _InterlockedCompareExchange(long volatile* destination, long exchange, long comparand);

class NiRefObject {
public:
    virtual ~NiRefObject() throw()
    {
        _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    }

    uint32_t m_uiRefCount;   // +0x08
};

// A physics object that takes part in reference counting: the low half of the
// word at +0x08 is the number of owning references, the high half is zero for
// an object that is not tracked.  src: reasoned name (the atomics and the
// initial value 0xffff0001 the constructor writes)
class hkReferencedObject {
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Destroy();

    union RefCountWord {
        uint32_t value;   // +0x08 the word the atomics compare and swap
        struct {
            uint16_t referenceCount;    // +0x08 number of owning references
            uint16_t memSizeAndFlags;   // +0x0a zero when the object is not tracked
        };
    };

    RefCountWord refCount;   // +0x08
};

// The owning pointer the character side keeps on a physics object. Clearing it
// drops the reference; the object is destroyed with the last one.  src: reasoned
// name (the atomics; the shared symbol map's NiRefObjectPtr)
class NiRefObjectPtr {
public:
    ~NiRefObjectPtr() throw() { Clear(); }

    void Clear()
    {
        hkReferencedObject* object = m_pObject;
        if (object != 0 && object->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = object->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&object->refCount.value,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                object->Destroy();
        }
        m_pObject = 0;
    }

    hkReferencedObject* m_pObject;   // +0x00
};

void bhkCharacterPointCollector_dtor(void* collector);
extern uint32_t bhkCharacterProxy_iCount;

// The collector that gathers the character's contacts.  src: reasoned name
// (it is destroyed from the character proxy and its own body releases the
// contacts it holds)
class bhkCharacterPointCollector {
public:
    ~bhkCharacterPointCollector() throw() { bhkCharacterPointCollector_dtor(this); }

    uint64_t m_words[160];
};

// The character shape proxy the controller keeps: the physics proxy object it
// drives and the point collector for its contacts.
// src: RTTI (??_7bhkCharacterProxy@@6B@)
class bhkCharacterProxy : public NiRefObject {
public:
    ~bhkCharacterProxy() throw();

    NiRefObjectPtr m_characterProxy;         // +0x10
    uint64_t m_unk18;                        // +0x18
    bhkCharacterPointCollector m_collector;  // +0x20
};

bhkCharacterProxy::~bhkCharacterProxy()
{
    m_characterProxy.Clear();
    --bhkCharacterProxy_iCount;
}
}   // namespace f4m_141e1ce60

// @f4 0x141e1d050
// bhkCharacterProxy::GethknpBSWorldRw   bhkcharacterproxy.cpp:135
namespace f4m_141e1d060 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void* bhkCharacterProxy_GethknpBSWorldRw(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x38) : 0; }
}   // namespace f4m_141e1d060

// @f4 0x141e1d070
// bhkCharacterProxy::CleanUp   bhkcharacterproxy.cpp:141
namespace f4m_141e1d080 {
extern __declspec(thread) volatile int etMemContextS[1];

struct ProxyBase
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
};

struct Proxy
{
    char pad00[0x20];
    ProxyBase base;
};

// src: PC_PDB_2019 0x141e1d080
void bhkCharacterProxy_CleanUp(Proxy* self)
{
    int saved = etMemContextS[0];
    etMemContextS[0] = saved;
    self->base.v02();
}
}   // namespace f4m_141e1d080

// @f4 0x141e1d0b0
// bhkCharacterProxy::SyncCharCollectorBodyId   bhkcharacterproxy.cpp:147
namespace f4m_141e1d0c0 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffffu, hknpBodyIdBaseDiscriminant> {
    explicit hknpBodyId(int value) : hkHandle(value) {}
};

class hknpCharacterProxy : public hkReferencedObject {
public:
    hknpBodyId getBodyId() const { return m_bodyId; }

private:
    unsigned char m_initialProxyState[0x20];
    hknpBodyId m_bodyId;
};

class bhkCharacterProxy {
public:
    void SyncCharCollectorBodyId();

private:
    hknpBodyId GethkBodyId() const
    {
        return spCharacterProxy ? spCharacterProxy->getBodyId() : hknpBodyId(hknpBodyId::InvalidValue);
    }

    unsigned char m_baseState[0x10];
    hknpCharacterProxy* spCharacterProxy;
    unsigned char m_collectorState[0x410 - 0x18];
    hknpBodyId m_collectorBodyId;
};

// src: PC_PDB_2019 0x141e1d0c0
void bhkCharacterProxy::SyncCharCollectorBodyId()
{
    m_collectorBodyId = GethkBodyId();
}
}   // namespace f4m_141e1d0c0

// @f4 0x142b14cd0
// `dynamic initializer for 'bhkCharacterProxy::ms_RTTI''   bhkcharacterproxy.cpp:15
namespace f4m_142b14ce0 {
// Runtime class information of the Ni object system (NiRTTI): name and parent.
struct NiRTTI
{
    const char* name;
    const NiRTTI* baseRTTI;
};

extern NiRTTI bhkCharacterProxy_ms_RTTI;
extern NiRTTI NiObject_ms_RTTI;

void NiRTTI_ctor(NiRTTI* rtti, const char* name, const NiRTTI* baseRTTI);

// Dynamic initializer: the class information of bhkCharacterProxy.
void init_ms_RTTI()
{
    NiRTTI_ctor(&bhkCharacterProxy_ms_RTTI, "bhkCharacterProxy", &NiObject_ms_RTTI);
}
}   // namespace f4m_142b14ce0
