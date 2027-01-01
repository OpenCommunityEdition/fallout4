#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"

class BGSConstructCellBlocksMap;
class BGSConstructCellSubBlocksMap;
class BGSConstructCellsMap;
class BGSConstructFormsInFileMap;
class BGSConstructFormsMap;
class BGSConstructWorldSpacesMap;
class BGSConstructedForms;
class BSTArrayHeapAllocator;
class TESFile;
class TESForm;
class TESObjectCELL;
class TESWorldSpace;
struct ConstructFormData;
struct UnloadedRefData;
template <class T, class U> struct BSTDefaultScatterTable;

enum CONSTRUCT_FLAGS {
    CONSTRUCT_CELL = 1,
    CONSTRUCT_PERSISTENT_CHILDREN,
    CONSTRUCT_TEMP_CHILDREN = 4,
    CONSTRUCT_FLAG_CELL_FOUND = 8,
};

struct ConstructFormData {
    ConstructFormData(unsigned int) : pForm(0), iFlags(0) {}
    ConstructFormData(TESForm *apForm, unsigned int aiFlags) : pForm(apForm), iFlags(aiFlags) {}
    ConstructFormData() : pForm(0), iFlags(0) {}
    void SetFlag(unsigned int);
    bool GetFlag(unsigned int aiFlags) const { return (iFlags & aiFlags) != 0; }
    TESForm * pForm;  // 0x0
    unsigned int iFlags;  // 0x8
};

class BGSConstructFormsMap : public BSTHashMap<unsigned int, ConstructFormData, BSTDefaultScatterTable> {
public:
    BGSConstructFormsMap();
    ~BGSConstructFormsMap();
    void SetFlag(unsigned int aiFlags) { iFlags |= aiFlags; }
    bool GetFlag(unsigned int aiFlags) const { return (iFlags & aiFlags) != 0; }
    unsigned int GetFlags() const { return iFlags; }
    void AddForm(TESForm * apForm, unsigned int aiFormID, unsigned int aiFlags);
protected:
    unsigned int iFlags;  // 0x30
};

class BGSConstructCellsMap : public BSTHashMap<unsigned int, BGSConstructFormsMap *, BSTDefaultScatterTable> {
public:
    BGSConstructCellsMap();
    ~BGSConstructCellsMap();
    void AddCellForm(TESWorldSpace *, int, int, TESForm *, unsigned int, unsigned int);
    void AddCellForm(TESObjectCELL * apCell, TESForm * apForm, unsigned int aiFormID, unsigned int aiFlags);
};

class BGSConstructCellSubBlocksMap : public BSTHashMap<unsigned int, BGSConstructCellsMap *, BSTDefaultScatterTable> {
public:
    BGSConstructCellSubBlocksMap();
    ~BGSConstructCellSubBlocksMap();
    void AddCellForm(TESWorldSpace * apWorldSpace, int aiCellX, int aiCellY, TESForm * apForm, unsigned int aiFormID, unsigned int aiFlags);
    void AddCellForm(TESObjectCELL * apCell, TESForm * apForm, unsigned int aiFormID, unsigned int aiFlags);
};

class BGSConstructCellBlocksMap : public BSTHashMap<unsigned int, BGSConstructCellSubBlocksMap *, BSTDefaultScatterTable> {
public:
    BGSConstructCellBlocksMap(bool abExteriors);
    ~BGSConstructCellBlocksMap();
    void AddCellForm(TESWorldSpace * apWorldSpace, int aiCellX, int aiCellY, TESForm * apForm, unsigned int aiFormID, unsigned int aiFlags);
    void AddCellForm(TESObjectCELL * apCell, TESForm * apForm, unsigned int aiFormID, unsigned int aiFlags);
    BGSConstructFormsMap *GetPersistentCell() { return pPersistentCell; }
    bool IsExteriors() { return bExteriors; }
    bool GetFormMapFlag(unsigned int aiFlags) const;
protected:
    BGSConstructFormsMap * pPersistentCell;  // 0x30
    bool bExteriors;  // 0x38
};

class BGSConstructWorldSpacesMap : public BSTHashMap<unsigned int, BGSConstructCellBlocksMap *, BSTDefaultScatterTable> {
public:
    BGSConstructWorldSpacesMap();
    ~BGSConstructWorldSpacesMap();
    void AddCellForm(TESWorldSpace * apWorldSpace, int aiCellX, int aiCellY, TESForm * apForm, unsigned int aiFormID, unsigned int aiFlags);
    void AddCellForm(TESObjectCELL * apCell, TESForm * apForm, unsigned int aiFormID, unsigned int aiFlags);
};

struct BGSVerifiedFormData {
    BGSVerifiedFormData() : iVerifiedCount(0), iPartiallyVerifiedCount(0) {}
    unsigned int iVerifiedCount;  // 0x0
    unsigned int iPartiallyVerifiedCount;  // 0x4
};

class BGSConstructFormsInFileMap : public BSTHashMap<unsigned int, BGSConstructFormsMap *, BSTDefaultScatterTable> {
public:
    BGSConstructFormsInFileMap();
    ~BGSConstructFormsInFileMap();
    void AddForm(TESForm * apForm, unsigned int aiFlags);
    void AddCellForm(TESWorldSpace * apWorldSpace, int aiCellX, int aiCellY, TESForm * apForm, unsigned int aiFormID, unsigned int aiFlags);
    void AddCellForm(TESObjectCELL * apCell, TESForm * apForm, unsigned int aiFormID, unsigned int aiFlags);
    void ConstructForms(TESFile * apFile, BGSConstructedForms * apConstructedForms);
protected:
    BGSConstructCellBlocksMap * pInteriorCells;  // 0x30
    BGSConstructWorldSpacesMap * pWorldSpaces;  // 0x38
    unsigned int iCount;  // 0x40
};

class BGSConstructedForms {
public:
    enum CATEGORY {
        CATEGORY_BASE_OBJECT,
        CATEGORY_CELL_WORLD,
        CATEGORY_REF,
        CATEGORY_COUNT,
    };
    void Clear();
    void AddFormData(ConstructFormData & arFormData);
    bool FindForm(unsigned int apForm) const;
    bool FindForm(TESForm * apForm) const;
    void SetAllocSize(unsigned int aiSize);
protected:
    BSTArray<ConstructFormData, BSTArrayHeapAllocator> FormsArray[3];  // 0x0
};

class BGSConstructFormsInAllFilesMap : public BSTHashMap<TESFile *, BGSConstructFormsInFileMap *, BSTDefaultScatterTable> {
public:
    BGSConstructFormsInAllFilesMap();
    ~BGSConstructFormsInAllFilesMap();
    void Clear();
    void AddForm(TESForm * apForm, unsigned int aiFlags);
    void AddReference(const UnloadedRefData * apUnloadedRefData, unsigned int aiFlags);
    void AddReference(TESWorldSpace * apWorldSpace, int aiCellX, int aiCellY, unsigned int aiRefID, unsigned int aiFlags);
    void AddReference(TESObjectCELL * apParentCell, unsigned int aiRefID, unsigned int aiFlags);
    void ConstructForms(bool abStillLoading);
    static void InitConstructedForm(const ConstructFormData & arFormData, bool abStillLoading);
protected:
    TESFile * GetFileForFormID(unsigned int aiFormID) const;
    BGSConstructedForms ConstructedForms;  // 0x30
    unsigned int iCount;  // 0x78
};
