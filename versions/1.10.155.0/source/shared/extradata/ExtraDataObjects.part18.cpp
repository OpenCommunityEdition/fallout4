#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "Setting.h"
#include <float.h>
#include "TESForm.h"
#include "BSExtraData.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x1400b8170
// ExtraTeleport::~ExtraTeleport   extradataobjects.cpp:873
namespace f4m_1400b8170 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct DoorTeleportData;
void DoorTeleportData_dtor(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraTeleport : public BSExtraData
{
public:
    virtual ~ExtraTeleport();

    DoorTeleportData* teleportData;
};

ExtraTeleport::~ExtraTeleport()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        DoorTeleportData_dtor(data);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_1400b8170

// @f4 0x1400b8270
// ExtraMapMarker::~ExtraMapMarker   extradataobjects.cpp:901
namespace f4m_1400b8270 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct DoorTeleportData;
void MapMarkerData_dtor(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraMapMarker : public BSExtraData
{
public:
    virtual ~ExtraMapMarker();

    DoorTeleportData* teleportData;
};

ExtraMapMarker::~ExtraMapMarker()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        MapMarkerData_dtor(data);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_1400b8270

// @f4 0x1400b8f70
// ExtraRagDollData::~ExtraRagDollData   extradataobjects.cpp:1410
namespace f4m_1400b8f70 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct DoorTeleportData;
void RagDollData_dtor(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraRagDollData : public BSExtraData
{
public:
    virtual ~ExtraRagDollData();

    DoorTeleportData* teleportData;
};

ExtraRagDollData::~ExtraRagDollData()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        RagDollData_dtor(data);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_1400b8f70

// @f4 0x1400c07f0
// ExtraAnimationSequencer::~ExtraAnimationSequencer   extradataobjects.cpp:4016
namespace f4m_1400c07f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct DoorTeleportData;
void BGSAnimationSequencer_dtor(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraAnimationSequencer : public BSExtraData
{
public:
    virtual ~ExtraAnimationSequencer();

    DoorTeleportData* teleportData;
};

ExtraAnimationSequencer::~ExtraAnimationSequencer()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        BGSAnimationSequencer_dtor(data);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_1400c07f0
