#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <new>
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x1409ddf90
// ViewCasterBase::GetViewCasterData   viewcaster.cpp:176
namespace f4m_1409ddfa0 {
// src: PC_PDB_2019 0x1409ddfa0
// ViewCasterData ViewCasterBase::GetViewCasterData() const: copies the view caster's current data under its
// read lock.

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

// Read-lock scope guard.  Reasoned name.
struct BSReadLockGuard1409ddfa0
{
    BSReadLockGuard1409ddfa0(BSReadWriteLock* lock_) : lock(lock_) { lock->LockForRead(); }
    ~BSReadLockGuard1409ddfa0()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle1409ddfa0
{
    ObjectRefHandle1409ddfa0(const ObjectRefHandle1409ddfa0& other) : handle(other.handle) {}

    uint32_t handle;
};

class NiAVObject;

// src: PC_PDB_2019 (ViewCasterData)
struct ViewCasterData
{
    ObjectRefHandle1409ddfa0 hActivatePickRef;      // 00
    ObjectRefHandle1409ddfa0 hMagnetismRef;         // 04
    ObjectRefHandle1409ddfa0 hTelekinesisPickRef;   // 08
    ObjectRefHandle1409ddfa0 hDialoguePickRef;      // 0c
    NiAVObject* pAVObject;                          // 10
    NiAVObject* pShapeCastAVObject;                 // 18
    uint32_t uiCollisionGroup;                      // 20
};

// ViewCasterBase::GetViewCasterDataRef, declared as in this unit's other match.
struct Object_1409de140;
void* ViewCasterBase_GetViewCasterDataRef(Object_1409de140* object);

// src: PC_PDB_2019 (ViewCasterBase)
class ViewCasterBase
{
public:
    ViewCasterData GetViewCasterData() const;

    char ViewCasterEvent[0x50];       // 00 BSTValueEventSource<ViewCasterUpdateEvent>
    char PickContactPoint[0x10];      // 50 BSTOptional<NiPoint3>
    BSReadWriteLock ViewCasterLock;   // 60
};

ViewCasterData ViewCasterBase::GetViewCasterData() const
{
    BSReadLockGuard1409ddfa0 locker(const_cast<BSReadWriteLock*>(&ViewCasterLock));
    return *(const ViewCasterData*)ViewCasterBase_GetViewCasterDataRef((Object_1409de140*)this);
}
}   // namespace f4m_1409ddfa0

// @f4 0x1409de010
// ViewCasterBase::GetGrabObjectData   viewcaster.cpp:182
namespace f4m_1409de020 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Sub20 {
    uint32_t d0;
    uint8_t unk04[0xc];
    uint64_t q10;
    uint64_t q18;
};

struct OutData {
    NiPoint3 pt;
    uint32_t d0c;
    uint64_t q10;
    uint64_t q18;
};

struct Obj09de020 {
    uint8_t unk00[0x50];
    NiPoint3 pt50;
    bool has5c;
    uint8_t unk5d[3];
    BSReadWriteLock lock60;
};

extern NiPoint3 NiPoint3_ZERO;
extern Sub20* ViewCasterBase_GetViewCasterDataRef(Obj09de020* self);

// src: PC_PDB_2019 0x1409de020
void fn_1409de020(Obj09de020* self, OutData* out) {
    ScopedReadLock guard(&self->lock60);
    Sub20* p = ViewCasterBase_GetViewCasterDataRef(self);
    const NiPoint3& src = self->has5c ? self->pt50 : NiPoint3_ZERO;
    out->pt.x = src.x;
    out->pt.y = src.y;
    out->pt.z = src.z;
    out->d0c = p->d0;
    out->q10 = p->q10;
    out->q18 = p->q18;
}
}   // namespace f4m_1409de020

