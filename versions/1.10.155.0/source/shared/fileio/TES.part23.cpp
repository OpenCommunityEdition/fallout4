#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140103b10
// TES::ForEachLoadedReference<`anonymous namespace'::GatherQueuedRefFunctor>   tes.h:728
namespace f4m_140103b20 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class GatherQueuedRefFunctor;
typedef GatherQueuedRefFunctor LoadedRefFunc;

class TESWorldSpace {
public:
    class TESObjectCELL* GetSkyCell();
};
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESForm {
    virtual ~TESForm();
    void* pFormData;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sFormInfo;
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference(const GatherQueuedRefFunctor& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    char pad60[0xd8 - 0x60];
    TESWorldSpace* pWorldSpace;

    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_f;

// src: PC_PDB_2019 0x140103b20
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_f->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        GridCellArray* pGrid = pGridCellA;
        result = pGrid->GridCellArray_ForEachAttachedCell(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference(arFunc);
done:
    return result;
}
}   // namespace f4m_140103b20
