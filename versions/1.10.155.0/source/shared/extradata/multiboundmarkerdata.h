#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSMultiBound;
class BSMultiBoundRoom;
class MultiBoundMarkerData;
class NiColorA;
class NiNode;
class TESFile;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

class MultiBoundMarkerData {
public:
    MultiBoundMarkerData();
    bool Load(TESFile *apFile);
    bool Compare(MultiBoundMarkerData *apCompare);
    void Copy(MultiBoundMarkerData *apCopy);
    bool IsDefault();
    const NiPoint3 &GetHalfExtents() { return HalfExtents; }
    void SetHalfExtents(const NiPoint3 &aExt) {
        HalfExtents.x = aExt.x;
        HalfExtents.y = aExt.y;
        HalfExtents.z = aExt.z;
    }
    static const NiPoint3 &GetDefaultHalfExtents() { return DefHalfExtents; }
    static const NiColorA &GetDrawColor();
    static NiNode *DrawMultiBound(MultiBoundMarkerData *apBound);
    static BSMultiBound *CreateMultiBoundForRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    static BSMultiBoundRoom *CreateRoomForRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    static bool MultiBoundIntersectsCell(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, int aiCellX, int aiCellY);
protected:
    static NiPoint3 DefHalfExtents;
    static NiColorA DrawColor;
    NiPoint3 HalfExtents;
};
