#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "Setting.h"
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"

// @f4 0x140ba35a0
// PowerArmorModMenu::HighlightWeaponPart   powerarmormodmenu.cpp:210
namespace f4m_140ba35b0 {
void BSTArrayBase_ctor(BSTArrayBase* apArray);     // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(BSTArrayBase* apArray);     // BSTArrayBase::~BSTArrayBase

class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

// BSScrapArray<BGSMod::Attachment::Mod*>
struct ObjectModArray {
    ObjectModArray()
    {
        allocator.pHeap = 0;
        allocator.pData = 0;
        allocator.uiCapacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~ObjectModArray()
    {
        if (allocator.pData) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Captures the array that collects the possible object mods.
struct CollectModsFunctor {
    ObjectModArray* pArray;
};

class TemplateItem {
public:
    void Template_Item_ForEachUniqueAttachmentInHierarchy(CollectModsFunctor& arFunctor);   // ForEachUniqueAttachmentInHierarchy
};

struct TemplateItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    TemplateItem** begin() { return size == 0 ? 0 : static_cast<TemplateItem**>(data); }
    TemplateItem** end() { return size == 0 ? 0 : static_cast<TemplateItem**>(data) + size; }
};

class TemplateItems {
public:
    virtual ~TemplateItems();

    TemplateItemArray Items;    // 0x08
};

class TESBoundObject {
public:
    virtual ~TESBoundObject();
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
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual TemplateItems* GetObjectTemplate();
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
};

class NiNode {
public:
    void NiNode_ForEachChild(CollectModsFunctor& arFunctor);   // ForEachChild
};

class PreviewModel {
public:
    virtual ~PreviewModel();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* GetRootNode();
};

class PreviewHolder {
public:
    virtual ~PreviewHolder();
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
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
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
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual PreviewModel* GetPreviewModel();
};

class ExamineMenu {
public:
    virtual ~ExamineMenu();

protected:
    BGSInventoryItem* GetModdedInventoryItem();

public:
    uint8_t unk008[0x2f0];
    PreviewHolder* pPreview;                // 0x2f8
    uint8_t unk300[0x258];
    bool bHighlightDirty;                   // 0x558
};

class PowerArmorModMenu : public ExamineMenu {
protected:
    virtual void HighlightWeaponPart();
};

// src: PC_PDB_2019 0x140ba35b0
void PowerArmorModMenu::HighlightWeaponPart()
{
    ObjectModArray possibleObjectModsA;
    TemplateItems* items = GetModdedInventoryItem()->pObject->GetObjectTemplate();
    for (TemplateItem* item : items->Items) {
        CollectModsFunctor functor = { &possibleObjectModsA };
        item->Template_Item_ForEachUniqueAttachmentInHierarchy(functor);
    }
    PreviewModel* model = pPreview->GetPreviewModel();
    if (model) {
        NiNode* root = model->GetRootNode();
        if (root) {
            CollectModsFunctor functor = { &possibleObjectModsA };
            root->NiNode_ForEachChild(functor);
        }
    }
    bHighlightDirty = true;
}
}   // namespace f4m_140ba35b0

// @f4 0x140ba3910
// PowerArmorModMenu::RegisterMenuComponents   powerarmormodmenu.cpp:321
namespace f4m_140ba3920 {
namespace Scaleform {
namespace GFx {
class Movie;
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// The movie's calls into the game.  src: PC_PDB_2019 (class name)
class FunctionHandler {
public:
    // The arguments of one call.  src: PC_PDB_2019 (class name)
    struct Params;
};
}  // namespace GFx
}  // namespace Scaleform

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    // src: PC_PDB_2019 (vtable entry name)
    virtual void UpdateItemList(int aiIndex);
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;                    // +20
    uint8_t pad40[0x2b0];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    bool bRepairing;                                  // +2F0
    bool bQueueHide;                                  // +2F1
    bool bHiding;                                     // +2F2
    uint8_t pad2F3[0x4d];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (vtable entry name)
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& params);

public:
    uint8_t pad340[0x4d0];
};

// The power armor station menu.  src: PC_PDB_2019 (class name)
class PowerArmorModMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& params);
    void AddTemporaryItemsToPlayer();
};

// Registers the menu's parts: the examine menu's, then gives the player the station's armor pieces for the list,
// fills the item list, and lets the movie offer equip and repair but not rename.  src: PC_PDB_2019 0x140ba3920
void PowerArmorModMenu::RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    ExamineMenu::RegisterMenuComponents(arParams);
    AddTemporaryItemsToPlayer();
    UpdateItemList(0);
    Scaleform::GFx::Value allowEquip(true);
    menuObj.SetMember("allowEquip", allowEquip);
    Scaleform::GFx::Value allowRepair(true);
    menuObj.SetMember("allowRepair", allowRepair);
    Scaleform::GFx::Value allowRename(false);
    menuObj.SetMember("allowRename", allowRename);
}
}   // namespace f4m_140ba3920

// @f4 0x140ba3b30
// PowerArmorModMenu::SetFilter   powerarmormodmenu.cpp:348
namespace f4m_140ba3b40 {
// src: PC_PDB_2019 0x140ba3b40

namespace Scaleform { namespace GFx {

class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask   = VTC_ConvertBit | 0x0F
    };

    enum ValueType
    {
        VT_Undefined     = 0x00,
        VT_Null          = 0x01,
        VT_Boolean       = 0x02,
        VT_Int           = 0x03,
        VT_UInt          = 0x04,
        VT_Number        = 0x05,
        VT_String        = 0x06,
        VT_StringW       = 0x07,
        VT_Object        = 0x08,
        VT_Array         = 0x09,
        VT_DisplayObject = 0x0A
    };

    union ValueUnion
    {
        int          IValue;
        unsigned int UIValue;
        double       NValue;
        bool         BValue;
        void*        pData;
    };

    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(nullptr), Type(VT_Int) { mValue.IValue = v; }
    ~Value() { if (IsManagedValue()) ReleaseManagedValue(); }

