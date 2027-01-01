#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <string.h>

// @f4 0x140726510
// PackageLocation::PackageLocation   packagelocation.cpp:127
namespace f4m_140726520 {
class TESForm;
class TESObjectREFR;
class TESObjectCELL;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_hNull;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_LOCATION)
enum PACK_INTERRUPT_LOCATION
{
};

// src: PC_PDB_2019 (IAIWorldLocationHandle)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

// src: PC_PDB_2019 (PACK_LOC_FILE)
struct PACK_LOC_FILE
{
    char eLocType;                  // 00
    uint32_t iFormID;               // 04
    uint32_t iRadius;               // 08
    uint32_t uiRefCollectionIndex;  // 0c
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    PackageLocation(PACK_LOC_FILE* apPLFile);
    virtual ~PackageLocation();

    char eLocType;                  // 08
    uint32_t iRad;                  // 0c
    uint32_t uiRefCollectionIndex;  // 10
    union {
        TESForm* pObject;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        uint32_t uiAliasID;
        PACK_INTERRUPT_LOCATION eInterruptLoc;
        uint8_t uiPackDataUID;
    };                              // 18
};

// src: PC_PDB_2019 0x140726520
PackageLocation::PackageLocation(PACK_LOC_FILE* apPLFile)
{
    eLocType = apPLFile->eLocType;
    iRad = apPLFile->iRadius;
    uiRefCollectionIndex = apPLFile->uiRefCollectionIndex;
    switch (eLocType) {
    case 1:
        pCell = (TESObjectCELL*)(uintptr_t)apPLFile->iFormID;
        iRad = 0;
        break;
    case 0:
    case 5:
    case 8:
    case 9:
    case 10:
    case 14:
        uiAliasID = apPLFile->iFormID;
        break;
    case 4:
    case 6:
        pObject = (TESForm*)(uintptr_t)apPLFile->iFormID;
        break;
    case 2:
    case 3:
    case 12:
    case 13:
        pObject = 0;
        break;
    case 11:
        uiPackDataUID = (uint8_t)apPLFile->iFormID;
        break;
    }
}
}   // namespace f4m_140726520

// @f4 0x140726610
// PackageLocation::SetLocType   packagelocation.cpp:664
namespace f4m_140726620 {
class TESForm;
class TESObjectREFR;
class TESObjectCELL;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_hNull;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_LOCATION)
enum PACK_INTERRUPT_LOCATION
{
};

// src: PC_PDB_2019 (IAIWorldLocationHandle)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    void SetLocType(PACK_LOC_TYPE aeType);

    char eLocType;                  // 08
    uint32_t iRad;                  // 0c
    uint32_t uiRefCollectionIndex;  // 10
    union {
        TESForm* pObject;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        uint32_t uiAliasID;
        PACK_INTERRUPT_LOCATION eInterruptLoc;
        uint8_t uiPackDataUID;
    };                              // 18
};

// src: PC_PDB_2019 0x140726620
void PackageLocation::SetLocType(PACK_LOC_TYPE aeType)
{
    if (aeType == eLocType)
        return;
    eLocType = (char)aeType;
    uiRefCollectionIndex = 0;
    switch (eLocType) {
    case 0:
        iRefHandle = 0;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 12:
        pObject = 0;
        break;
    case 1:
    case 13:
        pObject = 0;
        iRad = 0;
        break;
    case 8:
    case 9:
    case 14:
        uiAliasID = (uint32_t)-1;
        break;
    case 10:
        eInterruptLoc = (PACK_INTERRUPT_LOCATION)-1;
        break;
    case 11:
        uiPackDataUID = (uint8_t)-1;
        break;
    }
}
}   // namespace f4m_140726620

// @f4 0x1407266f0
// PackageLocation::GetLocReference   packagelocation.cpp:949
namespace f4m_140726700 {
struct RefObject {
    void** vtable;
    volatile long refCount;
};
struct TESObjectREFR {
    uint8_t base[32];
    RefObject refObject;
};
struct PointerHandle { uint32_t handle; };
struct NiPointerRef { TESObjectREFR* ptr; };
bool BSPointerHandleManagerInterface_GetSmartPointer(const PointerHandle* aHandle, NiPointerRef* aOut);

struct PackageLocation {
    uint8_t base[8];
    char eLocType;
    uint8_t pad[15];
    uint32_t iRefHandle;
    TESObjectREFR* GetLocReference() const;
};
// src: PC_PDB_2019 0x140726700
TESObjectREFR* PackageLocation::GetLocReference() const
{

    TESObjectREFR* p = nullptr;
    if (eLocType == 0) {
        PointerHandle handle = { iRefHandle };
        NiPointerRef spref = { nullptr };
        BSPointerHandleManagerInterface_GetSmartPointer(&handle, &spref);
        p = spref.ptr;
        if (p) {
            RefObject* ro = &p->refObject;
            uint32_t n = (uint32_t)_InterlockedDecrement(&ro->refCount);
            if ((n & 0x3ff) == 0) {
                void** vt = ro->vtable;
                ((void(*)(RefObject*))vt[1])(ro);
            }
        }
    }
    return p;
}
}   // namespace f4m_140726700