// @f4 0x1409de0a0
// ViewCasterBase::SetViewCasterData   viewcaster.cpp:152
namespace f4m_1409de0b0 {
class NiPoint3 { public: float x,y,z;
 NiPoint3(const NiPoint3& v):x(v.x),y(v.y),z(v.z) {}
 NiPoint3& operator=(const NiPoint3& v) { x=v.x; y=v.y; z=v.z; return *this; }
};
template<class T> class BSTOptional {
public:
 union { unsigned char AlignedBuffer[sizeof(T)]; float alignment; };
 bool hasValue;
 BSTOptional& operator=(const T& value) {
     if (hasValue) *reinterpret_cast<T*>(AlignedBuffer) = value;
     else { new (AlignedBuffer) T(value); hasValue = true; }
     return *this;
 }
};
struct ViewCasterData {
 unsigned int hActivatePickRef,hMagnetismRef,hTelekinesisPickRef,hDialoguePickRef;
 void* pAVObject;
 void* pShapeCastAVObject;
 unsigned int uiCollisionGroup;
};
enum ACTOR_LIFE_STATE { LIFE_STATE_ALIVE = 0 };
struct ViewCasterUpdateData {
 ViewCasterData CurrentVCData;
 bool PlayerShouldActivate;
 BSTOptional<ACTOR_LIFE_STATE> eActorLifeState;
 ViewCasterUpdateData(const ViewCasterData&);
};
class ViewCasterUpdateEvent;
template<class Event> class BSTValueEventSource {
 unsigned char eventState[80];
public:
 bool SetValueIfDifferent(const ViewCasterUpdateData&);
};
class BSReadWriteLock {
 unsigned int uiWriterThread,uiLock;
public:
 void LockForWrite();
 void UnlockWrite();
};
template<class T> struct WriteLockPolicy {
 static void Lock(T& lock) { lock.LockForWrite(); }
 static void Unlock(T& lock) { lock.UnlockWrite(); }
};
class ViewCasterBase {
 BSTValueEventSource<ViewCasterUpdateEvent> ViewCasterEvent;
 BSTOptional<NiPoint3> PickContactPoint;
 BSReadWriteLock ViewCasterLock;
protected:
 void SetViewCasterData(const ViewCasterData&, const NiPoint3&);
};
// src: PC_PDB_2019 0x1409de0b0
void ViewCasterBase::SetViewCasterData(const ViewCasterData& data,const NiPoint3& point) {
 BSAutoLock<BSReadWriteLock,WriteLockPolicy> lock(ViewCasterLock);
 ViewCasterEvent.SetValueIfDifferent(ViewCasterUpdateData(data));
 PickContactPoint = point;
}
}   // namespace f4m_1409de0b0

// @f4 0x1409de1e0
// ViewCaster::ViewCaster   viewcaster.cpp:211
namespace f4m_1409de1f0 {
class hknpSphereShape : public hkReferencedObject
{
public:
    static hknpSphereShape* createSphereShape(const hkVector4f&, float);
};

extern const hkVector4f DAT_143828470;
extern const float DAT_143758d78; // 16.0f
extern const float fBS2HkScaleSC;
class ViewCaster;
extern ViewCaster* DAT_1458e2b30;

class BSReadWriteLock
{
public:
    BSReadWriteLock();
    uint32_t uiWriterThread;
    volatile uint32_t uiLockState;
};

template<class T> struct BSTOptional
{
    BSTOptional() : hasValue(false) {}
    T value;
    bool hasValue;
};

struct ViewCasterData
{
    uint32_t uiUnknown00; // meaning unknown
    uint32_t uiUnknown04; // meaning unknown
    uint32_t uiUnknown08; // meaning unknown
    uint32_t uiUnknown0C; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint32_t uiUnknown20; // meaning unknown
};

struct ViewCasterUpdateData : ViewCasterData
{
    bool bUnknown28; // meaning unknown
    BSTOptional<uint32_t> uiUnknown2C; // meaning unknown
};

class ViewCasterUpdateEvent { public: typedef ViewCasterUpdateData Value; };
template<class T> class BSTValueEventSource
{
public:
    BSTValueEventSource();
    virtual ~BSTValueEventSource();
    BSTOptional<typename T::Value> value;
    BSSpinLock lock;
};

class ViewCasterBase
{
    BSTValueEventSource<ViewCasterUpdateEvent> events;
    BSTOptional<NiPoint3> position;
    BSReadWriteLock lock;
public:
    ViewCasterBase() {}
};

template<class T> struct BSTSingletonSDMOpStaticBuffer {};
template<class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template<class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template<class T, template<class> class Policy>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Policy<T> > >
{
    BSTSingletonSDM() { DAT_1458e2b30 = static_cast<T*>(this); }
};


class ViewCaster : public ViewCasterBase, public BSTSingletonSDM<ViewCaster, BSTSingletonSDMOpStaticBuffer>
{
public:
    ViewCaster();
    hkRefPtr<hknpSphereShape> spCastShape;
};

// Scope name inferred from the saved allocation context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
private:
    uint32_t previous;
};

