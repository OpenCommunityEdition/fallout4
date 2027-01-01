#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419f7210
// hkbClosestLocalFrameCollector::hkbClosestLocalFrameCollector   hkbclosestlocalframecollector.cpp:17
namespace f4m_1419f7220 {
extern unsigned char DAT_142df1628[];
extern unsigned char DAT_142dcc548[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

static __forceinline void HkAssignZero(void*& ref)
{
    if (ref != 0)
    {
        HkRemoveReference(ref);
    }
    (&ref)[0] = 0;
}

struct Collector
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
    unsigned int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    void* m30;
    short m38;
    uint8_t pad3a[0x6];
    unsigned int m40;
    uint8_t pad44[0x4];
    void* m48;
    unsigned int m50;
    uint8_t pad54[0x4];
    void* m58;
    void* m60;
    void* m68;
    short m70;
    uint8_t pad72[0x6];
    unsigned int m78;
    uint8_t pad7c[0x4];
    const char* m80;
    void* m88;
};

Collector* hkbClosestLocalFrameCollector_ctor(Collector* collector, const char* localFrameName)
{
    collector->m8 = 0xffff0001;
    void* zero = 0;
    (&collector->m0)[0] = DAT_142df1628;
    collector->m18 = 0xffff0001;
    collector->m10 = DAT_142dcc548;
    (&collector->m28)[0] = zero;
    collector->m40 = 0x7f7fffee;
    collector->m50 = 0xffff0001;
    collector->m48 = DAT_142dcc548;
    (&collector->m60)[0] = zero;
    collector->m78 = 0;
    (&collector->m80)[0] = localFrameName;
    (&collector->m88)[0] = zero;
    (&collector->m20)[0] = zero;
    HkAssignZero(collector->m28);
    collector->m30 = zero;
    collector->m38 = -1;
    collector->m58 = zero;
    HkAssignZero(collector->m60);
    collector->m68 = zero;
    collector->m70 = -1;
    return collector;
}
}   // namespace f4m_1419f7220

// @f4 0x1419f7330
// hkbClosestLocalFrameCollector::addFrame   hkbclosestlocalframecollector.cpp:23
namespace f4m_1419f7340 {
// src: PC_PDB_2019 0x1419f7340
// Havok/Behavior/Behavior/Utils/hkbClosestLocalFrameCollector.cpp

class hkLocalFrameGroup;
class hkLocalFrameCollector;
class hkbCharacter;

class hkLocalFrame : public hkReferencedObject
{
public:
    virtual void getLocalTransform(hkTransform& transform) const = 0;
    virtual void setLocalTransform(const hkTransform& transform) = 0;
    virtual void getLocalPosition(hkVector4& position) const = 0;
    virtual void getNearbyFrames(const hkVector4& target, hkReal maxDistance, hkLocalFrameCollector& collector) const = 0;
    virtual const char* getName() const = 0;
    virtual const hkLocalFrame* getParentFrame() const = 0;
    virtual void setParentFrame(const hkLocalFrame* parentFrame) = 0;
    virtual int getNumChildFrames() const = 0;
    virtual hkLocalFrame* getChildFrame(int i) const = 0;
    virtual const hkLocalFrameGroup* getGroup() const = 0;
    virtual void setGroup(const hkLocalFrameGroup* localFrameGroup) = 0;
};

class hkLocalFrameCollector : public hkReferencedObject
{
public:
    virtual void addFrame(const hkLocalFrame* localFrame, hkReal distance) = 0;
};

class hkbHandle : public hkReferencedObject
{
public:
    const hkLocalFrame* m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter* m_character;
    hkInt16 m_animationBoneIndex;

    __forceinline hkbHandle& operator=(const hkbHandle& other)
    {
        m_frame = other.m_frame;
        m_rigidBody = other.m_rigidBody;
        m_character = other.m_character;
        m_animationBoneIndex = other.m_animationBoneIndex;
        return *this;
    }
};

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector
{
public:
    virtual void addFrame(const hkLocalFrame* frame, hkReal distance);

    hkbHandle m_handle;
    hkReal m_closestDist;
    hkbHandle m_defaultHandle;
    hkReal m_minDistance;
    const char* m_localFrameName;
    const hkLocalFrameGroup* m_group;
};

void hkbClosestLocalFrameCollector::addFrame(const hkLocalFrame* frame, hkReal distance)
{
    const char* name = frame->getName();

    // An empty name or "*" accepts every frame; a leading or trailing '*' matches a suffix or a prefix.
    if (m_localFrameName && m_localFrameName[0] && !(m_localFrameName[0] == '*' && m_localFrameName[1] == 0))
    {
        if (!name)
            return;

        int len = hkString::strLen(m_localFrameName);
        int result;
        if (m_localFrameName[0] == '*' || m_localFrameName[len - 1] == '*')
        {
            int nameLen = hkString::strLen(name);
            if (nameLen < len - 1)
                return;

            if (m_localFrameName[0] == '*')
                result = hkString::strCmp(name + (nameLen - len + 1), m_localFrameName + 1);
            else
                result = hkString::strNcmp(name, m_localFrameName, len - 1);
        }
        else
        {
            result = hkString::strCmp(m_localFrameName, name);
        }
        if (result != 0)
            return;
    }

    if (m_group && m_group != frame->getGroup())
        return;

    if (distance >= m_closestDist)
        return;

    if (distance >= m_minDistance)
    {
        m_handle = m_defaultHandle;
        m_handle.m_frame = frame;
        m_closestDist = distance;
    }
}
}   // namespace f4m_1419f7340

