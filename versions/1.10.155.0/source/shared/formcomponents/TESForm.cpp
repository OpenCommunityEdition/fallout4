#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "TESForm.h"
#include <stdlib.h>
#include "BSFixedString.h"
#include <windows.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x140151ae0
// IFormFactory::~IFormFactory   tesform.cpp:386
namespace f4m_140151af0 {
// Object whose vtable is installed here (src: RTTI IFormFactory).
struct IFormFactory {
    const void* const* vtable;
};

// vtable of IFormFactory (src: RTTI .?AVIFormFactory@@)
extern const void* const DAT_142c4d018[];

// src: RTTI (constructor of IFormFactory with nothing to do but install its vtable)
void ConstructIFormFactory(IFormFactory* object)
{
    object->vtable = DAT_142c4d018;
}
}   // namespace f4m_140151af0

// @f4 0x140151b00
// IFormFactory::GetObjectName   tesform.cpp:449
namespace f4m_140151b10 {
// IFormFactory, virtual function slot 4 (RTTI). Not implemented in this
// build: returns 0.
class IFormFactory
{
public:
    virtual int IFormFactory_GetObjectName();
};

int IFormFactory::IFormFactory_GetObjectName()
{
    return 0;
}
}   // namespace f4m_140151b10

// @f4 0x140151b10
// IFormFactory::GetObjectType   tesform.cpp:454
namespace f4m_140151b20 {
// Number of bytes in this record's serialised form.
uint32_t IFormFactory_GetObjectType()
{
    return 0x7e;
}
}   // namespace f4m_140151b20

// @f4 0x140151b20
// IFormFactory::GetObjectCategory   tesform.cpp:459
namespace f4m_140151b30 {
// Returns the constant slot count 9.
int IFormFactory_GetObjectCategory()
{
    return 9;
}
}   // namespace f4m_140151b30

// @f4 0x140151b30
// IFormFactory::GetPropertyBridge   tesform.cpp:464
namespace f4m_140151b40 {
// IFormFactory virtual slot 7 (src: RTTI): null stub that returns zero.
int IFormFactory_GetPropertyBridge()
{
    return 0;
}
}   // namespace f4m_140151b40

// @f4 0x140151b40
// IFormFactory::IFactoryVisitor::~IFactoryVisitor   tesform.cpp:387
namespace f4m_140151b50 {
// Object whose vtable is installed here (src: RTTI IFormFactory::IFactoryVisitor).
struct IFormFactory_IFactoryVisitor {
    const void* const* vtable;
};

// vtable of IFormFactory::IFactoryVisitor (src: RTTI .?AVIFactoryVisitor@IFormFactory@@)
extern const void* const DAT_142c59740[];

// src: RTTI (constructor of IFormFactory::IFactoryVisitor with nothing to do but install its vtable)
void ConstructIFormFactory_IFactoryVisitor(IFormFactory_IFactoryVisitor* object)
{
    object->vtable = DAT_142c59740;
}
}   // namespace f4m_140151b50

// @f4 0x140151b60
// IFormFactory::GetFormFactory   tesform.cpp:390
namespace f4m_140151b70 {
extern "C" void* memset_f(void* dest, int value, size_t count);
extern "C" char DAT_1458d36c3;
extern "C" uint64_t DAT_1458d3bf0[];

extern "C" uint64_t IFormFactory_GetFormFactory(uint8_t index)
{
    if (DAT_1458d36c3 == 0) {
        memset_f(DAT_1458d3bf0, 0, 0x4F8);
        DAT_1458d36c3 = 1;
    }
    if (index < 0x9F) {
        return DAT_1458d3bf0[index];
    }
    return 0;
}
}   // namespace f4m_140151b70

// @f4 0x140151bc0
// IFormFactory::RegisterFormFactory   tesform.cpp:401
namespace f4m_140151bd0 {
extern "C" void* memset_f(void* dest, int value, size_t count);
extern "C" uint8_t DAT_1458d36c3;
extern "C" uint8_t DAT_1458d3bf0;

extern "C" void IFormFactory_RegisterFormFactory(uint8_t index, void* value)
{
    if (DAT_1458d36c3 == 0) {
        memset_f(&DAT_1458d3bf0, 0, 0x4F8);
        DAT_1458d36c3 = 1;
    }
    if (index < 0x9F) {
        reinterpret_cast<void**>(&DAT_1458d3bf0)[index] = value;
    }
}
}   // namespace f4m_140151bd0

// @f4 0x140151c20
// IFormFactory::UnregisterFormFactory   tesform.cpp:410
namespace f4m_140151c30 {
extern bool DAT_1458d36c3;              // the table has been cleared once
extern void* DAT_1458d3bf0[0x9F];       // one entry per form type

// Clears the entry for the form type, clearing the whole table on first use.
void IFormFactory_UnregisterFormFactory(uint8_t formType)
{
    if (!DAT_1458d36c3)
    {
        memset(DAT_1458d3bf0, 0, sizeof(DAT_1458d3bf0));
        DAT_1458d36c3 = true;
    }
    if (formType < 0x9F)
        DAT_1458d3bf0[formType] = 0;
}
}   // namespace f4m_140151c30

// @f4 0x140151c80
// IFormFactory::VisitFormFactories   tesform.cpp:415
namespace f4m_140151c90 {
class DispatchInterface140151c90_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint8_t DAT_1458d36c3;
extern unsigned char DAT_1458d3bf0[];

void IFormFactory_VisitFormFactories(uint64_t arg1)
{
    const uint8_t value61 = DAT_1458d36c3;
    if (value61 == 0) {
        return;
    } else {
        uint64_t loopValue1 = static_cast<uint64_t>(1);
        uint32_t loopValue2 = 0;
        uint64_t loopValue3 = reinterpret_cast<uintptr_t>(DAT_1458d3bf0);
        for (;;) {
            if (static_cast<uint32_t>(loopValue1) != 1) {
                return;
            } else {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(loopValue3);
                if (!(value531 == 0)) {
                    const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1);
                    loopValue1 = value611;
                    const uint64_t callResult671 = reinterpret_cast<DispatchInterface140151c90_43*>(arg1)->Invoke(value531);
                    loopValue1 = callResult671;
                }
                loopValue2 = (loopValue2 + 1);
                loopValue3 = (loopValue3 + 8);
                if (loopValue2 < 0x9f) {
                    continue;
                } else {
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_140151c90

// @f4 0x140151cf0
// IFormFactory::VisitObjectFactories   tesform.cpp:431
namespace f4m_140151d00 {
// IFactoryVisitor vtable: VisitFactory is the second slot.
struct IFactoryVisitorVtbl
{
    void (*destructor)(void* visitor);
    int (*VisitFactory)(void* visitor, const void* factory);
};

struct ObjectFactoryVisitor
{
    const IFactoryVisitorVtbl* vftable;
    void* visitor;
};

extern const unsigned char DAT_142c59a20[];
extern unsigned char DAT_1458d36c3;
extern const void* DAT_1458d3bf0[];

// IFormFactory_VisitObjectFactories - IFormFactory::VisitObjectFactories  // src: PDB 1.10.155
void IFormFactory_VisitObjectFactories(void* arVisitor)
{
    const IFactoryVisitorVtbl* vtable = (const IFactoryVisitorVtbl*)DAT_142c59a20;
    ObjectFactoryVisitor kvisitor;
    kvisitor.visitor = arVisitor;
    kvisitor.vftable = vtable;

    if (DAT_1458d36c3)
    {
        int result = 1;
        const void** factory = DAT_1458d3bf0;
        for (unsigned int index = 0; index < 0x9F; ++index)
        {
            if (result != 1)
                break;
            const void* current = *factory;
            if (current != nullptr)
            {
                result = vtable->VisitFactory(&kvisitor, current);
                vtable = kvisitor.vftable;
            }
            ++factory;
        }
    }
}
}   // namespace f4m_140151d00

// @f4 0x140151d70
// IFormFactory::FindObjectTypeFactory   tesform.cpp:437
namespace f4m_140151d80 {
// The visitor walked over the registered object types.  src: RTTI
// (??_7ObjectTypeFinder@?A0x19cde8d0@@6B@)
struct ObjectTypeFinder {
    struct Vtable {
        void* slot0;                                                    // 0x00
        int32_t (*visit)(ObjectTypeFinder* finder, void* object);       // 0x08
    };
    Vtable* vtable;   // 0x00
    int32_t type;     // 0x08
    int32_t pad;      // 0x0c
    void* result;     // 0x10
};

extern "C" unsigned char DAT_142c59a38[];
extern unsigned char DAT_1458d36c3;
extern void* DAT_1458d3bf0[0x9f];

// Looks the object type up in the registered type table.  src: reasoned name
void* ObjectType_FindByType(int32_t type)
{
    void* result = 0;
    if (type < 0x7e) {
        ObjectTypeFinder finder;
        finder.vtable = (ObjectTypeFinder::Vtable*)DAT_142c59a38;
        finder.type = type;
        finder.result = result;
        if (DAT_1458d36c3 != 0) {
            int32_t status = 1;
            for (uint32_t i = 0; i < 0x9f; ++i) {
                if (status != 1)
                    break;
                void* object = DAT_1458d3bf0[i];
                if (object != 0)
                    status = finder.vtable->visit(&finder, object);
            }
        }
        result = finder.result;
    }
    return result;
}
}   // namespace f4m_140151d80

// @f4 0x140151e00
// RegisterComponentAccessFunction::RegisterComponentAccessFunction   tesform.cpp:280
namespace f4m_140151e10 {
extern void* DAT_1458d36f0[]; // a global table indexed by a byte

// Reasoned: registers an entry in the global table; returns the registrar.
struct FUN_140151e10_Registrar
{
    FUN_140151e10_Registrar* RegisterComponentAccessFunction_ctor(uint8_t index, void* entry);
};

FUN_140151e10_Registrar* FUN_140151e10_Registrar::RegisterComponentAccessFunction_ctor(uint8_t index, void* entry)
{
    DAT_1458d36f0[index] = entry;
    return this;
}
}   // namespace f4m_140151e10

// @f4 0x140152020
// TESForm::~TESForm   tesform.cpp:624
namespace f4m_140152030 {
class TESForm;
void TESForm_dtor(uint8_t *self);
class TESForm {
public:
    void RemoveFromDataStructures();
    static void ReleaseFormDataStructures();
};

extern uint8_t DAT_142c4bf38;
extern uint8_t DAT_142c59758;
extern int TESForm_iTotalFormCount;
extern __declspec(thread) uint32_t etMemContextS;

void TESForm_dtor(uint8_t *self)
{
    struct { uint32_t v; } w_v1;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142c59758);
    w_v1.v = etMemContextS;
    etMemContextS = 0x62;
    ((TESForm *)(self))->RemoveFromDataStructures();
    TESForm_iTotalFormCount = TESForm_iTotalFormCount + -1;
    if (TESForm_iTotalFormCount == 0) {
        TESForm::ReleaseFormDataStructures();
    }
    etMemContextS = w_v1.v;
    *(uint8_t ***)self = (uint8_t **)(&DAT_142c4bf38);
    return;
}
}   // namespace f4m_140152030

// @f4 0x1401520a0
// TESForm::GetFormTypeName   tesform.cpp:652
namespace f4m_1401520b0 {
class DispatchInterface1401520b0_52 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t memset_f(uint64_t, uint32_t, uint32_t);

extern uint8_t DAT_1458d36c3;
extern unsigned char DAT_1458d3bf0[];
extern unsigned char DAT_142c52d90[];

uint64_t TESForm_GetFormTypeName(uint8_t arg1)
{
    const uint8_t value101 = DAT_1458d36c3;
    if (!(value101 != 0)) {
        memset_f(reinterpret_cast<uintptr_t>(DAT_1458d3bf0), 0, 0x4f8);
        DAT_1458d36c3 = 1;
    }
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(arg1)) >= 0x9f)) {
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(DAT_1458d3bf0) + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg1)))) * 8));
        if (!(value601 == 0)) {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value601);
            return reinterpret_cast<DispatchInterface1401520b0_52*>(value601)->Invoke();
        } else {
            return reinterpret_cast<uintptr_t>(DAT_142c52d90);
        }
    } else {
        return reinterpret_cast<uintptr_t>(DAT_142c52d90);
    }
}
}   // namespace f4m_1401520b0

// @f4 0x140152120
// TESForm::InitializeData   tesform.cpp:715
namespace f4m_140152130 {
// Does nothing (an empty override or callback).
void TESForm_InitializeData()
{
}
}   // namespace f4m_140152130

// @f4 0x140152130
// TESForm::InitializeDataComponent   tesform.cpp:720
namespace f4m_140152140 {
// Does nothing (an empty override or callback).
void TESForm_InitializeDataComponent()
{
}
}   // namespace f4m_140152140

// @f4 0x140152210
// TESForm::ClearData   tesform.cpp:761
namespace f4m_140152220 {
// Does nothing (an empty override or callback).
void TESForm_ClearData()
{
}
}   // namespace f4m_140152220

// @f4 0x140152220
// TESForm::ClearDataComponent   tesform.cpp:766
namespace f4m_140152230 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59(void*);
};

extern char DAT_142c4bb83[];

void TESForm_ClearDataComponent(Object* apThis)
{
	apThis->V59(DAT_142c4bb83);
}
}   // namespace f4m_140152230

// @f4 0x140152240
// TESForm::ClearDataAllComponents   tesform.cpp:772
namespace f4m_140152250 {
// src: PC_PDB_2019 0x140152250

extern char DAT_142c4bb83;
extern uint32_t DAT_1458d0698;
extern char DAT_1458d0690;
extern char QEmptyString_2_destroy_empty;

void TESFullName_ClearDataComponent(void* p);
void FormComponentCollection_ctor(void* p);
void FormComponentCollection_InitFormComponentArray(void* p, void* obj);
void FormComponentCollection_ClearDataAllComponents(void* p);
void FormComponentCollection_dtor(void* p);
void BGSLocalizedString_ctor(void* p1, void* p2);
void atexit_f(void* p);
void TESFullName_SetSparseFullName(void* obj, void* p);

class TESForm
{
public:
    virtual void unk00();            
    virtual void unk08();            
    virtual void unk10();            
    virtual void unk18();            
    virtual void unk20();            
    virtual void unk28();            
    virtual void unk30();            
    virtual void unk38();            
    virtual void unk40();            
    virtual void unk48();            
    virtual void unk50();            
    virtual void unk58();            
    virtual void unk60();            
    virtual void unk68();            
    virtual void unk70();            
    virtual void unk78();            
    virtual void unk80();            
    virtual void unk88();            
    virtual void unk90();            
    virtual void unk98();            
    virtual void unka0();            
    virtual void unka8();            
    virtual void unkb0();            
    virtual void unkb8();            
    virtual void unkc0();            
    virtual void unkc8();            
    virtual void unkd0();            
    virtual void unkd8();            
    virtual void unke0();            
    virtual void unke8();            
    virtual void unkf0();            
    virtual void unkf8();            
    virtual void unk100();           
    virtual void unk108();           
    virtual void unk110();           
    virtual void unk118();           
    virtual void unk120();           
    virtual void unk128();           
    virtual void unk130();           
    virtual void unk138();           
    virtual void unk140();           
    virtual void unk148();           
    virtual void unk150();           
    virtual void unk158();           
    virtual void unk160();           
    virtual void unk168();           
    virtual void unk170();           
    virtual void unk178();           
    virtual void unk180();           
    virtual void unk188();           
    virtual void unk190();           
    virtual void unk198();           
    virtual void unk1a0();           
    virtual void unk1a8();           
    virtual void unk1b0();           
    virtual void unk1b8();           
    virtual void unk1c0();           
    virtual void unk1c8();           
    virtual void unk1d0();           
    virtual void unk1d8(void* arg);  
    void ClearDataAllComponents();

    uint64_t data08;                 
    uint64_t data10;                 
    uint16_t data18;                 
    uint8_t type;                    
    uint8_t data1b;                  
    uint8_t data1c;                  
    uint8_t data1d;                  
    uint8_t data1e;                  
    uint8_t data1f;                  
    uint64_t field20;                
};

class FormComponentCollection
{
    uint8_t data[0x170];             
};

void TESForm::ClearDataAllComponents()
{
    switch (this->type)
    {
    case 0x3f:
        TESFullName_ClearDataComponent(&this->field20);
    case 0x16:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4b:
    case 0x4c:
    case 0x52:
        this->unk1d8(&DAT_142c4bb83);
        break;
    default:
    {
        FormComponentCollection components;
        FormComponentCollection_ctor(&components);
        FormComponentCollection_InitFormComponentArray(&components, this);
        FormComponentCollection_ClearDataAllComponents(&components);
        FormComponentCollection_dtor(&components);
        break;
    }
    }
    if ((DAT_1458d0698 & 1) == 0)
    {
        DAT_1458d0698 |= 1;
        BGSLocalizedString_ctor(&DAT_1458d0690, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }
    TESFullName_SetSparseFullName(this, &DAT_1458d0690);
}
}   // namespace f4m_140152250

// @f4 0x140152360
// TESForm::GetFormComponentFromForm   tesform.cpp:703
namespace f4m_140152370 {
typedef uint32_t (*FUN_140152370_Handler)(void* context, uint32_t value);
extern FUN_140152370_Handler DAT_1458d36f0[]; // handlers by type

// Reasoned: runs the handler registered for the type, or returns 0.
uint32_t TESForm_GetFormComponentFromForm(void* context, uint32_t type, uint32_t value)
{
    FUN_140152370_Handler handler = DAT_1458d36f0[type];
    if (handler)
        return handler(context, value);
    return 0;
}
}   // namespace f4m_140152370

// @f4 0x140152510
// TESForm::GetDataSizeAdded   tesform.cpp:4420
namespace f4m_140152520 {
class TESValueForm {
public:
    virtual ~TESValueForm() {}
};

class TESHealthForm {
public:
    virtual ~TESHealthForm() {}
};

class TESWeightForm {
public:
    virtual ~TESWeightForm() {}
};

class TESAttackDamageForm {
public:
    virtual ~TESAttackDamageForm() {}
};

int TESForm_GetDataSizeAdded(TESForm* form) {
    TESValueForm* v = dynamic_cast<TESValueForm*>(form);
    TESHealthForm* h = dynamic_cast<TESHealthForm*>(form);
    TESWeightForm* w = dynamic_cast<TESWeightForm*>(form);
    TESAttackDamageForm* a = dynamic_cast<TESAttackDamageForm*>(form);
    int size = 0;
    if (v) size += 4;
    if (h) size += 4;
    if (w) size += 4;
    if (a) size += 2;
    return size;
}
}   // namespace f4m_140152520

// @f4 0x140152760
// TESForm::MakeUniqueEditorID   tesform.cpp:5373
namespace f4m_140152770 {
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    const char* pString;
};

extern const char* BSstristr_f(const char* apString1, const char* apString2) throw();  // BSstristr
extern int BSsprintf_f(char* apDest, unsigned __int64 auiSize, const char* apFormat, ...) throw();  // BSsprintf

class TESForm
{
public:
    static TESForm* GetFormByEditorID(const BSFixedString& arSearchID) throw();
    static TESForm* GetFormByEditorID(const char* apSearchID) throw() { return GetFormByEditorID(BSFixedString(apSearchID)); }
    static void MakeUniqueEditorID(char* apBuf, unsigned int auiBufSize, bool abIncludeDuplicate, const char* apBaseID, unsigned int auiMinCounterDigits);
};

// src: PC_PDB_2019 0x140152770
void TESForm::MakeUniqueEditorID(char* apBuf, unsigned int auiBufSize, bool abIncludeDuplicate, const char* apBaseID, unsigned int auiMinCounterDigits)
{
    if (!GetFormByEditorID(apBaseID))
        BSsprintf_f(apBuf, auiBufSize, apBaseID);
    else
    {
        unsigned int uiCounterDigits = auiMinCounterDigits;
        bool bIncludeDuplicate = abIncludeDuplicate;
        if (BSstristr_f(apBaseID, "DUPLICATE"))
            bIncludeDuplicate = false;

        char cbaseID[260];
        BSsprintf_f(cbaseID, sizeof(cbaseID), "%s", apBaseID);

        unsigned int uiCounter = 0;
        unsigned int uiNumberStart = (unsigned int)-1;
        bool bDone = false;
        unsigned int uiLength = (unsigned int)strlen(cbaseID);
        for (unsigned int i = uiLength - 1; !bDone && i != 0; --i)
        {
            if (cbaseID[i] >= '0' && cbaseID[i] <= '9')
                uiNumberStart = i;
            else
            {
                bDone = true;
                if (uiNumberStart < (unsigned int)-1)
                    uiCounterDigits = uiLength - uiNumberStart;
            }
        }

        if (uiNumberStart != (unsigned int)-1)
        {
            char* pNumber = cbaseID + uiNumberStart;
            uiCounter = atoi(pNumber);
            *pNumber = 0;
        }

        char cformat[9];
        if (uiCounterDigits)
        {
            strcpy_s(cformat, "%s%s%0_u");
            cformat[6] = (char)('0' + uiCounterDigits);
        }
        else
            strcpy_s(cformat, "%s%s%u");

        const char* pDuplicate = bIncludeDuplicate ? "DUPLICATE" : "";
        do
        {
            ++uiCounter;
            BSsprintf_f(apBuf, auiBufSize, cformat, cbaseID, pDuplicate, uiCounter);
        } while (GetFormByEditorID(apBuf));
    }
}
}   // namespace f4m_140152770