// src: PC_PDB_2019 0x1409de1f0
ViewCaster::ViewCaster()
{
    MemoryContextScope context(0x37);
    spCastShape.setAndDontIncrementRefCount(hknpSphereShape::createSphereShape(DAT_143828470, fBS2HkScaleSC * DAT_143758d78));
}
}   // namespace f4m_1409de1f0

// @f4 0x1409de2f0
// ViewCaster::~ViewCaster   viewcaster.cpp:219
namespace f4m_1409de300 {
struct Ref { virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned n):old(etMemContextS){etMemContextS=n;}~Tag(){etMemContextS=old;}};
struct EventSource{void BSTEventSource_UnregisterSink(void*);};struct Manager{unsigned long long unk00,unk08;EventSource source;};extern Manager* DAT_145a5f750;extern void* DAT_1458e2b30;extern void* DAT_142d115c0[];extern void* DAT_142d115a8[];
struct Object{void** vtable;unsigned long long unk08,unk10,unk18,unk20,unk28,unk30;bool pending;unsigned char unk39;unsigned short unk3a;unsigned unk3c;bool active;unsigned char unk41;unsigned short unk42;unsigned unk44;unsigned long long unk48,unk50;unsigned unk58;bool registered;unsigned char unk5d;unsigned short unk5e;unsigned long long unk60,unk68;Ref* shape;void BSTValueEventSource_ClearValue();void ViewCaster_dtor();};
// src: PC_PDB_2019 0x1409de300
void Object::ViewCaster_dtor(){{Tag tag(0x32);if(shape)shape->Drop();shape=0;}if(shape)shape->Drop();shape=0;DAT_1458e2b30=0;if(registered)registered=false;vtable=DAT_142d115c0;if(DAT_145a5f750)DAT_145a5f750->source.BSTEventSource_UnregisterSink(this);BSTValueEventSource_ClearValue();if(active){if(pending)pending=false;active=false;}vtable=DAT_142d115a8;}
}   // namespace f4m_1409de300

// @f4 0x1409e3300
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >   bstglobalevent.h:112
namespace f4m_1409e3310 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ViewCasterUpdateEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >* DAT_145a5f750;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a5f750 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ViewCasterUpdateEvent> >::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_1409e3310

// @f4 0x1409e33b0
// BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>::EventSource<ViewCasterUpdateEvent>   bstglobalevent.h:112
namespace f4m_1409e33c0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ViewCasterUpdateEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>* DAT_145a5f758;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<ViewCasterUpdateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ViewCasterUpdateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a5f758 = static_cast<BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_1409e33c0

// @f4 0x1409e3e70
// BSTValueEventSource<ViewCasterUpdateEvent>::BroadcastEvent   bstvalueevent.h:412
namespace f4m_1409e3e80 {
template <class T>
struct BSTOptional_1409e3e80 {
    BSTOptional_1409e3e80() {}
    BSTOptional_1409e3e80(const BSTOptional_1409e3e80& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            value = a_other.value;
            hasValue = true;
        }
    }

    T value;
    bool hasValue;
};

struct ViewCasterData_1409e3e80 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    struct __declspec(align(8)) Status {
        bool unk00;
        BSTOptional_1409e3e80<uint32_t> target;   // +0x04
    } status;                                       // +0x28
};

class ViewCasterUpdateEvent {
public:
    ViewCasterUpdateEvent() : hasValue(false) {}
    explicit ViewCasterUpdateEvent(const ViewCasterData_1409e3e80& a_data) : data(a_data), hasValue(true) {}

