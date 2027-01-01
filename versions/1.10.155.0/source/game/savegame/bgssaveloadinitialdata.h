#pragma once
#include "game/savegame/bgssaveloadstructs.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesformdef.h"

class BGSChangeFlags;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSSaveLoadFile;
class BGSUnloadedFormBuffer;
class TESForm;
class TESObjectCELL;
class TESWorldSpace;
struct CreatedReferenceInitialData;
struct ExteriorCellInitialDataChar;
struct ExteriorCellInitialDataShort;
struct InitialDataTypeData;
struct InteriorCellInitialData;
struct MovedReferenceInitialData;
struct ReferenceInitialData;
struct ReferenceLocationInitialData;

enum INITIAL_DATA_TYPE {
    INITIAL_DATA_NONE,
    INITIAL_DATA_EXTERIOR_CELL_CHAR,
    INITIAL_DATA_EXTERIOR_CELL_SHORT,
    INITIAL_DATA_INTERIOR_CELL,
    INITIAL_DATA_REFERENCE_LOCATION,
    INITIAL_DATA_CREATED_REFERENCE,
    INITIAL_DATA_MOVED_REFERENCE,
    INITIAL_DATA_TYPE_COUNT,
};

#pragma pack(push, 1)
struct ExteriorCellInitialDataChar {
    unsigned short sWorldSpaceIDIndex;
    char cCellX;
    char cCellY;
    int iDetachTime;
};

struct ExteriorCellInitialDataShort {
    unsigned short sWorldSpaceIDIndex;
    short sCellX;
    short sCellY;
    int iDetachTime;
};

struct InteriorCellInitialData {
    int iDetachTime;
};

struct CellInitialData {
    void Initialize(InteriorCellInitialData *apExteriorCellInitialDataChar);
    void Initialize(ExteriorCellInitialDataShort *apExteriorCellInitialDataChar);
    void Initialize(ExteriorCellInitialDataChar *apExteriorCellInitialDataChar);
    unsigned int iWorldSpaceID;
    int iCellX;
    int iCellY;
    int iDetachTime;
};

struct ReferenceLocationInitialData {
    BGSNumericIDIndex LocationIDIndex;
    NiPoint3 Location;
    NiPoint3 Angle;
};

enum CreatedReferenceType {
    CREATED_REFERENCE_NORMAL = 1,
    CREATED_REFERENCE_PERSISTENT,
    CREATED_REFERENCE_TALKING_ACTIVATOR = 4,
    CREATED_REFERENCE_PERMANENTLY_PERSISTENT = 8,
};

struct CreatedReferenceInitialData {
    ReferenceLocationInitialData RefLocationData;
    unsigned char cCreatedReferenceFlags;
    BGSNumericIDIndex BoundIDIndex;
};

struct MovedReferenceInitialData {
    ReferenceLocationInitialData RefLocationData;
    BGSNumericIDIndex OriginalLocationIDIndex;
    short sOriginalCellX;
    short sOriginalCellY;
};

#pragma pack(pop)

struct ReferenceInitialData {
    void Initialize(MovedReferenceInitialData *apReferenceLocationInitialData);
    void Initialize(CreatedReferenceInitialData *apReferenceLocationInitialData);
    void Initialize(ReferenceLocationInitialData *apReferenceLocationInitialData);
    bool GetLocationCellAndWorld(TESObjectCELL *&arpCell, TESWorldSpace *&arpWorld);
    bool GetOriginalLocationCellAndWorld(TESObjectCELL *&arpCell, TESWorldSpace *&arpWorld);
    unsigned int iLocationID;
    unsigned int iBoundID;
    unsigned int iOriginalLocationID;
    int iOriginalCellX;
    int iOriginalCellY;
    NiPoint3 Location;
    NiPoint3 Angle;
    unsigned char cCreatedReferenceFlags;
};

struct InitialDataTypeData {
    unsigned char cSize;
    bool bRefType;
    bool bCellType;
};

class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE GetInitialDataType(unsigned int aiFormID, ENUM_FORM_ID aeFormType, BGSChangeFlags aiChangeFlags);
    static INITIAL_DATA_TYPE GetInitialDataType(TESForm *apForm, BGSChangeFlags aiChangeFlags);
    static unsigned int GetInitialDataTypeSize(INITIAL_DATA_TYPE aeType) { return iInitialDataTypeData[aeType].cSize; }
    static unsigned int GetInitialDataTypeDataSize(INITIAL_DATA_TYPE aeType);
    static bool IsInitialDataRefType(INITIAL_DATA_TYPE aeType) { return iInitialDataTypeData[aeType].bRefType; }
    static bool IsInitialDataCellType(INITIAL_DATA_TYPE aeType) { return iInitialDataTypeData[aeType].bCellType; }
    static unsigned int LoadInitialDataStruct(char *apLoadGameBuffer, INITIAL_DATA_TYPE aeType, void *apInitialDataBuffer);
    static unsigned int LoadInitialDataStruct(const BGSUnloadedFormBuffer &apLoadGameBuffer, INITIAL_DATA_TYPE aeType,
                                              void *apInitialDataBuffer);
    static unsigned int LoadInitialDataStruct(BGSLoadFormBuffer *apLoadGameBuffer, INITIAL_DATA_TYPE aeType, void *apInitialDataBuffer);
    static unsigned int LoadInitialDataStruct(BGSSaveLoadFile *apFile, unsigned int auiCompressedSize, INITIAL_DATA_TYPE aeType,
                                              void *apInitialDataBuffer);
    static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer *apSaveGameBuffer, TESForm *apForm, BGSChangeFlags aiChangeFlags);
    static INITIAL_DATA_TYPE LoadInitialData(BGSLoadFormBuffer *apLoadGameBuffer, TESForm *apForm, BGSChangeFlags aiChangeFlags);
    static TESForm *CreateReference(unsigned int aiFormID, ReferenceInitialData *apReferenceInitialData, TESForm *apPreExistingForm);
protected:
    static InitialDataTypeData iInitialDataTypeData[7];
};