    ValueType GetType() const      { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const   { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const    { return (Type & VTC_ManagedBit) != 0; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

private:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    ObjectInterface* pObjectInterface;  // 0x00
    ValueType        Type;              // 0x08
    ValueUnion       mValue;            // 0x10
    void*            DataAux;           // 0x18
};

}} // namespace Scaleform::GFx

// Base menus: only the members this function touches are named.
class WorkbenchMenuBase
{
public:
    virtual ~WorkbenchMenuBase();
    unsigned int GetInventoryFilterFlag();

protected:
    virtual void SetFilter();

public:
    void* pUnknown008;  // 0x008
    void* pUnknown010;  // 0x010
    void* pUnknown018;  // 0x018
    void* pUnknown020;  // 0x020
    void* pUnknown028;  // 0x028
    void* pUnknown030;  // 0x030
    void* pUnknown038;  // 0x038
    void* pUnknown040;  // 0x040
    void* pUnknown048;  // 0x048
    void* pUnknown050;  // 0x050
    void* pUnknown058;  // 0x058
    void* pUnknown060;  // 0x060
    void* pUnknown068;  // 0x068
    void* pUnknown070;  // 0x070
    void* pUnknown078;  // 0x078
    void* pUnknown080;  // 0x080
    void* pUnknown088;  // 0x088
    void* pUnknown090;  // 0x090
    void* pUnknown098;  // 0x098
    void* pUnknown0A0;  // 0x0A0
    void* pUnknown0A8;  // 0x0A8
    void* pUnknown0B0;  // 0x0B0
    void* pUnknown0B8;  // 0x0B8
    void* pUnknown0C0;  // 0x0C0
    void* pUnknown0C8;  // 0x0C8
    void* pUnknown0D0;  // 0x0D0
    void* pUnknown0D8;  // 0x0D8
    void* pUnknown0E0;  // 0x0E0
    void* pUnknown0E8;  // 0x0E8
    void* pUnknown0F0;  // 0x0F0
    void* pUnknown0F8;  // 0x0F8
    void* pUnknown100;  // 0x100
    void* pUnknown108;  // 0x108
    void* pUnknown110;  // 0x110
    void* pUnknown118;  // 0x118
    void* pUnknown120;  // 0x120
    void* pUnknown128;  // 0x128
    void* pUnknown130;  // 0x130
    void* pUnknown138;  // 0x138
    void* pUnknown140;  // 0x140
    void* pUnknown148;  // 0x148
    void* pUnknown150;  // 0x150
    void* pUnknown158;  // 0x158
    void* pUnknown160;  // 0x160
    void* pUnknown168;  // 0x168
    void* pUnknown170;  // 0x170
    void* pUnknown178;  // 0x178
    void* pUnknown180;  // 0x180
    void* pUnknown188;  // 0x188
    void* pUnknown190;  // 0x190
    void* pUnknown198;  // 0x198
    void* pUnknown1A0;  // 0x1A0
    void* pUnknown1A8;  // 0x1A8
    void* pUnknown1B0;  // 0x1B0
    void* pUnknown1B8;  // 0x1B8
    void* pUnknown1C0;  // 0x1C0
    void* pUnknown1C8;  // 0x1C8
    void* pUnknown1D0;  // 0x1D0
    void* pUnknown1D8;  // 0x1D8
    void* pUnknown1E0;  // 0x1E0
    void* pUnknown1E8;  // 0x1E8
    void* pUnknown1F0;  // 0x1F0
    void* pUnknown1F8;  // 0x1F8
    void* pUnknown200;  // 0x200
    void* pUnknown208;  // 0x208
    void* pUnknown210;  // 0x210
    void* pUnknown218;  // 0x218
    void* pUnknown220;  // 0x220
    void* pUnknown228;  // 0x228
    void* pUnknown230;  // 0x230
    void* pUnknown238;  // 0x238
    void* pUnknown240;  // 0x240
    void* pUnknown248;  // 0x248
    void* pUnknown250;  // 0x250
    void* pUnknown258;  // 0x258
    void* pUnknown260;  // 0x260
    void* pUnknown268;  // 0x268
    void* pUnknown270;  // 0x270
    void* pUnknown278;  // 0x278
    void* pUnknown280;  // 0x280
    void* pUnknown288;  // 0x288
    void* pUnknown290;  // 0x290
    void* pUnknown298;  // 0x298
    void* pUnknown2A0;  // 0x2A0
    void* pUnknown2A8;  // 0x2A8
    void* pUnknown2B0;  // 0x2B0
    void* pUnknown2B8;  // 0x2B8
    void* pUnknown2C0;  // 0x2C0
    void* pUnknown2C8;  // 0x2C8
    void* pUnknown2D0;  // 0x2D0
    void* pUnknown2D8;  // 0x2D8
    void* pUnknown2E0;  // 0x2E0
    void* pUnknown2E8;  // 0x2E8
    void* pUnknown2F0;  // 0x2F0
    void* pUnknown2F8;  // 0x2F8
    void* pUnknown300;  // 0x300
    void* pUnknown308;  // 0x308
    void* pUnknown310;  // 0x310
    void* pUnknown318;  // 0x318
    void* pUnknown320;  // 0x320
    void* pUnknown328;  // 0x328
    void* pUnknown330;  // 0x330
    void* pUnknown338;  // 0x338
    void* pUnknown340;  // 0x340
    void* pUnknown348;  // 0x348
    void* pUnknown350;  // 0x350
    void* pUnknown358;  // 0x358
    void* pUnknown360;  // 0x360
    void* pUnknown368;  // 0x368
    void* pUnknown370;  // 0x370
    void* pUnknown378;  // 0x378
    void* pUnknown380;  // 0x380
    void* pUnknown388;  // 0x388
    void* pUnknown390;  // 0x390
    void* pUnknown398;  // 0x398
    void* pUnknown3A0;  // 0x3A0
    void* pUnknown3A8;  // 0x3A8
    void* pUnknown3B0;  // 0x3B0
    void* pUnknown3B8;  // 0x3B8
    void* pUnknown3C0;  // 0x3C0
    void* pUnknown3C8;  // 0x3C8
    void* pUnknown3D0;  // 0x3D0
    void* pUnknown3D8;  // 0x3D8
    void* pUnknown3E0;  // 0x3E0
    void* pUnknown3E8;  // 0x3E8
    void* pUnknown3F0;  // 0x3F0
    void* pUnknown3F8;  // 0x3F8
    void* pUnknown400;  // 0x400
    void* pUnknown408;  // 0x408
    void* pUnknown410;  // 0x410
    void* pUnknown418;  // 0x418
    void* pUnknown420;  // 0x420
    void* pUnknown428;  // 0x428
    void* pUnknown430;  // 0x430
    void* pUnknown438;  // 0x438
    void* pUnknown440;  // 0x440
    void* pUnknown448;  // 0x448
    void* pUnknown450;  // 0x450
    void* pUnknown458;  // 0x458
    void* pUnknown460;  // 0x460
    void* pUnknown468;  // 0x468
    void* pUnknown470;  // 0x470
    void* pUnknown478;  // 0x478
    void* pUnknown480;  // 0x480
    Scaleform::GFx::Value kUnknownValue488;  // 0x488
};

class ExamineMenu : public WorkbenchMenuBase
{
};

class PowerArmorModMenu : public ExamineMenu
{
protected:
    virtual void SetFilter();
};

void PowerArmorModMenu::SetFilter()
{
    Scaleform::GFx::Value filterer;
    kUnknownValue488.GetMember("filterer", &filterer);
    GetInventoryFilterFlag();
    filterer.SetMember("itemFilter", Scaleform::GFx::Value(4));
}
}   // namespace f4m_140ba3b40

// @f4 0x140ba4030
// PowerArmorModMenu::AddTemporaryItemsToPlayer   powerarmormodmenu.cpp:482
namespace f4m_140ba4040 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class TESContainer;

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESBoundObject
{
public:
    enum
    {
        FORM_TYPE_ARMO = 0x1d,
    };

    char cTESForm[0x1a];
    unsigned char eFormType;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    BGSInventoryItem(BGSInventoryItem& arItem);
    ~BGSInventoryItem();
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    void AddTemporaryInventoryItem(BGSInventoryItem& arItem);

    char cTESForm[0xf8];
    BGSInventoryList* pInventoryList;
};

extern TESObjectREFR* pPlayer_f;   // the player

TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);   // TESObjectREFR::HasContainer
void TESObjectREFR_RemoveTemporaryInventoryItems(TESObjectREFR* apRef);              // TESObjectREFR::RemoveTemporaryInventoryItems

