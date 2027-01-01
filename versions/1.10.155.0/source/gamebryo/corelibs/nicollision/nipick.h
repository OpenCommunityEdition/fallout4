#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

class NiAVObject;
class NiNode;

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
        Record(NiAVObject * pObject);
        NiAVObject * GetAVObject();
        NiNode * GetParent();
        void SetIntersection(const NiPoint3 & intersect);
        const NiPoint3 & GetIntersection() const;
        void SetDistance(float fDistance);
        float GetDistance() const;
        void SetTexture(const NiPoint2 & texture);
        const NiPoint2 & GetTexture() const;
        void SetTriangleIndex(unsigned short usIndex);
        unsigned short GetTriangleIndex() const;
        void SetVertexIndices(unsigned short, unsigned short, unsigned short);
        void GetVertexIndices(unsigned short &, unsigned short &, unsigned short &) const;
        void SetColor(const NiColorA &);
        const NiColorA & GetColor() const;
        void SetProxyParent(NiNode *);
        void SetNormal(const NiPoint3 & normal);
        const NiPoint3 & GetNormal() const;
        void Initialize(NiAVObject * pObject);
    protected:
        NiPointer<NiAVObject> m_spObject;  // 0x0
        NiPoint3 m_intersect;  // 0x8
        NiPoint3 m_normal;  // 0x14
        float m_fDistance;  // 0x20
        NiPoint2 m_texture;  // 0x24
        NiPointer<NiNode> m_spProxyParent;  // 0x30
        unsigned short m_usTriangleIndex;  // 0x38
        unsigned short m_usVertexIndex[3];  // 0x3a
        NiColorA m_color;  // 0x40
    };
    class Results : protected NiTScrapArray<NiPick::Record *> {
    public:
        Results(unsigned int uiInitialSize, unsigned int uiGrowBy);
        virtual ~Results();
        unsigned int GetSize() const;
        unsigned int GetEffectiveSize() const;
        NiPick::Record * GetAt(unsigned int uiIndex) const;
        NiPick::Record * RemoveAtAndFill(unsigned int);
        void ClearArray(bool bDeallocateRecords);
        void SortResults();
        void FindClosest();
        NiPick::Record * AddNew(NiAVObject * pObject);
    protected:
        unsigned int m_uiValidResults;  // 0x18
    };
    NiPick(unsigned int uiResultsInitialSize, unsigned int uiResultsGrowBy);
    ~NiPick();
    void SetPickType(NiPick::PickType ePickType);
    NiPick::PickType GetPickType() const;
    void SetSortType(NiPick::SortType eSortType);
    NiPick::SortType GetSortType() const;
    void SetIntersectType(NiPick::IntersectType eIntersectType);
    NiPick::IntersectType GetIntersectType() const;
    void SetCoordinateType(NiPick::CoordinateType eType);
    NiPick::CoordinateType GetCoordinateType() const;
    void SetFrontOnly(bool bFrontOnly);
    bool GetFrontOnly() const;
    void SetObserveAppCullFlag(bool bObserveAppCullFlag);
    bool GetObserveAppCullFlag() const;
    void SetTarget(NiAVObject * pObject);
    NiAVObject * GetTarget();
    void RemoveTarget();
    void SetReturnTexture(bool bReturnTexture);
    bool GetReturnTexture() const;
    void SetReturnNormal(bool bReturnNormal);
    bool GetReturnNormal() const;
    void SetReturnSmoothNormal(bool bReturnSmoothNormal);
    bool GetReturnSmoothNormal() const;
    void SetReturnColor(bool bReturnColor);
    bool GetReturnColor() const;
    bool PickObjects(const NiPoint3 & kOrigin, const NiPoint3 & kDir, bool bAppend);
    void ClearResultsArray(bool bDeallocateRecords);
    const NiPick::Results & GetResults() const;
    NiPick::Results & GetResults();
    NiPick::Record * Add(NiAVObject * pkObject);
    unsigned int GetSize();
    NiPick::Record * GetLastAddedRecord();
protected:
    NiPick::PickType m_ePickType;  // 0x0
    NiPick::SortType m_eSortType;  // 0x4
    NiPick::IntersectType m_eIntersectType;  // 0x8
    NiPick::CoordinateType m_eCoordinateType;  // 0xc
    bool m_bFrontOnly;  // 0x10
    bool m_bObserveAppCullFlag;  // 0x11
    NiPointer<NiAVObject> m_spRoot;  // 0x18
    NiPick::Results m_pickResults;  // 0x20
    NiPick::Record * m_pLastAddedRecord;  // 0x40
    bool m_bReturnTexture;  // 0x48
    bool m_bReturnNormal;  // 0x49
    bool m_bReturnSmoothNormal;  // 0x4a
    bool m_bReturnColor;  // 0x4b
};