// @f4 0x1419f74f0
// hkbClosestLocalFrameCollector::setRigidBody   hkbclosestlocalframecollector.cpp:102
namespace f4m_1419f7500 {
struct Object;

struct Object
{
    int8_t pad0[88];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    int16_t m70; // +0x70
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    uint32_t m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o;
    o = (HkReferencedObject*)p;
    if (((o->m8 >> 16u) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 4294901760) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        uint32_t oldVal, newVal;
        long* word = (long*)&o->m8;
        do
        {
            oldVal = *word;
            newVal = (4294901760 & oldVal) | ((oldVal - 0x1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((0xffff & newVal) == 0)
        {
            o->vf3();
        }
    }
}

void hkbClosestLocalFrameCollector_setRigidBody(Object* apArg1, void* __restrict apArg2)
{
    apArg1->m58 = 0;
    if ((&apArg1->m60)[0])
    {
        HkRemoveReference((apArg1->m60));
    }
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0xffffu;
    if (apArg2 != nullptr)
    {
        HkAddReference(apArg2);
    }
    if ((&apArg1->m60)[0] != 0)
    {
        HkRemoveReference(((&apArg1->m60)[0]));
    }
    apArg1->m60 = apArg2;
}
}   // namespace f4m_1419f7500

// @f4 0x1419f75e0
// hkbClosestLocalFrameCollector::setCharacterAndBone   hkbclosestlocalframecollector.cpp:108
namespace f4m_1419f75f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    uint16_t m70; // +0x70
};



struct HkReferencedObject
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2() throw();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkRemoveReference(void* __restrict p)
{
    HkReferencedObject* o;
    o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m8;
        unsigned long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (0xffff0000 & oldVal) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if (0 == (0xffff & newVal))
        {
            o->vf3();
        }
    }
}

void hkbClosestLocalFrameCollector_setCharacterAndBone(Object* apArg1, void* apArg2, unsigned short apArg3)
{
    apArg1->m58 = 0;
    if ((&apArg1->m60)[0] != 0)
    {
        HkRemoveReference((((&apArg1->m60)[0])));
    }
    (&apArg1->m60)[0] = 0;
    (&apArg1->m68)[0] = 0;
    apArg1->m70 = apArg3;
    apArg1->m68 = apArg2;
}
}   // namespace f4m_1419f75f0

// @f4 0x1419f7680
// hkbClosestLocalFrameCollector::setMinimumDistance   hkbclosestlocalframecollector.cpp:115
namespace f4m_1419f7690 {
// The collector stores its minimum-distance setting at offset 0x78.
struct hkbClosestLocalFrameCollector
{
    char reserved[120];
    float m_minDistance;
};

// src: PC_PDB_2019 0x1419f7690
// hkbClosestLocalFrameCollector::setMinimumDistance(float)
void hkbClosestLocalFrameCollector_setMinimumDistance(hkbClosestLocalFrameCollector* self, float minDistance)
{
    self->m_minDistance = minDistance;
}
}   // namespace f4m_1419f7690

// @f4 0x1419f7690
// hkbClosestLocalFrameCollector::setGroup   hkbclosestlocalframecollector.cpp:120
namespace f4m_1419f76a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
};


void hkbClosestLocalFrameCollector_setGroup(Object* apArg1, void* apArg2)
{
    apArg1->m88 = apArg2;
}
}   // namespace f4m_1419f76a0

// @f4 0x1419f76a0
// hkLocalFrameCollector::hkLocalFrameCollector
namespace f4m_1419f76b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142df15f8[];

Object* hkLocalFrameCollector_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142df15f8;
    return apArg1;
}
}   // namespace f4m_1419f76b0

// @f4 0x1419f76c0
// hkLocalFrameCollector::operator delete   hklocalframe.h:95
namespace f4m_1419f76d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkLocalFrameCollector : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x1419f76d0 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkLocalFrameCollector::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace f4m_1419f76d0

// @f4 0x1419f7710
// hkbClosestLocalFrameCollector::operator delete   hkbclosestlocalframecollector.h:20
namespace f4m_1419f7720 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbClosestLocalFrameCollector_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419f7720

// @f4 0x1419f7760
// hkLocalFrameCollector::`scalar deleting destructor'
namespace f4m_1419f7770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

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

hkObj* target_1419f7770(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419f7770

// @f4 0x1419f77c0
// hkbClosestLocalFrameCollector::`scalar deleting destructor'
namespace f4m_1419f77d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbClosestLocalFrameCollector_dtor(void* self);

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

hkObj* target_1419f77d0(hkObj* self, uint32_t flags) {
    hkbClosestLocalFrameCollector_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419f77d0
