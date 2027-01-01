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