// Gives the player a temporary copy of each armor piece in the inventory.
struct AddTemporaryArmorFunctor
{
    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const
    {
        if (arItem.pObject->eFormType == TESBoundObject::FORM_TYPE_ARMO)
        {
            BGSInventoryItem kItem(arItem);
            pPlayer_f->AddTemporaryInventoryItem(kItem);
        }
        return BSContainer::Continue;
    }
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    AddTemporaryArmorFunctor& rFunctor;
};

void TESContainer_ForEachContainerObject(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (PowerArmorModMenu, 2128 bytes: the power armor reference at 0x2f8)
class PowerArmorModMenu
{
protected:
    void AddTemporaryItemsToPlayer();

public:
    char cExamineMenu[0x2f8];
    TESObjectREFR* pPowerArmorRef;
};

// Replaces the player's temporary items with the power armor's armor pieces.
// src: PC_PDB_2019 0x140ba4040
void PowerArmorModMenu::AddTemporaryItemsToPlayer()
{
    TESObjectREFR_RemoveTemporaryInventoryItems(pPlayer_f);
    TESObjectREFR* pRef = pPowerArmorRef;
    if (pRef)
    {
        AddTemporaryArmorFunctor kAddArmor = {};
        BGSInventoryList* pList = pRef->pInventoryList;
        if (pList)
        {
            BSAutoReadLock kLock(pList->rwLock);
            for (BSTArray<BGSInventoryItem>::iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
            {
                if (kAddArmor(*it) != BSContainer::Continue)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = TESObjectREFR_HasContainer(pRef);
            if (pContainer)
            {
                ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), kAddArmor };
                TESContainer_ForEachContainerObject(pContainer, kVisitor);
            }
        }
    }
}
}   // namespace f4m_140ba4040

// @f4 0x140ba4150
// PowerArmorModMenu::EquipSelectedItem   powerarmormodmenu.cpp:515
namespace f4m_140ba4160 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140ba4160 (function name and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, virtual function and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class ActorCause;
class ActorValueInfo;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSLocation;
class BGSObjectInstance;
class BGSObjectInstanceExtra;
class BGSOutfit;
class BGSScene;
class BGSSoundDescriptorForm;
class BSFaceGenNiNode;
class BSFixedString;
class ButtonEvent;
class DialogueResponse;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class TargetEntry;
class TESActorBase;
class TESPackage;
class TESTopicInfo;
class TrapData;
class TrapEntry;
class UIMessage;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
template <class T> class NiRect;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource {};
}
enum BIPED_OBJECT {};
enum EQUIP_TYPE {};
enum IO_TASK_PRIORITY {};
enum MENU_RENDER_CONTEXT {};
enum RESET_3D_FLAGS {};
enum UI_MESSAGE_RESULTS {};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
    IRR_STEALING = 1,
    IRR_SELLING = 2,
    IRR_DROPPING = 3,
    IRR_STORE_IN_CONTAINER = 4,
    IRR_STORE_IN_TEAMMATE = 5
};

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_TypeMask = 0x8f
            };

            enum ValueTypeControlManaged
            {
                VTC_ManagedBit = 0x40
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apValue, void* apData);
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Int = 0x03,
                VT_DisplayObject = 0x0a
            };

            Value(long aiValue) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = aiValue; }

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            __forceinline bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult = 0)
            {
                return Invoke(apName, apResult, 0, 0);
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        class Movie;

        // src: PDB 1.10.155 (class FunctionHandler and its Params: the arguments of a call from the script)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;
                Movie* pMovie;
                Value* pThis;
                Value* pArgsWithThisRef;
                Value* pArgs;
                unsigned int ArgCount;
                void* pUserData;
            };
        };
    }
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, base, the constructors, the destructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin, end, operator[],
// AddUninitialized, Add and Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer, with the bodies of the
// game's own copies)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 0x140ba7c70 (the assignment of a pointer); src: PDB 1.10.155 (member, the constructors, the destructor, GetPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PC_PDB_2019 0x140080790 (the destructor); src: PDB 1.10.155 (base; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ~ExtraDataList();

    uint8_t unknown004[0x24];
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

struct EquipEntryStackVisit;
struct Lambda_140ba6f50;

// src: PC_PDB_2019 0x1401a7c70 (GetStackAt), 0x140ba6f50 (the ForEachStack instance over Lambda_140ba6f50); src: PDB 1.10.155
// (members, the nested class Stack with its base and members, the member template ForEachStack)
class BGSInventoryItem
{
public:
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;           // 10
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;       // 18
        unsigned int uiCount;                                                           // 20
        unsigned short usFlags;                                                         // 24
    };

    const Stack* GetStackAt(unsigned int auiIndex) const;

    template <class TFunctor>
    BSContainer::ForEachResult ForEachStack(const TFunctor& arFunctor) const;

    // BGSInventoryItem::ForEachStack over the closure of InventoryUserUIInterfaceEntry::ForEachEntryStack's lambda for the first
    // lambda of EquipSelectedItem (src: PDB 1.10.155): the one instance this unit calls; the shared map has no name for it.
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack(const EquipEntryStackVisit& arFunctor) const;

    TESBoundObject* pObject;  // 00
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class, the virtual functions up to GetBaseActorValue in the PDB's order)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
};

// src: PC_PDB_2019 0x1403fc730 (RemoveTemporaryInventoryItems); src: PDB 1.10.155 (class, the first eight bases, the destructor,
// GetBaseActorValue and the new virtual functions up to Is3rdPersonVisible in the PDB's order, the nested struct RemoveItemData,
// the member; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    struct RemoveItemData;

    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool,
        BGSEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int,
        unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>,
        int, TESObjectREFR*, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;

    void RemoveTemporaryInventoryItems();

protected:
    virtual ~TESObjectREFR();

public:
    uint8_t unknown060[0xb0];
};

// src: PC_PDB_2019 0x140236510 (the constructor and its parameters); src: PDB 1.10.155 (members)
struct TESObjectREFR::RemoveItemData
{
    RemoveItemData(TESBoundObject* apObject, int aiNumber, ITEM_REMOVE_REASON aeReason, unsigned int auiStackID,
                   TESObjectREFR* apOtherCont, const NiPoint3* apDropLoc, const NiPoint3* apRotate)
        : pObject(apObject), iNumber(aiNumber), eReason(aeReason), pOtherContainer(apOtherCont), pDropLoc(apDropLoc),
          pRotate(apRotate)
    {
        if (auiStackID != 0xffffffff) StackDataA.Add(auiStackID);
    }

    BSTSmallArray<unsigned int, 4> StackDataA;  // 00
    TESBoundObject* pObject;                     // 20
    int iNumber;                                 // 28
    ITEM_REMOVE_REASON eReason;                  // 2c
    TESObjectREFR* pOtherContainer;              // 30
    const NiPoint3* pDropLoc;                    // 38
    const NiPoint3* pRotate;                     // 40
};