    ViewCasterData_1409e3e80 data;
    bool hasValue;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& a_event);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

extern BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>* DAT_145a5f758;
extern uint8_t DAT_145a5f7d0[];
extern uint8_t* DAT_1458cec18;

inline BSTEventSource<ViewCasterUpdateEvent>* GetEventSource_1409e3e80()
{
    if (!DAT_145a5f758) {
        DAT_145a5f758 = new (DAT_145a5f7d0) BSTGlobalEvent::EventSource<ViewCasterUpdateEvent>(DAT_1458cec18 + 0x10);
    }
    return &DAT_145a5f758->source;
}

template <class T>
class BSTValueEventSource {
public:
    void BroadcastEvent();

    uint64_t unk00;
    ViewCasterData_1409e3e80 value;   // +0x08
    bool hasValue;                    // +0x40
    uint8_t pad41[7];
    BSSpinLock lock;                  // +0x48
};

// src: PC_PDB_2019 0x1409e3e80
// Sends the current value (or "no value") to the global listeners, under the lock.
template <>
void BSTValueEventSource<ViewCasterUpdateEvent>::BroadcastEvent()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (hasValue) {
        GetEventSource_1409e3e80()->Notify(ViewCasterUpdateEvent(value));
    } else {
        GetEventSource_1409e3e80()->Notify(ViewCasterUpdateEvent());
    }
}
}   // namespace f4m_1409e3e80

// @f4 0x1409e50f0
// hknpShapeQueryInterface::castRay   hknpshapequeryinterface.inl:30
namespace f4m_1409e5100 {
// src: PC_PDB_2019 0x1409e5100
// static void hknpShapeQueryInterface::castRay(const hknpRayCastQuery&, const hknpShape&, const hkTransformf&,
// hknpCollisionQueryCollector*) (Game/AI/ViewCaster.cpp): casts a ray against a single shape.


class hkMonitorStream;
// hkMonitorStream__m_instance
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// src: Havok (hkMonitorStream)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        unsigned int m_time0;
    };

    static hkMonitorStream& getInstance() { return *hkMonitorStream_m_instance.getData(); }

    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    // HK_TIMER_BEGIN / HK_TIMER_END
    void timerBegin(const char* commandAndName)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = commandAndName;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// src: PC_PDB_2019 (hkcdRay)
struct hkcdRay
{
    const hkSimdFloat32 getFraction() const { return m_direction.getW(); }

    hkVector4f m_origin;        // 00
    hkVector4f m_direction;     // 10: the fraction is kept in w
};

struct hknpCollisionQuery
{
    char m_filterAndLevel[0x20];
};

// src: PC_PDB_2019 (hknpRayCastQuery, 0x60 bytes)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;              // 20
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;                            // 08
    hkSimdFloat32 m_earlyOutThreshold;      // 10
};

class hknpTriangleShape;

// src: Havok (hknpCollisionQueryContext)
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(hknpTriangleShape* queryTriangle, hknpTriangleShape* targetTriangle)
        : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(queryTriangle), m_targetTriangle(targetTriangle),
          m_externallyAllocatedTriangles(true)
    {
    }

    ~hknpCollisionQueryContext();

    const void* m_dispatcher;                   // 00
    const void* m_shapeTagCodec;                // 08
    hknpTriangleShape* m_queryTriangle;         // 10
    hknpTriangleShape* m_targetTriangle;        // 18
    hkBool32 m_externallyAllocatedTriangles;    // 20
};

// src: Havok (hknpQueryFilterData)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;              // 00
    hkUint32 m_collisionFilterInfo;     // 04
    hkUint64 m_userData;                // 08
};

class hknpShape;
class hknpBody;

// src: Havok (hknpShapeKeyPath)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 m_key;     // 00
    int m_size;         // 04
};