// @f4 0x140152940
// TESForm::AddChange   tesform.cpp:1838
namespace f4m_140152950 {
extern void* pSaveLoadGame;
bool BGSSaveLoadGame_AddChange(void* manager, void* a, int b, void* c);

bool TESForm_AddChange(void* a, int b)
{
    void* manager = pSaveLoadGame;
    if (manager != NULL)
    {
        return BGSSaveLoadGame_AddChange(manager, a, b, NULL);
    }
    return false;
}
}   // namespace f4m_140152950

// @f4 0x140152970
// TESForm::ForceChange   tesform.cpp:1843
namespace f4m_140152980 {
// name: forwards to global manager when registered (no map names)

extern void* pSaveLoadGame;

void BGSSaveLoadGame_AddChange(void* manager, void* arg, uint32_t value, bool flag);

// src: reasoned name (forwards to the manager when one is registered)
void NotifyRegisteredManager_140152980(void* arg, uint32_t value)
{
    void* manager = pSaveLoadGame;
    if (manager) {
        BGSSaveLoadGame_AddChange(manager, arg, value, true);
    }
}
}   // namespace f4m_140152980

// @f4 0x1401529a0
// TESForm::RemoveChange   tesform.cpp:1853
namespace f4m_1401529b0 {
// Removes change flags from a form: the save-load system's change records drop them, when that system exists.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class TESForm;

// Private stand-ins until include/ has the types; the global and its function keep their placeholder names.
extern void* pSaveLoadGame;   // the save-load system's change records
void BGSSaveLoadGame_RemoveChange(void* changes, TESForm* form, uint32_t changeFlags);   // drops the form's change flags there

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void TESForm_RemoveChange(uint32_t changeFlags);   // TESForm::RemoveChange (src: CommonLibF4 TESForms.h, slot 0x0E)
};

void TESForm::TESForm_RemoveChange(uint32_t changeFlags)
{
    if (pSaveLoadGame)
        BGSSaveLoadGame_RemoveChange(pSaveLoadGame, this, changeFlags);
}
}   // namespace f4m_1401529b0

// @f4 0x1401529d0
// TESForm::FindInFileFast   tesform.cpp:1864
namespace f4m_1401529e0 {
// Always false (a trivial override).
bool TESForm_FindInFileFast()
{
    return false;
}
}   // namespace f4m_1401529e0

// @f4 0x1401529e0
// TESForm::CheckSaveGame   tesform.cpp:1872
namespace f4m_1401529f0 {
// Always true (a trivial override).
bool TESForm_CheckSaveGame()
{
    return true;
}
}   // namespace f4m_1401529f0

// @f4 0x1401529f0
// TESForm::SaveGame   tesform.cpp:1879
namespace f4m_140152a00 {
struct FormSaveBuffer;
void BGSSaveGameBuffer_ExpandBuffer(FormSaveBuffer* buffer, uint32_t capacity);

struct FormSaveBuffer
{
    void* saveContext;
    char* data;
    uint32_t capacity;
    uint32_t cursor;
    uint16_t recordChangeFlags;
    uint8_t componentChangeFlags;
    uint8_t formChangeFlags;

    template<class Value>
    void Write(Value value)
    {
        uint32_t end = cursor + sizeof(Value);
        if (end > capacity)
        {
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        }
        *reinterpret_cast<Value*>(data + cursor) = value;
        cursor = end;
    }
};

struct AlchemyItem
{
    void* vtable;
    void* file;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;

    void TESForm_SaveGame(FormSaveBuffer* buffer) const;
};

void AlchemyItem::TESForm_SaveGame(FormSaveBuffer* buffer) const
{
    if (buffer->formChangeFlags & 1)
    {
        buffer->Write(flags);
        buffer->Write(loadState);
    }
}
}   // namespace f4m_140152a00

// @f4 0x140152a80
// TESForm::LoadGame   tesform.cpp:1890
namespace f4m_140152a90 {
struct LoadBuffer
{
	void BGSLoadGameBuffer_LoadDataEndian(void* a_data, uint32_t a_size, uint32_t a_elementSize);  // read data

	uint8_t  unk00[0x40];
	uint32_t changeFlags;  // 40
};

class Form
{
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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void SetDelete(uint32_t a_deleted);  // 68
	virtual void Unk0E();
	virtual void Unk0F();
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
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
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
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void* Get3D() const;  // 198

	void TESForm_LoadGame(LoadBuffer* a_buffer);

	bool IsInitiallyDisabled() const { return ((formFlags >> 22) & 1) != 0; }

	uint64_t unk08;      // 08
	uint32_t formFlags;  // 10
	uint32_t formID;     // 14
	uint16_t unk18;      // 18
};

void Form::TESForm_LoadGame(LoadBuffer* a_buffer)
{
	if (a_buffer->changeFlags & 1) {
		uint32_t flags = 0;
		a_buffer->BGSLoadGameBuffer_LoadDataEndian(&flags, 4, 4);
		uint16_t lowFlags = 0;
		a_buffer->BGSLoadGameBuffer_LoadDataEndian(&lowFlags, 2, 2);
		unk18 = (unk18 & 0xFFC0) | (lowFlags & 0x3F);
		if (Get3D()) {
			bool wasDisabled = IsInitiallyDisabled();
			formFlags = (formFlags & ~0xD12860) | (flags & 0xD12860);
			if (wasDisabled && !IsInitiallyDisabled()) {
				formFlags |= 0x400000;
				if (Get3D())
					SetDelete(1);
			}
		} else {
			formFlags = (formFlags & ~0x10860) | (flags & 0x10860);
		}
	}
}
}   // namespace f4m_140152a90

// @f4 0x140152b80
// TESForm::InitLoadGame   tesform.cpp:1923
namespace f4m_140152b90 {
// Does nothing (an empty override or callback).
void TESForm_InitLoadGame()
{
}
}   // namespace f4m_140152b90

// @f4 0x140152b90
// TESForm::FinishLoadGame   tesform.cpp:1929
namespace f4m_140152ba0 {
// Does nothing (an empty override or callback).
void TESForm_FinishLoadGame()
{
}
}   // namespace f4m_140152ba0

// @f4 0x140152ba0
// TESForm::Revert   tesform.cpp:1935
namespace f4m_140152bb0 {
// Does nothing (an empty override or callback).
void TESForm_Revert()
{
}
}   // namespace f4m_140152bb0

// @f4 0x140152bb0
// TESForm::InitItem   tesform.cpp:2213
namespace f4m_140152bc0 {
extern __declspec(thread) int32_t etMemContextS;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

class Form;

struct FormLoader
{
	FormLoader* FormComponentCollection_ctor();  // construct
	void FormComponentCollection_dtor();  // destroy
	void FormComponentCollection_InitFormComponentArray(Form* a_form);
	void FormComponentCollection_InitAllComponents(Form* a_form);

	uint64_t raw[0x2E];
};

class Form
{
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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void InitItemImpl();  // B0

	void TESForm_InitItem();

	bool IsInitialized() const { return ((flags >> 3) & 1) != 0; }

	uint64_t unk08;  // 08
	uint32_t flags;  // 10
};

void Form::TESForm_InitItem()
{
	AllocContext context(0x62);
	if (!IsInitialized()) {
		FormLoader loader;
		loader.FormComponentCollection_ctor();
		loader.FormComponentCollection_InitFormComponentArray(this);
		loader.FormComponentCollection_InitAllComponents(this);
		loader.FormComponentCollection_dtor();
	}
	InitItemImpl();
	flags |= 8;
	context.Restore();
}
}   // namespace f4m_140152bc0

// @f4 0x140152c50
// TESForm::GetFormTypeByNumericID   tesform.cpp:815
namespace f4m_140152c60 {
// TESForm_GetFormTypeByNumericID: 40 bytes.
// Looks the id up through TESForm_GetFormByNumericID; on a hit it returns the byte
// stored at offset 0x1a of the record, and on a miss it defers to
// TESFile_GetTypeForTransientFormID with the same id. The record type is not in the shared
// headers yet, so only the fields this function touches are declared.

struct LookupRecord
{
    void* f00;
    void* f08;
    void* f10;
    unsigned short f18;
    unsigned char field1A;
};

LookupRecord* TESForm_GetFormByNumericID(int id);
unsigned char TESFile_GetTypeForTransientFormID(int id);

unsigned char TESForm_GetFormTypeByNumericID(int id)
{
    LookupRecord* record = TESForm_GetFormByNumericID(id);
    if (record != nullptr)
    {
        return record->field1A;
    }
    return TESFile_GetTypeForTransientFormID(id);
}
}   // namespace f4m_140152c60

// @f4 0x140152c80
// TESForm::GetFormByNumericID   tesform.cpp:833
namespace f4m_140152c90 {
// src: PC_PDB_2019 0x140152c90
// Shared/FormComponents/TESForm.cpp
// Looks up a form by its numeric form ID in the global form table.

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int aiSearchID);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned int aValue, unsigned int aSeed);
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

private:
    unsigned int m_unk00;   // +0x00
    unsigned int m_unk04;   // +0x04
};

struct FormTableEntry
{
    unsigned int key;       // +0x00
    TESForm* pForm;         // +0x08
    FormTableEntry* next;   // +0x10
};

class FormTable
{
public:
    const FormTableEntry* GetAt(const FormTableEntry* apTable, unsigned int aHashValue, unsigned int aKey) const
    {
        const FormTableEntry* pResult = nullptr;
        const FormTableEntry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiCount - 1)] : nullptr;
        if (pEntry && pEntry->next)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != m_pSentinel);
        }
        return pResult;
    }

    __forceinline bool GetAtImpl(unsigned int aKey, TESForm*& apValue) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        const FormTableEntry* pEntry = GetAt(m_pEntries, hash, aKey);
        bool result = pEntry != nullptr;
        if (result)
            apValue = pEntry->pForm;
        return result;
    }

    unsigned int m_unk00;            // +0x00
    unsigned int m_unk04;            // +0x04
    unsigned int m_unk08;            // +0x08
    unsigned int m_uiCount;          // +0x0C
    unsigned int m_unk10;            // +0x10
    unsigned int m_unk14;            // +0x14
    FormTableEntry* m_pSentinel;     // +0x18
    unsigned int m_unk20;            // +0x20
    unsigned int m_unk24;            // +0x24
    FormTableEntry* m_pEntries;      // +0x28
};

extern FormTable* TESForm_pAllForms;
extern BSReadWriteLock TESForm_AllFormsMapLock;

TESForm* TESForm::GetFormByNumericID(unsigned int aiSearchID)
{
    bool found = false;

    TESForm_AllFormsMapLock.LockForRead();

    TESForm* pForm = nullptr;
    FormTable* pTable = TESForm_pAllForms;
    if (pTable)
        found = pTable->GetAtImpl(aiSearchID, pForm);
    if (!found)
        pForm = nullptr;

    TESForm_AllFormsMapLock.UnlockRead();
    return pForm;
}
}   // namespace f4m_140152c90

// @f4 0x140152d30
// TESForm::GetFormByEditorID   tesform.cpp:846
namespace f4m_140152d40 {
class BSReadWriteLock
{
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, uint64_t ullKey, unsigned int auiSeed);
};

struct FormBucket
{
    uint64_t uiKey;
    uint64_t uiValue;
    FormBucket* pNext;
};

struct FormMap
{
    uint8_t aucUnk00[0xc];
    uint32_t uiMask;
    uint8_t aucUnk10[0x8];
    FormBucket* pEnd;
    uint8_t aucUnk20[0x8];
    FormBucket* pBuckets;
};

class TESForm
{
public:
    static TESForm* GetFormByEditorID(BSFixedString const& arSearchID);
};

extern "C" int atexit(void (__cdecl*)());
extern "C" unsigned int DAT_1458d4178;
extern "C" BSFixedString DAT_1458d4170;
extern "C" char DAT_142c4bb83;
extern "C" void QEmptyString_2_destroy_empty_2();
extern "C" FormMap* TESForm_pAllFormsByEditorID;
extern "C" BSReadWriteLock TESForm_AllFormsEditorIDMapLock;

BSFixedString* BSFixedString_ctor(BSFixedString* apThis, const char* apText);
void BSFixedString_dtor(BSFixedString* apThis);
const char* BSFixedString_QString(BSFixedString const* apThis);
void BSReadWriteLock_LockForRead(BSReadWriteLock* apThis);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apThis);
void atexit_f(void* apFn);

// src: PC_PDB_2019 0x140152d40
TESForm* TESForm::GetFormByEditorID(BSFixedString const& arSearchID)
{
    uint64_t uiResult = 0;

    if (BSFixedString_QString(&arSearchID))
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
            atexit_f(&QEmptyString_2_destroy_empty_2);
        }

        if (arSearchID.pData != DAT_1458d4170.pData)
        {
            if (TESForm_pAllFormsByEditorID)
            {
                BSReadWriteLock_LockForRead(&TESForm_AllFormsEditorIDMapLock);

                const char* pText = BSFixedString_QString(&arSearchID);
                FormMap* pMap = TESForm_pAllFormsByEditorID;
                BSFixedString kKey;
                BSFixedString* pKey = BSFixedString_ctor(&kKey, pText);

                unsigned int uiHash;
                BSCRC32::GenerateCRC(uiHash, (uint64_t)pKey->pData, 0);

                FormBucket* pFound = 0;
                FormBucket* pBuckets = pMap->pBuckets;
                if (pBuckets)
                {
                    FormBucket* pBucket = &pBuckets[uiHash & (pMap->uiMask - 1)];
                    if (pBucket && pBucket->pNext)
                    {
                        do
                        {
                            if (pBucket->uiKey == (uint64_t)pKey->pData)
                            {
                                pFound = pBucket;
                                break;
                            }
                            pBucket = pBucket->pNext;
                        } while (pBucket && pBucket != pMap->pEnd);
                    }
                }

                FormBucket* pResult = pFound;
                if (pResult)
                    uiResult = pResult->uiValue;

                BSFixedString_dtor(&kKey);
                BSReadWriteLock_UnlockRead(&TESForm_AllFormsEditorIDMapLock);
            }
        }
    }

    return (TESForm*)uiResult;
}
}   // namespace f4m_140152d40

// @f4 0x140152e60
// TESForm::GetFormByEditorID   tesform.cpp:859
namespace f4m_140152e70 {
// A temporary BSFixedString: constructed by BSFixedString_ctor_2 (which returns the string), destroyed by BSFixedString_dtor.
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

BSFixedString_FUN_141b41e60* BSFixedString_ctor_2(BSFixedString_FUN_141b41e60* self, const char* string) throw();
void* TESForm_GetFormByEditorID(BSFixedString_FUN_141b41e60* name) throw();

// Looks something up by a temporary BSFixedString made from the name.
void* TESForm_GetFormByEditorID_2(const char* name)
{
    BSFixedString_FUN_141b41e60 temporary;
    void* result = TESForm_GetFormByEditorID(BSFixedString_ctor_2(&temporary, name));
    return result;
}
}   // namespace f4m_140152e70

// @f4 0x140152ea0
// TESForm::GetFormByEditorID   tesform.cpp:866
namespace f4m_140152eb0 {
extern "C" void* BSFixedString_ctor(void* self, void* arg);
extern "C" void* TESForm_GetFormByEditorID(void* self);
extern "C" void BSFixedString_dtor(void* self);

extern "C" void* TESForm_GetFormByEditorID_3(void* self)
{
    void* arg;
    void* p = BSFixedString_ctor(&arg, self);
    void* result = TESForm_GetFormByEditorID(p);
    BSFixedString_dtor(&arg);
    return result;
}
}   // namespace f4m_140152eb0

// @f4 0x140152ee0
// TESForm::ReserveUnloadedFormID   tesform.cpp:7730
namespace f4m_140152ef0 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int aData, unsigned int aSeed);
}

class BSReadWriteLock {
public:
    __declspec(noalias) void LockForWrite();
    __declspec(noalias) void UnlockWrite();
    volatile long iWriterThread;
    volatile long iLock;
};

struct BSSetKeyValuePolicyDummy;
struct BSTSetKeyValuePolicy {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class P> struct BSTScatterTableEntry {
    K key;
    BSTScatterTableEntry* pNext;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class P, class H, class A, int N> struct BSTScatterTableTraits {};

typedef BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy> UIntEntry;
typedef BSTScatterTableTraits<unsigned int, unsigned int, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<UIntEntry>, 8> UIntTraits;

template <class Traits> class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase {
    friend class BSTScatterTableKernel<Traits>;
public:
    char pad00[0x20];
    UIntEntry* pEntries;
private:
    void Rehash();
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits> {
public:
    struct NoOpPreviousValueFunctor {};
    template <class F>
    bool SetAt(UIntEntry* apEntries, unsigned int auiHash, const unsigned int& arKey, const unsigned int& arValue, F& arFunctor);

    void Insert(const unsigned int& key) {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        const unsigned int hash = crc;
        NoOpPreviousValueFunctor functor;
        while (!SetAt(this->pEntries, hash, key, key, functor)) {
            this->Rehash();
        }
    }
};

class TESForm {
public:
    static void ReserveUnloadedFormID(unsigned int aID);
};

extern BSReadWriteLock DAT_1458d4140;
extern BSTScatterTableKernel<UIntTraits> DAT_1436d7740;

// src: PC_PDB_2019 0x140152ef0
void TESForm::ReserveUnloadedFormID(unsigned int aID)
{
    DAT_1458d4140.LockForWrite();
    DAT_1436d7740.Insert(aID);
    DAT_1458d4140.UnlockWrite();
}
}   // namespace f4m_140152ef0

// @f4 0x140152fa0
// TESForm::ReleaseUnloadedFormID   tesform.cpp:7738
namespace f4m_140152fb0 {
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lock;
};

extern BSReadWriteLock DAT_1458d4140;
extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" __declspec(dllimport) int memcpy_s(void* dst, size_t dstSize, const void* src, size_t maxCount);

static inline uint32_t HashKey(uint32_t aID) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, aID, 0);
    return hash;
}

struct FormHashEntry {
    uint32_t key;
    uint32_t reserved04;
    FormHashEntry* next;
};

extern FormHashEntry* DAT_1436d7760;
extern uint32_t DAT_1436d7744;
extern FormHashEntry* DAT_1436d7750;
extern uint32_t DAT_1436d7748;

// src: PC_PDB_2019 0x140152fb0
void fn_140152fb0(uint32_t aID) {
    BSReadWriteLock_LockForWrite(&DAT_1458d4140);
    uint32_t hash = HashKey(aID);
    FormHashEntry* table = DAT_1436d7760;
    if (table) {
        FormHashEntry* cur = &table[hash & (DAT_1436d7744 - 1)];
        if (cur->next) {
            FormHashEntry* sentinel = DAT_1436d7750;
            FormHashEntry* prev = 0;
            do {
                if (cur->key == aID) {
                    FormHashEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(FormHashEntry), next, sizeof(FormHashEntry));
                        next->next = 0;
                    }
                    ++DAT_1436d7748;
                    BSReadWriteLock_UnlockWrite(&DAT_1458d4140);
                    return;
                }
                prev = cur;
                cur = cur->next;
            } while (cur != sentinel);
            BSReadWriteLock_UnlockWrite(&DAT_1458d4140);
            return;
        }
    }
    BSReadWriteLock_UnlockWrite(&DAT_1458d4140);
}
}   // namespace f4m_140152fb0

// @f4 0x140153110
// TESForm::SaveGameUnloadedFormData   tesform.cpp:7755
namespace f4m_140153120 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

class BGSSaveGameBuffer {
public:
    void SaveFormID(unsigned int auiFormID, unsigned int auiVersion);
    void SaveVariableSizedValue(unsigned int auiValue);
};

template <class Key>
struct BSTSetEntry {
    Key key;
    BSTSetEntry* pNext;
};