// src: PDB 1.10.155 (class, the first base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PC_PDB_2019 0x140ec2130, 0x140ec2180; src: PDB 1.10.155 (class, the first base, the nested struct
// ScopedInventoryChangeMessageContext with its members, the constructor and the destructor)
class PlayerCharacter : public Actor
{
public:
    struct ScopedInventoryChangeMessageContext
    {
        ScopedInventoryChangeMessageContext(bool aSuppressMessages, bool aSuppressAudio);
        ~ScopedInventoryChangeMessageContext();

        const bool SuppressMessages;
        const bool SuppressAudio;
    };
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_f;

// src: PC_PDB_2019 0x1401a3650 (RequestInventoryItem); src: PDB 1.10.155 (class)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;
};

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only placeholders: the
// zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr (src: PDB 1.10.155), which the game
// reads where the code calls QInstance().
extern BGSInventoryInterface* DAT_1458d4980;  // BGSInventoryInterface's pinstanceS (src: PDB 1.10.155)

namespace InventoryInterface
{
    // src: PDB 1.10.155 (namespace, class, member, the conversion to its identifier)
    class Handle
    {
    public:
        operator const unsigned int&() const { return uiID; }

    private:
        unsigned int uiID;  // 00
    };
}

struct EquipStackVisit;
struct EquipFindStackVisit;

// src: PDB 1.10.155 (class, members, QInvHandle, the member template ForEachEntryStack and its locals)
class InventoryUserUIInterfaceEntry
{
public:
    const InventoryInterface::Handle& QInvHandle() const { return hInvHandle; }

    // InventoryUserUIInterfaceEntry::ForEachEntryStack (src: PDB 1.10.155), written once for each closure this unit passes it,
    // because each of its instances builds its own lambda over that closure.
    void ForEachEntryStack(const EquipStackVisit& arFunctor) const;
    void ForEachEntryStack(const EquipFindStackVisit& arFunctor) const;

protected:
    InventoryInterface::Handle hInvHandle;           // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;  // 08
};

// InventoryUserUIInterface::INVALID_ENTRY (src: PDB 1.10.155), the entry handed out for an index outside the list: a static
// member the shared map does not name, so it is read through its address.
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of InventoryUserUIInterfaceEntry::ForEachEntryStack over the first lambda of EquipSelectedItem, at namespace
// scope; its call operator is declared only: it runs only inside the declared-only BGSInventoryItem_ForEachStack instance.
struct EquipEntryStackVisit
{
    const InventoryUserUIInterfaceEntry* pEntry;
    unsigned int& uiourStackID;
    unsigned int& uiitemStackID;
    const EquipStackVisit& arFunctor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of InventoryUserUIInterfaceEntry::ForEachEntryStack over the second lambda's inner lambda, named as the shared
// map names the game's lambda type for its ForEachStack instance; its call operator is declared only: it runs only inside that
// instance.
struct Lambda_140ba6f50
{
    const InventoryUserUIInterfaceEntry* pEntry;
    unsigned int& uiourStackID;
    unsigned int& uiitemStackID;
    const EquipFindStackVisit& arFunctor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const;
};

// src: PDB 1.10.155 (the instance over the first lambda's closure; its game copy at 0x140ba6a10 has no shared-map name)
inline void InventoryUserUIInterfaceEntry::ForEachEntryStack(const EquipStackVisit& arFunctor) const
{
    const BGSInventoryItem* pitem = DAT_1458d4980->RequestInventoryItem(hInvHandle);
    if (pitem)
    {
        unsigned int uiourStackID = 0;
        unsigned int uiitemStackID = 0;
        const EquipEntryStackVisit stackVisit = { this, uiourStackID, uiitemStackID, arFunctor };
        pitem->BGSInventoryItem_ForEachStack(stackVisit);
    }
}

// src: PDB 1.10.155 (the instance over the third lambda's closure; its game copy at 0x140ba69a0 has no shared-map name)
inline void InventoryUserUIInterfaceEntry::ForEachEntryStack(const EquipFindStackVisit& arFunctor) const
{
    const BGSInventoryItem* pitem = DAT_1458d4980->RequestInventoryItem(hInvHandle);
    if (pitem)
    {
        unsigned int uiourStackID = 0;
        unsigned int uiitemStackID = 0;
        const Lambda_140ba6f50 stackVisit = { this, uiourStackID, uiitemStackID, arFunctor };
        pitem->ForEachStack(stackVisit);
    }
}

// src: PDB 1.10.155 (class, GetEntry with its parameter aEntryIndex, the member template ForEachEntry with its parameter, members; the
// base is one gap)
class InventoryUserUIInterface
{
public:
    InventoryUserUIInterfaceEntry& GetEntry(int aEntryIndex)
    {
        return (!bEntriesInvalid && aEntryIndex >= 0 && static_cast<unsigned int>(aEntryIndex) < StackedEntriesA.size)
                   ? StackedEntriesA[aEntryIndex]
                   : InventoryUserUIInterface_INVALID_ENTRY;
    }

    template <class TForEachFunc>
    void ForEachEntry(const TForEachFunc& arForEachFunc)
    {
        for (BSTArrayIterator<InventoryUserUIInterfaceEntry> iter = StackedEntriesA.begin(), iterEnd = StackedEntriesA.end();
             iter != iterEnd && !bEntriesInvalid; ++iter)
        {
            if (arForEachFunc(*iter) == BSContainer::Stop) break;
        }
    }

protected:
    uint8_t unknown000[0x60];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;  // 60
    bool bEntriesInvalid;                                                             // 78
    uint8_t unknown079[0x7];
};

// src: PC_PDB_2019 0x140146f40; src: PDB 1.10.155 (class)
class BGSPickupPutdownSounds
{
public:
    static BGSSoundDescriptorForm* GetPickupSound(TESForm* apForm, bool abReturnDefaultIfNone);
};

namespace SendHUDMessage
{
    // src: PC_PDB_2019 0x140ae1e90
    void ShowHUDMessage(const char* apcMessageA, const char* apcSoundA, bool abThrottle, bool abWarning);
}

// src: PC_PDB_2019 0x14372e700
extern SettingT<GameSettingCollection> sCantEquipBrokenItem;

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412be3f0
    void PlayMenuSound(const BGSSoundDescriptorForm* apSoundForm, bool abOverrideToUIOutputModel);
}

namespace PowerArmor
{
    // src: PC_PDB_2019 0x1409cc290
    void HandleItemTransfer(TESObjectREFR& arArmorFurniture, TESBoundObject& arItem, bool abFromContainer,
                            BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspItemExtra);
}

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (virtual slots 0 to 2; the size, 0x10)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params&);
    virtual void MapCodeObjectFunctions();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, member, virtual slots 3 to 18)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage&);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT, const BSFixedString&) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString&, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent*);
    virtual bool OnButtonEventRelease(const BSFixedString&);
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString&);
    virtual void SetViewportRect(const NiRect<float>&);

    Scaleform::GFx::Value MenuObj;  // 20
    uint8_t unknown040[0x30];
};

// src: PDB 1.10.155 (base, virtual slot 19; the size, 0xE0)
class GameMenuBase : public IMenu
{
private:
    virtual void unknown098();

public:
    uint8_t unknown070[0x70];
};

// src: PDB 1.10.155 (base, member, the nested struct ModChoiceData, virtual slots 20 to 26; the size, 0x340)
class WorkbenchMenuBase : public GameMenuBase
{
public:
    struct ModChoiceData;

    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed(bool) = 0;
    virtual bool GetWorkbenchHasInventory() const;
    virtual const ModChoiceData* QCurrentModChoiceData() const;
    virtual void ShowBuildFailureMessage();

