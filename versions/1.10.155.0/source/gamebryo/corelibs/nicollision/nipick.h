#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include <new>
#include <string.h>

class NiPick {
public:
    enum IntersectType {
        BOUND_INTERSECT,
        TRIANGLE_INTERSECT,
    };
    enum PickType {
        FIND_ALL,
        FIND_FIRST,
    };
    enum SortType {
        SORT,
        NO_SORT,
    };
    enum CoordinateType {
        MODEL_COORDINATES,
        WORLD_COORDINATES,
    };
    class Record {
    public:
        Record(NiAVObject *pObject);
        NiAVObject *GetAVObject();
        NiNode *GetParent();
        void SetIntersection(const NiPoint3 &intersect);
        const NiPoint3 &GetIntersection() const;
        void SetDistance(float fDistance);
        float GetDistance() const;
        void SetTexture(const NiPoint2 &texture);
        const NiPoint2 &GetTexture() const;
        void SetTriangleIndex(unsigned short usIndex);
        unsigned short GetTriangleIndex() const;
        void SetVertexIndices(unsigned short, unsigned short, unsigned short);
        void GetVertexIndices(unsigned short &, unsigned short &, unsigned short &) const;
        void SetColor(const NiColorA &);
        const NiColorA &GetColor() const;
        void SetProxyParent(NiNode *);
        void SetNormal(const NiPoint3 &normal);
        const NiPoint3 &GetNormal() const;
        void Initialize(NiAVObject *pObject);
    protected:
        NiPointer<NiAVObject> m_spObject;
        NiPoint3 m_intersect;
        NiPoint3 m_normal;
        float m_fDistance;
        NiPoint2 m_texture;
        NiPointer<NiNode> m_spProxyParent;
        unsigned short m_usTriangleIndex;
        unsigned short m_usVertexIndex[3];
        NiColorA m_color;
    };
    class Results : protected NiTScrapArray<Record *> {
    public:
        Results(unsigned int uiInitialSize, unsigned int uiGrowBy);
        virtual ~Results();
        unsigned int GetSize() const;
        unsigned int GetEffectiveSize() const;
        Record *GetAt(unsigned int uiIndex) const;
        Record *RemoveAtAndFill(unsigned int);
        void ClearArray(bool bDeallocateRecords);
        void SortResults();
        void FindClosest();
        Record *AddNew(NiAVObject *pObject);
    protected:
        unsigned int m_uiValidResults;
    };
    NiPick(unsigned int uiResultsInitialSize, unsigned int uiResultsGrowBy);
    ~NiPick();
    void SetPickType(PickType ePickType) { m_ePickType = ePickType; }
    PickType GetPickType() const { return m_ePickType; }
    void SetSortType(SortType eSortType) { m_eSortType = eSortType; }
    SortType GetSortType() const { return m_eSortType; }
    void SetIntersectType(IntersectType eIntersectType) { m_eIntersectType = eIntersectType; }
    IntersectType GetIntersectType() const { return m_eIntersectType; }
    void SetCoordinateType(CoordinateType eType) { m_eCoordinateType = eType; }
    CoordinateType GetCoordinateType() const { return m_eCoordinateType; }
    void SetFrontOnly(bool bFrontOnly) { m_bFrontOnly = bFrontOnly; }
    bool GetFrontOnly() const { return m_bFrontOnly; }
    void SetObserveAppCullFlag(bool bObserveAppCullFlag) { m_bObserveAppCullFlag = bObserveAppCullFlag; }
    bool GetObserveAppCullFlag() const { return m_bObserveAppCullFlag; }
    void SetTarget(NiAVObject *pObject);
    NiAVObject *GetTarget();
    void RemoveTarget();
    void SetReturnTexture(bool bReturnTexture) { m_bReturnTexture = bReturnTexture; }
    bool GetReturnTexture() const { return m_bReturnTexture; }
    void SetReturnNormal(bool bReturnNormal) { m_bReturnNormal = bReturnNormal; }
    bool GetReturnNormal() const { return m_bReturnNormal; }
    void SetReturnSmoothNormal(bool bReturnSmoothNormal) { m_bReturnSmoothNormal = bReturnSmoothNormal; }
    bool GetReturnSmoothNormal() const { return m_bReturnSmoothNormal; }
    void SetReturnColor(bool bReturnColor) { m_bReturnColor = bReturnColor; }
    bool GetReturnColor() const;
    bool PickObjects(const NiPoint3 &kOrigin, const NiPoint3 &kDir, bool bAppend);
    void ClearResultsArray(bool bDeallocateRecords);
    const Results &GetResults() const;
    Results &GetResults() { return m_pickResults; }
    Record *Add(NiAVObject *pkObject);
    unsigned int GetSize();
    Record *GetLastAddedRecord();
protected:
    PickType m_ePickType;
    SortType m_eSortType;
    IntersectType m_eIntersectType;
    CoordinateType m_eCoordinateType;
    bool m_bFrontOnly;
    bool m_bObserveAppCullFlag;
    NiPointer<NiAVObject> m_spRoot;
    Results m_pickResults;
    Record *m_pLastAddedRecord;
    bool m_bReturnTexture;
    bool m_bReturnNormal;
    bool m_bReturnSmoothNormal;
    bool m_bReturnColor;
};

#include "gamebryo/corelibs/nicollision/nipick.inl"