template <class Key>
class BSTSet {
public:
    typedef BSTSetEntry<Key> Entry;

    struct const_iterator {
        const Entry* pCur;
        const Entry* pEnd;

        const_iterator() : pCur(0), pEnd(0) {}

        const_iterator& operator++() {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return pCur != arOther.pCur;
        }
    };

    const_iterator begin() const {
        const_iterator it;
        if (pEntries) {
            it.pCur = pEntries;
            it.pEnd = pEntries + uiSize;
            while ((it.pCur < it.pEnd) ? !it.pCur->pNext : false) {
                ++it.pCur;
            }
        }
        return it;
    }

    const_iterator end() const {
        const_iterator it;
        if (pEntries) {
            it.pCur = pEntries + uiSize;
            it.pEnd = pEntries + uiSize;
        }
        return it;
    }

    uint32_t uiReserved;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t uiAllocatorContext;
    Entry* pEntries;
};

extern BSReadWriteLock DAT_1458d4140;
extern BSTSet<unsigned int> DAT_1436d7740;

struct SaveBufferArg {
    BGSSaveGameBuffer* pBuffer;
};

void TESForm_SaveGameUnloadedFormData(SaveBufferArg aArg) {
    DAT_1458d4140.LockForRead();
    aArg.pBuffer->SaveVariableSizedValue(DAT_1436d7740.uiSize - DAT_1436d7740.uiFreeCount);
    for (BSTSet<unsigned int>::const_iterator it = DAT_1436d7740.begin(), e = DAT_1436d7740.end(); it != e; ++it)
        aArg.pBuffer->SaveFormID(it.pCur->key, 0);
    DAT_1458d4140.UnlockRead();
}
}   // namespace f4m_140153120

// @f4 0x1401531f0
// TESForm::LoadGameUnloadedFormData   tesform.cpp:7765
namespace f4m_140153200 {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);
}

// src: symbol map (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile int32_t iLock;
};

// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
};

// src: symbol map (BGSSaveLoadGame)
class BGSSaveLoadGame
{
public:
    void ClearFormID(uint32_t auiFormID);
};

// src: symbol map (BSTScatterTableEntry<uint32_t, uint32_t, BSTSetKeyValuePolicy>)
struct FormIDSetEntry
{
    uint32_t key;                   // 00
    FormIDSetEntry* next;           // 08
};

// src: symbol map (BSTSet<uint32_t> scatter table; layout from the code)
struct FormIDSet
{
    void BSTScatterTableBase_Rehash();           // Rehash (grows the table)

    static uint32_t CalcHash(uint32_t auiKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, auiKey, 0);
        return hash;
    }

    // BSTScatterTable iterator: skips the free entries.  src: reasoned name
    struct iterator
    {
        explicit iterator(const FormIDSet& arSet) : m_entry(0), m_end(0)
        {
            if (arSet.m_entries) {
                m_entry = arSet.m_entries;
                m_end = arSet.m_entries + arSet.m_capacity;
            }
            while (arSet.m_entries && m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator(FormIDSetEntry* apEntry, FormIDSetEntry* apEnd) : m_entry(apEntry), m_end(apEnd)
        {
            while (m_entry < m_end && !m_entry->next)
                ++m_entry;
        }
        iterator& operator++()
        {
            do
                ++m_entry;
            while (m_entry < m_end && !m_entry->next);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return m_entry != arOther.m_entry; }
        uint32_t operator*() const { return m_entry->key; }

        FormIDSetEntry* m_entry;
        FormIDSetEntry* m_end;
    };

    iterator begin() const
    {
        return iterator(*this);
    }
    iterator end() const
    {
        FormIDSetEntry* end = 0;
        if (m_entries)
            end = m_entries + m_capacity;
        return iterator(end, end);
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    FormIDSetEntry* GetFreeEntry(FormIDSetEntry* apEntries)
    {
        FormIDSetEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                FormIDSetEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            --m_freeCount;
        }
        return free;
    }

    // BSTScatterTable insert, inlined.  src: reasoned name
    __forceinline void Insert(const uint32_t& arKey)
    {
        const uint32_t hash = CalcHash(arKey);
        for (;;) {
            FormIDSetEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                FormIDSetEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    FormIDSetEntry* sentinel = m_sentinel;
                    entry->key = arKey;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                FormIDSetEntry* iter = entry;
                do {
                    if (iter->key == arKey)
                        return;
                    iter = iter->next;
                } while (iter != m_sentinel);
                FormIDSetEntry* free = GetFreeEntry(entries);
                if (free) {
                    FormIDSetEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        FormIDSetEntry* next = entry->next;
                        free->key = arKey;
                        free->next = next;
                        entry->next = free;
                    } else {
                        FormIDSetEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(FormIDSetEntry), entry, sizeof(FormIDSetEntry));
                        prev->next = free;
                        FormIDSetEntry* sentinel = m_sentinel;
                        entry->key = arKey;
                        entry->next = sentinel;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash();
        }
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;            // 04
    uint32_t m_freeCount;           // 08
    uint32_t m_freeIndex;           // 0c
    FormIDSetEntry* m_sentinel;     // 10
    uint8_t pad18[0x20 - 0x18];
    FormIDSetEntry* m_entries;      // 20
};

extern BSReadWriteLock DAT_1458d4140;   // guards the unloaded form IDs
extern FormIDSet DAT_1436d7740;         // form IDs of unloaded forms with save data
extern BGSSaveLoadGame* pSaveLoadGame;  // the save/load manager

// src: PC_PDB_2019 (layout)
class TESForm
{
public:
    static void LoadGameUnloadedFormData(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140153200
void TESForm::LoadGameUnloadedFormData(BGSLoadGameBuffer* apLoadGameBuffer)
{
    DAT_1458d4140.LockForWrite();
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uiCount; ++i) {
        uint32_t uiFormID;
        apLoadGameBuffer->LoadFormID(uiFormID);
        DAT_1436d7740.Insert(uiFormID);
    }
    DAT_1458d4140.UnlockWrite();

    DAT_1458d4140.LockForRead();
    for (FormIDSet::iterator it = DAT_1436d7740.begin(), itEnd = DAT_1436d7740.end(); it != itEnd; ++it)
        pSaveLoadGame->ClearFormID(*it);
    DAT_1458d4140.UnlockRead();
}
}   // namespace f4m_140153200

// @f4 0x140153450
// TESForm::RevertUnloadedFormData   tesform.cpp:7787
namespace f4m_140153460 {
// TESForm::RevertUnloadedFormData  // src: PDB 1.10.155

extern unsigned char DAT_1458d4140[];        // ReservedUnloadedFormSetLock  // src: PDB 1.10.155
extern unsigned DAT_1436d7744;               // ReservedUnloadedFormSet.uiSize  // src: PDB 1.10.155
extern unsigned DAT_1436d7748;               // ReservedUnloadedFormSet.uiFree  // src: PDB 1.10.155
extern unsigned DAT_1436d774c;               // ReservedUnloadedFormSet.uiLastFree  // src: PDB 1.10.155
extern unsigned __int64 DAT_1436d7760;       // ReservedUnloadedFormSet.pTable  // src: PDB 1.10.155

extern void BSReadWriteLock_LockForWrite(void* lock);       // BSReadWriteLock::LockForWrite  // src: PDB 1.10.155
extern void BSReadWriteLock_UnlockWrite(void* lock);       // BSReadWriteLock::UnlockWrite  // src: reasoned
extern void BSTScatterTableKernel_NoOpFunctor(unsigned int* a, unsigned int* b); // NoOpFunctor  // src: PDB 1.10.155

struct ReservedFormEntry                     // BSTScatterTableEntry<unsigned,unsigned,BSTSetKeyValuePolicy>  // src: PDB 1.10.155
{
    unsigned int Item;
    ReservedFormEntry* pNext;
};

void TESForm_RevertUnloadedFormData(void* /*buffer*/)
{
    BSReadWriteLock_LockForWrite(DAT_1458d4140);

    ReservedFormEntry* pTable = reinterpret_cast<ReservedFormEntry*>(DAT_1436d7760);
    if (pTable != nullptr)
    {
        unsigned int remaining = DAT_1436d7744;
        while (remaining--)
        {
            if (pTable->pNext != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor(&pTable->Item, &pTable->Item);
                pTable->pNext = nullptr;
            }
            ++pTable;
        }
    }
    else
    {
        DAT_1436d7744 = 0;
    }

    DAT_1436d7748 = DAT_1436d7744;
    DAT_1436d774c = DAT_1436d7744;
    BSReadWriteLock_UnlockWrite(DAT_1458d4140);
}
}   // namespace f4m_140153460

// @f4 0x1401534f0
// TESForm::GetFormByString   tesform.cpp:879
namespace f4m_140153500 {
class TESForm;
class TESFile;
class TESDataHandler;

// Temporary scrap-heap allocation released by hand.
struct AutoScrapBuffer
{
    void* data;
};

struct BSFixedString
{
    const char* data;
};

extern TESDataHandler* DAT_1458cf080;

AutoScrapBuffer* MemoryManager_AutoScrapBuffer_ctor(AutoScrapBuffer* buffer, size_t size, size_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
bool BSStringUtilities_FindStrippedEnds(const char* text, size_t* start, size_t* end);
bool BSStringUtilities_IsWhitespaceString(const char* text);
BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
void BSFixedString_dtor(BSFixedString* string);
TESFile* TESDataHandler_GetListFile(TESDataHandler* handler, const char* name);
bool TESFile_IsCompiledFile(TESFile* file);
void TESFile_AdjustFormIDFileIndex(TESFile* file, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
TESForm* TESForm_GetFormByEditorID(const BSFixedString* editorID);

// Looks up a form from text: first as an editor ID, otherwise as a hexadecimal form ID, optionally preceded by a
// file name and the separator (the form ID is then adjusted for that file).
TESForm* TESForm_GetFormByString(const char* text, char separator)
{
    if (text) {
        uint32_t size = static_cast<uint32_t>(strlen(text)) + 1;
        AutoScrapBuffer buffer;
        MemoryManager_AutoScrapBuffer_ctor(&buffer, size, 8);
        char* copy = static_cast<char*>(buffer.data);
        strcpy_s(copy, size, text);

        char* split = strchr(copy, separator);
        char* fileName = 0;
        char* name = copy;
        if (split) {
            *split = 0;
            fileName = copy;
            name = split + 1;
        }

        size_t start;
        size_t end;
        if (BSStringUtilities_FindStrippedEnds(name, &start, &end)) {
            name[end + 1] = 0;
            name += start;
        }

        TESForm* form;
        {
            BSFixedString editorID;
            form = TESForm_GetFormByEditorID(BSFixedString_ctor(&editorID, name));
            BSFixedString_dtor(&editorID);
        }
        if (!form) {
            char* rest = 0;
            uint32_t formID = strtoul(name, &rest, 16);
            if (formID && BSStringUtilities_IsWhitespaceString(rest)) {
                bool valid = true;
                if (fileName) {
                    if (BSStringUtilities_FindStrippedEnds(fileName, &start, &end)) {
                        fileName[end + 1] = 0;
                        fileName += start;
                    }
                    TESFile* file = TESDataHandler_GetListFile(DAT_1458cf080, fileName);
                    if (file && TESFile_IsCompiledFile(file)) {
                        TESFile_AdjustFormIDFileIndex(file, &formID);
                    } else {
                        valid = false;
                    }
                }
                if (valid) {
                    form = TESForm_GetFormByNumericID(formID);
                }
            }
        }

        MemoryManager_AutoScrapBuffer_dtor(&buffer);
        return form;
    }
    return 0;
}
}   // namespace f4m_140153500

// @f4 0x140153680
// TESForm::GetFile   tesform.cpp:2094
namespace f4m_140153690 {
class TESFile;

// The files a form comes from.  src: modding community (CommonLibF4 TESFileArray)
struct TESFileArray {
    TESFile*& operator[](uint32_t index) { return data[index]; }

    TESFile** data;
    uint32_t size;
};

// A form: the files it comes from at 0x8.  src: modding community (CommonLibF4 TESForm)
class TESForm {
public:
    TESFile* GetFile(int32_t index);

    void* vtable;
    TESFileArray* sourceFiles;
};

// One of the files that define or change the form; an index out of range gives the last one.  src: modding community (CommonLibF4 + Address Library)
TESFile* TESForm::GetFile(int32_t index)
{
    TESFileArray* files = sourceFiles;
    if (files) {
        int32_t count = files->size;
        if (count > 0) {
            if (index < 0 || index >= count) {
                index = count - 1;
            }
            return (*files)[index];
        }
    }
    return 0;
}
}   // namespace f4m_140153690

// @f4 0x1401536b0
// TESForm::GetRevertFile   tesform.cpp:2105
namespace f4m_1401536c0 {
// name: TESForm vtable slot 23 (12 form classes); last entry of the file array at +8

struct PointerArray {
    void** data;
    int32_t size;
};

struct PointerArrayHolder {
    void* unknown0;
    PointerArray* array;
};

// src: reasoned name (returns the last element of the holder's array, or null when empty)
void* TESForm_GetLastSourceFile(PointerArrayHolder* holder)
{
    PointerArray* array = holder->array;
    if (array && array->size > 0) {
        uint32_t index = static_cast<uint32_t>(array->size) - 1;
        void** data = array->data;
        return data[index];
    }
    return nullptr;
}
}   // namespace f4m_1401536c0

// @f4 0x1401536e0
// TESForm::GetOwnerMaster   tesform.cpp:2112
namespace f4m_1401536f0 {
void TESFileContainer_GetMaster(unsigned __int64, unsigned int);

void TESForm_GetOwnerMaster(unsigned __int64 auiArg0)
{
	TESFileContainer_GetMaster(auiArg0 + 8, 0);
}
}   // namespace f4m_1401536f0

// @f4 0x1401537e0
// TESForm::GetFormTypeFromFormString   tesform.cpp:4554
namespace f4m_1401537f0 {
struct Entry
{
    uint32_t value;
    uint8_t unknown004[0x14];
};

extern Entry DAT_1436d67e0[];
extern Entry DAT_1436d76c8[];
extern uint32_t lasttype;
extern uint32_t ilastformstring;

uint32_t TESForm_GetFormTypeFromFormString(uint32_t key)
{
    if (key == ilastformstring)
        return lasttype;

    uint32_t index = 0;
    Entry* entry = DAT_1436d67e0;
    int64_t end = (int64_t)DAT_1436d76c8;
    do
    {
        if (entry->value == key)
        {
            lasttype = index;
            ilastformstring = key;
            return index;
        }
        ++entry;
        ++index;
    }
    while ((int64_t)entry < end);
    return 0;
}
}   // namespace f4m_1401537f0

// @f4 0x140153830
// TESForm::GetFormTypeFromString   tesform.cpp:4587
namespace f4m_140153840 {
struct Entry
{
    char* name;
    uint8_t unknown008[0x10];
};

extern Entry DAT_1436d67d8[];

uint32_t TESForm_GetFormTypeFromString(const char* text)
{
    uint32_t result = 0;
    if (text != 0)
    {
        uint32_t index = 0;
        Entry* entry = DAT_1436d67d8;
        while (index < 0x9f && result == 0)
        {
            if (_stricmp(text, entry->name) == 0)
                result = index;
            ++index;
            ++entry;
        }
    }
    return result;
}
}   // namespace f4m_140153840

// @f4 0x1401538b0
// TESForm::ChunkIDToString   tesform.cpp:4599
namespace f4m_1401538c0 {
// TESForm::ChunkIDToString  // src: PDB 1.10.155
// Writes the four bytes of a chunk id into a buffer as text, NUL terminated at [4].
void TESForm_ChunkIDToString(int aeID, char *apBuffer, unsigned int uiBufSize)
{
    if (apBuffer && uiBufSize >= 5) {
        apBuffer[0] = (char)aeID;
        apBuffer[4] = 0;
        apBuffer[1] = (char)(aeID >> 8);
        apBuffer[2] = (char)(aeID >> 16);
        apBuffer[3] = (char)((unsigned int)aeID >> 24);
    }
}
}   // namespace f4m_1401538c0

// @f4 0x1401538e0
// TESForm::GetFormDetailedString   tesform.cpp:4616
namespace f4m_1401538f0 {
struct ShaderDescriptionEntry {
    const char* name;
    char reserved[16];
};

struct TESEffectShader {
    char base[0x14];
    unsigned int formId;
    char reserved[2];
    unsigned char descriptionIndex;
};

extern const ShaderDescriptionEntry DAT_1436d67d8[];
extern const char DAT_142c59ad8[];
extern const char DAT_142c4bb83[];

int BSsprintf_f(char* buffer, size_t capacity, const char* format, ...);

void TESForm_GetFormDetailedString(const TESEffectShader* shader, char* buffer, unsigned int capacity) {
    BSsprintf_f(buffer, capacity, DAT_142c59ad8,
        DAT_1436d67d8[shader->descriptionIndex].name, DAT_142c4bb83, shader->formId);
}
}   // namespace f4m_1401538f0

// @f4 0x140153930
// TESForm::RemoveFromDataStructures   tesform.cpp:1009
namespace f4m_140153940 {
extern __declspec(thread) uint32_t etMemContextS;

struct SavedContext {
    uint32_t context;
};

class BSReadWriteLock;
extern BSReadWriteLock TESForm_AllFormsMapLock;
extern BSReadWriteLock TESForm_AllFormsEditorIDMapLock;
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);

void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);

struct TESForm;

struct FormMapEntry {
    uint32_t key;
    TESForm* value;
    FormMapEntry* next;
};

struct FormMapIterator {
    FormMapEntry* entry;
    FormMapIterator(FormMapEntry* e) : entry(e) {}
};

// Receives the value of a removed entry.
struct RemovedValue {
    TESForm** value;
};

struct FormScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    FormMapEntry* sentinel;
    uint64_t unk18;
    FormMapEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt(FormMapEntry* table, uint32_t hash, const uint32_t& key, const RemovedValue& removed);

    FormMapIterator Find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        FormMapEntry* found = 0;
        if (entries) {
            FormMapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return FormMapIterator(found);
    }

    bool Remove(const uint32_t& key, TESForm*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        RemovedValue out = { &value };
        return BSTScatterTableKernel_ConditionalRemoveAt(entries, hash, key, out);
    }
};

struct FormMap {
    uint64_t unk00;
    FormScatterTable table;

    bool GetAt(const uint32_t& key, TESForm*& value)
    {
        FormMapIterator it = table.Find(key);
        bool found = it.entry != 0;
        if (found) {
            value = it.entry->value;
        }
        return found;
    }
};

extern FormMap* TESForm_pAllForms;

struct FormListeners {
    void BGSSaveLoadGame_RemoveChanges(TESForm* form);
};
extern FormListeners* pSaveLoadGame;

struct FormIDListeners {
    void TESDataHandler_RemoveIDFromDataHandler(uint32_t formID);
};
extern FormIDListeners* DAT_1458cf080;

struct TESForm {
    const void* const* vtable;
    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;

    bool IsFlagBit14Set() const { return (formFlags >> 14) & 1; }

    void TESForm_RemoveFromDataStructures();
};

void TESForm::TESForm_RemoveFromDataStructures()
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x56;
    if (!IsFlagBit14Set() && TESForm_pAllForms) {
        TESForm* removedForm = 0;
        bool removed = false;
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsMapLock);
        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
        TESForm* existing = 0;
        TESForm_pAllForms->GetAt(formID, existing);
        if (!existing || existing == this) {
            TESForm_pAllForms->table.Remove(formID, removedForm);
            removed = true;
        }
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsMapLock);
        if (removed) {
            if (pSaveLoadGame) {
                pSaveLoadGame->BGSSaveLoadGame_RemoveChanges(this);
            }
            if (DAT_1458cf080) {
                DAT_1458cf080->TESDataHandler_RemoveIDFromDataHandler(formID);
            }
        }
    }
    etMemContextS = saved.context;
}
}   // namespace f4m_140153940

// @f4 0x140153ad0
// TESForm::SetNeedToChangeProcess   tesform.cpp:1578
namespace f4m_140153ae0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetNeedToChangeProcess(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x20000u;
    else
        form->formFlags &= ~0x20000u;
}
}   // namespace f4m_140153ae0

// @f4 0x140153af0
// TESForm::SetHasSpokenFlag   tesform.cpp:1499
namespace f4m_140153b00 {
struct Object_140153b00
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void Update(int now); // slot 13

    void TESForm_SetHasSpokenFlag(bool value); // set flag bit 6

    uint8_t  pad08[8];
    uint32_t flags; // 0x10
};