// @f4 0x140726840
// PackageLocation::SetLocReference   packagelocation.cpp:967
namespace f4m_140726850 {
uint64_t BSPointerHandleManagerInterface_CreateHandle(uint64_t);

extern uint32_t BSUntypedPointerHandle_hNull;

uint32_t PackageLocation_SetLocReference(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
    if (!(arg2 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
        if (!((value2 & 0x3ff) != 0)) {
            const uint32_t value3 = BSUntypedPointerHandle_hNull;
            *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value3;
            return value3;
        }
        const uint64_t callResult1 = BSPointerHandleManagerInterface_CreateHandle(reinterpret_cast<uintptr_t>(&outputValue1));
        const uint32_t value4 = outputValue1;
        *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value4;
        return value4;
    }
    const uint64_t callResult1 = BSPointerHandleManagerInterface_CreateHandle(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value3;
    return value3;
}
}   // namespace f4m_140726850

// @f4 0x140726950
// PackageLocation::Copy   packagelocation.cpp:1179
namespace f4m_140726960 {
class AIWorldLocationContext;
class IAIWorldLocation;
class TESObjectREFR;
class TESObjectCELL;
class TESForm;
class BGSKeyword;
class PackageLocation;

// src: PDB 1.10.155
enum PACK_LOC_TYPE
{
	PLT_NONE = -1,
	PLT_REFERENCE = 0,
	PLT_CELL = 1,
	PLT_CURRLOC = 2,
	PLT_EDITORLOC = 3,
	PLT_OBJECT = 4,
	PLT_TYPE = 5,
	PLT_LINKEDREF = 6,
	PLT_FIRSTLOC = 7,
	PLT_REF_ALIAS = 8,
	PLT_LOC_ALIAS = 9,
	PLT_INTERRUPT_DATA = 10,
	PLT_PACK_DATA_TARGET = 11,
	PLT_SELF = 12,
	PLT_EDITOR_CELL = 13,
	PLT_REF_COLLECTION = 14
};

// src: PDB 1.10.155
enum PACKAGE_OBJECT_TYPE
{
	POTYPE_NONE = 0
};

// src: PDB 1.10.155
enum PACK_INTERRUPT_LOCATION
{
	PIL_NONE = -1
};

// src: PDB 1.10.155
class IAIWorldLocationHandle
{
public:
	virtual ~IAIWorldLocationHandle();
	virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& aContext) const = 0;
	virtual const PackageLocation* GetAsPackageLocation() const;
	virtual bool IsRefAtLocation(AIWorldLocationContext& aContext, TESObjectREFR* apRef) const = 0;
};

// src: PDB 1.10.155
class PackageLocation : public IAIWorldLocationHandle
{
public:
	void Copy(const PackageLocation* apCopy, bool abNoneOK);
	void SetLocType(PACK_LOC_TYPE aeLocType);
	unsigned int GetRadius() const;
	void SetRadius(unsigned int aiRad);
	unsigned int GetLocRefHandle() const;
	TESObjectCELL* GetLocCell() const;
	TESForm* GetLocObject() const;
	PACKAGE_OBJECT_TYPE GetLocObjectType() const;
	BGSKeyword* GetLocLinkedRefKeyword() const;
	void SetLocRefHandle(unsigned int aiRefHandle);
	void SetLocCell(TESObjectCELL* apCell);
	void SetLocObject(TESForm* apObject);
	void SetLocObjectType(PACKAGE_OBJECT_TYPE aeObjType);
	void SetLocLinkedRefKeyword(BGSKeyword* apKeyword);

	char eLocType;
	unsigned int iRad;
	unsigned int uiRefCollectionIndex;
	union
	{
		TESForm* pObject;
		PACKAGE_OBJECT_TYPE eObjType;
		unsigned int iRefHandle;
		TESObjectCELL* pCell;
		TESForm* pLocForm;
		unsigned int uiAliasID;
		PACK_INTERRUPT_LOCATION eInterruptLoc;
		unsigned char uiPackDataUID;
	};
};

extern unsigned int BSUntypedPointerHandle_hNull;

unsigned int PackageLocation::GetRadius() const
{
	switch (eLocType)
	{
	case PLT_NONE:
	case PLT_CELL:
	case PLT_EDITOR_CELL:
		return 0;
	default:
		return iRad;
	}
}

void PackageLocation::SetRadius(unsigned int aiRad)
{
	switch (eLocType)
	{
	case PLT_NONE:
	case PLT_CELL:
	case PLT_EDITOR_CELL:
		break;
	default:
		iRad = aiRad;
		break;
	}
}

unsigned int PackageLocation::GetLocRefHandle() const
{
	if (eLocType == PLT_REFERENCE)
		return iRefHandle;
	return BSUntypedPointerHandle_hNull;
}

TESObjectCELL* PackageLocation::GetLocCell() const
{
	return eLocType == PLT_CELL ? pCell : nullptr;
}

TESForm* PackageLocation::GetLocObject() const
{
	return eLocType == PLT_OBJECT ? pObject : nullptr;
}

PACKAGE_OBJECT_TYPE PackageLocation::GetLocObjectType() const
{
	return eLocType == PLT_TYPE ? eObjType : POTYPE_NONE;
}

BGSKeyword* PackageLocation::GetLocLinkedRefKeyword() const
{
	return eLocType == PLT_LINKEDREF ? (BGSKeyword*)pLocForm : nullptr;
}

void PackageLocation::SetLocRefHandle(unsigned int aiRefHandle)
{
	eLocType = PLT_REFERENCE;
	iRefHandle = aiRefHandle;
}

void PackageLocation::SetLocCell(TESObjectCELL* apCell)
{
	eLocType = PLT_CELL;
	pCell = apCell;
}

void PackageLocation::SetLocObject(TESForm* apObject)
{
	eLocType = PLT_OBJECT;
	pObject = apObject;
}

void PackageLocation::SetLocObjectType(PACKAGE_OBJECT_TYPE aeObjType)
{
	eLocType = PLT_TYPE;
	eObjType = aeObjType;
}

void PackageLocation::SetLocLinkedRefKeyword(BGSKeyword* apKeyword)
{
	if (eLocType == PLT_LINKEDREF)
		pLocForm = (TESForm*)apKeyword;
}

// src: PC_PDB_2019 0x140726960
void PackageLocation::Copy(const PackageLocation* apCopy, bool abNoneOK)
{
	if (apCopy != nullptr && (abNoneOK || apCopy->eLocType != PLT_NONE))
	{
		SetLocType((PACK_LOC_TYPE)apCopy->eLocType);
		uiRefCollectionIndex = apCopy->uiRefCollectionIndex;
		switch (eLocType)
		{
		case PLT_REFERENCE:
		{
			SetRadius(apCopy->GetRadius());
			unsigned int refHandle = BSUntypedPointerHandle_hNull;
			if (apCopy->eLocType == PLT_REFERENCE)
				refHandle = apCopy->iRefHandle;
			SetLocRefHandle(refHandle);
			break;
		}
		case PLT_CELL:
			SetLocCell(apCopy->GetLocCell());
			break;
		case PLT_OBJECT:
			SetRadius(apCopy->GetRadius());
			SetLocObject(apCopy->GetLocObject());
			break;
		case PLT_TYPE:
			SetRadius(apCopy->GetRadius());
			SetLocObjectType(apCopy->GetLocObjectType());
			break;
		case PLT_LINKEDREF:
			SetLocLinkedRefKeyword(apCopy->GetLocLinkedRefKeyword());
		case PLT_CURRLOC:
		case PLT_EDITORLOC:
		case PLT_FIRSTLOC:
		case PLT_SELF:
			SetRadius(apCopy->GetRadius());
			break;
		case PLT_REF_ALIAS:
		case PLT_LOC_ALIAS:
		case PLT_INTERRUPT_DATA:
		case PLT_REF_COLLECTION:
			iRefHandle = apCopy->iRefHandle;
			SetRadius(apCopy->GetRadius());
			break;
		case PLT_PACK_DATA_TARGET:
			uiPackDataUID = apCopy->uiPackDataUID;
			SetRadius(apCopy->GetRadius());
			break;
		case PLT_EDITOR_CELL:
			pCell = nullptr;
			break;
		}
	}
}
}   // namespace f4m_140726960

// @f4 0x140726b60
// PackageLocation::Compare   packagelocation.cpp:1242
namespace f4m_140726b70 {
class TESForm;
class TESObjectREFR;
class TESObjectCELL;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_hNull;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_LOCATION)
enum PACK_INTERRUPT_LOCATION
{
};

// src: PC_PDB_2019 (IAIWorldLocationHandle)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    bool Compare(PackageLocation* apCompare);