// src: Havok (hknpShapeQueryInfo)
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_shapeToWorld(0)
    {
        m_parentShape = 0;
        m_shapeAabb = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleIsNonUniform = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }

    const hknpBody* m_body;                 // 00
    const hknpShape* m_rootShape;           // 08
    const hknpShape* m_parentShape;         // 10
    hknpShapeKeyPath m_shapeKeyPath;        // 18
    const hkTransformf* m_shapeToWorld;     // 20
    const void* m_shapeAabb;                // 28
    float m_shapeConvexRadius;              // 30
    hkUint32 m_shapeIsScaled;               // 34
    hkUint32 m_shapeScaleIsNonUniform;      // 38
    hkVector4f m_shapeScale;                // 40
    hkVector4f m_shapeScaleOffset;          // 50
};

// src: PC_PDB_2019 (hknpShape, 0x30 bytes; virtual slots from its vtable)
class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;                                // 20
    virtual int calcSize() const;                               // 28
    virtual void calcAabb() const;                              // 30
    virtual void* getMutationSignals();                         // 38
    virtual int getNumberOfSupportVertices() const;             // 40
    virtual void getSupportVertices() const;                    // 48
    virtual void getSupportingVertex() const;                   // 50
    virtual void convertVertexIdsToVertices() const;            // 58
    virtual int getNumberOfFaces() const;                       // 60
    virtual void getFaceInfo() const;                           // 68
    virtual int getFaceVertices() const;                        // 70
    virtual int getSupportingFace() const;                      // 78
    virtual float calcMinAngleBetweenFaces() const;             // 80
    virtual void getSignedDistances() const;                    // 88
    virtual int getSignedDistanceContacts() const;              // 90
    virtual void* createShapeKeyMask() const;                   // 98
    virtual int getShapeKeys() const;                           // a0
    virtual int getLeafShapes() const;                          // a8
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& targetShapeFilterData,
                             const hknpShapeQueryInfo& targetShapeInfo,
                             hknpCollisionQueryCollector* collector) const;   // b0

    hkUint16 m_flags;                   // 10
    hkUint8 m_numShapeKeyBits;          // 12
    hkUint8 m_dispatchType;             // 13
    float m_convexRadius;               // 14
    hkUint64 m_userData;                // 18
    void* m_properties;                 // 20
};

// src: PC_PDB_2019 (hknpInplaceTriangleShape: a triangle shape built in a local buffer)
class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float radius);

    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }

    __declspec(align(16)) char m_buffer[0xf0];
};

inline hknpCollisionQueryContext::~hknpCollisionQueryContext()
{
    if (!m_externallyAllocatedTriangles)
    {
        reinterpret_cast<hkReferencedObject*>(m_queryTriangle)->removeReference();
        reinterpret_cast<hkReferencedObject*>(m_targetTriangle)->removeReference();
    }
}

class hknpShapeQueryInterface
{
public:
    static void castRay(const hknpRayCastQuery& query, const hknpShape& targetShape,
                        const hkTransformf& targetShapeTransform, hknpCollisionQueryCollector* collector);
};

void hknpShapeQueryInterface::castRay(const hknpRayCastQuery& query, const hknpShape& targetShape,
                                      const hkTransformf& targetShapeTransform,
                                      hknpCollisionQueryCollector* collector)
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    stream.timerBegin("TtCastRay");

    {
        hknpInplaceTriangleShape targetTriangle(0.0f);
        hknpCollisionQueryContext queryContext(0, targetTriangle.getTriangleShape());

        hknpQueryFilterData targetShapeFilterData;
        hknpShapeQueryInfo targetShapeInfo;
        targetShapeInfo.m_shapeToWorld = &targetShapeTransform;

        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, query.m_ray.getFraction());

        targetShape.castRayImpl(&queryContext, query, targetShapeFilterData, targetShapeInfo, collector);
    }

    stream.timerBegin("Et");
}
}   // namespace f4m_1409e5100

// @f4 0x142a74c30
// `dynamic initializer for 'bUseFuzzyPicking''   viewcaster.cpp:62
namespace f4m_142a74c40 {
// src: PC_PDB_2019 0x142a74c40: bUseFuzzyPicking. One definition, two functions: its dynamic initializer 0x142a74c40 and its atexit
// destructor 0x142bc68f0.
SettingT<INISettingCollection> bUseFuzzyPicking("bUseFuzzyPicking:Interface", true);
}   // namespace f4m_142a74c40