void Object_140153b00::TESForm_SetHasSpokenFlag(bool value)
{
    uint32_t f = flags;
    if (((uint8_t)(f >> 6) & 1) != value)
    {
        if (value)
        {
            flags = f | 0x40;
        }
        else
        {
            flags = f & ~0x40;
        }
        Update(1);
    }
}
}   // namespace f4m_140153b00

// @f4 0x140153b40
// TESForm::SetHavokDeath   tesform.cpp:1555
#pragma push_macro("F4_TESFORM_CHANGE_DECLARATIONS")
namespace f4m_140153b50 {
#ifndef F4_TESFORM_CHANGE_DECLARATIONS
#define F4_TESFORM_CHANGE_DECLARATIONS
class TESForm;
class TESFile;
struct TESFileArray;
struct FormCopyMap;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
};

class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile*);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, FormCopyMap* copies);
    virtual bool AddChange(uint32_t changes);

    bool hasFlag(uint32_t mask) const { return (formFlags & mask) != 0; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
};
#endif

void TESForm_SetHavokDeath(TESForm* form, bool enabled)
{
    const uint32_t mask = 1u << 16;
    if (form->hasFlag(mask) != enabled) {
        if (enabled) {
            form->formFlags |= mask;
        } else {
            form->formFlags &= ~mask;
        }
        form->AddChange(1);
    }
}
}   // namespace f4m_140153b50
#pragma pop_macro("F4_TESFORM_CHANGE_DECLARATIONS")

// @f4 0x140153b90
// TESForm::SetInPlaceableWater   tesform.cpp:1655
namespace f4m_140153ba0 {
struct Object_140153ba0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void Update(int now); // slot 13

    void TESForm_SetInPlaceableWater(bool value); // set flag bit 6

    uint8_t  pad08[8];
    uint32_t flags; // 0x10
};

void Object_140153ba0::TESForm_SetInPlaceableWater(bool value)
{
    uint32_t f = flags;
    if (((uint8_t)(f >> 6) & 1) != value)
    {
        if (value)
        {
            flags = f | 0x40;
        }
        else
        {
            flags = f & ~0x40;
        }
        Update(1);
    }
}
}   // namespace f4m_140153ba0

// @f4 0x140153be0
// TESForm::GetHiResFirstPerson   tesform.cpp:1629
namespace f4m_140153bf0 {
struct Record {
    void* unk00;
    void* unk08;
    uint32_t flags;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t type;
};

bool TESForm_GetHiResFirstPerson(Record* record)
{
    bool result = false;
    uint32_t type = record->type;
    if (type == 0x2b || type == 0x69)
        result = (record->flags >> 30) & 1;
    return result;
}
}   // namespace f4m_140153bf0

// @f4 0x140153c00
// TESForm::SetOnLocalMap   tesform.cpp:1646
namespace f4m_140153c10 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class AlchemyItem : public TESForm {
public:
    void TESForm_SetOnLocalMap(bool enabled);
};

// src: RTTI for AlchemyItem, virtual slot 38; the enabled state clears the inhibiting record flag.
void AlchemyItem::TESForm_SetOnLocalMap(bool enabled)
{
    if (enabled)
        formFlags &= ~0x200u;
    else
        formFlags |= 0x200u;
}
}   // namespace f4m_140153c10

// @f4 0x140153c20
// TESForm::CanBeOnLocalMap   tesform.cpp:1667
namespace f4m_140153c30 {
bool TESForm_CanBeOnLocalMap(int32_t type)
{
    switch (type) {
    case 27:
    case 28:
    case 36:
    case 37:
    case 38:
    case 40:
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_140153c30

// @f4 0x140153c50
// TESForm::SetFormRetainsID   tesform.cpp:1424
namespace f4m_140153c60 {
struct Form_140153c60
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void unk0C();
    virtual void Changed(uint32_t flags); // slot 13
    virtual void unk0E();
    virtual void unk0F();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1A();
    virtual void unk1B();
    virtual void unk1C();
    virtual void unk1D();
    virtual void unk1E();
    virtual void unk1F();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk2A();
    virtual void unk2B();
    virtual void unk2C();
    virtual void unk2D();
    virtual void unk2E();
    virtual void unk2F();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void* GetData(); // slot 51

    void TESForm_SetFormRetainsID(bool value);

    uint8_t  pad08[8];
    uint32_t flags; // 0x10, bit 22
};

// Sets or clears flag bit 22 and, when it changes and the form has data, reports the change.
void Form_140153c60::TESForm_SetFormRetainsID(bool value)
{
    uint32_t f = flags;
    if (static_cast<bool>((f >> 22) & 1) != value)
    {
        if (value)
        {
            f |= 1 << 22;
        }
        else
        {
            f &= ~(1u << 22);
        }
        flags = f;
        if (GetData())
        {
            Changed(1);
        }
    }
}
}   // namespace f4m_140153c60

// @f4 0x140153cb0
// TESForm::IsCreated   tesform.cpp:1690
namespace f4m_140153cc0 {
struct Object
{
	char pad00[0x14];
	unsigned int uiID;
};
extern void* DAT_1458cf080;
void TESDataHandler_IsFormIDCreated(void* apThis, unsigned int auiID);

void TESForm_IsCreated(Object* apThis)
{
	TESDataHandler_IsFormIDCreated(DAT_1458cf080, apThis->uiID);
}
}   // namespace f4m_140153cc0

// @f4 0x140153cd0
// TESForm::SetNonOccluder   tesform.cpp:1300
namespace f4m_140153ce0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask10(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x10;
    } else {
        fields[4] &= ~0x10;
    }
}
}   // namespace f4m_140153ce0

// @f4 0x140153cf0
// TESForm::SetMaster   tesform.cpp:1292
namespace f4m_140153d00 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask1(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x1;
    } else {
        fields[4] &= ~0x1;
    }
}
}   // namespace f4m_140153d00

// @f4 0x140153d10
// TESForm::SetDelete   tesform.cpp:1309
namespace f4m_140153d20 {
// Marks a form deleted or not; when that changes, the form records a change of its form flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type; formFlags, the change type and the flag test after CommonLibF4
// TESForms.h, slots no allowed source names by their offset.
// src: RTTI (TESForm)
class TESForm
{
public:
    enum
    {
        kDeleted = 1u << 5,
        kFormFlagsChange = 1u << 0   // CHANGE_TYPE::kFormFlags
    };

    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual bool AddChange(uint32_t changeFlags);   // src: CommonLibF4 TESForms.h, slot 0x0D

    void TESForm_SetDelete(bool deleted);   // SetDelete (src: CommonLibF4 TESForms.h, slot 0x28)

    unsigned char unknown008[0x8];
    uint32_t formFlags;
};

void TESForm::TESForm_SetDelete(bool deleted)
{
    uint32_t flags = formFlags;
    bool wasDeleted = (flags >> 5) & 1;
    if (wasDeleted != deleted)
    {
        formFlags = deleted ? (flags | kDeleted) : (flags & ~kDeleted);
        AddChange(kFormFlagsChange);
    }
}
}   // namespace f4m_140153d20

// @f4 0x140153d60
// TESForm::SetInitialized   tesform.cpp:1804
namespace f4m_140153d70 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x8;
    } else {
        fields[4] &= ~0x8;
    }
}
}   // namespace f4m_140153d70

// @f4 0x140153d80
// TESForm::SetAltered   tesform.cpp:1452
namespace f4m_140153d90 {
// src: RTTI (TESForm); name from the reconstructed 1.10.984 PDB (modding community), paired by vtable slot
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void SetAltered(bool altered);

    unsigned char unknown008[0x8];
    uint32_t formFlags;   // 10
};

void TESForm::SetAltered(bool altered)
{
    MemoryContextScope scope(0x56);
    if (altered)
        formFlags |= 2;
    else
        formFlags &= ~2u;
}
}   // namespace f4m_140153d90

// @f4 0x140153dd0
// TESForm::SetIgnore   tesform.cpp:1354
namespace f4m_140153de0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetIgnore(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x1000u;
    else
        form->formFlags &= ~0x1000u;
}
}   // namespace f4m_140153de0

// @f4 0x140153df0
// TESForm::SetKnownFlag   tesform.cpp:1515
namespace f4m_140153e00 {
class FlaggedObject
{
public:
    virtual ~FlaggedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D(uint32_t changed);

    uint64_t unk08;
    uint32_t flags;

    bool IsEnabled() const
    {
        return ((flags >> 6) & 1) != 0;
    }

    void TESForm_SetKnownFlag(bool enable);
};

// Sets or clears flag bit 6 and notifies the object when the value changes.
void FlaggedObject::TESForm_SetKnownFlag(bool enable)
{
    if (IsEnabled() != enable)
    {
        if (enable)
            flags |= 0x40;
        else
            flags &= ~0x40;
        Unk0D(1);
    }
}
}   // namespace f4m_140153e00

// @f4 0x140153e40
// TESForm::SetUnlockedFlag   tesform.cpp:1531
namespace f4m_140153e50 {
// src: reasoned name. Sets or clears a bit flag and notifies through a virtual method.
struct Obj
{
    void** vtbl;          // 0x00
    uint8_t pad[0x8];     // 0x08
    uint32_t flags;       // 0x10
};

void TESForm_SetUnlockedFlag(Obj* self, bool enable)
{
    uint32_t f = self->flags;
    bool current = (f >> 16) & 1;
    if (current == enable)
        return;
    if (enable)
        f |= (1u << 16);
    else
        f &= ~(1u << 16);
    self->flags = f;
    ((void(*)(Obj*, int))self->vtbl[13])(self, 1);
}
}   // namespace f4m_140153e50

// @f4 0x140153e90
// TESForm::SetTreatAsPowerFlag   tesform.cpp:1547
namespace f4m_140153ea0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetTreatAsPowerFlag(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x80u;
    else
        form->formFlags &= ~0x80u;
}
}   // namespace f4m_140153ea0

// @f4 0x140153eb0
// TESForm::SetRandomAnim   tesform.cpp:1570
namespace f4m_140153ec0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetRandomAnim(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x10000u;
    else
        form->formFlags &= ~0x10000u;
}
}   // namespace f4m_140153ec0

// @f4 0x140153ed0
// TESForm::SetFireOff   tesform.cpp:1772
namespace f4m_140153ee0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetFireOff(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x80u;
    else
        form->formFlags &= ~0x80u;
}
}   // namespace f4m_140153ee0

// @f4 0x140153ef0
// TESForm::SetTemporary   tesform.cpp:1279
namespace f4m_140153f00 {
class TESForm;
class TESDataHandler;

extern TESDataHandler* pSaveLoadGame;

void TESForm_RemoveFromDataStructures(TESForm* form);
void BGSSaveLoadGame_RemoveChanges(TESDataHandler* handler, TESForm* form);

// A form: its flags at 0x10 (0x4000: temporary).  src: modding community (CommonLibF4 TESForm)
class TESForm {
public:
    void SetTemporary();

    char unk00[0x10];
    uint32_t formFlags;
};

// Marks the form as temporary (not saved) and tells the shared handler about it, if there is one.  src: modding community (CommonLibF4 + Address Library)
void TESForm::SetTemporary()
{
    TESForm_RemoveFromDataStructures(this);
    if (pSaveLoadGame) {
        BGSSaveLoadGame_RemoveChanges(pSaveLoadGame, this);
    }
    formFlags |= 0x4000;
}
}   // namespace f4m_140153f00

// @f4 0x140153f70
// TESForm::SetIgnoreFriendlyHits   tesform.cpp:1593
namespace f4m_140153f80 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetIgnoreFriendlyHits(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x100000u;
    else
        form->formFlags &= ~0x100000u;
}
}   // namespace f4m_140153f80

// @f4 0x140153f90
// TESForm::SetObstacle   tesform.cpp:1601
namespace f4m_140153fa0 {
class TESFileArray;
struct TESForm
{
    virtual ~TESForm();
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetObstacle(TESForm* form, bool enabled)
{
    const uint32_t mask = 1u << 25;
    if (enabled)
        form->formFlags |= mask;
    else
        form->formFlags &= ~mask;
}
}   // namespace f4m_140153fa0

// @f4 0x140153fb0
// TESForm::SetNoAIAcquire   tesform.cpp:1756
namespace f4m_140153fc0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetNoAIAcquire(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x2000000u;
    else
        form->formFlags &= ~0x2000000u;
}
}   // namespace f4m_140153fc0

// @f4 0x140153fd0
// TESForm::SetReflectedByAutoWater   tesform.cpp:1780
namespace f4m_140153fe0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetReflectedByAutoWater(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x10000000u;
    else
        form->formFlags &= ~0x10000000u;
}
}   // namespace f4m_140153fe0

// @f4 0x140153ff0
// TESForm::SetLockMultiBound   tesform.cpp:1788
namespace f4m_140154000 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetLockMultiBound(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x80000000u;
    else
        form->formFlags &= ~0x80000000u;
}
}   // namespace f4m_140154000

// @f4 0x140154010
// TESForm::SetGlobalConstant   tesform.cpp:1796
namespace f4m_140154020 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask40(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x40;
    } else {
        fields[4] &= ~0x40;
    }
}
}   // namespace f4m_140154020

// @f4 0x140154030
// TESForm::SetChildCanUse   tesform.cpp:1608
namespace f4m_140154040 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetChildCanUse(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x20000000u;
    else
        form->formFlags &= ~0x20000000u;
}
}   // namespace f4m_140154040

// @f4 0x140154050
// TESForm::SetPersistentFlag   tesform.cpp:1616
namespace f4m_140154060 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetPersistentFlag(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x400u;
    else
        form->formFlags &= ~0x400u;
}
}   // namespace f4m_140154060

// @f4 0x140154070
// TESForm::SetDisabled   tesform.cpp:1812
#pragma push_macro("F4_TESFORM_CHANGE_DECLARATIONS")
namespace f4m_140154080 {
#ifndef F4_TESFORM_CHANGE_DECLARATIONS
#define F4_TESFORM_CHANGE_DECLARATIONS
class TESForm;
class TESFile;
struct TESFileArray;
struct FormCopyMap;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
};

class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile*);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, FormCopyMap* copies);
    virtual bool AddChange(uint32_t changes);

    bool hasFlag(uint32_t mask) const { return (formFlags & mask) != 0; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
};
#endif

void TESForm_SetDisabled(TESForm* form, bool enabled)
{
    const uint32_t mask = 1u << 11;
    if (form->hasFlag(mask) != enabled) {
        if (enabled) {
            form->formFlags |= mask;
        } else {
            form->formFlags &= ~mask;
        }
        form->AddChange(1);
    }
}
}   // namespace f4m_140154080
#pragma pop_macro("F4_TESFORM_CHANGE_DECLARATIONS")

// @f4 0x1401540c0
// TESForm::SetEmpty   tesform.cpp:1364
namespace f4m_1401540d0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetEmpty(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x2000u;
    else
        form->formFlags &= ~0x2000u;
}
}   // namespace f4m_1401540d0

// @f4 0x1401540e0
// TESForm::SetResetDestruct   tesform.cpp:1376
namespace f4m_1401540f0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetResetDestruct(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x2000u;
    else
        form->formFlags &= ~0x2000u;
}
}   // namespace f4m_1401540f0

// @f4 0x140154100
// TESForm::SetDestroyed   tesform.cpp:1388
#pragma push_macro("F4_TESFORM_CHANGE_DECLARATIONS")
namespace f4m_140154110 {
#ifndef F4_TESFORM_CHANGE_DECLARATIONS
#define F4_TESFORM_CHANGE_DECLARATIONS
class TESForm;
class TESFile;
struct TESFileArray;
struct FormCopyMap;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
};

class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile*);
    virtual bool LoadPartial(TESFile*);
    virtual bool LoadEdit(TESFile*);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, FormCopyMap* copies);
    virtual bool AddChange(uint32_t changes);

    bool hasFlag(uint32_t mask) const { return (formFlags & mask) != 0; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
};
#endif

void TESForm_SetDestroyed(TESForm* form, bool enabled)
{
    const uint32_t mask = 1u << 23;
    if (form->hasFlag(mask) != enabled) {
        if (enabled) {
            form->formFlags |= mask;
        } else {
            form->formFlags &= ~mask;
        }
        form->AddChange(1);
    }
}
}   // namespace f4m_140154110
#pragma pop_macro("F4_TESFORM_CHANGE_DECLARATIONS")

// @f4 0x140154150
// TESForm::SetDestructible   tesform.cpp:1401
namespace f4m_140154160 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetDestructible(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x1000000u;
    else
        form->formFlags &= ~0x1000000u;
}
}   // namespace f4m_140154160

// @f4 0x140154170
// TESForm::SetVATSTargetOverride   tesform.cpp:1409
namespace f4m_140154180 {
class FlagOwner
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Refresh(int32_t mode);

    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unkBits00 : 26;
    uint32_t unkBit26 : 1;
    uint32_t unkBits27 : 5;
};

// Sets or clears flag bit 26 and refreshes the object when the value changes.
void TESForm_SetVATSTargetOverride(FlagOwner* owner, bool state)
{
    bool current = owner->unkBit26;
    if (current != state)
    {
        if (state)
            owner->unkBit26 = 1;
        else
            owner->unkBit26 = 0;
        owner->Refresh(1);
    }
}
}   // namespace f4m_140154180

// @f4 0x1401541c0
// TESForm::SetHasResults   tesform.cpp:1444
namespace f4m_1401541d0 {
class TESForm {
public:
    virtual ~TESForm();
    uint32_t GetFormType() const { return formType; }
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

void TESForm_SetHasResults(TESForm* form, bool enabled)
{
    if (enabled)
        form->formFlags |= 0x2000u;
    else
        form->formFlags &= ~0x2000u;
}
}   // namespace f4m_1401541d0

// @f4 0x1401541e0
// TESForm::IsDefaultForm   tesform.cpp:1827
namespace f4m_1401541f0 {
// Answers whether the value lies in the accepted window: one through 2047 inclusive.
// Zero is not accepted, and neither is anything above the last accepted value, so the
// window is written with both of its real bounds rather than as a pair of exclusions.
bool TESForm_IsDefaultForm(unsigned int value)
{
    if (value >= 1 && value <= 2047)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_1401541f0

// @f4 0x140154200
// TESForm::IsDefaultForm   tesform.cpp:2086
namespace f4m_140154210 {
// Reasoned: whether the id at 0x14 is in 1..2047.
struct FUN_140154210_Object
{
    bool TESForm_IsDefaultForm_2() const;

    uint8_t  unk00[0x14];
    uint32_t id; // 0x14
};

bool FUN_140154210_Object::TESForm_IsDefaultForm_2() const
{
    return id - 1 <= 0x7FE ? true : false;
}
}   // namespace f4m_140154210

// @f4 0x1401544c0
// TESForm::LoadSoundTagComponent   tesform.cpp:2079
namespace f4m_1401544d0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual unsigned __int64 V70();
};

void BGSSoundTagComponent_Load(unsigned __int64, unsigned __int64);

void TESForm_LoadSoundTagComponent(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = apThis->V70();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	BGSSoundTagComponent_Load(v0, auiArg1);
	return;
	}
}
}   // namespace f4m_1401544d0

// @f4 0x140154510
// TESForm::LoadForm   tesform.cpp:2175
namespace f4m_140154520 {
// src: reasoned name

void* TESFile_LoadForm(void*, void*);

void* TESForm_LoadForm(char* rcx, char* rdx)
{
    return TESFile_LoadForm(rdx, rcx);
}
}   // namespace f4m_140154520

// @f4 0x140154530
// TESForm::Copy   tesform.cpp:2237
namespace f4m_140154540 {
// Does nothing (an empty override or callback).
void TESForm_Copy()
{
}
}   // namespace f4m_140154540

// @f4 0x140154600
// TESForm::CopyAllComponents   tesform.cpp:2256
namespace f4m_140154610 {
void FormComponentCollection_ctor(uint64_t);
void FormComponentCollection_InitFormComponentArray(uint64_t, uint64_t);
void FormComponentCollection_CopyAllComponents(uint64_t, uint64_t);
void FormComponentCollection_dtor(uint64_t);

void TESForm_CopyAllComponents(uint64_t argument1,uint64_t argument2)

{
  uint8_t value1 [368];
  uint8_t value2 [368];
  
  FormComponentCollection_ctor((uint64_t)(value2));
  FormComponentCollection_ctor((uint64_t)(value1));
  FormComponentCollection_InitFormComponentArray((uint64_t)(value2),(uint64_t)(argument1));
  FormComponentCollection_InitFormComponentArray((uint64_t)(value1),(uint64_t)(argument2));
  FormComponentCollection_CopyAllComponents((uint64_t)(value2),(uint64_t)(value1));
  FormComponentCollection_dtor((uint64_t)(value1));
  FormComponentCollection_dtor((uint64_t)(value2));
  return;
}
}   // namespace f4m_140154610