    PACKAGE_OBJECT_TYPE GetLocObjectType() const { return eLocType == 5 ? eObjType : (PACKAGE_OBJECT_TYPE)0; }
    // src: reasoned name (cell location accessor, type 1)
    TESObjectCELL* GetLocCell() const { return eLocType == 1 ? pCell : 0; }
    // src: reasoned name (object location accessor, type 4)
    TESForm* GetLocObject() const { return eLocType == 4 ? pObject : 0; }
    // src: reasoned name (interrupt location accessor, type 10)
    PACK_INTERRUPT_LOCATION GetLocInterrupt() const { return eLocType == 10 ? eInterruptLoc : (PACK_INTERRUPT_LOCATION)-1; }
    // src: reasoned name (package data location accessor, type 11)
    uint8_t GetLocPackDataUID() const { return eLocType == 11 ? uiPackDataUID : (uint8_t)-1; }
    // src: reasoned name (location form accessor, type 6)
    TESForm* GetLocForm() const { return eLocType == 6 ? pLocForm : 0; }

private:
    uint32_t GetRadius() const
    {
        switch (eLocType) {
        case -1:
        case 1:
        case 13:
            return 0;
        }
        return iRad;
    }

    // src: reasoned name (reference handle of a near-reference location, type 0)
    BSPointerHandle<TESObjectREFR> GetLocReferenceHandle() const
    {
        BSPointerHandle<TESObjectREFR> handle;
        if (eLocType == 0)
            handle.m_handle.m_handle = iRefHandle;
        return handle;
    }

public:
    char eLocType;                  // 08
    uint32_t iRad;                  // 0c
    uint32_t uiRefCollectionIndex;  // 10
    union {
        TESForm* pObject;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        uint32_t uiAliasID;
        PACK_INTERRUPT_LOCATION eInterruptLoc;
        uint8_t uiPackDataUID;
    };                              // 18
};