// @f4 0x142a74ee0
// `dynamic initializer for 'fLargeActivatePickLength_G''   viewcaster.cpp:66
namespace f4m_142a74ef0 {
// src: PC_PDB_2019 0x142a74ef0: fLargeActivatePickLength_G. One definition, two functions: its dynamic initializer 0x142a74ef0 and its atexit
// destructor 0x142bc6a70.
SettingT<INISettingCollection> fLargeActivatePickLength_G("fLargeActivatePickLength_G:Interface", 500.0f);
}   // namespace f4m_142a74ef0

// @f4 0x142a75150
// `dynamic initializer for 'iMaxViewCasterPicksFuzzy''   viewcaster.cpp:70
namespace f4m_142a75160 {
// src: PC_PDB_2019 0x142a75160: iMaxViewCasterPicksFuzzy. One definition, two functions: its dynamic initializer 0x142a75160 and its atexit
// destructor 0x142bc6b70.
SettingT<INISettingCollection> iMaxViewCasterPicksFuzzy("iMaxViewCasterPicksFuzzy:Interface", 5);
}   // namespace f4m_142a75160

// @f4 0x142a751b0
// `dynamic initializer for 'iMaxViewCasterPicksGamebryo''   viewcaster.cpp:72
namespace f4m_142a751c0 {
// src: PC_PDB_2019 0x142a751c0: iMaxViewCasterPicksGamebryo. One definition, two functions: its dynamic initializer 0x142a751c0 and its atexit
// destructor 0x142bc6bb0.
SettingT<INISettingCollection> iMaxViewCasterPicksGamebryo("iMaxViewCasterPicksGamebryo:Interface", 10);
}   // namespace f4m_142a751c0

// @f4 0x142a75210
// `dynamic initializer for 'iMaxViewCasterPicksHavok''   viewcaster.cpp:71
namespace f4m_142a75220 {
// src: PC_PDB_2019 0x142a75220: iMaxViewCasterPicksHavok. One definition, two functions: its dynamic initializer 0x142a75220 and its atexit
// destructor 0x142bc6bf0.
SettingT<INISettingCollection> iMaxViewCasterPicksHavok("iMaxViewCasterPicksHavok:Interface", 10);
}   // namespace f4m_142a75220

// @f4 0x142bc68e0
// `dynamic atexit destructor for 'bUseFuzzyPicking''
namespace f4m_142bc68f0 {
// src: PC_PDB_2019 0x142a74c40: bUseFuzzyPicking. One definition, two functions: its dynamic initializer 0x142a74c40 and its atexit
// destructor 0x142bc68f0.
SettingT<INISettingCollection> bUseFuzzyPicking("bUseFuzzyPicking:Interface", true);
}   // namespace f4m_142bc68f0

// @f4 0x142bc6920
// `dynamic atexit destructor for 'f3rdPersonCameraBoneHeightMult_G''
namespace f4m_142bc6930 {
// src: PC_PDB_2019 0x142a74ca0: f3rdPersonCameraBoneHeightMult_G. One definition, two functions: its dynamic initializer 0x142a74ca0 and its atexit
// destructor 0x142bc6930.
SettingT<INISettingCollection> f3rdPersonCameraBoneHeightMult_G("f3rdPersonCameraBoneHeightMult:Interface", 3.0f);
}   // namespace f4m_142bc6930

// @f4 0x142bc6960
// `dynamic atexit destructor for 'f3rdPersonCameraPickBoost_G''
namespace f4m_142bc6970 {
// src: PC_PDB_2019 0x142a74d10: f3rdPersonCameraPickBoost_G. One definition, two functions: its dynamic initializer 0x142a74d10 and its atexit
// destructor 0x142bc6970.
SettingT<INISettingCollection> f3rdPersonCameraPickBoost_G("f3rdPersonCameraPickBoost:Interface", 20.0f);
}   // namespace f4m_142bc6970