// @f4 0x140154690
// TESForm::InitAllComponents   tesform.cpp:2267
namespace f4m_1401546a0 {
extern "C" void FormComponentCollection_ctor(void* self);
extern "C" void FormComponentCollection_InitFormComponentArray(void* self, void* arg);
extern "C" void FormComponentCollection_InitAllComponents(void* self, void* arg);
extern "C" void FormComponentCollection_dtor(void* self);

extern "C" void TESForm_InitAllComponents(void* arg)
{
    uint8_t buffer[0x170];
    FormComponentCollection_ctor(buffer);
    FormComponentCollection_InitFormComponentArray(buffer, arg);
    FormComponentCollection_InitAllComponents(buffer, arg);
    FormComponentCollection_dtor(buffer);
}
}   // namespace f4m_1401546a0

// @f4 0x1401546e0
// TESForm::BelongsInGroup   tesform.cpp:2387
namespace f4m_1401546f0 {
struct EffectShaderFilter {
    unsigned int category;
    unsigned int reserved;
    unsigned int identifier;
    unsigned int options;
};

struct ShaderLookupEntry {
    unsigned int identifier;
    char reserved[20];
};

struct TESEffectShader {
    char base[0x1A];
    unsigned char lookupIndex;
};

extern unsigned int DAT_1436d6810;
extern ShaderLookupEntry DAT_1436d67e0[];

bool TESForm_BelongsInGroup(const TESEffectShader* shader, const EffectShaderFilter* filter) {
    bool result = false;
    if (filter && filter->category == DAT_1436d6810 && filter->options == 0) {
        if (filter->identifier == DAT_1436d67e0[shader->lookupIndex].identifier) {
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1401546f0

// @f4 0x140154730
// TESForm::CreateGroupData   tesform.cpp:2409
namespace f4m_140154740 {
// Fills a record header for the form when there is a header and no parent group: the form record's code, the form type's code as the flags, everything else zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// FORM after CommonLibF4 TESFile.h.
struct FORM
{
    uint32_t form;             // 00
    uint32_t length;           // 04
    uint32_t flags;            // 08
    uint32_t formID;           // 0C
    uint32_t versionControl;   // 10
    uint16_t formVersion;      // 14
    uint16_t vcVersion;        // 16
};

struct FORM_GROUP;

// One entry of the game's table of form types; the record code is named in our own words.
struct FormTypeEntry
{
    uint32_t recordCode;   // 00
    unsigned char unknown04[0x14];
};

extern FormTypeEntry DAT_1436d67e0[];   // the form type table

// src: RTTI (TESForm); formType after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();
    void TESForm_CreateGroupData(FORM* header, FORM_GROUP* group);   // TESForm's CreateGroupData

    unsigned char unknown008[0x12];
    uint8_t formType;   // 1A
};

void TESForm::TESForm_CreateGroupData(FORM* header, FORM_GROUP* group)
{
    if (header && !group)
    {
        header->form = DAT_1436d67e0[2].recordCode;
        header->formID = 0;
        header->flags = DAT_1436d67e0[formType].recordCode;
        header->length = 0;
        header->versionControl = 0;
        header->formVersion = 0;
        header->vcVersion = 0;
    }
}
}   // namespace f4m_140154740

// @f4 0x140154770
// TESForm::IsParentForm   tesform.cpp:2645
namespace f4m_140154780 {
// Always false (a trivial override).
bool TESForm_IsParentForm()
{
    return false;
}
}   // namespace f4m_140154780

// @f4 0x140154780
// TESForm::IsParentFormTree   tesform.cpp:2652
namespace f4m_140154790 {
// Always false (a trivial override).
bool TESForm_IsParentFormTree()
{
    return false;
}
}   // namespace f4m_140154790

// @f4 0x140154790
// TESForm::SetInGameFormFlags   tesform.cpp:5356
namespace f4m_1401547a0 {
// Sets or clears bits in a word of the object it is given, then hands the object to one of the
// slots of that object's own table and answers with what the slot answers.  The third argument
// picks which of the two happens: when it is set, the bits named by the second argument are turned
// on in the word; when it is clear, exactly those bits are turned off and every other bit of the
// word is left as it was.  The hand-off is the last thing done and is left to answer for this
// function: it goes to the slot by jump, with the object and the flag 1.
// src: no name is recoverable for this function.  Nothing in the executable points at it as data -
// its cross-references are all code, so it sits in no table of pointers and is not itself a table
// body - and it reads no string; the table it jumps through belongs to its argument, not to it.
// The two operations and the flag they are chosen by are what it is called here for.

// The object, as far as this function sees it: the table it dispatches through, and the word at
// +0x18 whose bits are written here.
struct BitsOwner_1401547a0
{
    void**        table;   // 0x00 its own table; the slot at +0x68 is what this hands the object to
    unsigned char gap_08[0x10];
    uint16_t      bits;    // 0x18
};

// What that slot is called with: the object, and a flag this function passes as 1.  Whatever it
// answers becomes this function's answer unchanged.
typedef bool (*Handoff_1401547a0)(BitsOwner_1401547a0* self, uint32_t flag);

bool TESForm_SetInGameFormFlags(BitsOwner_1401547a0* self, uint16_t mask, bool setNotClear)
{
    if (setNotClear)
    {
        self->bits |= mask;
    }
    else
    {
        self->bits &= (uint16_t)~mask;
    }

    return ((Handoff_1401547a0)self->table[0x68 / sizeof(void*)])(self, 1);
}
}   // namespace f4m_1401547a0

// @f4 0x1401547c0
// TESForm::GetFormIDWithoutIndex   tesform.cpp:3932
namespace f4m_1401547d0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt14ByFFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[5]) & 0xffffff;
}
}   // namespace f4m_1401547d0

// @f4 0x1401547d0
// TESForm::FormIDMatchesWithoutIndex   tesform.cpp:3940
namespace f4m_1401547e0 {
// Reasoned: whether the form id at 0x14 matches in its low 24 bits (the same object in any file).
struct FUN_1401547e0_Form
{
    bool TESForm_FormIDMatchesWithoutIndex(uint32_t formID) const;

    uint8_t  unk00[0x14];
    uint32_t formID; // 0x14
};

bool FUN_1401547e0_Form::TESForm_FormIDMatchesWithoutIndex(uint32_t id) const
{
    return ((formID ^ id) & 0xFFFFFF) == 0;
}
}   // namespace f4m_1401547e0

// @f4 0x1401549e0
// TESForm::AddCompileIndex   tesform.cpp:4026
namespace f4m_1401549f0 {
class TESFile;

TESFile* TESFile_GetIndexFile(TESFile* file, uint32_t index);
void TESFile_AdjustFormIDFileIndex(TESFile* file, uint32_t& id);

// A form.  src: modding community (CommonLibF4 TESForm)
class TESForm {
public:
    static void AddCompileIndex(uint32_t& id, TESFile* file);
};

// Turns a file-relative form id into a load-order one (hard-coded ids 1-0x7ff stay as they are).  src: modding community (CommonLibF4 + Address Library)
void TESForm::AddCompileIndex(uint32_t& id, TESFile* file)
{
    if (id - 1 > 0x7FE && file) {
        TESFile* master = TESFile_GetIndexFile(file, (id >> 24) + 1);
        if (!master) {
            master = file;
        }
        TESFile_AdjustFormIDFileIndex(master, id);
    }
}
}   // namespace f4m_1401549f0

// @f4 0x140154a40
// TESForm::ReleaseFormDataStructures   tesform.cpp:977
namespace f4m_140154a50 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
};
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(void* manager, uint32_t* state) throw();
void BSTScatterTableBase_dtor(void* object) throw();
void TESForm_AllFormsByEditorID_dtor(void* object) throw();

struct ScopedMemoryContext_140154a50
{
    explicit ScopedMemoryContext_140154a50(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_140154a50() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Block_140154a50
{
    char pad[8];
    char body[8];
};

extern Block_140154a50* TESForm_pAllForms;
extern void* TESForm_pAllFormsByEditorID;

void TESForm_ReleaseFormDataStructures()
{
    ScopedMemoryContext_140154a50 scope(0x62);
    Block_140154a50* a = TESForm_pAllForms;
    if (a)
    {
        BSTScatterTableBase_dtor(a->body);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(a, false);
        TESForm_pAllForms = 0;
    }
    void* b = TESForm_pAllFormsByEditorID;
    if (b)
    {
        TESForm_AllFormsByEditorID_dtor(b);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(b, false);
        TESForm_pAllFormsByEditorID = 0;
    }
}
}   // namespace f4m_140154a50

// @f4 0x140154b30
// TESForm::GetFormComponent   tesform.cpp:679
namespace f4m_140154b40 {
// src: RTTI
struct TESForm {
    void* unk00;
    void* unk08;
    void* unk10;
    uint16_t unk18;
    uint8_t formType;
};

typedef void* (*FormComponentFactory)(TESForm* form, uint32_t signature, void* request);

extern FormComponentFactory DAT_1458d36f0[];

static inline FormComponentFactory& GetFactory(uint32_t type)
{
    return DAT_1458d36f0[type];
}

void* TESForm_GetFormComponent(TESForm* form, uint32_t signature, void* request)
{
    if (GetFactory(form->formType))
        return GetFactory(form->formType)(form, signature, request);
    return 0;
}
}   // namespace f4m_140154b40

// @f4 0x140154b50
// TESForm::GetFormComponent   tesform.cpp:691
namespace f4m_140154b60 {
// addr: 0x140154b60
// src: reasoned name

struct D140154b60 {
    char pad[0x1a];
    uint8_t index;
};

typedef int (*Fn140154b60)(void*, int, int);
extern Fn140154b60 DAT_1458d36f0[];

int TESForm_GetFormComponent_2(D140154b60* self, int a, int b)
{
    auto callAt = [](uint8_t i, D140154b60* s, int x, int y) { return DAT_1458d36f0[i](s, x, y); };
    if (DAT_1458d36f0[self->index])
        return callAt(self->index, self, a, b);
    return 0;
}
}   // namespace f4m_140154b60

// @f4 0x140154b70
// TESForm::InitializeFormDataStructures   tesform.cpp:957
namespace f4m_140154b80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
struct MemoryManager {
  void *MemoryManager_Allocate(size_t, unsigned, bool);
  static MemoryManager *GetSingleton() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
  }
};
extern __declspec(thread) unsigned etMemContextS;
struct ScatterEntry {
  unsigned __int64 key, value;
  ScatterEntry *next;
};
struct ScatterTable {
  char policies[12];
  unsigned capacity, free, good;
  const void *sentinel;
  void *allocator;
  ScatterEntry *entries;
  static unsigned bucketCount(unsigned requested) {
    unsigned n = 1, shifts = 31;
    while (n < requested && shifts--)
      n *= 2;
    return n;
  }
  void setCapacity(unsigned n, const void *end) {
    capacity = n;
    free = n;
    good = n;
    sentinel = end;
  }
  void clearLinks() {
    if (entries) {
      unsigned count = capacity;
      ScatterEntry *entry = entries;
      while (count--)
        (entry++)->next = 0;
    }
  }
};
extern ScatterTable *TESForm_pAllForms;
extern ScatterTable *TESForm_pAllFormsByEditorID;
extern const unsigned DAT_1436d776c, DAT_1436d7768;
struct MemoryContext {
  unsigned prev;
  explicit MemoryContext(unsigned n) : prev(etMemContextS) {
    etMemContextS = n;
  }
  void restore() const { etMemContextS = prev; }
};
void TESForm_InitializeFormDataStructures() {
  MemoryContext context(98);
  if (!TESForm_pAllForms) {
    void *block = MemoryManager::GetSingleton()->MemoryManager_Allocate(
        sizeof(ScatterTable), 0, false);
    if (block) {
      ScatterTable *table = new (block) ScatterTable;
      unsigned n = ScatterTable::bucketCount(262144);
      table->setCapacity(n, &DAT_1436d776c);
      table->entries = static_cast<ScatterEntry *>(
          MemoryManager::GetSingleton()->MemoryManager_Allocate(n * sizeof(ScatterEntry),
                                                       0, false));
      table->clearLinks();
      TESForm_pAllForms = table;
    } else
      TESForm_pAllForms = 0;
  }
  if (!TESForm_pAllFormsByEditorID) {
    void *block = MemoryManager::GetSingleton()->MemoryManager_Allocate(
        sizeof(ScatterTable), 0, false);
    if (block) {
      ScatterTable *table = new (block) ScatterTable;
      unsigned n = ScatterTable::bucketCount(4001);
      table->setCapacity(n, &DAT_1436d7768);
      table->entries = static_cast<ScatterEntry *>(
          MemoryManager::GetSingleton()->MemoryManager_Allocate(n * sizeof(ScatterEntry),
                                                       0, false));
      table->clearLinks();
      TESForm_pAllFormsByEditorID = table;
    } else
      TESForm_pAllFormsByEditorID = 0;
  }
  context.restore();
}
}   // namespace f4m_140154b80

// @f4 0x140154da0
// TESForm::FreeFormBuffer   tesform.cpp:2634
namespace f4m_140154db0 {
class MemoryManager;
class TESForm;
class MemoryManager {
    friend class TESForm;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESForm {
public:
    void FreeFormBuffer();
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * TESForm_pFormBuffer;
extern __declspec(thread) uint32_t etMemContextS;

// src: PC_PDB_2019 0x140154db0
void TESForm::FreeFormBuffer()
{
    uint8_t *self = (uint8_t *)this;
    struct { uint32_t v; } w_v1;
    uint8_t *v2;
    bool v4;

    v2 = TESForm_pFormBuffer;
    v4 = DAT_1438cce00 != 2;
    w_v1.v = etMemContextS;
    etMemContextS = 0x62;
    if (v4) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v2), false);
    etMemContextS = w_v1.v;
    TESForm_pFormBuffer = (uint8_t *)0x0;
    return;
}
}   // namespace f4m_140154db0

// @f4 0x140154e30
// TESForm::GetFilledSlots   tesform.cpp:6473
namespace f4m_140154e40 {
extern "C" void* BGSBipedObjectForm_GetFormAsBipedObject(void* obj);

struct Cls_140154e40;

struct Vtbl_140154e40 {
    uint8_t unk00[0x240];
    uint32_t (__fastcall* GetSomething)(Cls_140154e40* self);
};

struct Cls_140154e40 {
    Vtbl_140154e40* vtable;
};

extern "C" uint32_t TESForm_GetFilledSlots(Cls_140154e40* self)
{
    void* sub = BGSBipedObjectForm_GetFormAsBipedObject(self);
    if (sub != nullptr) {
        return *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(sub) + 8);
    }
    uint32_t result = self->vtable->GetSomething(self);
    if (result == 0xFFFFFFFFU) {
        result = 0;
    }
    return result;
}
}   // namespace f4m_140154e40

// @f4 0x140154e70
// TESForm::GetFilledSlotsImpl   tesform.cpp:6492
namespace f4m_140154e80 {
int TESForm_GetFilledSlotsImpl()
{
    return -1;
}
}   // namespace f4m_140154e80

// @f4 0x140154e80
// TESForm::GetDesirability   tesform.cpp:6501
namespace f4m_140154e90 {
float TESForm_GetDesirability()
{
    return 0.0f;
}
}   // namespace f4m_140154e90

// @f4 0x140154e90
// GetAsActor   tesform.cpp:7685
namespace f4m_140154ea0 {
struct TargetStruct
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" TargetStruct* GetAsActor_f(TargetStruct* self)
{
    if (self != nullptr)
    {
        if (self->unk1a == 0x41)
        {
            return self;
        }
    }
    return nullptr;
}
}   // namespace f4m_140154ea0

// @f4 0x140154eb0
// GetAsActor   tesform.cpp:7693
namespace f4m_140154ec0 {
struct TargetStruct
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" TargetStruct* GetAsActor_2(TargetStruct* self)
{
    if (self != nullptr)
    {
        if (self->unk1a == 0x41)
        {
            return self;
        }
    }
    return nullptr;
}
}   // namespace f4m_140154ec0

// @f4 0x140154ed0
// TESFormUtils::IsSpellForm   tesform.cpp:5334
namespace f4m_140154ee0 {
struct Form140154ee0 {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

// True for forms of type 0x19 or 0x1A.
bool TESFormUtils_IsSpellForm(Form140154ee0* form)
{
    bool result = false;
    if (form) {
        int type = form->formType;
        if (type >= 0x19 && type <= 0x1A)
            result = true;
    }
    return result;
}
}   // namespace f4m_140154ee0

// @f4 0x140154f00
// BGSTypedFormValuePair::GetFormValuePair   tesform.cpp:6528
namespace f4m_140154f10 {
struct KeyedEntry {
    void* key;
    void* value;
};

// A small BSTArray of keyed entries.  src: modding community (BSTArray)
struct KeyedEntryArray {
    KeyedEntry* begin() const { return size == 0 ? 0 : data; }
    KeyedEntry* end() const { return size == 0 ? 0 : data + size; }

    KeyedEntry* Find(void* key) {
        for (KeyedEntry* it = begin(), *last = end(); it != last; ++it) {
            if (it->key == key) {
                return it;
            }
        }
        return 0;
    }

    KeyedEntry* data;
    uint64_t capacity;
    uint32_t size;
};

// Returns the entry whose key is key, or null.
KeyedEntry* BGSTypedFormValuePair_GetFormValuePair(KeyedEntryArray* array, void* key) {
    return array ? array->Find(key) : 0;
}
}   // namespace f4m_140154f10

// @f4 0x140154f50
// BGSTypedFormValuePair::GetFormValue   tesform.cpp:6550
namespace f4m_140154f60 {
class TESForm;

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int integer;
    float real;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair> FormValues;

inline const Pair* FindPair(FormValues* values, const TESForm* form)
{
    if (values) {
        const Pair* pair = values->begin();
        const Pair* end = values->end();
        const Pair* result = nullptr;
        while (pair != end) {
            if (pair->first == form) {
                result = pair;
                break;
            }
            ++pair;
        }
        return result;
    }
    return 0;
}

// src: PC_PDB_2019 0x140154f60
unsigned int GetFormValue(FormValues* values, const TESForm* form)
{
    const Pair* pair = FindPair(values, form);
    return pair ? pair->second.integer : 0;
}
}
}   // namespace f4m_140154f60

// @f4 0x140154fa0
// BGSTypedFormValuePair::GetFormValueFloat   tesform.cpp:6559
namespace f4m_140154fb0 {
class TESForm;

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!size)
            return nullptr;
        return static_cast<T*>(data);
    }

    T* end()
    {
        if (!size)
            return nullptr;
        return static_cast<T*>(data) + size;
    }
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int integer;
    float real;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair> FormValues;

inline const Pair* FindPair(FormValues* values, const TESForm* form)
{
    if (values) {
        const Pair* pair = values->begin();
        const Pair* end = values->end();
        const Pair* result = nullptr;
        while (pair != end) {
            if (pair->first == form) {
                result = pair;
                break;
            }
            ++pair;
        }
        return result;
    }
    return nullptr;
}

// src: PC_PDB_2019 0x140154fb0
float GetFormValueFloat(FormValues* apPairs, const TESForm* apForm)
{
    const Pair* pair = FindPair(apPairs, apForm);
    return pair ? pair->second.real : 0.0f;
}
}
}   // namespace f4m_140154fb0

// @f4 0x140155270
// BGSTypedFormValuePair::RemoveForm   tesform.cpp:6615
namespace f4m_140155280 {
void BSTArrayBase_dtor(void* apBase);        // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(void* apAllocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void Deallocate(void* apMemory, bool abAligned);
};
extern char DAT_1438cc980[];       // MemoryManager singleton buffer
extern uint32_t DAT_1438cce00;     // MemoryManager init fence
__forceinline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class TESForm;

