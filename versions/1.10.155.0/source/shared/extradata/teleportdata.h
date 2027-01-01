#pragma once
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BGSLoadGameBuffer;
class BGSLocalizedString;
class BGSSaveGameBuffer;
class BGSWorldLocation;
class DoorTeleportData;
class TESFile;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
template <class T> class NiPointer;
template <int T, int U> class BSUntypedPointerHandle;

class DoorTeleportData {
public:
    enum TELEPORT_DATA_FLAGS {
        TDF_NOALARM = 1,
        TDF_INSTANT,
        TDF_RELATIVE = 4,
    };
    DoorTeleportData();
    ~DoorTeleportData();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QLinkedDoor() const { return hLinkedDoor; }
    void GetLinkedDoorPtr(NiPointer<TESObjectREFR> &arDoor) const;
    const NiPoint3 &GetTeleportPosition();
    const NiPoint3 &GetTeleportRotation();
    TESObjectCELL *GetTeleportCell();
    const BGSLocalizedString &GetTeleportCellMapName() const;
    TESWorldSpace *GetTeleportWorldSpace();
    void GetTeleportWorldLocation(BGSWorldLocation &arOutTeleportWorld);
    TESForm *GetTeleportSpace();
    TESObjectCELL *QTransitionCell() const { return pTransitionCell; }
    bool GetNoAlarm() { return (cFlags &0x1) ? true : false; }
    void SetNoAlarm(bool abVal) {
        if (abVal)
            cFlags |= 1;
        else
            cFlags &= ~1;
    }
    bool GetInstant() { return (cFlags & 0x2) ? true : false; }
    void SetInstant(bool);
    bool GetRelativePosition() { return (cFlags & 0x4) ? true : false; }
    void SetRelativePosition(bool);
    void SetTeleportPosition(const NiPoint3 &aTeleportPos);
    void SetTeleportRotation(const NiPoint3 &aTeleportRot);
    void SetConnectedCellsPublic(TESObjectREFR *apDoorRef, bool abIsPublic);
    void Load(TESFile *apFile);
    bool InitItem(TESForm *apOwner);
    void Copy(DoorTeleportData *apCopy);
    bool Compare(DoorTeleportData *apCompare);
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void InitLoadGame(BGSLoadGameBuffer *);
    void SetLinkedDoor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahDoor) { hLinkedDoor = ahDoor; }
private:
    TESObjectCELL *pTransitionCell;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedDoor;
    NiPoint3 position;
    NiPoint3 rotation;
    unsigned char cFlags;
};