    uint8_t unknown0e0[0x218];
    NiPointer<TESObjectREFR> spWorkbenchRef;  // 2f8
    uint8_t unknown300[0x40];
};

// src: PC_PDB_2019 0x140b1b280 (GetSelectedIndex); src: PDB 1.10.155 (base, members, virtual slots 27 to 47; the size, 0x810)
class ExamineMenu : public WorkbenchMenuBase
{
public:
    virtual bool TryCreate();
    virtual EQUIP_TYPE GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry&) const;
    virtual void ShowCurrent3D();
    virtual TESBoundObject* GetCurrentObj();
    virtual void FindWeaponMods(TESBoundObject*, Scaleform::GFx::Value&);
    virtual void BuildPossibleModList(TESBoundObject*);
    virtual void SwitchMod(int, Scaleform::GFx::Value&);
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview(bool);
    virtual BGSObjectInstanceExtra* GetInitialObjectInstanceExtra();
    virtual BGSObjectInstanceExtra* GetObjectInstanceExtra();
    virtual const ExtraDataList* GetItemExtraDataList();
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual const char* GetCurrentName();
    virtual void RenameCurrent(const char*);
    virtual void UpdateItemCard(bool);
    virtual void UpdateItemList(int);

protected:
    int GetSelectedIndex() const;

public:
    uint8_t unknown340[0x30];
    InventoryUserUIInterface InvInterface;  // 370
    uint8_t unknown3f0[0x98];
    Scaleform::GFx::Value ItemList;  // 488
    uint8_t unknown4a8[0x368];
};

// src: PC_PDB_2019 0x140ba4160, 0x140ba4040; src: PDB 1.10.155 (base; the size, 0x850)
class PowerArmorModMenu : public ExamineMenu
{
protected:
    void AddTemporaryItemsToPlayer();
    void EquipSelectedItem();

public:
    uint8_t unknown810[0x40];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The first lambda: it records the selected entry's stack that can be equipped; its call operator is declared only: it runs only
// inside the declared-only BGSInventoryItem_ForEachStack instance.
// src: PDB 1.10.155 (the captured local's name)
struct EquipStackVisit
{
    unsigned int& equippableStack;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack, unsigned int aStackIndex) const;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda inside the second lambda: it finds the equipped stack's new index; its call operator is declared only: it runs only
// inside the ForEachStack instance over Lambda_140ba6f50.
// src: PDB 1.10.155 (the captured locals' names)
struct EquipFindStackVisit
{
    BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount>& spextra;
    unsigned int& newindex;
    unsigned int& curindex;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack, unsigned int auiStackIndex) const;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The second lambda: for each entry of the item list that holds the equipped item, it looks for the equipped stack and counts the
// entries until it is found.
// src: PDB 1.10.155 (the captured locals' names, the parameter)
struct EquipFindEntryVisit
{
    const BGSInventoryItem*& pitem;
    BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount>& spextra;
    unsigned int& newindex;
    unsigned int& curindex;

    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& arEntry) const
    {
        if (DAT_1458d4980->RequestInventoryItem(arEntry.QInvHandle()) == pitem)
        {
            const EquipFindStackVisit stackVisit = { spextra, newindex, curindex };
            arEntry.ForEachEntryStack(stackVisit);
        }
        ++curindex;
        return newindex == 0xffffffff ? BSContainer::Continue : BSContainer::Stop;
    }
};

void PowerArmorModMenu::EquipSelectedItem()
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    const InventoryUserUIInterfaceEntry& rentry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem* pitem = DAT_1458d4980->RequestInventoryItem(rentry.QInvHandle());
    if (pitem)
    {
        unsigned int equippableStack = 0xffffffff;
        const EquipStackVisit stackVisit = { equippableStack };
        rentry.ForEachEntryStack(stackVisit);
        if (equippableStack < 0xffffffff)
        {
            spWorkbenchRef->RemoveTemporaryInventoryItems();
            TESBoundObject* pobject = pitem->pObject;
            TESObjectREFR::RemoveItemData rid(pobject, 1, IRR_STORE_IN_CONTAINER, equippableStack, spWorkbenchRef, 0, 0);
            BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount> spextra;
            spextra = pitem->GetStackAt(equippableStack)->spExtra.GetPtr();
            pPlayer_f->RemoveItem(rid);
            PowerArmor::HandleItemTransfer(*spWorkbenchRef, *pobject, false, spextra);
            UIUtils::PlayMenuSound(BGSPickupPutdownSounds::GetPickupSound(pobject, true), true);
            AddTemporaryItemsToPlayer();

            unsigned int newindex = 0xffffffff;
            unsigned int curindex = 0;
            const EquipFindEntryVisit entryVisit = { pitem, spextra, newindex, curindex };
            InvInterface.ForEachEntry(entryVisit);
            UpdateItemList(newindex != 0xffffffff ? newindex : GetSelectedIndex());
            if (newindex != 0xffffffff) ItemList.SetMember("selectedIndex", Scaleform::GFx::Value(static_cast<long>(newindex)));
            ItemList.Invoke("RefreshList");
            MenuObj.Invoke("UpdateButtons");
            CreateModdedInventoryItem();
            HighlightWeaponPart();
        }
        else
        {
            SendHUDMessage::ShowHUDMessage(sCantEquipBrokenItem.uValue.str, 0, true, true);
        }
    }
}
}   // namespace f4m_140ba4160

// @f4 0x140ba4640
// PowerArmorModMenu::UnequipSelectedItem   powerarmormodmenu.cpp:609
namespace f4m_140ba4650 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140ba4650 (function name and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, virtual function and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class ActorCause;
class ActorValueInfo;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSEquipIndex;
class BGSEquipSlot;
class BGSLocation;
class BGSObjectInstance;
class BGSObjectInstanceExtra;
class BGSOutfit;
class BGSScene;
class BGSSoundDescriptorForm;
class BSFaceGenNiNode;
class BSFixedString;
class ButtonEvent;
class ContainerObject;
class DialogueResponse;
class MagicCaster;
class MagicTarget;
class NiAVObject;
class TargetEntry;
class TESActorBase;
class TESPackage;
class TESTopicInfo;
class TrapData;
class TrapEntry;
class UIMessage;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
template <class T> class NiRect;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource {};
}
enum BIPED_OBJECT {};
enum EQUIP_TYPE {};
enum IO_TASK_PRIORITY {};
enum MENU_RENDER_CONTEXT {};
enum RESET_3D_FLAGS {};
enum UI_MESSAGE_RESULTS {};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
    IRR_STEALING = 1,
    IRR_SELLING = 2,
    IRR_DROPPING = 3,
    IRR_STORE_IN_CONTAINER = 4,
    IRR_STORE_IN_TEAMMATE = 5
};

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
            };

        public:
            enum ValueType
            {
                VT_DisplayObject = 0x0a
            };

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult = 0)
            {
                return Invoke(apName, apResult, 0, 0);
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;
        };

        class Movie;

        // src: PDB 1.10.155 (class FunctionHandler and its Params: the arguments of a call from the script)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;
                Movie* pMovie;
                Value* pThis;
                Value* pArgsWithThisRef;
                Value* pArgs;
                unsigned int ArgCount;
                void* pUserData;
            };
        };
    }
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 0x141b10930, 0x141b10bf0; src: PDB 1.10.155 (its members)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (the read-lock policy: its two static members)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin, end, operator[],
// AddUninitialized, Add, Clear with its parameter and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = arFunctor(*iter);
            if (eResult != BSContainer::Continue) break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer, with the bodies of the