// @f4 0x142bc69a0
// `dynamic atexit destructor for 'fActivatePickLength_G''
namespace f4m_142bc69b0 {
// src: PC_PDB_2019 0x142a74d80: fActivatePickLength_G. One definition, two functions: its dynamic initializer 0x142a74d80 and its atexit
// destructor 0x142bc69b0.
SettingT<INISettingCollection> fActivatePickLength_G("fActivatePickLength:Interface", 180.0f);
}   // namespace f4m_142bc69b0

// @f4 0x142bc69e0
// `dynamic atexit destructor for 'fActivatePickRadius_G''
namespace f4m_142bc69f0 {
// src: PC_PDB_2019 0x142a74df0: fActivatePickRadius_G. One definition, two functions: its dynamic initializer 0x142a74df0 and its atexit
// destructor 0x142bc69f0.
SettingT<INISettingCollection> fActivatePickRadius_G("fActivatePickRadius:Interface", 16.0f);
}   // namespace f4m_142bc69f0

// @f4 0x142bc6a20
// `dynamic atexit destructor for 'fCommandActivatePickRadius_G''
namespace f4m_142bc6a30 {
// src: PC_PDB_2019 0x142a74e80: fCommandActivatePickRadius_G. One definition, two functions: its dynamic initializer 0x142a74e80 and its atexit
// destructor 0x142bc6a30.
SettingT<INISettingCollection> fCommandActivatePickRadius_G("fCommandActivatePickRadius:Interface", 32.0f);
}   // namespace f4m_142bc6a30

// @f4 0x142bc6a60
// `dynamic atexit destructor for 'fLargeActivatePickLength_G''
namespace f4m_142bc6a70 {
// src: PC_PDB_2019 0x142a74ef0: fLargeActivatePickLength_G. One definition, two functions: its dynamic initializer 0x142a74ef0 and its atexit
// destructor 0x142bc6a70.
SettingT<INISettingCollection> fLargeActivatePickLength_G("fLargeActivatePickLength_G:Interface", 500.0f);
}   // namespace f4m_142bc6a70

// @f4 0x142bc6b20
// `dynamic atexit destructor for 'fTeammateCommandMenuDegrees''
namespace f4m_142bc6b30 {
// src: PC_PDB_2019 0x142a750f0: fTeammateCommandMenuDegrees. One definition, two functions: its dynamic initializer 0x142a750f0 and its atexit
// destructor 0x142bc6b30.
SettingT<INISettingCollection> fTeammateCommandMenuDegrees("fTeammateCommandMenuDegrees:Combat", 16.0f);
}   // namespace f4m_142bc6b30

// @f4 0x142bc6b60
// `dynamic atexit destructor for 'iMaxViewCasterPicksFuzzy''
namespace f4m_142bc6b70 {
// src: PC_PDB_2019 0x142a75160: iMaxViewCasterPicksFuzzy. One definition, two functions: its dynamic initializer 0x142a75160 and its atexit
// destructor 0x142bc6b70.
SettingT<INISettingCollection> iMaxViewCasterPicksFuzzy("iMaxViewCasterPicksFuzzy:Interface", 5);
}   // namespace f4m_142bc6b70

// @f4 0x142bc6ba0
// `dynamic atexit destructor for 'iMaxViewCasterPicksGamebryo''
namespace f4m_142bc6bb0 {
// src: PC_PDB_2019 0x142a751c0: iMaxViewCasterPicksGamebryo. One definition, two functions: its dynamic initializer 0x142a751c0 and its atexit
// destructor 0x142bc6bb0.
SettingT<INISettingCollection> iMaxViewCasterPicksGamebryo("iMaxViewCasterPicksGamebryo:Interface", 10);
}   // namespace f4m_142bc6bb0

// @f4 0x142bc6be0
// `dynamic atexit destructor for 'iMaxViewCasterPicksHavok''
namespace f4m_142bc6bf0 {
// src: PC_PDB_2019 0x142a75220: iMaxViewCasterPicksHavok. One definition, two functions: its dynamic initializer 0x142a75220 and its atexit
// destructor 0x142bc6bf0.
SettingT<INISettingCollection> iMaxViewCasterPicksHavok("iMaxViewCasterPicksHavok:Interface", 10);
}   // namespace f4m_142bc6bf0
