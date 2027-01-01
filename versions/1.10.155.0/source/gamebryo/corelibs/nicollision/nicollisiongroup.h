#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

class NiAVObject;

class NiCollisionGroup {
public:
    class Intersect {
    public:
        Intersect(NiAVObject *, NiAVObject *, NiAVObject *, NiAVObject *);
        Intersect();
        NiAVObject * pkRoot0;  // 0x0
        NiAVObject * pkRoot1;  // 0x8
        NiAVObject * pkObj0;  // 0x10
        NiAVObject * pkObj1;  // 0x18
        float fTime;  // 0x20
        NiPoint3 kPoint;  // 0x24
        NiPoint3 kNormal0;  // 0x30
        NiPoint3 kNormal1;  // 0x3c
        const NiPoint3 ** appkTri1;  // 0x48
        const NiPoint3 ** appkTri2;  // 0x50
    };
    class Record {
    public:
        enum IntersectCacheMode {
            NO_INTERSECT,
            INTERSECT,
            NEED_TEST,
        };
        Record(NiAVObject * pkRoot, NiAVObject * pkObject, int iMaxDepth, int iBinSize);
        NiAVObject * GetRoot();
        void SetAVObject(NiAVObject *);
        NiAVObject * GetAVObject();
        int GetMaxDepth();
        int GetBinSize();
        bool m_bLocked;  // 0x0
        NiCollisionGroup::Record::IntersectCacheMode m_eIntersectCache;  // 0x4
    protected:
        NiAVObject * m_pkRoot;  // 0x8
        NiAVObject * m_pkObject;  // 0x10
        int m_iMaxDepth;  // 0x18
        int m_iBinSize;  // 0x1c
    };
    typedef int (*Callback)(NiCollisionGroup::Intersect &);
    typedef NiTPrimitiveArray<NiCollisionGroup::Record *> NiRecordArray;
    NiCollisionGroup();
    ~NiCollisionGroup();
    void AddCollider(NiAVObject *, bool, int, int);
    void AddCollidee(NiAVObject *, bool, int, int);
    void RemoveCollider(NiAVObject *);
    void RemoveCollidee(NiAVObject *);
    void Remove(NiAVObject *);
    void RemoveAll();
    void UpdateWorldData();
    bool TestCollisions(float);
    void FindCollisions(float);
protected:
    void Add(NiAVObject *, NiTPrimitiveArray<NiCollisionGroup::Record *> &, bool, int, int);
    NiTPrimitiveArray<NiCollisionGroup::Record *> m_kColliders;  // 0x0
    NiTPrimitiveArray<NiCollisionGroup::Record *> m_kCollidees;  // 0x18
};