// game's own copies)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 0x140ba7c70 (the assignment of a pointer); src: PDB 1.10.155 (member, the constructors, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PC_PDB_2019 0x140080790 (the destructor); src: PDB 1.10.155 (base; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ~ExtraDataList();

    uint8_t unknown004[0x24];
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PC_PDB_2019 0x1401a6e50, 0x1401a5f80; src: PDB 1.10.155 (members, the nested class Stack)
class BGSInventoryItem
{
public:
    class Stack;

    const ExtraDataList* GetExtraDataAt(unsigned int auiIndex) const;
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;  // 00
    uint8_t unknown008[0x8];
};

struct UnequipSelectedItemVisit;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of the header template TESObjectREFR::ForEachInventoryItem that this function reaches, at namespace scope; its
// call operator is declared only: it runs only inside the declared-only TESContainer_ForEachContainerObject_2 instance below.
struct UnequipContainerVisit
{
    BGSInventoryItem& rScratchItem;
    const UnequipSelectedItemVisit& arFunctor;

    BSContainer::ForEachResult operator()(ContainerObject* apContObj) const;
};

// src: PDB 1.10.155 (class)
class TESContainer
{
public:
    // TESContainer::ForEachContainerObject over the closure of ForEachInventoryItem's lambda (src: PDB 1.10.155): the one instance
    // this unit calls; the shared map has no name for it.
    BSContainer::ForEachResult TESContainer_ForEachContainerObject_2(const UnequipContainerVisit& arFunc);
};

class TESObjectREFR;

// src: PDB 1.10.155 (members, the member template ForEach)
class BGSInventoryList
{
public:
    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
        DataA.ForEach(arFunctor);
    }

    uint8_t unknown000[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;  // 58
    float fCachedWeight;  // 70
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;  // 74
    mutable BSReadWriteLock RWLock;  // 78
};

// src: PDB 1.10.155 (class, the virtual functions up to GetBaseActorValue in the PDB's order)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
};

// src: PC_PDB_2019 0x1403fc730 (RemoveTemporaryInventoryItems); src: PDB 1.10.155 (class, the first eight bases, the destructor,
// GetBaseActorValue and the new virtual functions up to Is3rdPersonVisible in the PDB's order, the nested struct RemoveItemData,
// HasContainer, the member template ForEachInventoryItem, the member; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    struct RemoveItemData;

    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool,
        BGSEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int,
        unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>,
        int, TESObjectREFR*, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;

    void RemoveTemporaryInventoryItems();

    // TESObjectREFR::HasContainer (src: PDB 1.10.155): the shared map has no name at this address.
    TESContainer* TESObjectREFR_HasContainer() const;

    template <class TFunctor>
    void ForEachInventoryItem(const TFunctor& arFunctor, bool abSkipIfOriginalContainer) const
    {
        if (pInventoryList)
        {
            pInventoryList->ForEach(arFunctor);
        }
        else if (!abSkipIfOriginalContainer)
        {
            TESContainer* pContainer = TESObjectREFR_HasContainer();
            if (pContainer)
            {
                BGSInventoryItem& rScratchItem = BGSInventoryItem::GetScratchItem();
                const UnequipContainerVisit itemVisit = { rScratchItem, arFunctor };
                pContainer->TESContainer_ForEachContainerObject_2(itemVisit);
            }
        }
    }

protected:
    virtual ~TESObjectREFR();

public:
    uint8_t unknown060[0x98];
    BGSInventoryList* pInventoryList;  // f8
    uint8_t unknown100[0x10];
};

// src: PC_PDB_2019 0x140236510 (the constructor and its parameters); src: PDB 1.10.155 (members)
struct TESObjectREFR::RemoveItemData
{
    RemoveItemData(TESBoundObject* apObject, int aiNumber, ITEM_REMOVE_REASON aeReason, unsigned int auiStackID,
                   TESObjectREFR* apOtherCont, const NiPoint3* apDropLoc, const NiPoint3* apRotate)
        : pObject(apObject), iNumber(aiNumber), eReason(aeReason), pOtherContainer(apOtherCont), pDropLoc(apDropLoc),
          pRotate(apRotate)
    {
        if (auiStackID != 0xffffffff) StackDataA.Add(auiStackID);
    }

    BSTSmallArray<unsigned int, 4> StackDataA;  // 00
    TESBoundObject* pObject;                     // 20
    int iNumber;                                 // 28
    ITEM_REMOVE_REASON eReason;                  // 2c
    TESObjectREFR* pOtherContainer;              // 30
    const NiPoint3* pDropLoc;                    // 38
    const NiPoint3* pRotate;                     // 40
};

// src: PDB 1.10.155 (class, the first base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PC_PDB_2019 0x140ec2130, 0x140ec2180; src: PDB 1.10.155 (class, the first base, the nested struct
// ScopedInventoryChangeMessageContext with its members, the constructor and the destructor)
class PlayerCharacter : public Actor
{
public:
    struct ScopedInventoryChangeMessageContext
    {
        ScopedInventoryChangeMessageContext(bool aSuppressMessages, bool aSuppressAudio);
        ~ScopedInventoryChangeMessageContext();

        const bool SuppressMessages;
        const bool SuppressAudio;
    };
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_f;

// src: PC_PDB_2019 0x1401a3650 (RequestInventoryItem); src: PDB 1.10.155 (class)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;
};

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only placeholders: the
// zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr (src: PDB 1.10.155), which the game
// reads where the code calls QInstance().
extern BGSInventoryInterface* DAT_1458d4980;  // BGSInventoryInterface's pinstanceS (src: PDB 1.10.155)

namespace InventoryInterface
{
    // src: PDB 1.10.155 (namespace, class, member, the conversion to its identifier)
    class Handle
    {
    public:
        operator const unsigned int&() const { return uiID; }

    private:
        unsigned int uiID;  // 00
    };
}

// src: PDB 1.10.155 (class, members, QInvHandle)
class InventoryUserUIInterfaceEntry
{
public:
    const InventoryInterface::Handle& QInvHandle() const { return hInvHandle; }

protected:
    InventoryInterface::Handle hInvHandle;           // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;  // 08
};

// InventoryUserUIInterface::INVALID_ENTRY (src: PDB 1.10.155), the entry handed out for an index outside the list: a static
// member the shared map does not name, so it is read through its address.
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// src: PDB 1.10.155 (class, GetEntry with its parameter aEntryIndex, members; the base is one gap)
class InventoryUserUIInterface
{
public:
    InventoryUserUIInterfaceEntry& GetEntry(int aEntryIndex)
    {
        return (!bEntriesInvalid && aEntryIndex >= 0 && static_cast<unsigned int>(aEntryIndex) < StackedEntriesA.size)
                   ? StackedEntriesA[aEntryIndex]
                   : InventoryUserUIInterface_INVALID_ENTRY;
    }

protected:
    uint8_t unknown000[0x60];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;  // 60
    bool bEntriesInvalid;                                                             // 78
    uint8_t unknown079[0x7];
};