class BGSTypedFormValuePair {
public:
    union SharedVal {
        uint32_t uiValue;
        float fValue;
    };
    struct FormPair {   // BSTTuple<TESForm*, SharedVal>
        TESForm* first;
        SharedVal second;
    };
    class PairArray {   // BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>
    public:
        ~PairArray() {
            if (Allocator.data) {
                Allocator.Deallocate();
                Base.size = 0;
            }
            BSTArrayBase_dtor(&Base);
            BSTArrayHeapAllocator_dtor(&Allocator);
        }
        FormPair* begin() const { return Base.size == 0 ? 0 : static_cast<FormPair*>(Allocator.data); }
        FormPair* end() const { return Base.size == 0 ? 0 : static_cast<FormPair*>(Allocator.data) + Base.size; }
        bool empty() const { return Base.size == 0; }
        __forceinline uint32_t Find(const TESForm* apForm) const {
            uint32_t uiIndex = 0;
            for (const FormPair* pPair = begin(), *pEnd = end(); pPair != pEnd; ++pPair, ++uiIndex) {
                if (pPair->first == apForm)
                    return uiIndex;
            }
            return 0xffffffff;
        }
        void RemoveAt(uint32_t auiIndex) {
            if (Base.size == 1) {
                if (Allocator.data)
                    Base.size = 0;
            } else {
                Base.MoveItems(Allocator.data, auiIndex, auiIndex + 1, Base.size - auiIndex - 1, sizeof(FormPair));
                --Base.size;
            }
        }
        BSTArrayHeapAllocator Allocator;   // 00
        BSTArrayBase Base;                 // 10
    };
    static void RemoveForm(PairArray*& arpPairs, const TESForm* apForm);
};

// src: PC_PDB_2019 0x140155280
void BGSTypedFormValuePair::RemoveForm(PairArray*& arpPairs, const TESForm* apForm) {
    if (arpPairs) {
        uint32_t uiIndex = arpPairs->Find(apForm);
        if (uiIndex != 0xffffffff) {
            arpPairs->RemoveAt(uiIndex);
            if (arpPairs->empty()) {
                PairArray* pPairs = arpPairs;
                if (pPairs) {
                    pPairs->~PairArray();
                    GetMemoryManager().Deallocate(pPairs, false);
                }
                arpPairs = 0;
            }
        }
    }
}
}   // namespace f4m_140155280

// @f4 0x1401553a0
// BGSTypedFormValuePair::Copy   tesform.cpp:6869
namespace f4m_1401553b0 {
// A heap block holding an item array: the heap allocator lives at offset 0 and
// the element count at offset 0x10.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BGSTypedFormValuePair_Clear(ItemArray** self);
void MemoryManager_UpdateInitState(void* memoryManager, uint32_t* initState);
ItemArray* MemoryManager_Allocate(void* memoryManager, size_t size, uint32_t alignment, bool aligned);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArray_CopyTo(const ItemArray* src, ItemArray* dest);

extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// Replaces *self with a freshly allocated copy of src's items.
// src: reasoned name (deep-copies an item array into a new heap block)
void CopyItemArray(ItemArray** self, ItemArray* src)
{
    BGSTypedFormValuePair_Clear(self);

    if (src) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        ItemArray* copy = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ItemArray), 0, false);
        if (copy) {
            BSTArrayHeapAllocator_ctor(&copy->allocator);
            BSTArrayBase_ctor(&copy->base);
        } else {
            copy = 0;
        }

        *self = copy;
        BSTArray_CopyTo(src, copy);
    }
}
}   // namespace f4m_1401553b0

// @f4 0x140155440
// BGSTypedFormValuePair::Clear   tesform.cpp:6685
namespace f4m_140155450 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void BGSTypedFormValuePair_Clear(int64_t *argument1)

{
  int64_t *value1;
  
  value1 = (int64_t *)*argument1;
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    *argument1 = 0;
    return;
  }
  *argument1 = 0;
  return;
}
}   // namespace f4m_140155450

// @f4 0x1401554e0
// BGSTypedFormValuePair::CountPairs   tesform.cpp:6696
namespace f4m_1401554f0 {
// src: REASONED reads the selected field, or returns zero for a null pointer.
uint32_t ReadDwordAt10OrZero(const uint32_t* fields) {
    if (fields) {
        return fields[4];
    }
    return 0;
}
}   // namespace f4m_1401554f0

// @f4 0x140155500
// BGSTypedFormValuePair::FindIndexForForm   tesform.cpp:6705
namespace f4m_140155510 {
class TESForm;

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int integer;
    float real;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair> FormValues;

// src: PC_PDB_2019 0x140155510
unsigned int FindIndexForForm(const TESForm* form, FormValues* values)
{
    if (values) {
        unsigned int index = 0;
        for (const Pair& pair : *values) {
            if (pair.first == form)
                return index;
            ++index;
        }
    }
    return static_cast<unsigned int>(-1);
}
}
}   // namespace f4m_140155510

// @f4 0x140155550
// BGSTypedFormValuePair::GetPairAtIndex   tesform.cpp:6731
namespace f4m_140155560 {
struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase {};

// src: reasoned name; returns the selected sixteen-byte record when its index is in range.
void* GetArrayRecordIfInRange(const RecordArray* array, uint32_t index)
{
    if (array && index < array->size)
        return static_cast<uint8_t*>(array->data) + static_cast<uint64_t>(index) * 16;
    return 0;
}
}   // namespace f4m_140155560

// @f4 0x140155570
// BGSTypedFormValuePair::ModValues   tesform.cpp:6651
namespace f4m_140155580 {
struct Form;
struct ModifierContext;
struct ValueEntries;

struct ValueTable
{
    ValueEntries* entries;
};

struct ScaledValue
{
    uint32_t formId;
    float value;
    uint32_t flags;
    int16_t rankStepPercent;

    enum Mode
    {
        SetValue,
        AddScaledSource,
        AddValue
    };

    Mode GetMode() const
    {
        return static_cast<Mode>((flags >> 11) & 3);
    }
};

Form* Property_Mod_GetPairForm(const ScaledValue* value);
uint32_t BGSTypedFormValuePair_GetFormValue(const ValueEntries* entries, const Form* form);
void BGSTypedFormValuePair_SetFormValue(ValueTable* values, const Form* form, uint32_t value);

void BGSTypedFormValuePair_ModValues(ValueTable* values, const ScaledValue* modifier, const ModifierContext* context,
    const ValueEntries* source, uint8_t rank)
{
    Form* form = Property_Mod_GetPairForm(modifier);
    if (form)
    {
        const int additionalRanks = rank ? rank - 1 : 0;
        const float amount = (modifier->rankStepPercent * 0.01f) * additionalRanks + modifier->value;
        switch (modifier->GetMode())
        {
        case ScaledValue::SetValue:
            BGSTypedFormValuePair_SetFormValue(values, form, static_cast<uint32_t>(amount));
            break;

        case ScaledValue::AddScaledSource:
        {
            float sourceAmount = static_cast<float>(BGSTypedFormValuePair_GetFormValue(source, form)) * amount;
            sourceAmount += static_cast<float>(BGSTypedFormValuePair_GetFormValue(values->entries, form));
            BGSTypedFormValuePair_SetFormValue(values, form, static_cast<uint32_t>(sourceAmount));
            break;
        }

        case ScaledValue::AddValue:
        {
            const float current = static_cast<float>(BGSTypedFormValuePair_GetFormValue(values->entries, form));
            BGSTypedFormValuePair_SetFormValue(values, form, static_cast<uint32_t>(current + amount));
            break;
        }
        }
    }
}
}   // namespace f4m_140155580

// @f4 0x140155b40
// BGSTypedFormValuePair::ChangeIntToFloat   tesform.cpp:6857
namespace f4m_140155b50 {
class TESForm;

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* result = 0;
        if (size)
            result = static_cast<T*>(data);
        return result;
    }

    T* end()
    {
        T* result = 0;
        if (size)
            result = static_cast<T*>(data) + size;
        return result;
    }
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int integer;
    float real;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair> FormValues;

// src: PC_PDB_2019 0x140155b50
void ChangeIntToFloat(FormValues*& values)
{
    if (values) {
        for (Pair& pair : *values)
            pair.second.real = static_cast<float>(pair.second.integer);
    }
}
}
}   // namespace f4m_140155b50

// @f4 0x140155ba0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140155bb0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140155bb0

// @f4 0x140155bb0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140155bc0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140155bc0

// @f4 0x140155c00
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140155c10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140155c10

// @f4 0x140155c50
// `anonymous namespace'::GetFormFactory   tesform.cpp:369
namespace f4m_140155c60 {
// src: PC_PDB_2019 0x140155c60

class IFormFactory
{
public:
    virtual ~IFormFactory();
    virtual unsigned int GetFormType();
    virtual const char* GetName();
};

extern bool DAT_1458d36c3;
extern IFormFactory* DAT_1458d3bf0[0x9F];

namespace
{
    IFormFactory* GetFormFactory(const char* apName)
    {
        IFormFactory* pFactory = nullptr;
        if (!DAT_1458d36c3)
        {
            memset(DAT_1458d3bf0, 0, sizeof(DAT_1458d3bf0));
            DAT_1458d36c3 = true;
        }

        for (uint32_t i = 0; i < 0x9F; i++)
        {
            if (DAT_1458d3bf0[i])
            {
                const char* pName = DAT_1458d3bf0[i]->GetName();
                if (pName && _stricmp(apName, pName) == 0)
                {
                    pFactory = DAT_1458d3bf0[i];
                    i = 0x9F;
                }
            }
        }

        return pFactory;
    }
}
}   // namespace f4m_140155c60

// @f4 0x140155d60
// <lambda_e94a1810119762e466496aedb64a8bdf>::operator()   tesform.cpp:7759
namespace f4m_140155d70 {
struct ObjectOperationContext {
    void** target;
};
extern void BGSSaveGameBuffer_SaveFormID(void* target, void* source, uint32_t options);

// src: reasoned name; applies the operation and continues traversal.
uint32_t DispatchObjectOperation(ObjectOperationContext* context, void* source)
{
    BGSSaveGameBuffer_SaveFormID(*context->target, source, 0);
    return 1;
}
}   // namespace f4m_140155d70

// @f4 0x140155d90
// <lambda_882847157124622d861aca2587af5b98>::operator()   tesform.cpp:7777
namespace f4m_140155da0 {
struct KeyedManager;
extern KeyedManager* pSaveLoadGame;
extern void BGSSaveLoadGame_ClearFormID(KeyedManager* manager, uint32_t key);

uint32_t lambda_88284715_op_call(void* context, uint32_t key)
{
    (void)context;
    BGSSaveLoadGame_ClearFormID(pSaveLoadGame, key);
    return 1;
}
}   // namespace f4m_140155da0

// @f4 0x140155db0
// <lambda_882847157124622d861aca2587af5b98>::<helper_func_cdecl>   tesform.cpp:7780
namespace f4m_140155dc0 {
struct KeyedManager;
extern KeyedManager* pSaveLoadGame;
extern void BGSSaveLoadGame_ClearFormID(KeyedManager* manager, uint32_t key);

uint32_t lambda_88284715(uint32_t key)
{
    BGSSaveLoadGame_ClearFormID(pSaveLoadGame, key);
    return 1;
}
}   // namespace f4m_140155dc0

// @f4 0x140155e00
// <lambda_eaa1f53e29583d3265950b03ff7fa3bd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140155e10 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_eaa1f53e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140155e10

// @f4 0x140155e80
// <lambda_5796a19a9e110bda2b11d3264bd64872>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140155e90 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_5796a19a_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140155e90

// @f4 0x140155f10
// <lambda_5094b7363f03b273d491631d9e0fe6bd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140155f20 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_5094b736_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140155f20

// @f4 0x140155f30
// <lambda_5094b7363f03b273d491631d9e0fe6bd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140155f40 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_5094b736(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140155f40

// @f4 0x140155f80
// <lambda_e02b1662d3a2459333f66a58ea660b9d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140155f90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e02b1662_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140155f90

// @f4 0x140155fd0
// <lambda_e02b1662d3a2459333f66a58ea660b9d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140155fe0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e02b1662(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140155fe0

// @f4 0x140156070
// BSCRC32::CRC<TESForm *>   bscrc32.h:107
namespace f4m_140156080 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140156080

// @f4 0x140156090
// BSCRC32::CRC<TESForm *>   bscrc32.h:96
namespace f4m_1401560a0 {
void BSCRC32_GenerateCRC_2(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_2(&value, *source, scale);
    return value;
}
}   // namespace f4m_1401560a0

// @f4 0x140156200
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsi   bstscattertable.h:606
namespace f4m_140156210 {
struct ScatterTableEntry140156210
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140156210* next;
};