// src: PC_PDB_2019 0x140726b70
bool PackageLocation::Compare(PackageLocation* apCompare)
{
    if (!apCompare)
        return true;
    if (eLocType != apCompare->eLocType)
        return true;
    if (GetRadius() != apCompare->GetRadius())
        return true;
    if (GetLocReferenceHandle() != apCompare->GetLocReferenceHandle())
        return true;
    if (GetLocCell() != apCompare->GetLocCell())
        return true;
    if (GetLocObject() != apCompare->GetLocObject())
        return true;
    if (GetLocObjectType() != apCompare->GetLocObjectType())
        return true;
    if (eLocType == 8 || eLocType == 9 || eLocType == 14) {
        if (uiAliasID != apCompare->uiAliasID)
            return true;
        if (eLocType == 14 && uiRefCollectionIndex != apCompare->uiRefCollectionIndex)
            return true;
    }
    if (GetLocInterrupt() != apCompare->GetLocInterrupt())
        return true;
    if (GetLocPackDataUID() != apCompare->GetLocPackDataUID())
        return true;
    if (GetLocForm() != apCompare->GetLocForm())
        return true;
    return false;
}
}   // namespace f4m_140726b70

// @f4 0x140726d00
// PackageLocation::InitItem   packagelocation.cpp:1341
namespace f4m_140726d10 {
class TESFile;

class TESForm // src: RTTI
{
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void UnknownVirtual07();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void UnknownVirtual13();
    virtual void UnknownVirtual14();
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual29();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual31();
    virtual void UnknownVirtual32();
    virtual void UnknownVirtual33();
    virtual void UnknownVirtual34();
    virtual void UnknownVirtual35();
    virtual void UnknownVirtual36();
    virtual void UnknownVirtual37();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual39();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual41();
    virtual void UnknownVirtual42();
    virtual void UnknownVirtual43();
    virtual void UnknownVirtual44();
    virtual void UnknownVirtual45();
    virtual void UnknownVirtual46();
    virtual void UnknownVirtual47();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual49();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual51();
    virtual void UnknownVirtual52();
    virtual void UnknownVirtual53();
    virtual void UnknownVirtual54();
    virtual void UnknownVirtual55();
    virtual void UnknownVirtual56();
    virtual void ReportUnresolvedReference(); // src: reasoned name from failed form resolution

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    enum FormType : uint8_t
    {
        kPackage = 0x52
    };

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class TESObjectCELL : public TESForm // src: RTTI
{
};

class TESObjectREFR : public TESForm // src: RTTI
{
};

struct ObjectRefHandle // src: reasoned name from reference-to-handle conversion
{
    uint32_t value;
};

class PackageLocation // src: RTTI
{
public:
    virtual void Destroy();

    enum Type : int8_t
    {
        kNearReference = 0,
        kInCell = 1,
        kObjectID = 4,
        kObjectType = 5,
        kLinkedReference = 6,
        kReferenceAlias = 8,
        kLocationAlias = 9,
        kPackageData = 10
    };