// src: PC_PDB_2019 0x140147050; src: PDB 1.10.155 (class)
class BGSPickupPutdownSounds
{
public:
    static BGSSoundDescriptorForm* GetPutdownSound(TESForm* apForm, bool abReturnDefaultIfNone);
};

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412be3f0
    void PlayMenuSound(const BGSSoundDescriptorForm* apSoundForm, bool abOverrideToUIOutputModel);
}

namespace PowerArmor
{
    // src: PC_PDB_2019 0x1409cc290
    void HandleItemTransfer(TESObjectREFR& arArmorFurniture, TESBoundObject& arItem, bool abFromContainer,
                            BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspItemExtra);
}

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (virtual slots 0 to 2; the size, 0x10)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params&);
    virtual void MapCodeObjectFunctions();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, member, virtual slots 3 to 18)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage&);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT, const BSFixedString&) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString&, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent*);
    virtual bool OnButtonEventRelease(const BSFixedString&);
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString&);
    virtual void SetViewportRect(const NiRect<float>&);

    Scaleform::GFx::Value MenuObj;  // 20
    uint8_t unknown040[0x30];
};

// src: PDB 1.10.155 (base, virtual slot 19; the size, 0xE0)
class GameMenuBase : public IMenu
{
private:
    virtual void unknown098();

public:
    uint8_t unknown070[0x70];
};

// src: PDB 1.10.155 (base, member, the nested struct ModChoiceData, virtual slots 20 to 26; the size, 0x340)
class WorkbenchMenuBase : public GameMenuBase
{
public:
    struct ModChoiceData;

    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed(bool) = 0;
    virtual bool GetWorkbenchHasInventory() const;
    virtual const ModChoiceData* QCurrentModChoiceData() const;
    virtual void ShowBuildFailureMessage();

    uint8_t unknown0e0[0x218];
    NiPointer<TESObjectREFR> spWorkbenchRef;  // 2f8
    uint8_t unknown300[0x40];
};

// src: PC_PDB_2019 0x140b1b280 (GetSelectedIndex); src: PDB 1.10.155 (base, members, virtual slots 27 to 47; the size, 0x810)
class ExamineMenu : public WorkbenchMenuBase
{
public:
    virtual bool TryCreate();
    virtual EQUIP_TYPE GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry&) const;
    virtual void ShowCurrent3D();
    virtual TESBoundObject* GetCurrentObj();
    virtual void FindWeaponMods(TESBoundObject*, Scaleform::GFx::Value&);
    virtual void BuildPossibleModList(TESBoundObject*);
    virtual void SwitchMod(int, Scaleform::GFx::Value&);
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview(bool);
    virtual BGSObjectInstanceExtra* GetInitialObjectInstanceExtra();
    virtual BGSObjectInstanceExtra* GetObjectInstanceExtra();
    virtual const ExtraDataList* GetItemExtraDataList();
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual const char* GetCurrentName();
    virtual void RenameCurrent(const char*);
    virtual void UpdateItemCard(bool);
    virtual void UpdateItemList(int);

protected:
    int GetSelectedIndex() const;

public:
    uint8_t unknown340[0x30];
    InventoryUserUIInterface InvInterface;  // 370
    uint8_t unknown3f0[0x98];
    Scaleform::GFx::Value ItemList;  // 488
    uint8_t unknown4a8[0x368];
};

// src: PC_PDB_2019 0x140ba4650, 0x140ba4040; src: PDB 1.10.155 (base; the size, 0x850)
class PowerArmorModMenu : public ExamineMenu
{
protected:
    void AddTemporaryItemsToPlayer();
    void UnequipSelectedItem();

public:
    uint8_t unknown810[0x40];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It finds the inventory item of the workbench that holds the selected item's object, and stops there.
// src: PDB 1.10.155 (the captured locals' names)
struct UnequipSelectedItemVisit
{
    const BGSInventoryItem*& pitem;
    const BGSInventoryItem*& pequippedItem;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.pObject == pitem->pObject) pequippedItem = &arItem;
        return pequippedItem ? BSContainer::Stop : BSContainer::Continue;
    }
};

void PowerArmorModMenu::UnequipSelectedItem()
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    const BGSInventoryItem* pitem = DAT_1458d4980->RequestInventoryItem(InvInterface.GetEntry(GetSelectedIndex()).QInvHandle());
    if (pitem)
    {
        const BGSInventoryItem* pequippedItem = 0;
        const UnequipSelectedItemVisit itemVisit = { pitem, pequippedItem };
        spWorkbenchRef->ForEachInventoryItem(itemVisit, false);
        if (pequippedItem)
        {
            spWorkbenchRef->RemoveTemporaryInventoryItems();
            TESBoundObject* pobject = pitem->pObject;
            TESObjectREFR::RemoveItemData rid(pequippedItem->pObject, 1, IRR_STORE_IN_CONTAINER, 0, pPlayer_f, 0, 0);
            BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount> spextraData;
            spextraData = pitem->GetExtraDataAt(0);
            spWorkbenchRef->RemoveItem(rid);
            PowerArmor::HandleItemTransfer(*spWorkbenchRef, *pobject, false, spextraData);
            UIUtils::PlayMenuSound(BGSPickupPutdownSounds::GetPutdownSound(pobject, true), true);
            pPlayer_f->RemoveTemporaryInventoryItems();
            AddTemporaryItemsToPlayer();
            UpdateItemList(GetSelectedIndex());
            ItemList.Invoke("RefreshList");
            MenuObj.Invoke("UpdateButtons");
            CreateModdedInventoryItem();
            HighlightWeaponPart();
        }
    }
}
}   // namespace f4m_140ba4650

// @f4 0x140ba4ae0
// <lambda_c0906444cb43e2cb3e56c59073085d9c>::operator()   powerarmormodmenu.cpp:229
namespace f4m_140ba4af0 {
struct NiExtraData {
    uint64_t pad0[5];
    uint32_t id;
};

struct NiAVObject2 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8();
    uint8_t pad8[0x100];
    uint8_t flags;
};

struct LookupForm_1403546d0 {
    uint64_t dummy;
};

struct ModArray {
    uint64_t pad0;
    LookupForm_1403546d0** data;
    uint64_t pad10;
    uint32_t size;
};

struct LambdaCtx {
    ModArray* arr;
};

struct VatsEffectTarget {
    volatile long refCount;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern int64_t BSConnectPoint_ChildOrigin_TagS;

void* NiObjectNET_GetExtraData(void*, void*);
LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t);
extern "C" void* op_new(int);
VatsEffectTarget* VatsEffectTarget_ctor(VatsEffectTarget*, void*);
void VatsEffectControl_AddTarget(void*);
void* VatsEffectControl_Enable(int, int);
void VatsEffectTarget_dtor(VatsEffectTarget*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct SmartPtr {
    VatsEffectTarget* ptr;
    SmartPtr(VatsEffectTarget* p) {
        ptr = p;
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    ~SmartPtr() {
        VatsEffectTarget* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            VatsEffectTarget_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, p, 0);
        }
    }
};

