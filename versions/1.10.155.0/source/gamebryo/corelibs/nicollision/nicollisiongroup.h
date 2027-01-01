#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

class NiAVObject;

class NiCollisionGroup {
public:
    class Intersect {
    public:
        Intersect(NiAVObject *, NiAVObject *, NiAVObject *, NiAVObject *);
        Intersect() :
            pkRoot0(0),
            pkRoot1(0),
            pkObj0(0),
            pkObj1(0),
            fTime(0.0f),
            kPoint(NiPoint3::ZERO),
            kNormal0(NiPoint3::ZERO),
            kNormal1(NiPoint3::ZERO),
            appkTri1(0),
            appkTri2(0) {}

        NiAVObject *pkRoot0;
        NiAVObject *pkRoot1;
        NiAVObject *pkObj0;
        NiAVObject *pkObj1;
        float fTime;
        NiPoint3 kPoint;
        NiPoint3 kNormal0;
        NiPoint3 kNormal1;
        const NiPoint3 **appkTri1;
        const NiPoint3 **appkTri2;
    };
    class Record {
    public:
        enum IntersectCacheMode {
            NO_INTERSECT,
            INTERSECT,
            NEED_TEST,
        };
        Record(NiAVObject *pkRoot, NiAVObject *pkObject, int iMaxDepth, int iBinSize) {
            m_pkRoot = pkRoot;
            m_pkObject = pkObject;
            m_iMaxDepth = iMaxDepth;
            m_iBinSize = iBinSize;
            m_bLocked = false;
            m_eIntersectCache = NEED_TEST;
        }

        NiAVObject *GetRoot() { return m_pkRoot; }
        void SetAVObject(NiAVObject *);
        NiAVObject *GetAVObject() { return m_pkObject; }
        int GetMaxDepth() { return m_iMaxDepth; }
        int GetBinSize() { return m_iBinSize; }
        bool m_bLocked;
        IntersectCacheMode m_eIntersectCache;
    protected:
        NiAVObject *m_pkRoot;
        NiAVObject *m_pkObject;
        int m_iMaxDepth;
        int m_iBinSize;
    };
    typedef int (*Callback)(Intersect &);
    typedef NiTPrimitiveArray<Record *> NiRecordArray;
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
    void Add(NiAVObject *, NiTPrimitiveArray<Record *> &, bool, int, int);
    NiTPrimitiveArray<Record *> m_kColliders;
    NiTPrimitiveArray<Record *> m_kCollidees;
};