    void ResolveLocationForms(TESForm* owner);

private:
    Type type;
    uint32_t radius;
    uint64_t locationFlags;
    union
    {
        uint32_t formID;
        TESForm* form;
        ObjectRefHandle reference;
    } location;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);
ObjectRefHandle& BSPointerHandleManagerInterface_GetHandle(ObjectRefHandle& handle, TESObjectREFR* reference);
void TESPackage_QInterruptOverrideType(TESForm* owner);
extern ObjectRefHandle BSUntypedPointerHandle_hNull;

// src: reasoned name from resolving serialized location form IDs
void PackageLocation::ResolveLocationForms(TESForm* owner)
{
    const uint8_t locationType = static_cast<uint8_t>(type);
    if (locationType == kObjectType || locationType == kReferenceAlias ||
        locationType == kLocationAlias || locationType == 11 ||
        locationType == 13 || locationType == 14)
        return;

    uint32_t formID = location.formID;
    TESForm::AddCompileIndex(formID, owner->GetFile(-1));

    switch (type)
    {
        case kNearReference:
        {
            TESObjectREFR* reference = dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(formID));
            if (reference)
            {
                ObjectRefHandle handle;
                const ObjectRefHandle& referenceHandle = BSPointerHandleManagerInterface_GetHandle(handle, reference);
                type = kNearReference;
                location.reference = referenceHandle;
            }
            else
            {
                owner->ReportUnresolvedReference();
                const ObjectRefHandle invalidReference = BSUntypedPointerHandle_hNull;
                type = kNearReference;
                location.reference = invalidReference;
            }
            return;
        }
        case kInCell:
        {
            TESObjectCELL* cell = dynamic_cast<TESObjectCELL*>(TESForm_GetFormByNumericID(formID));
            if (cell)
            {
                type = kInCell;
                location.form = cell;
            }
            else
            {
                owner->ReportUnresolvedReference();
                type = kInCell;
                location.form = nullptr;
            }
            return;
        }
        case kObjectID:
        {
            TESForm* form = TESForm_GetFormByNumericID(formID);
            if (form)
            {
                type = kObjectID;
                location.form = form;
            }
            else
            {
                owner->ReportUnresolvedReference();
                type = kObjectID;
                location.form = nullptr;
            }
            return;
        }
        case kLinkedReference:
            if (formID)
            {
                formID = location.formID;
                if (formID && owner)
                {
                    TESForm::AddCompileIndex(formID, owner->GetFile(-1));
                    location.form = TESForm_GetFormByNumericID(formID);
                }
            }
            return;
        case kPackageData:
            if (owner->formType == TESForm::kPackage)
                TESPackage_QInterruptOverrideType(owner);
            return;
    }
}
}   // namespace f4m_140726d10

// @f4 0x140726f20
// PackageLocation::GetIsValidLocation   packagelocation.cpp:2796
namespace f4m_140726f30 {
class TESForm;
class TESObjectREFR;
class TESObjectCELL;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_hNull;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};


// src: symbol map (NiPointer<TESObjectREFR>); stand-in without destructor, released by hand as in the original
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (HandleManager)
class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    void* SourceFiles;          // 08
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint16_t sInGameFormFlags;  // 18
    uint8_t cFormType;          // 1a
};

class TESObjectREFR : public TESForm
{
public:
    BSHandleRefObject handleRefObject;  // 20
};

class TESObjectCELL : public TESForm
{
};

class TESFaction : public TESForm
{
};

class BGSListForm : public TESForm
{
public:
    int GetItemIndex(const TESForm* apForm) const;
};

class TESActorBaseData
{
public:
    char GetFactionRank(const TESFaction* apFaction, bool abPlayer) const;
};

class TESNPC : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
    TESActorBaseData actorData;     // 68
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_LOCATION)
enum PACK_INTERRUPT_LOCATION
{
};

// src: PC_PDB_2019 (IAIWorldLocationHandle)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    bool GetIsValidLocation(TESForm* apForm) const;

    // src: reasoned name (cell location accessor, type 1)
    TESObjectCELL* GetLocCell() const { return eLocType == 1 ? pCell : 0; }
    // src: reasoned name (object location accessor, type 4)
    TESForm* GetLocObject() const { return eLocType == 4 ? pObject : 0; }

    // src: reasoned name (reference handle of a near-reference location, type 0)
    BSPointerHandle<TESObjectREFR> GetLocReferenceHandle() const
    {
        BSPointerHandle<TESObjectREFR> handle;
        if (eLocType == 0)
            handle.m_handle.m_handle = iRefHandle;
        return handle;
    }

    char eLocType;                  // 08
    uint32_t iRad;                  // 0c
    uint32_t uiRefCollectionIndex;  // 10
    union {
        TESForm* pObject;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        uint32_t uiAliasID;
        PACK_INTERRUPT_LOCATION eInterruptLoc;
        uint8_t uiPackDataUID;
    };                              // 18
};