int lambda_c0906444_op_call(LambdaCtx* ctx, NiAVObject2* obj) {
    if (obj && obj->vf8()) {
        if ((obj->flags & 1) == 0) {
            NiExtraData* extra = (NiExtraData*)NiObjectNET_GetExtraData(obj, &BSConnectPoint_ChildOrigin_TagS);
            if (extra) {
                uint32_t id = extra->id;
                if (id != 0) {
                    LookupForm_1403546d0* mod = BGSObjectInstanceExtra_GetModFromID(id);
                    ModArray* arr = ctx->arr;
                    uint32_t idx = (uint32_t)-1;
                    for (uint32_t i = 0; i < arr->size; i++) {
                        if (idx != (uint32_t)-1) {
                            break;
                        }
                        if (arr->data[i] == mod) {
                            idx = i;
                        }
                    }
                    if (idx < (uint32_t)-1) {
                        void* mem = op_new(0xa8);
                        VatsEffectTarget* target = mem ? VatsEffectTarget_ctor((VatsEffectTarget*)mem, obj) : 0;
                        SmartPtr sptarget(target);
                        VatsEffectControl_AddTarget(&sptarget);
                        VatsEffectControl_Enable(0, 0);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ba4af0

// @f4 0x140ba6520
// NiNode::ForEachChild<<lambda_c0906444cb43e2cb3e56c59073085d9c> >   ninode.inl:64
namespace f4m_140ba6530 {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}


extern BSFixedString BSConnectPoint_ChildOrigin_TagS;

class NiExtraData
{
public:
    void* vtable00;
    uint32_t uiRefCount;
    uint32_t unk0C;
    BSFixedString kName;
    uint64_t unk18;
    uint64_t unk20;
    int32_t iValue;
};

class NiAVObject;

class VatsEffectTarget
{
public:
    VatsEffectTarget(NiAVObject* apObject);
    ~VatsEffectTarget();

    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    long uiRefCount;
    uint32_t unk04;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
};

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

template <>
class BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer(VatsEffectTarget* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }

    ~BSTSmartPointer()
    {
        VatsEffectTarget* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    VatsEffectTarget* pPtr;
};

class VatsEffectControl
{
public:
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount>& aspTarget);
    static void Enable(bool abEnable, bool abForce);
};

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

class BGSObjectInstanceExtra
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(uint32_t auiID);
};

class NiObjectNET
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void* IsGeometry();

    NiExtraData* GetExtraData(const BSFixedString& arKey) const;

    uint32_t uiRefCount;
    uint32_t unk0C;
    BSFixedString kName;
    void* pControllers;
    void* pExtraData;
};

class NiAVObject : public NiObjectNET
{
public:
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint32_t uiFlags;
    uint32_t unk10C;
};

class NiNode : public NiAVObject
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachChild(const T& aFunctor) const;

    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    NiAVObject** ppChildren;
    uint16_t usCapacity;
    uint16_t usSize;
};

typedef BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator> ModArray;

struct lambda_c0906444cb43e2cb3e56c59073085d9c
{
    const ModArray& rMods;

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        if (apChild->IsGeometry() && !(apChild->uiFlags & 1))
        {
            NiExtraData* pExtra = apChild->GetExtraData(BSConnectPoint_ChildOrigin_TagS);
            if (pExtra && pExtra->iValue)
            {
                BGSMod::Attachment::Mod* pMod = BGSObjectInstanceExtra::GetModFromID(pExtra->iValue);
                uint32_t uiIndex = 0xFFFFFFFF;
                for (uint32_t i = 0; i < rMods.size; ++i)
                {
                    if (uiIndex != 0xFFFFFFFF)
                        break;
                    if (static_cast<BGSMod::Attachment::Mod**>(rMods.data)[i] == pMod)
                        uiIndex = i;
                }
                if (uiIndex < 0xFFFFFFFF)
                {
                    BSTSmartPointer<VatsEffectTarget, ::BSTSmartPointerIntrusiveRefCount> spTarget(new VatsEffectTarget(apChild));
                    VatsEffectControl::AddTarget(spTarget);
                    VatsEffectControl::Enable(false, false);
                }
            }
        }
        return BSContainer::FER_CONTINUE;
    }
};

// Calls the functor on every child until it says stop.
template <class T>
BSContainer::ForEachResult NiNode::ForEachChild(const T& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    uint32_t i = 0;
    while (eResult == BSContainer::FER_CONTINUE && i < usSize)
    {
        NiAVObject* pChild = ppChildren[i];
        if (pChild)
            eResult = aFunctor(pChild);
        ++i;
    }
    return eResult;
}

// src: PC_PDB_2019 0x140ba6530
template BSContainer::ForEachResult NiNode::ForEachChild<lambda_c0906444cb43e2cb3e56c59073085d9c>(
    const lambda_c0906444cb43e2cb3e56c59073085d9c& aFunctor) const;
}   // namespace f4m_140ba6530

// @f4 0x140ba6bf0
// TESObjectREFR::ForEachInventoryItem<<lambda_765d97b0f64a83a3fe890b19c175befb> >   tesobjectrefr.h:1031
namespace f4m_140ba6c00 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject(manager, &pair);
        }
    }
}
}   // namespace f4m_140ba6c00

// @f4 0x140ba6cf0
// TESObjectREFR::ForEachInventoryItem<<lambda_e5813745caa3e6f0101d741851ccb3c7> >   tesobjectrefr.h:1031
namespace f4m_140ba6d00 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach_2(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_3(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_2(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach_2(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_3(manager, &pair);
        }
    }
}
}   // namespace f4m_140ba6d00

// @f4 0x140ba7f00
// TMenuFactory<PowerArmorModMenu,&g_pPowerArmorModMenuNameA>::CreateMenu   tmenufactory.h:49
namespace f4m_140ba7f10 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0() throw();
    virtual void vf1() throw();
    virtual void vf2() throw();
    virtual void vf3() throw();
    virtual void vf4() throw();
    virtual void vf5() throw();
    virtual void vf6() throw();
    virtual void vf7() throw();
    virtual void vf8() throw();
    virtual void vf9() throw();
    virtual Object2* vf10(size_t, uint32_t) throw();
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x7f8];
    uint8_t m810;
    uint8_t pad811[0x37];
    uint8_t m848;
};

extern Object* Scaleform_Memory_pGlobalHeap;
extern __declspec(thread) int etMemContextS;
extern char DAT_142d241f8[];
extern char DAT_142d24438[];
void ExamineMenu_ctor(Object2*, int) throw();
void WorkbenchMenuBase_ModChoiceData_ctor(void*, void*, void*, uint8_t) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

Object2* TMenuFactory_CreateMenu()
{
    ContextGuard guard(0x42);
    Object2* result = Scaleform_Memory_pGlobalHeap->vf10(0x850, 0);
    if (result)
    {
        ExamineMenu_ctor(result, 2);
        result->m0 = DAT_142d241f8;
        result->m10 = DAT_142d24438;
        WorkbenchMenuBase_ModChoiceData_ctor(&result->m810, 0, 0, 0);
        result->m848 = 0;
        return result;
    }
    return result;
}
}   // namespace f4m_140ba7f10
