#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "shared/formcomponents/tesform.h"

class BSFixedString;
class BSNavmeshObstacleCoverData;
class BSNavmeshObstacleCoverDataArray;
class NavMeshObstacleCoverManager;
class TESBoundObject;
class TESFile;
class TESObjectREFR;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class NiPointer;

class NavMeshObstacleCoverManager : public TESForm, public BSTSingletonImplicit<NavMeshObstacleCoverManager> {
public:
    NavMeshObstacleCoverManager();
    virtual ~NavMeshObstacleCoverManager();
    bool IsObstacle(const TESBoundObject & arBoundObject);
    void GenerateCoverData(TESObjectREFR & arRef);
    virtual bool Load(TESFile * apFile);
    virtual void ClearData();
    BSNavmeshObstacleCoverData * GetObstacleCoverData(const BSFixedString & arModel, unsigned int auiIndex) const;
protected:
    BSTHashMap<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, BSTDefaultScatterTable> ObstacleCoverMap;  // 0x20
};