// src: PC_PDB_2019 0x140726f30
bool PackageLocation::GetIsValidLocation(TESForm* apForm) const
{
    bool result = false;
    if (apForm) {
        switch (eLocType) {
        case 1:
            if (apForm->cFormType == 0x3f && apForm == GetLocCell())
                result = true;
            break;
        case 0:
            if (apForm->cFormType == 0x40) {
                const BSPointerHandle<TESObjectREFR> handle = GetLocReferenceHandle();
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
                result = apForm == spref.m_pObject;
                TESObjectREFR* ref = spref.m_pObject;
                if (ref)
                    ref->handleRefObject.DecRefHandle();
            }
            break;
        case 4: {
            TESForm* object = GetLocObject();
            if (object) {
                if (object == apForm)
                    result = true;
                else if (object->cFormType == 0x5e)     // list form: it may hold the form itself
                    result = static_cast<BGSListForm*>(object)->GetItemIndex(apForm) >= 0;
                else if (object->cFormType == 0xe      // faction: the actor may be a member
                         && apForm->cFormType == 0x2d)
                    result = static_cast<TESNPC*>(apForm)->actorData.GetFactionRank(static_cast<TESFaction*>(object), false) > -1;
            }
            break;
        }
        case 5:
            if (apForm->cFormType == 5)
                result = true;
            break;
        case 3:
            result = true;
            break;
        case 6:
            result = true;
            break;
        case 12:
            result = true;
            break;
        case 13:
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140726f30

// @f4 0x1407270c0
// PackageLocation::GetAsInteriorCell   packagelocation.cpp:2772
namespace f4m_1407270d0 {
class TESObjectCELL {
public:
    enum { kInterior = 1 };

    char unknown00[0x40];
    unsigned char cellFlags;
};

class Actor {
public:
    TESObjectCELL* GetEditorLocationInteriorCell();
};

enum PACK_LOC_TYPE : signed char {
    kInCell = 1,
    kEditorLocation = 13
};

class PackageLocation {
public:
    TESObjectCELL* GetAsInteriorCell(Actor& actor) const;

private:
    char unknown00[0x08];
    PACK_LOC_TYPE locationType;
    char unknown09[0x0F];
    TESObjectCELL* cell;
};

// src: PC_PDB_2019 0x1407270d0
TESObjectCELL* PackageLocation::GetAsInteriorCell(Actor& actor) const {
    TESObjectCELL* result = 0;
    switch (locationType) {
    case kInCell:
        if (cell) {
            result = (cell->cellFlags & TESObjectCELL::kInterior) != 0 ? cell : 0;
        }
        break;
    case kEditorLocation:
        return actor.GetEditorLocationInteriorCell();
    }
    return result;
}
}   // namespace f4m_1407270d0

// @f4 0x140728180
// PackageLocation::GetRunningPackageLocReference   packagelocation.cpp:888
namespace f4m_140728190 {
class HandleManager;
class BGSKeyword;
class BGSLocation;
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) const;   // src: PC_PDB_2019 0x140481000

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetGenericLocation() const;   // src: PC_PDB_2019 0x140e2b870
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by its handle and holds it: the lookup adds a reference to an object it
// finds, and the holder drops that reference when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const BSPointerHandle<T>& handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
// src: modding-community facts (the values, named after the editor's list of package location types)
enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_REFERENCE = 0,
    PACK_LOC_IN_CELL = 1,
    PACK_LOC_NEAR_PACKAGE_START = 2,
    PACK_LOC_NEAR_EDITOR_LOCATION = 3,
    PACK_LOC_OBJECT_ID = 4,
    PACK_LOC_OBJECT_TYPE = 5,
    PACK_LOC_NEAR_LINKED_REFERENCE = 6,
    PACK_LOC_AT_PACKAGE_LOCATION = 7,
    PACK_LOC_ALIAS_REFERENCE = 8,
    PACK_LOC_ALIAS_LOCATION = 9,
    PACK_LOC_TARGET = 10,
    PACK_LOC_TARGET_LOCATION = 11,
    PACK_LOC_NEAR_SELF = 12,
    PACK_LOC_NEAR_EDITOR_LOCATION_CELL = 13,
    PACK_LOC_ALIAS_REF_COLLECTION = 14
};

// src: reasoned name (the handle that stands for no reference, kept by the game as a data object of its own)
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 (PackageLocation, 0x20 bytes; its IAIWorldLocationHandle base, which owns the virtual table
// pointer, is folded in)
class PackageLocation
{
public:
    virtual ~PackageLocation();   // src: PC_PDB_2019 0x1407265f0

    TESObjectREFR* GetRunningPackageLocReference(Actor* apActor);

    // src: reasoned name (the handle a location of the near-reference type keeps; a location of any other type
    // keeps something else in that place and gives the handle that stands for no reference)
    BSPointerHandle<TESObjectREFR> GetLocRefHandle() const
    {
        BSPointerHandle<TESObjectREFR> hRef(BSUntypedPointerHandle_hNull);
        if (eLocType == PACK_LOC_NEAR_REFERENCE)
            hRef.m_handle.m_handle = iRefHandle;
        return hRef;
    }

    // src: PC_PDB_2019 (the members; what is kept at 18 depends on the location type)
    char eLocType;                      // 08  a PACK_LOC_TYPE value
    uint32_t iRad;                      // 0c
    uint32_t uiRefCollectionIndex;      // 10
    union
    {
        TESForm* pObject;               // 18
        uint32_t iRefHandle;            // 18
    };
};

// src: PC_PDB_2019 0x140728190
TESObjectREFR* PackageLocation::GetRunningPackageLocReference(Actor* apActor)
{
    TESObjectREFR* pRef = 0;
    // Q14: the near-package-start type is tested by itself and the switch stands in the first branch. With the
    // package-start branch first the function compiles to different code, 8 bytes shorter (that branch then
    // stands at the top with a return of its own); as a case of the switch it is 12 or 16 bytes shorter (the
    // type is then not compared by itself ahead of the switch).
    if (eLocType != PACK_LOC_NEAR_PACKAGE_START) {
        // Q14: the cases stand in the order of the compiled code; in ascending order of the location type the
        // function compiles to different code, 4 bytes shorter.
        switch (eLocType) {
        case PACK_LOC_NEAR_REFERENCE: {
            // The reference the location names. The reference the lookup added is dropped again before the
            // pointer is returned.
            BSScopedHandleRef<TESObjectREFR> spref(GetLocRefHandle());
            pRef = spref;
            break;
        }
        case PACK_LOC_NEAR_LINKED_REFERENCE:
            // The linked reference of the actor; it is asked for a second time once it is known to exist.
            if (apActor && apActor->GetLinkedRef(0))
                pRef = apActor->GetLinkedRef(0);
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION:
        case PACK_LOC_NEAR_EDITOR_LOCATION_CELL:
            // The actor itself, when there is one.
            if (apActor)
                pRef = apActor;
            break;
        case PACK_LOC_NEAR_SELF:
            // The actor itself, null or not.
            pRef = apActor;
            break;
        case PACK_LOC_OBJECT_ID:
        case PACK_LOC_OBJECT_TYPE: {
            // The object the process of the actor picked as the location, else the actor itself.
            BSScopedHandleRef<TESObjectREFR> spref(apActor->pCurrentProcess->GetGenericLocation());
            if (spref)
                pRef = spref;
            else
                pRef = apActor;
            break;
        }
        }
    } else {
        // Near the package start: the actor itself, when there is one.
        if (apActor)
            pRef = apActor;
    }
    return pRef;
}
}   // namespace f4m_140728190

// @f4 0x1407286b0
// PackageLocation::SaveGame   packagelocation.cpp:2867
namespace f4m_1407286c0 {
// A save-game buffer: its bytes at +0x08, capacity at +0x10 and used size at +0x14.
struct TargetSaveBuffer {
    void* unk00;        // 00
    uint8_t* data;      // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

// A packed target: its kind at +0x08, a value at +0x0C, a second value at +0x10 and the kind's data at +0x18.
struct SavedTarget {
    char unk00[0x08];       // 00
    int8_t kind;            // 08
    char unk09[0x03];       // 09
    uint32_t value;         // 0C
    uint32_t extra;         // 10
    char unk14[0x04];       // 14
    union {
        uint32_t number;    // kinds 0, 5, 8, 9, 10, 14
        void* form;         // kinds 1-4, 13
        uint8_t byte;       // kind 11
    };                      // 18
};

void BGSSaveGameBuffer_ExpandBuffer(TargetSaveBuffer* buffer, uint32_t size);                                         // grows the buffer
void BGSSaveGameBuffer_SaveFormID(TargetSaveBuffer* buffer, uint32_t* handle, uint32_t unk);                        // writes a reference handle
void BGSSaveGameBuffer_SaveFormID_2(TargetSaveBuffer* buffer, void* form, uint32_t unk);                              // writes a form
void BGSSaveGameBuffer_SaveDataEndian(TargetSaveBuffer* buffer, const void* data, uint32_t size, uint32_t count, uint32_t unk);  // writes raw data

// Appends a value to a save buffer.
template <class T>
__forceinline void TargetSaveWrite(TargetSaveBuffer* buffer, T value)
{
    const uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: reasoned name (saves a packed target; the real name is not known yet).
// Writes the kind and value, then the kind's data: a reference handle (kind 0), a form (kinds 1-4, 13), four raw bytes
// (kinds 5, 10), a number (kinds 8, 9), a number and the second value (kind 14) or a byte (kind 11).
void PackageLocation_SaveGame(SavedTarget* target, TargetSaveBuffer* buffer)
{
    TargetSaveWrite(buffer, static_cast<uint8_t>(target->kind));
    TargetSaveWrite(buffer, target->value);
    switch (target->kind) {
    case 0: {
        uint32_t handle = target->number;
        BGSSaveGameBuffer_SaveFormID(buffer, &handle, 0);
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4:
    case 13:
        BGSSaveGameBuffer_SaveFormID_2(buffer, target->form, 0);
        break;
    case 5:
    case 10:
        BGSSaveGameBuffer_SaveDataEndian(buffer, &target->number, 4, 4, 0);
        break;
    case 8:
    case 9:
        TargetSaveWrite(buffer, target->number);
        break;
    case 14:
        TargetSaveWrite(buffer, target->number);
        TargetSaveWrite(buffer, target->extra);
        break;
    case 11:
        TargetSaveWrite(buffer, target->byte);
        break;
    }
}
}   // namespace f4m_1407286c0

// @f4 0x140728850
// PackageLocation::LoadGame   packagelocation.cpp:2922
namespace f4m_140728860 {
class L8860Loader;

// A form as this fixup reads it: its type at +0x1A; slot 51 (vtable offset 0x198) gives its reference.
class BF40Form {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void* GetReference();  // 51

    char unk08[0x12];        // 08
    uint8_t formType;        // 1A
};

// A typed value loaded from a save: its type at +0x08, a value at +0x0C and its payload at +0x10/+0x18.
struct L8860Value {
    char unk00[0x08];        // 00
    int8_t type;             // 08
    char unk09[0x03];        // 09
    uint32_t unk0C;          // 0C
    uint32_t extra;          // 10
    char unk14[0x04];        // 14
    union {
        uint32_t handle;     // 18 (type 0)
        void* form;          // 18 (types 1-4 and 13)
        uint32_t number;     // 18 (types 5, 8-10, 14)
        uint8_t byte;        // 18 (type 11)
    };
};

void BGSLoadGameBuffer_LoadDataEndian(L8860Loader* loader, void* value, uint32_t size, uint32_t count);  // reads raw values
void BGSLoadGameBuffer_LoadFormID(L8860Loader* loader, uint32_t* handle);                           // reads a reference handle
void BGSLoadGameBuffer_LoadFormID_2(L8860Loader* loader, uint32_t* formID);                           // reads a form id
BF40Form* TESForm_GetFormByNumericID(uint32_t formID);                             // looks a form up

// src: reasoned name (loads a typed value; the real name is not known yet).
// Reads the value's type and header, then its payload as the type asks: a reference handle, a form (by id), a
// number, two numbers or a byte.
void PackageLocation_LoadGame(L8860Value* value, L8860Loader* loader)
{
    BGSLoadGameBuffer_LoadDataEndian(loader, &value->type, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(loader, &value->unk0C, 4, 4);
    switch (value->type) {
    case 0: {
        uint32_t handle = 0;
        BGSLoadGameBuffer_LoadFormID(loader, &handle);
        value->handle = handle;
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4:
    case 13: {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID_2(loader, &formID);
        value->form = TESForm_GetFormByNumericID(formID);
        break;
    }
    case 5:
    case 8:
    case 9:
    case 10:
        BGSLoadGameBuffer_LoadDataEndian(loader, &value->number, 4, 4);
        break;
    case 14:
        BGSLoadGameBuffer_LoadDataEndian(loader, &value->number, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(loader, &value->extra, 4, 4);
        break;
    case 11:
        BGSLoadGameBuffer_LoadDataEndian(loader, &value->byte, 1, 1);
        break;
    }
}
}   // namespace f4m_140728860

// @f4 0x142a63250
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a63260 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a63260

// @f4 0x142a63260
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a63270 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a63270

// @f4 0x142a63270
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationInteriorCell,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a63280 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void destroy_TypeName();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName);
    return atexit_f(destroy_TypeName);
}
}   // namespace f4m_142a63280

// @f4 0x142a63290
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a632a0 {
// Static initializer: constructs the global at BGSTypedItem_TypeName_2 and registers its teardown to run at exit.

struct GlobalObject
{
	void BSFixedString_ctor();

	uint64_t unk00;  // 00
};

extern GlobalObject BGSTypedItem_TypeName_2;

void destroy_TypeName_2();
int atexit_f(void (*a_func)());

void init_TypeName_2()
{
	BGSTypedItem_TypeName_2.BSFixedString_ctor();
	atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a632a0

// @f4 0x142a632b0
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a632c0 {
// Registers one factory with the runtime, then hands its teardown record to the
// exit table. Both records are process-wide globals.
void BSFixedString_ctor(void* factory);
void atexit_f(void* teardown);

extern unsigned char BGSTypedItem_TypeName_3[];
extern unsigned char destroy_TypeName_3[];

// src: reasoned name (dynamic initializer that registers a factory object and
// its process-exit teardown record)
void RegisterFactoryAndTeardown()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a632c0

// @f4 0x142a632d0
// `dynamic initializer for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''   bgstypeditem.h:57
namespace f4m_142a632e0 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_4;
void BSFixedString_ctor(GlobalObject* object);
void destroy_TypeName_4();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_TypeName_3()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_4);
    return atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a632e0

// @f4 0x142bbce00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbce10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbce10

// @f4 0x142bbce10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbce20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbce20

// @f4 0x142bbce20
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationInteriorCell,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbce30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bbce30

// @f4 0x142bbce30
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbce40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bbce40

// @f4 0x142bbce40
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbce50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bbce50

// @f4 0x142bbce50
// `dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName''
namespace f4m_142bbce60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bbce60
