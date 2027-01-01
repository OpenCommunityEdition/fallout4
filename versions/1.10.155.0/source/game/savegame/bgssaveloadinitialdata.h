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

struct ExteriorCellInitialDataChar {
    unsigned short sWorldSpaceIDIndex;  // 0x0
    char cCellX;  // 0x2
    char cCellY;  // 0x3
    int iDetachTime;  // 0x4
};

struct ExteriorCellInitialDataShort {
    unsigned short sWorldSpaceIDIndex;  // 0x0
    short sCellX;  // 0x2
    short sCellY;  // 0x4
    int iDetachTime;  // 0x6
};

struct InteriorCellInitialData {
    int iDetachTime;  // 0x0
};

struct CellInitialData {
    void Initialize(InteriorCellInitialData * apExteriorCellInitialDataChar);
    void Initialize(ExteriorCellInitialDataShort * apExteriorCellInitialDataChar);
    void Initialize(ExteriorCellInitialDataChar * apExteriorCellInitialDataChar);
    unsigned int iWorldSpaceID;  // 0x0
    int iCellX;  // 0x4
    int iCellY;  // 0x8
    int iDetachTime;  // 0xc
};

struct ReferenceLocationInitialData {
    BGSNumericIDIndex LocationIDIndex;  // 0x0
    NiPoint3 Location;  // 0x3
    NiPoint3 Angle;  // 0xf
};

enum CreatedReferenceType {
    CREATED_REFERENCE_NORMAL = 1,
    CREATED_REFERENCE_PERSISTENT,
    CREATED_REFERENCE_TALKING_ACTIVATOR = 4,
    CREATED_REFERENCE_PERMANENTLY_PERSISTENT = 8,
};

struct CreatedReferenceInitialData {
    ReferenceLocationInitialData RefLocationData;  // 0x0
    unsigned char cCreatedReferenceFlags;  // 0x1b
    BGSNumericIDIndex BoundIDIndex;  // 0x1c
};

struct MovedReferenceInitialData {
    ReferenceLocationInitialData RefLocationData;  // 0x0
    BGSNumericIDIndex OriginalLocationIDIndex;  // 0x1b
    short sOriginalCellX;  // 0x1e
    short sOriginalCellY;  // 0x20
};

struct ReferenceInitialData {
    void Initialize(MovedReferenceInitialData * apReferenceLocationInitialData);
    void Initialize(CreatedReferenceInitialData * apReferenceLocationInitialData);
    void Initialize(ReferenceLocationInitialData * apReferenceLocationInitialData);
    bool GetLocationCellAndWorld(TESObjectCELL *& arpCell, TESWorldSpace *& arpWorld);
    bool GetOriginalLocationCellAndWorld(TESObjectCELL *& arpCell, TESWorldSpace *& arpWorld);
    unsigned int iLocationID;  // 0x0
    unsigned int iBoundID;  // 0x4
    unsigned int iOriginalLocationID;  // 0x8
    int iOriginalCellX;  // 0xc
    int iOriginalCellY;  // 0x10
    NiPoint3 Location;  // 0x14
    NiPoint3 Angle;  // 0x20
    unsigned char cCreatedReferenceFlags;  // 0x2c
};

struct InitialDataTypeData {
    unsigned char cSize;  // 0x0
    bool bRefType;  // 0x1
    bool bCellType;  // 0x2
};

class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE GetInitialDataType(unsigned int aiFormID, ENUM_FORM_ID aeFormType, BGSChangeFlags aiChangeFlags);
    static INITIAL_DATA_TYPE GetInitialDataType(TESForm * apForm, BGSChangeFlags aiChangeFlags);
    static unsigned int GetInitialDataTypeSize(INITIAL_DATA_TYPE aeType);
    static unsigned int GetInitialDataTypeDataSize(INITIAL_DATA_TYPE aeType);
    static bool IsInitialDataRefType(INITIAL_DATA_TYPE aeType);
    static bool IsInitialDataCellType(INITIAL_DATA_TYPE aeType);
    static unsigned int LoadInitialDataStruct(char * apLoadGameBuffer, INITIAL_DATA_TYPE aeType, void * apInitialDataBuffer);
    static unsigned int LoadInitialDataStruct(const BGSUnloadedFormBuffer & apLoadGameBuffer, INITIAL_DATA_TYPE aeType, void * apInitialDataBuffer);
    static unsigned int LoadInitialDataStruct(BGSLoadFormBuffer * apLoadGameBuffer, INITIAL_DATA_TYPE aeType, void * apInitialDataBuffer);
    static unsigned int LoadInitialDataStruct(BGSSaveLoadFile * apFile, unsigned int auiCompressedSize, INITIAL_DATA_TYPE aeType, void * apInitialDataBuffer);
    static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer * apSaveGameBuffer, TESForm * apForm, BGSChangeFlags aiChangeFlags);
    static INITIAL_DATA_TYPE LoadInitialData(BGSLoadFormBuffer * apLoadGameBuffer, TESForm * apForm, BGSChangeFlags aiChangeFlags);
    static TESForm * CreateReference(unsigned int aiFormID, ReferenceInitialData * apReferenceInitialData, TESForm * apPreExistingForm);
protected:
    static InitialDataTypeData iInitialDataTypeData[7];
};