struct ScatterTable140156210
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140156210* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140156210(ScatterTable140156210* table, ScatterTableEntry140156210* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140156210* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140156210* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140156210* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140156210

// @f4 0x1401562d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:606
namespace f4m_1401562e0 {
struct ScatterTableEntry1401562e0
{
    uint32_t key;
    ScatterTableEntry1401562e0* next;
};

struct ScatterTable1401562e0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1401562e0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1401562e0(ScatterTable1401562e0* table, ScatterTableEntry1401562e0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1401562e0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1401562e0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1401562e0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1401562e0

// @f4 0x1401563c0
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::CopyTo<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1401563d0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401563d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown1401563d0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown1401563d0Iterator {
public:
    explicit Unknown1401563d0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown1401563d0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1401563d0Iterator& other) const { return item != other.item; }

    T* item;
};

// An item of the array: a pointer and a 32-bit value.
struct Unknown1401563d0Item {
    Unknown1401563d0Item(const Unknown1401563d0Item& other) : unk00(other.unk00), unk08(other.unk08) {}
    Unknown1401563d0Item& operator=(const Unknown1401563d0Item& other)
    {
        if (&other != this) {
            unk00 = other.unk00;
            unk08 = other.unk08;
        }
        return *this;
    }

    void* unk00;
    uint32_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown1401563d0 {
public:
    Unknown1401563d0Iterator<const Unknown1401563d0Item> begin() const
    {
        const Unknown1401563d0Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown1401563d0Iterator<const Unknown1401563d0Item>(first);
    }
    Unknown1401563d0Iterator<const Unknown1401563d0Item> end() const
    {
        const Unknown1401563d0Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown1401563d0Iterator<const Unknown1401563d0Item>(last);
    }

    Unknown1401563d0Item* Data() const { return static_cast<Unknown1401563d0Item*>(allocator.data); }
    Unknown1401563d0Item& operator[](uint32_t index) const { return Data()[index]; }

    void BSTArray_SetSize(uint32_t count);

    void Push(const Unknown1401563d0Item& item)
    {
        Unknown1401563d0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 16);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) Unknown1401563d0Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies source into dest, reusing dest's items and growing its block first when it is too small; false when the
// block could not grow.
bool BSTArray_CopyTo(const Unknown1401563d0& source, Unknown1401563d0& dest)
{
    if (dest.base.size >= source.base.size) {
        uint32_t i = 0;
        for (auto& item : source) {
            dest[i++] = item;
        }
        dest.BSTArray_SetSize(source.base.size);
        return true;
    }
    if (dest.allocator.capacity < source.base.size) {
        Unknown1401563d0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &dest.allocator;
        bool grown = BSTArrayBase_SetAllocSize(&dest.base, functor, dest.allocator.capacity, source.base.size, 16);
        functor.vtable = DAT_142c496c8;
        if (!grown) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = dest.base.size;
    for (auto& item : source) {
        if (i < count) {
            dest[i++] = item;
        } else {
            dest.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_1401563d0

// @f4 0x140156550
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_882847157124622d861aca2587af5b98> >   bstset.h:102
namespace f4m_140156560 {
extern "C" void* pSaveLoadGame;
extern "C" void BGSSaveLoadGame_ClearFormID(void* g, uint32_t key);
struct _140156560_Entry {
    uint32_t key;
    uint32_t pad04;
    _140156560_Entry* next;
};

struct _140156560_Iter {
    _140156560_Entry* cur;
    _140156560_Entry* end;

    _140156560_Iter(_140156560_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140156560_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _140156560_Entry* entries;

    _140156560_Iter Begin() const {
        return _140156560_Iter(entries, cap);
    }

    _140156560_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x140156560
void _140156560_TraverseEntries(_140156560_Table* table) {
    _140156560_Iter it = table->Begin();
    _140156560_Entry* end = table->End();
    while (it.cur != end) {
        BGSSaveLoadGame_ClearFormID(pSaveLoadGame, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_140156560

// @f4 0x1401565f0
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_e94a1810119762e466496aedb64a8bdf> >   bstset.h:102
namespace f4m_140156600 {
extern "C" void BGSSaveGameBuffer_SaveFormID(void* ctx, uint32_t key, uint32_t flag);
struct _140156600_Entry {
    uint32_t key;
    uint32_t pad04;
    _140156600_Entry* next;
};

struct _140156600_Iter {
    _140156600_Entry* cur;
    _140156600_Entry* end;

    _140156600_Iter(_140156600_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140156600_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _140156600_Entry* entries;

    _140156600_Iter Begin() const {
        return _140156600_Iter(entries, cap);
    }

    _140156600_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x140156600
void _140156600_TraverseEntries(_140156600_Table* table, void*** ctx) {
    _140156600_Iter it = table->Begin();
    _140156600_Entry* end = table->End();
    while (it.cur != end) {
        BGSSaveGameBuffer_SaveFormID(**ctx, it.cur->key, 0);
        it.Advance();
    }
}
}   // namespace f4m_140156600

// @f4 0x140156690
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1505
namespace f4m_1401566a0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The save and load manager.  src: RTTI
class BGSSaveLoadGame {
public:
    // BGSSaveLoadGame::ClearFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveLoadGame_ClearFormID(uint32_t formID);
};

// The save and load manager.  src: reasoned
extern BGSSaveLoadGame* pSaveLoadGame;

// A hash table: a set of form ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormIDSet {
public:
    struct Entry {
        uint32_t key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<uint,BSTScatterTableDefaultHashPolicy,BSTScatterTableH  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_882847157124622d861aca2587af5b98_>: clears each form id from the save manager
// (the lambda's type has no name in C++).
struct ClearFormIDs88284715 {
    BSContainer::ForEachResult operator()(const uint32_t& formID)
    {
        pSaveLoadGame->BGSSaveLoadGame_ClearFormID(formID);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void FormIDSet::BSTScatterTableBase_ForEachImpl<ClearFormIDs88284715>(ClearFormIDs88284715& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1401566a0

// @f4 0x140156730
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1505
namespace f4m_140156740 {
// src: PC_PDB_2019 0x140156740
// Shared/FormComponents/TESForm.cpp
// Visits the used slots of a scatter table and saves each key as a form ID.

class BGSSaveGameBuffer
{
public:
    void SaveFormID(unsigned int aFormID, unsigned int aUnk);
};

struct BSTScatterTableEntry
{
    unsigned int key;                 // +0x00
    unsigned int value;               // +0x04
    BSTScatterTableEntry* next;       // +0x08
};

// A functor that saves each visited form ID. The owning buffer is held by
// reference to the caller's pointer variable.
struct FormIDSaveFunctor
{
    BGSSaveGameBuffer** m_ppBuffer; // +0x00

    void operator()(const BSTScatterTableEntry& aEntry) const
    {
        (*m_ppBuffer)->SaveFormID(aEntry.key, 0);
    }
};

// The set's ForEach wrapper: it keeps the caller's functor by reference and
// forwards each entry to it.
struct FormIDSetForEachShim
{
    const FormIDSaveFunctor& m_Functor; // +0x00

    void operator()(const BSTScatterTableEntry& aEntry) const
    {
        m_Functor(aEntry);
    }
};

// Moves the cursor to the next used slot; false when the table is exhausted.
static __forceinline bool AdvanceToUsed(const BSTScatterTableEntry*& apEntry,
                                        const BSTScatterTableEntry* apEnd)
{
    if (apEntry >= apEnd)
        return false;
    if (apEntry->next)
        return false;
    ++apEntry;
    return true;
}

class BSTScatterTableBase
{
public:
    void ForEachImpl(const FormIDSetForEachShim& aFunctor) const;

private:
    uint32_t m_unk00;                     // +0x00
    uint32_t m_uiCapacity;                // +0x04
    uint32_t m_unk08;                     // +0x08
    uint32_t m_unk0C;                     // +0x0C
    uint32_t m_unk10;                     // +0x10
    uint32_t m_unk14;                     // +0x14
    uint32_t m_unk18;                     // +0x18
    uint32_t m_unk1C;                     // +0x1C
    const BSTScatterTableEntry* m_pTable; // +0x20
};

void BSTScatterTableBase::ForEachImpl(const FormIDSetForEachShim& aFunctor) const
{
    const BSTScatterTableEntry* pEntry = nullptr;
    const BSTScatterTableEntry* pEnd = nullptr;
    if (m_pTable)
    {
        pEntry = m_pTable;
        pEnd = m_pTable + m_uiCapacity;
        while (AdvanceToUsed(pEntry, pEnd))
        {
        }
    }
    const BSTScatterTableEntry* pEnd2 = nullptr;
    if (m_pTable)
        pEnd2 = m_pTable + m_uiCapacity;
    while (pEntry != pEnd2)
    {
        aFunctor(*pEntry);
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->next);
    }
}
}   // namespace f4m_140156740

// @f4 0x140156830
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BS   bstscattertable.h:342
namespace f4m_140156840 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140156840

// @f4 0x140156900
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:962
namespace f4m_140156910 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_140156910

// @f4 0x1401569c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsi   bstscattertable.h:438
namespace f4m_1401569d0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1401569d0

// @f4 0x140156b30
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *,   bstscattertable.h:438
namespace f4m_140156b40 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140156b40

// @f4 0x140156ca0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:1058
namespace f4m_140156cb0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_140156cb0

// @f4 0x140156d30
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *,TE   bstscattertable.h:1058
namespace f4m_140156d40 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_140156d40

// @f4 0x140156dc0
// BSStringT<char,-1,DynamicMemoryManagementPol>::BSStringT<char,-1,DynamicMemoryManagementPol>   bsstring.h:649
namespace f4m_140156dd0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

void BSStringT_Set(Object*, unsigned __int64, unsigned int);

Object* BSStringT_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	BSStringT_Set(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace f4m_140156dd0

// @f4 0x140156df0
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140156e00 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140156e00

// @f4 0x140156e40
// BSTDefaultScatterTable<unsigned int,TESForm *>::BSTDefaultScatterTable<unsigned int,TESForm *>   bstscattertable.h:1679
namespace f4m_140156e50 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTDefaultScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140156e50

// @f4 0x140156e60
// BSTDefaultScatterTable<BSFixedString,TESForm *>::BSTDefaultScatterTable<BSFixedString,TESForm *>   bstscattertable.h:1679
namespace f4m_140156e70 {
void BSTScatterTableBase_ctor_2(void* apThis);

void* BSTDefaultScatterTable_ctor_2(void* apThis)
{
	BSTScatterTableBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_140156e70

// @f4 0x140156e80
// BSTHashMap<unsigned int,TESForm *,BSTDefaultScatterTable>::BSTHashMap<unsigned int,TESForm *,BSTDefaultScatterTable>   bsthashmap.h:455
namespace f4m_140156e90 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_140156e90

// @f4 0x140156ea0
// BSTHashMap<BSFixedString,TESForm *,BSTDefaultScatterTable>::BSTHashMap<BSFixedString,TESForm *,BSTDefaultScatterTable>   bsthashmap.h:455
namespace f4m_140156eb0 {
void BSTScatterTableBase_ctor_2(void*);

void* BSTHashMap_ctor_2(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_140156eb0

// @f4 0x140156ec0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,TESForm *,BSTDefaultScatterTable<unsigned int,TESForm *> > >::BSTHashMapBase<BSTHashMapTraits<unsigned int,TESForm *,BSTDefaultScatterTable<unsigned int,TE   bsthashmap.h:153
namespace f4m_140156ed0 {
void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor(ptr);
    return apArg1;
}
}   // namespace f4m_140156ed0

// @f4 0x140156ee0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,TESForm *,BSTDefaultScatterTable<BSFixedString,TESForm *> > >::BSTHashMapBase<BSTHashMapTraits<BSFixedString,TESForm *,BSTDefaultScatterTable<BSFixedStrin   bsthashmap.h:153
namespace f4m_140156ef0 {
void BSTScatterTableBase_ctor_2(void*);

void* BSTHashMapBase_ctor_2(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_140156ef0

// @f4 0x140156f20
// BSTScatterTable<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<unsigned int,TESForm *,BSTScatterTableDefaultKV   bstscattertable.h:1593
namespace f4m_140156f30 {
void BSTScatterTableBase_ctor(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140156f30

// @f4 0x140156f40
// BSTScatterTable<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<BSFixedString,TESForm *,BSTScatterTableDefault   bstscattertable.h:1593
namespace f4m_140156f50 {
void BSTScatterTableBase_ctor_2(void* apThis);

void* BSTScatterTable_ctor_2(void* apThis)
{
	BSTScatterTableBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_140156f50

// @f4 0x140156f80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:1012
namespace f4m_140156f90 {
extern char DAT_1436d776c;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436d776c;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_140156f90

// @f4 0x140157060
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:1012
namespace f4m_140157070 {
extern char DAT_1436d7768;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_2(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436d7768;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_140157070

// @f4 0x140157330
// TESForm::AllFormsByEditorID::AllFormsByEditorID   tesform.h:1000
namespace f4m_140157340 {
void BSTScatterTableBase_ctor_2(void*);

void* TESForm_AllFormsByEditorID_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_2(ptr);
    return apArg1;
}
}   // namespace f4m_140157340

// @f4 0x1401573b0
// BSVMLoadTask::BSVMLoadTask   tesform.cpp:1968
namespace f4m_1401573c0 {
// addr: 0x1401573c0
// src: RTTI (BSVMLoadTask vtable)

extern "C" void IOTask_ctor(void*, int, bool);
extern unsigned char DAT_142c59a58[];

struct LoadTask_1401573c0 { void* vtable; char pad[0x58]; };

LoadTask_1401573c0* BSVMLoadTask_ctor(LoadTask_1401573c0* self, void* a, unsigned int b, void* c, void* d, char e)
{
    IOTask_ctor(self, e != 0, true);
    *(void**)((char*)self + 0x40) = a;
    self->vtable = DAT_142c59a58;
    *(void**)((char*)self + 0x48) = d;
    *(void**)((char*)self + 0x50) = (void*)(uint64_t)b;
    *(void**)((char*)self + 0x58) = c;
    return self;
}
}   // namespace f4m_1401573c0

// @f4 0x140157490
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1401574a0 {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1401574a0

// @f4 0x140157560
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:1024
namespace f4m_140157570 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140157570

// @f4 0x140157620
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:1024
namespace f4m_140157630 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_3(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_2(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_140157630

// @f4 0x140157740
// std::unique_ptr<BSStorageDefs::StreamBuffer,std::default_delete<BSStorageDefs::StreamBuffer> >::~unique_ptr<BSStorageDefs::StreamBuffer,std::default_delete<BSStorageDefs::StreamBuffer> >   memory:1398
namespace f4m_140157750 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

struct OwnedState;

void MemoryManager_AutoScrapBuffer_dtor(void* member) throw();

// Heap block whose member at 0x08 is torn down by its own routine.
struct OwnedState
{
    ~OwnedState() { MemoryManager_AutoScrapBuffer_dtor(&member); }

    void* unk00;
    uint8_t member[0x10];  // 0x08
};

// Owning pointer to a heap-allocated state block.
struct OwnedStatePointer
{
    OwnedState* state;

    void std_unique_ptr_dtor();
};

// Destroys and frees the owned state block, if any.
void OwnedStatePointer::std_unique_ptr_dtor()
{
    OwnedState* current = state;
    if (current)
    {
        current->~OwnedState();
        GameHeapFree(current);
    }
}
}   // namespace f4m_140157750

// @f4 0x140157790
// TESForm::AllFormsByEditorID::~AllFormsByEditorID   tesform.h:1001
#pragma push_macro("BSFixedString_1401577a0")
namespace f4m_1401577a0 {
// addr: 0x1401577a0
// src: reasoned from PC_PDB_2019 0x1401577a0

#define BSFixedString_1401577a0 BSFixedString
// Destroys the editor-ID map: frees its entry table and resets its counters.

class TESForm_1401577a0;

class BSFixedString_1401577a0
{
public:
    ~BSFixedString_1401577a0();

    const char* data; // +0x00
};

struct ScatterEntry_1401577a0
{
    BSFixedString_1401577a0 key;      // +0x00
    TESForm_1401577a0* value;         // +0x08
    ScatterEntry_1401577a0* next;     // +0x10
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_3(const BSFixedString_1401577a0& key, TESForm_1401577a0* const& value);
extern "C" void MemoryManager_Deallocate(void* manager, void* p, bool unk);
extern "C" void MemoryManager_UpdateInitState(char* manager, uint32_t* fence);
extern "C" void BSTScatterTableBase_dtor_2(struct ScatterTable_1401577a0& table);

extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

struct ScatterTable_1401577a0
{
    uint32_t m_uiUnk00;      // +0x00
    uint32_t m_uiCount;      // +0x04
    uint32_t m_uiFree; uint32_t m_uiLastFree;
    uint32_t m_uiUnk10;      // +0x10
    uint32_t m_uiUnk14;      // +0x14
    uint32_t m_uiUnk18;      // +0x18
    uint32_t m_uiUnk1C;      // +0x1C
    ScatterEntry_1401577a0* m_pEntries; // +0x20
};

class TESForm_1401577a0
{
public:
    class AllFormsByEditorID_1401577a0
    {
    public:
        void TESForm_AllFormsByEditorID_dtor();

        uint64_t m_unk00;
        ScatterTable_1401577a0 m_table; // +0x08
    };
};

void TESForm_1401577a0::AllFormsByEditorID_1401577a0::TESForm_AllFormsByEditorID_dtor()
{
    ScatterTable_1401577a0* table = &m_table;
    ScatterEntry_1401577a0* pEntry = table->m_pEntries;
    if (pEntry != nullptr)
    {
        uint32_t i = table->m_uiCount;
        while (i-- != 0)
        {
            if (pEntry->next != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_3(pEntry->key, pEntry->value);
                pEntry->next = nullptr;
                pEntry->key.~BSFixedString_1401577a0();
            }
            ++pEntry;
        }

        ScatterEntry_1401577a0* pEntries = table->m_pEntries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(DAT_1438cc980, pEntries, false);
        table->m_pEntries = nullptr;
        table->m_uiCount = 0;
    }
    else
    {
        table->m_uiCount = 0;
    }
    table->m_uiFree = 0;
    table->m_uiLastFree = 0;

    BSTScatterTableBase_dtor_2(*table);
}
}   // namespace f4m_1401577a0
#pragma pop_macro("BSFixedString_1401577a0")

// @f4 0x140157970
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_882847157124622d861aca2587af5b98> >::operator()   bstset.h:155
namespace f4m_140157980 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_ClearFormID(unsigned __int64, unsigned int);

unsigned int BSTSetBase_SetForEachConstShimFunctor_op_call(void*, Arg1* apArg1)
{
	BGSSaveLoadGame_ClearFormID(pSaveLoadGame, apArg1->u0);
	return 1;
}
}   // namespace f4m_140157980

// @f4 0x140157990
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_e94a1810119762e466496aedb64a8bdf> >::operator()   bstset.h:155
namespace f4m_1401579a0 {
struct Object;
struct Arg1;
struct Type2_0;
struct Type3_0;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned int u0;
};

struct Type2_0
{
	Type3_0* p0;
};

struct Type3_0
{
	unsigned __int64 u0;
};

void BGSSaveGameBuffer_SaveFormID(unsigned __int64, unsigned int, unsigned int);

unsigned int BSTSetBase_SetForEachConstShimFunctor_op_call_2(Object* apThis, Arg1* apArg1)
{
	BGSSaveGameBuffer_SaveFormID(apThis->p0->p0->u0, apArg1->u0, 0);
	return 1;
}
}   // namespace f4m_1401579a0

// @f4 0x1401579c0
// std::default_delete<BSStorageDefs::StreamBuffer>::operator()   memory:1149
namespace f4m_1401579d0 {
extern "C" void MemoryManager_AutoScrapBuffer_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void std_default_delete_op_call(void* self, void* ptr)
{
    if (ptr == nullptr) {
        return;
    }
    MemoryManager_AutoScrapBuffer_dtor(reinterpret_cast<uint8_t*>(ptr) + 8);
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_1401579d0

// @f4 0x140157a30
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140157a40 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140157a40

// @f4 0x140157ab0
// BSTHashMap<unsigned int,TESForm *,BSTDefaultScatterTable>::`scalar deleting destructor'
namespace f4m_140157ac0 {
// The owner whose second word is initialized by the reset call.
struct OwnerBlock
{
    uint64_t tag;    // 0x00
    uint64_t body;   // 0x08
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSTScatterTableBase_dtor(void*);
void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);

// Resets the block and, when asked to, runs the release pass.
void* BSTHashMap_scalar_deleting_destructor(OwnerBlock* owner, int flags)
{
    BSTScatterTableBase_dtor(&owner->body);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, owner, 0);
    }
    return owner;
}
}   // namespace f4m_140157ac0

// @f4 0x140157b10
// BSTScatterTableEntry<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140157b20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140157b20

// @f4 0x140157b70
// TESForm::AllFormsByEditorID::`scalar deleting destructor'
namespace f4m_140157b80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESForm_AllFormsByEditorID_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESForm_AllFormsByEditorID_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESForm_AllFormsByEditorID_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140157b80

// @f4 0x140157bd0
// BSMemStorage::`scalar deleting destructor'
namespace f4m_140157be0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSMemStorage_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSMemStorage_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSMemStorage_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140157be0

// @f4 0x140157c30
// BSStorage::`scalar deleting destructor'
namespace f4m_140157c40 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSStorage_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSStorage_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSStorage_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140157c40

// @f4 0x140157c90
// BSVMLoadTask::`scalar deleting destructor'
namespace f4m_140157ca0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void IOTask_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSVMLoadTask_scalar_deleting_destructor(void* object, uint32_t flags)
{
    IOTask_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140157ca0

// @f4 0x140157cf0
// IFormFactory::IFactoryVisitor::`scalar deleting destructor'
namespace f4m_140157d00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c59740;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IFormFactory_IFactoryVisitor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c59740;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140157d00

// @f4 0x140157d40
// `anonymous namespace'::ObjectFactoryVisitor::`scalar deleting destructor'
namespace f4m_140157d50 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c59740;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ObjectFactoryVisitor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c59740;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140157d50

// @f4 0x140157d90
// `anonymous namespace'::ObjectTypeFinder::`scalar deleting destructor'
namespace f4m_140157da0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c59740;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ObjectTypeFinder_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c59740;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140157da0

// @f4 0x140157de0
// BSStorageDefs::StreamBuffer::`scalar deleting destructor'
namespace f4m_140157df0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_AutoScrapBuffer_dtor(void*, int);

void* BSStorageDefs_StreamBuffer_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MemoryManager_AutoScrapBuffer_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140157df0

// @f4 0x140157e40
// TESForm::`scalar deleting destructor'
namespace f4m_140157e50 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESForm_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESForm_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESForm_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140157e50

// @f4 0x140157ea0
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140157eb0 {
// BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal {
    BSTTupleTESFormBGSTypedFormValuePair_SharedVal(const BSTTupleTESFormBGSTypedFormValuePair_SharedVal& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleTESFormBGSTypedFormValuePair_SharedVal& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::Add(const BSTTupleTESFormBGSTypedFormValuePair_SharedVal& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleTESFormBGSTypedFormValuePair_SharedVal));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleTESFormBGSTypedFormValuePair_SharedVal*>(data)[index]) BSTTupleTESFormBGSTypedFormValuePair_SharedVal(item);
    }
    return index;
}
}   // namespace f4m_140157eb0

// @f4 0x140157f00
// TESFileContainer::Add   tesfilecontainer.h:127
namespace f4m_140157f10 {
uint64_t TESFileArray_AddNew(uint64_t);
uint64_t TESFileArray_Add(uint64_t);

uint64_t TESFileContainer_Add(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = TESFileArray_Add(value1);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return callResult1;
    }
    const uint64_t callResult1 = TESFileArray_AddNew(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = callResult1;
    return callResult1;
}
}   // namespace f4m_140157f10

// @f4 0x140157f30
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140157f40 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace f4m_140157f40

// @f4 0x140157f70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140157f80 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, TESForm*>: one slot of the hash table.
struct UintTESFormEntry {
    uint32_t key;
    void* value;
    UintTESFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, TESForm*>>
struct UintTESFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintTESFormEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintTESFormEntry), 0, false);
}
}   // namespace f4m_140157f80

// @f4 0x140157fc0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *,TESForm *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140157fd0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<TESForm*, TESForm*>: one slot of the hash table.
struct TESFormTESFormEntry {
    void* key;
    void* value;
    TESFormTESFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm*, TESForm*>>
struct TESFormTESFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESFormTESFormEntryAllocator::BSTScatterTableHeapAllocator_Allocate_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESFormTESFormEntry), 0, false);
}
}   // namespace f4m_140157fd0

// @f4 0x140158060
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140158070 {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140158070

// @f4 0x140158110
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *,TESForm *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140158120 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140158120

// @f4 0x1401581a0
// BSVMLoadTask::Finish   tesform.cpp:1995
namespace f4m_1401581b0 {
extern void *pIOManager;
void IOManager_AddPostProcessTask(void *manager, void *task);

// Forwards the load task to the task manager's queue routine.
void BSVMLoadTask_Finish(void *task)
{
    IOManager_AddPostProcessTask(pIOManager, task);
}
}   // namespace f4m_1401581b0

// @f4 0x1401581b0
// TESDataHandler::GetActiveFile   tesdatahandler.h:545
namespace f4m_1401581c0 {
struct Obj {
    char m_pad_0x0[0xfa8];
    void* m_value;
};

void* TESDataHandler_GetActiveFile(Obj* self) { return self->m_value; }
}   // namespace f4m_1401581c0

// @f4 0x1401581c0
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1401581d0 {
struct Item_1401581d0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object_1401581d0
{
    Item_1401581d0* BSTArray_GetAt(uint32_t index) const;

    Item_1401581d0* items; // 0x00
};

// The address of the item at the index.
Item_1401581d0* Object_1401581d0::BSTArray_GetAt(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1401581d0

// @f4 0x1401581d0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,TESForm *,BSTDefaultScatterTable<BSFixedString,TESForm *> > >::GetAt   bsthashmap.h:211
namespace f4m_1401581e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_1401581e0

// @f4 0x1401581e0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:301
namespace f4m_1401581f0 {
struct HashEntry1581f0_1401581f0 {
    uint32_t key;                  
    uint32_t unk04;                
    HashEntry1581f0_1401581f0* next;         
};

struct HashTable1581f0_1401581f0 {
    uint32_t unk00;                
    uint32_t bucketCount;          
    uint32_t unk08;                
    uint32_t unk0c;                
    HashEntry1581f0_1401581f0* end;          
};

HashEntry1581f0_1401581f0* BSTScatterTableKernel_GetAt_2(HashTable1581f0_1401581f0* table, HashEntry1581f0_1401581f0* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry1581f0_1401581f0* found = 0;
    if (buckets != 0) {
        HashEntry1581f0_1401581f0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_1401581f0

// @f4 0x140158230
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BS   bstscattertable.h:301
namespace f4m_140158240 {
// One slot of the scatter table; an unused slot has no next pointer.
struct TableEntry
{
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct ScatterTable
{
    uint32_t reserved00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t growth;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_3(TableEntry* entries, uint32_t hash, const uint64_t& key);
};

// Returns the entry holding key in the chain that starts at the hash's slot, or null.
TableEntry* ScatterTable::BSTScatterTableKernel_GetAt_3(TableEntry* entries, uint32_t hash, const uint64_t& key)
{
    TableEntry* found = 0;
    if (entries)
    {
        TableEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}
}   // namespace f4m_140158240

// @f4 0x140158290
// TESForm::AllFormsByEditorID::GetAt   tesform.h:1003
namespace f4m_1401582a0 {
extern "C" void* BSFixedString_ctor(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" bool BSTScatterTableBase_GetAtImpl(void* self, void* str, void* arg);

extern "C" bool TESForm_AllFormsByEditorID_GetAt(void* self, const char* str, void* arg)
{
    uint8_t buffer[8];
    void* result = BSFixedString_ctor(buffer, str);
    bool ok = BSTScatterTableBase_GetAtImpl(reinterpret_cast<uint8_t*>(self) + 8, result, arg);
    BSFixedString_dtor(buffer);
    return ok;
}
}   // namespace f4m_1401582a0

// @f4 0x1401582e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1133
namespace f4m_1401582f0 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_2(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace f4m_1401582f0

// @f4 0x140158370
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFi   bstscattertable.h:1133
namespace f4m_140158380 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140158380
{
    uint64_t key;
    uint64_t value;
    HashEntry_140158380* next;
};

struct HashMap_140158380
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140158380* sentinel;
    uint64_t unk18;
    HashEntry_140158380* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_140158380* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry_140158380* found = nullptr;
    if (map->entries) {
        HashEntry_140158380* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140158380

// @f4 0x140158410
// BSVMLoadTask::GetDescription   tesform.cpp:1973
namespace f4m_140158420 {
// Describes the virtual machine's load task for the IO system's task list: copies its name into the caller's
// buffer.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-in until include/ has the type.
// src: RTTI (BSVMLoadTask)
class BSVMLoadTask
{
public:
    virtual ~BSVMLoadTask();
    bool BSVMLoadTask_GetDescription(char* buffer, uint32_t size) const;
};

bool BSVMLoadTask::BSVMLoadTask_GetDescription(char* buffer, uint32_t size) const
{
    strcpy_s(buffer, size, "VMLoadTask");
    return true;
}
}   // namespace f4m_140158420

// @f4 0x1401584a0
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_1401584b0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_1401584b0 { uint32_t key; Entry_1401584b0* next; };

struct Table_1401584b0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1401584b0* sentinel;
    uint8_t pad18[0x8];
    Entry_1401584b0* entries;

    __forceinline Entry_1401584b0* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1401584b0* result = 0;
        if (entries) {
            Entry_1401584b0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1401584b0 {
    uint8_t pad0[0x8];
    Table_1401584b0 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_1401584b0(Owner_1401584b0* table, const uint32_t& key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_1401584b0

// @f4 0x140158520
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsi   bstscattertable.h:236
namespace f4m_140158530 {
// BSTScatterTableEntry<uint, TESForm*>: one slot of the hash table.
struct UintTESFormEntry {
    uint32_t key;
    void* value;
    UintTESFormEntry* next;
};

// BSTScatterTableKernel for keys uint and values TESForm*: the counts of a hash table.
struct UintTESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintTESFormEntry* BSTScatterTableKernel_GetNewEntry(UintTESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintTESFormEntry* UintTESFormEntryKernel::BSTScatterTableKernel_GetNewEntry(UintTESFormEntry* entries)
{
    UintTESFormEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140158530

// @f4 0x140158580
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *,   bstscattertable.h:236
namespace f4m_140158590 {
// BSTScatterTableEntry<TESForm*, TESForm*>: one slot of the hash table.
struct TESFormTESFormEntry {
    void* key;
    void* value;
    TESFormTESFormEntry* next;
};

// BSTScatterTableKernel for keys TESForm* and values TESForm*: the counts of a hash table.
struct TESFormTESFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESFormTESFormEntry* BSTScatterTableKernel_GetNewEntry_2(TESFormTESFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESFormTESFormEntry* TESFormTESFormEntryKernel::BSTScatterTableKernel_GetNewEntry_2(TESFormTESFormEntry* entries)
{
    TESFormTESFormEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140158590

// @f4 0x140158640
// BSTScatterTableDefaultHashPolicy<TESForm *>::Hash   bstscattertable.h:1634
namespace f4m_140158650 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140158650

// @f4 0x1401586d0
// `anonymous namespace'::InitializeFactories   tesform.cpp:322
namespace f4m_1401586e0 {
uint64_t memset_f(uint64_t, uint32_t, uint32_t);

extern uint8_t DAT_1458d36c3;
extern unsigned char DAT_1458d3bf0[];

void InitializeFactories_f()
{
    const uint8_t value1 = DAT_1458d36c3;
    if (value1 != 0) {
        return;
    }
    memset_f(reinterpret_cast<uintptr_t>(DAT_1458d3bf0), 0, 0x4f8);
    DAT_1458d36c3 = 1;
    return;
}
}   // namespace f4m_1401586e0

// @f4 0x140158740
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140158750 {
// A BSTArray of 16-byte elements: the heap block first, then the element count.  src: modding community (BSTArray layout)
struct Item16 {
    uint64_t a;
    uint64_t b;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);
};

// Moves count elements from srcIndex to destIndex inside the array's own block.
template <class T>
void BSTArray<T>::BSTArray_MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(T));
}

template class BSTArray<Item16>;
}   // namespace f4m_140158750

// @f4 0x140158770
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BS   bstscattertable.h:148
namespace f4m_140158780 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140158780

// @f4 0x140158780
// BSVMLoadTask::PostProcess   tesform.cpp:2001
namespace f4m_140158790 {
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* heap, void* ptr);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void BSVMLoadTask_PostProcess(void* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x40);
    ScrapHeap_Deallocate(heap, ptr);
}
}   // namespace f4m_140158790

// @f4 0x140158800
// BSFixedString::QEmptyString   bsfixedstring.h:104
namespace f4m_140158810 {
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty_3();

void* BSFixedString_QEmptyString()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty_3);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_140158810

// @f4 0x140158950
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140158960 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_3(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_3(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140158960
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140158a60
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *,TE   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140158a70 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_4(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_3(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_4(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140158a70
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140158b70
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_140158b80 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140158b80

// @f4 0x140158bd0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int   bstscattertable.h:691
namespace f4m_140158be0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_140158be0

// @f4 0x140158bf0
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_140158c00 {
// src: PC_PDB_2019 0x140158c00
// Shared/FormComponents/TESForm.cpp

class TESForm;

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t uiValue;
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(BSTArrayIterator const& arOther) : pEntry(arOther.pEntry) {}

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);

    uint32_t GetIndex(BSTArrayIterator<T> aWhere) const
    {
        return static_cast<uint32_t>(aWhere.pEntry - static_cast<T*>(data));
    }
};

template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = GetIndex(aWhere);
    if (size == 1)
    {
        if (data)
        {
            size = 0;
        }
    }
    else
    {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
        --size;
    }

    if (size == 0)
    {
        return BSTArrayIterator<T>(nullptr);
    }

    return BSTArrayIterator<T>(static_cast<T*>(data) + index);
}

typedef BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> FormValuePair;
template BSTArrayIterator<FormValuePair> BSTArray<FormValuePair, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<FormValuePair> aWhere);
}   // namespace f4m_140158c00

// @f4 0x140158c90
// BSTHashMapBase<BSTHashMapTraits<unsigned int,TESForm *,BSTDefaultScatterTable<unsigned int,TESForm *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140158ca0 {
struct Entry
{
    uint32_t key;
    void* value;
    Entry* next;
};

struct EntryTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeSearchIndex;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct RemovedValue
{
    void** destination;
};

struct EntryMap
{
    void* owner;
    EntryTable table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(EntryTable* table, Entry* entries, uint32_t hash,
    const uint32_t* key, RemovedValue* removed);

bool BSTHashMapBase_RemoveAt(EntryMap* map, const uint32_t* key, void** value)
{
    EntryTable* table = &map->table;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    RemovedValue removed = { value };
    return BSTScatterTableKernel_ConditionalRemoveAt(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_140158ca0

// @f4 0x140158cf0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsi   bstscattertable.h:681
namespace f4m_140158d00 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140158d00

// @f4 0x140158d20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:1150
namespace f4m_140158d30 {
struct Result {
    unsigned int value;
};

struct Owner {
    char field_00[0x20];
    void* table;
};

void BSCRC32_GenerateCRC(Result* out, unsigned int key, int flag);
void BSTScatterTableKernel_ConditionalRemoveAt(Owner* owner, void* table, unsigned int hash, unsigned int* key, void** value);

// Hashes the key, then forwards the owner's table, key and value to a lookup.
void BSTScatterTableBase_RemoveAtImpl(Owner* owner, unsigned int* key, void* value) {
    Result hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    void* argument = value;
    BSTScatterTableKernel_ConditionalRemoveAt(owner, owner->table, hash.value, key, &argument);
}
}   // namespace f4m_140158d30

// @f4 0x140158d80
// BSTSetBase<BSTSetTraits<unsigned int,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::RemoveElement   bstset.h:84
namespace f4m_140158d90 {
struct UnkMap_140158d90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140158d90
{
    uint64_t unk00;
    UnkMap_140158d90 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(UnkMap_140158d90* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTSetBase_RemoveElement(UnkOwner_140158d90* a_this, const uint32_t* a_key)
{
    UnkMap_140158d90* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_2(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140158d90

// @f4 0x140158dd0
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_140158de0 {
class TESForm;
namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned i;
    float f;
};
}
template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> FormValue;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<FormValue, BSTArrayHeapAllocator> FormValueArray;
typedef BSTArrayIterator<FormValue> FormValueIterator;

template<>
// src: PC_PDB_2019 0x140158de0
FormValueIterator FormValueArray::RemoveFast(FormValueIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(FormValue));
    --size;
    return FormValueIterator(*this, index);
}
}   // namespace f4m_140158de0

// @f4 0x140158e60
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140158e70 {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 16  /* sizeof(BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>) */);
    size -= count;
}
}   // namespace f4m_140158e70

// @f4 0x140158ec0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,unsigned int,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,u   bstscattertable.h:1159
namespace f4m_140158ed0 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint32_t* key, bool* removal);

bool BSTScatterTableBase_RemoveImpl(HashTable* table, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    bool removal;
    return BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->entries, hash, key, &removal);
}
}   // namespace f4m_140158ed0

// @f4 0x140158f10
// TESFileContainer::RemoveLast   tesfilecontainer.h:135
namespace f4m_140158f20 {
uint64_t TESFileArray_Remove(uint64_t, uint64_t);

void TESFileContainer_RemoveLast(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>((value2 - 1)) * 8));
    const uint64_t callResult1 = TESFileArray_Remove(value1, value4);
    *reinterpret_cast<uint64_t*>(arg1) = callResult1;
    return;
}
}   // namespace f4m_140158f20

// @f4 0x140158f40
// TESFileContainer::RemoveNonMasters   tesfilecontainer.h:143
namespace f4m_140158f50 {
struct Obj { void* p0; };
void* TESFileArray_RemoveNonMasters(void* p);
// Refreshes the held pointer in place when present.
void TESFileContainer_RemoveNonMasters(Obj* self)
{
    if (self->p0)
        self->p0 = TESFileArray_RemoveNonMasters(self->p0);
}
}   // namespace f4m_140158f50

// @f4 0x140158fc0
// BSVMLoadTask::Run   tesform.cpp:1980
namespace f4m_140158fd0 {
class BSStorage;
class BSVMLoadTask;
namespace BSScript {
struct IHandleReaderWriter;
class ObjectBindPolicy;
}
namespace BSScript {
class ObjectBindPolicy {
public:
    void LoadFromBoundInfoBuffer(unsigned __int64, BSScript::IHandleReaderWriter const &, BSStorage const &);
};
}
class BSVMLoadTask {
public:
    virtual void Run();
};

extern uint8_t DAT_142c599e8;
extern int64_t DAT_1458d3308;
uint8_t GameScript_DataFileHandleReaderWriter_ctor(uint8_t *, uint8_t *, uint8_t *);
void BSMemStorage_dtor(uint8_t *);

void BSScript_IHandleReaderWriter_dtor(uint8_t *);

// src: PC_PDB_2019 0x140158fd0
void BSVMLoadTask::Run()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    uint8_t s58[24];
    struct { uint8_t **f0; uint32_t f1; uint64_t f2; uint8_t f3; uint64_t f4; uint64_t f5; uint64_t f6; } m_s40;

    m_s40.f1 = 0;
    m_s40.f2 = 0;
    m_s40.f3 = 0;
    m_s40.f0 = (uint8_t **)(&DAT_142c599e8);
    m_s40.f5 = 0;
    m_s40.f4 = (uint64_t)*(uint32_t *)(self + 0x50);
    this_00 = (uint8_t *)(DAT_1458d3308 + 0x288);
    m_s40.f6 = *(uint64_t *)(self + 0x40);
    GameScript_DataFileHandleReaderWriter_ctor (s58,*(uint8_t **)(self + 0x48),(uint8_t *)(DAT_1458d3308 + 0x1e0));
    ((BSScript::ObjectBindPolicy *)(this_00))->LoadFromBoundInfoBuffer(*(uint64_t *)(self + 0x58), *(BSScript::IHandleReaderWriter const *)((uint8_t *)s58), *(BSStorage const *)((uint8_t *)&m_s40.f0));
    BSScript_IHandleReaderWriter_dtor((uint8_t *)s58);
    BSMemStorage_dtor((uint8_t *)&m_s40.f0);
    return;
}
}   // namespace f4m_140158fd0

// @f4 0x140159070
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140159080 {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>) */);
}
}   // namespace f4m_140159080

// @f4 0x1401590d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsi   bstscattertable.h:370
namespace f4m_1401590e0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1401590e0

// @f4 0x140159220
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *,   bstscattertable.h:370
namespace f4m_140159230 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140159230

// @f4 0x140159370
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsign   bstscattertable.h:1077
namespace f4m_140159380 {
void BSCRC32_GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);

struct MapEntry
{
    uint32_t key;
    void* value;
    MapEntry* next;
};

struct InsertHint
{
};

// Hash map keyed by a 32-bit id.
struct IdMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const MapEntry* sentinel;
    void* unk18;
    MapEntry* entries;

    bool BSTScatterTableKernel_SetAt(MapEntry* table, uint32_t hash, const uint32_t& key, void* const& value, InsertHint& hint);
    void BSTScatterTableBase_Rehash_2();
    void BSTScatterTableBase_SetAtImpl_3(const uint32_t& key, void* const& value);
};

// Inserts the pair, growing the table until the insert succeeds.
void IdMap::BSTScatterTableBase_SetAtImpl_3(const uint32_t& key, void* const& value)
{
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, key, 0);
    uint32_t hash = crc;
    InsertHint hint;
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, hint))
        BSTScatterTableBase_Rehash_2();
}
}   // namespace f4m_140159380

// @f4 0x140159400
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,TESForm *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *,TE   bstscattertable.h:1077
namespace f4m_140159410 {
struct HashMap_140159410
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140159410* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_140159410* map);

void BSTScatterTableBase_SetAtImpl_4(HashMap_140159410* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_140159410

// @f4 0x1401594b0
// BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1401594c0 {
struct BSTTupleTESFormBGSTypedFormValuePair_SharedVal;  // BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>
struct BSTTupleTESFormBGSTypedFormValuePair_SharedValArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleTESFormBGSTypedFormValuePair_SharedValArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 16  /* sizeof(BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1401594c0

// @f4 0x1401595a0
// `anonymous namespace'::ObjectFactoryVisitor::VisitFactory   tesform.cpp:334
namespace f4m_1401595b0 {
class VisitedObject
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int GetType();
};

class ObjectVisitor
{
public:
    virtual ~ObjectVisitor();
    virtual int Visit(VisitedObject* object);
};

// Forwards every object except those of type 0x7e to the wrapped visitor.
class SkipTypeVisitor : public ObjectVisitor
{
public:
    virtual int Visit(VisitedObject* object);

    ObjectVisitor* inner;
};

// src: reasoned name (filtering visitor forwarding to an inner visitor)
int SkipTypeVisitor::Visit(VisitedObject* object)
{
    if (object->GetType() != 0x7e) {
        return inner->Visit(object);
    }
    return 1;
}
}   // namespace f4m_1401595b0

// @f4 0x1401595f0
// `anonymous namespace'::ObjectTypeFinder::VisitFactory   tesform.cpp:354
namespace f4m_140159600 {
class DispatchInterface140159600_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t ObjectTypeFinder_VisitFactory(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140159600_16*>(arg2)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if (!(static_cast<uint32_t>(callResult1) != value3)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
        return 0;
    }
    return 1;
}
}   // namespace f4m_140159600

// @f4 0x140159630
// std::unique_ptr<BSStorageDefs::StreamBuffer,std::default_delete<BSStorageDefs::StreamBuffer> >::_Delete   memory:1442
namespace f4m_140159640 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Reference
{
    Object* object;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_AutoScrapBuffer_dtor(uint8_t* field);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);

void std_unique_ptr_Delete(Reference* reference)
{
    Object* object = reference->object;
    if (object == NULL)
        return;
    MemoryManager_AutoScrapBuffer_dtor(&object->unknown008);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(object, false);
}
}   // namespace f4m_140159640

// @f4 0x1429abdf0
// `dynamic initializer for 'TESForm::AllFormsEditorIDMapLock''   tesform.cpp:482
namespace f4m_1429abe00 {
extern uint8_t TESForm_AllFormsEditorIDMapLock;
void* BSReadWriteLock_ctor(void*);

void* init_AllFormsEditorIDMapLock(void) {
    return BSReadWriteLock_ctor(&TESForm_AllFormsEditorIDMapLock);
}
}   // namespace f4m_1429abe00

// @f4 0x1429abe00
// `dynamic initializer for 'TESForm::AllFormsMapLock''   tesform.cpp:481
namespace f4m_1429abe10 {
extern uint8_t TESForm_AllFormsMapLock;
void* BSReadWriteLock_ctor(void*);

void* init_AllFormsMapLock(void) {
    return BSReadWriteLock_ctor(&TESForm_AllFormsMapLock);
}
}   // namespace f4m_1429abe10

// @f4 0x1429abe10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429abe20 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429abe20

// @f4 0x1429abe40
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429abe50 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429abe50

// @f4 0x1429abe50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429abe60 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429abe60

// @f4 0x1429abe60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429abe70 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429abe70

// @f4 0x1429abe70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429abe80 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429abe80

// @f4 0x1429abe80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429abe90 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429abe90

// @f4 0x1429abe90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429abea0 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429abea0

// @f4 0x1429abea0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429abeb0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429abeb0

// @f4 0x1429abec0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429abed0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429abed0

// @f4 0x1429abee0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429abef0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429abef0

// @f4 0x1429abef0
// `anonymous namespace'::`dynamic initializer for 'ReservedUnloadedFormSet''   tesform.cpp:7723
namespace f4m_1429abf00 {
extern uint8_t destroy_ReservedUnloadedFormSet;
void* atexit_f(void*);

void* init_ReservedUnloadedFormSet(void) {
    return atexit_f(&destroy_ReservedUnloadedFormSet);
}
}   // namespace f4m_1429abf00

// @f4 0x1429abf00
// `anonymous namespace'::`dynamic initializer for 'ReservedUnloadedFormSetLock''   tesform.cpp:7724
namespace f4m_1429abf10 {
extern uint8_t DAT_1458d4140;
void* BSReadWriteLock_ctor(void*);

void* init_ReservedUnloadedFormSetLock(void) {
    return BSReadWriteLock_ctor(&DAT_1458d4140);
}
}   // namespace f4m_1429abf10

// @f4 0x1429abf70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429abf80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429abf80

// @f4 0x1429abf90
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429abfa0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429abfa0

// @f4 0x1429abfb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429abfc0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429abfc0

// @f4 0x1429abfd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429abfe0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429abfe0

// @f4 0x1429abff0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_1429ac000 {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    return atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_1429ac000

// @f4 0x1429ac020
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_1429ac030 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_1429ac030

// @f4 0x1429ac050
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_1429ac060 {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    return atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_1429ac060

// @f4 0x1429ac080
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_1429ac090 {
struct BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    return atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_1429ac090

// @f4 0x1429ac0b0
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_1429ac0c0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_1429ac0c0

// @f4 0x1429ac0e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429ac0f0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d4164;
extern "C" float DAT_1458d4168;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d4164 = v;
    DAT_1458d4168 = v;
}
}   // namespace f4m_1429ac0f0

// @f4 0x1429ac110
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429ac120 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d4154;
extern "C" float DAT_1458d4158;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d4154 = v;
    DAT_1458d4158 = v;
}
}   // namespace f4m_1429ac120

// @f4 0x142b57c00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b57c10 {
class BSHandleRefObject142b57c10 {
public:
    virtual ~BSHandleRefObject142b57c10();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b57c10 {
    BSHandleRefObject142b57c10* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b57c10 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b57c10()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b57c10* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b57c10* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b57c10

// @f4 0x142b57c60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b57c70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b57c70

// @f4 0x142b57c70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b57c80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b57c80

// @f4 0x142b57c80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b57c90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b57c90

// @f4 0x142b57c90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b57ca0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b57ca0

// @f4 0x142b57ca0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b57cb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b57cb0

// @f4 0x142b57cb0
// `anonymous namespace'::`dynamic atexit destructor for 'ReservedUnloadedFormSet''
namespace f4m_142b57cc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436d7740;
void BSTScatterTableBase_dtor_3(void *object);

void destroy_ReservedUnloadedFormSet_2() { BSTScatterTableBase_dtor_3(&DAT_1436d7740); }
}   // namespace f4m_142b57cc0

// @f4 0x142b57d00
// `BSFixedString::QEmptyString'::`2'::`dynamic atexit destructor for 'empty''
namespace f4m_142b57d10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1458d4170;
void BSFixedString_dtor(void *object);

void QEmptyString_2_destroy_empty_3() { BSFixedString_dtor(&DAT_1458d4170); }
}   // namespace f4m_142b57d10

// @f4 0x142b57d10
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142b57d20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142b57d20

// @f4 0x142b57d20
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142b57d30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142b57d30

// @f4 0x142b57d30
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142b57d40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142b57d40

// @f4 0x142b57d40
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142b57d50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142b57d50

// @f4 0x142b57d50
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142b57d60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142b57d60
