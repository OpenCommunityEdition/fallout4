#include "f4_common.h"
#include <string.h>
#include "BSScrapArray.h"
#include <limits.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x140050470
// BGSMod::Template::Item::Data::ClearName   bgsmod_template.cpp:468
namespace f4m_140050470 {
struct MemoryManager;
struct InstanceResourceOwner;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
template <class T>
T& ResourceField(InstanceResourceOwner* object, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// src: reasoned name; clears the owned resource and its validity flag.
void ReleasePrimaryInstanceResource(InstanceResourceOwner* object)
{
    void* resource = ResourceField<void*>(object, 0x18);
    ResourceField<uint8_t>(object, 0x28) = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    ResourceField<void*>(object, 0x18) = 0;
}
}   // namespace f4m_140050470

// @f4 0x1400504d0
// BGSMod::Template::Item::Data::CloneNameKeywords   bgsmod_template.cpp:481
namespace f4m_1400504d0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_1400504d0(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

void* operator new[](size_t size)
{
    return Allocate_1400504d0(size);
}

struct PointerArray_1400504d0
{
    char pad00[0x18];
    void** data;        // 0x18
    char pad20[8];
    uint8_t count;      // 0x28

    void Item_Data_CloneNameKeywords();
};

// Reallocates the pointer array and copies the old contents into it.
void PointerArray_1400504d0::Item_Data_CloneNameKeywords()
{
    if (count)
    {
        void** old = data;
        data = new void*[count];
        for (uint32_t i = 0; i < count; ++i)
            data[i] = old[i];
    }
}
}   // namespace f4m_1400504d0

// @f4 0x140050580
// BGSMod::Template::Item::Data::Load   bgsmod_template.cpp:499
namespace f4m_140050580 {
// src: PC_PDB_2019 0x140050580
// Shared/FormComponents/BGSMod_Template.cpp

class BGSKeyword;

namespace BSStreamer
{
class ScrapStreamer
{
public:
    unsigned long long unk00;   // 0x00
    unsigned int uiSize;        // 0x08
    unsigned int uiUnk0C;       // 0x0c
    unsigned char* pCursor;     // 0x10
    unsigned short usVersion;   // 0x18
    unsigned short usUnk1A;     // 0x1a
    unsigned int uiUnk1C;       // 0x1c

    template <typename T>
    ScrapStreamer& operator>>(T& value)
    {
        unsigned char* pValue = reinterpret_cast<unsigned char*>(&value);
        for (unsigned int i = 0; i < sizeof(T); ++i)
            *pValue++ = *pCursor++;
        return *this;
    }
};
} // namespace BSStreamer

namespace BGSMod
{
namespace Container
{
struct Data
{
    void* pUnk00;               // 0x00
    void* pUnk08;               // 0x08
    unsigned int uiUnk10;       // 0x10
    unsigned int uiUnk14;       // 0x14

    void Load(BSStreamer::ScrapStreamer& arStream);
};
} // namespace Container

namespace Template
{
class Item
{
public:
    struct Data : Container::Data
    {
        BGSKeyword** pNameKeywordA;     // 0x18
        unsigned short usLevelMin;      // 0x20
        unsigned short usLevelMax;      // 0x22
        unsigned short usParent;        // 0x24
        unsigned char cTierStartLevel;  // 0x26
        unsigned char cAltLevelsPerTier;// 0x27
        unsigned char cKeywords;        // 0x28
        bool bDefault;                  // 0x29
        bool bFullNameEditorOnly;       // 0x2a

        void Load(BSStreamer::ScrapStreamer& arStream);
    };
};
} // namespace Template
} // namespace BGSMod

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

void BGSMod::Template::Item::Data::Load(BSStreamer::ScrapStreamer& arStream)
{
    BGSMod::Container::Data::Load(arStream);

    arStream >> usLevelMin;
    arStream >> usLevelMax;
    arStream >> usParent;
    arStream >> bDefault;
    arStream >> cKeywords;

    if (cKeywords)
    {
        pNameKeywordA = new BGSKeyword*[cKeywords];
        for (unsigned int i = 0; i < cKeywords; ++i)
        {
            unsigned int uiid;
            arStream >> uiid;
            pNameKeywordA[i] = (BGSKeyword*)(uintptr_t)uiid;
        }
    }
    else
    {
        pNameKeywordA = 0;
    }

    if (arStream.usVersion >= 0x5b)
    {
        arStream >> cTierStartLevel;
        arStream >> cAltLevelsPerTier;
    }
}
}   // namespace f4m_140050580

// @f4 0x140050810
// BGSMod::Template::Item::PassesFilter   bgsmod_template.cpp:197
namespace f4m_140050810 {
// src: Modding community restricted keyword flag.
class BGSKeyword : public TESForm {
public:
    bool IsRestricted() const { return ((iFormFlags >> 15) & 1) != 0; }
};

// src: PC_PDB_2019 base component and full name layout.
class TESFullName : public BaseFormComponent {
public:
    BSFixedString fullName;
};

// src: Modding community tuple layout.
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

// src: PC_PDB_2019 layout, with the shared scrap allocator and array base.
template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    const T* GetData() const { return static_cast<const T*>(data); }
};

// src: PC_PDB_2019
struct INSTANCE_FILTER {
    unsigned int GetKeywordChance(BGSKeyword* keyword) const;

    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

namespace BGSMod {

// src: Modding community object modifier container layout.
class Container {
public:
    struct Data;
    Data* properties;
    unsigned int propertyCount;
};

namespace Template {

class Item;

// src: Reasoned name for the parent template's item collection.
class Items : public BaseFormComponent {
public:
    BSTArrayHeapAllocator items;
};

struct KeywordFilter {
    bool& passes;
    const INSTANCE_FILTER& filter;

    bool operator()(BGSKeyword* keyword) const {
        if (keyword && keyword->IsRestricted())
            passes = filter.GetKeywordChance(keyword) != 0;
        return passes;
    }
};

// src: PC_PDB_2019
class Item : public TESFullName, public Container {
public:
    bool PassesFilter(const INSTANCE_FILTER& arFilter) const;
    bool HasNameKeyword(const BGSKeyword* keyword) const;

    // src: Reasoned parent item lookup.
    const Item* GetParent() const {
        if (pParentTemplate) {
            const unsigned short parentIndex = usParent;
            if (parentIndex != USHRT_MAX)
                return static_cast<Item**>(pParentTemplate->items.data)[parentIndex];
        }
        return nullptr;
    }

    // src: PC_PDB_2019 keyword visitor.
    template <class Visitor>
    void ForNameKeyword(Visitor visit, bool includeParents) const;

    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

}
}

void Template_Item_ForNameKeyword(const BGSMod::Template::Item* item, BGSMod::Template::KeywordFilter filter, bool includeParents);

template <class Visitor>
void BGSMod::Template::Item::ForNameKeyword(Visitor visit, bool includeParents) const
{
    if (cKeywords) {
        for (unsigned int index = 0; index < cKeywords; ++index) {
            if (!visit(pNameKeywordA[index]))
                return;
        }
    }

    const Item* parent = includeParents ? GetParent() : nullptr;
    if (!parent)
        return;
    Template_Item_ForNameKeyword(parent, visit, true);
}

// src: PC_PDB_2019 0x140050810
bool BGSMod::Template::Item::PassesFilter(const INSTANCE_FILTER& arFilter) const
{
    bool bpasses = true;
    KeywordFilter filter = {bpasses, arFilter};
    ForNameKeyword(filter, true);

    if (bpasses) {
        unsigned int count = arFilter.KeywordChanceA.size;
        if (count) {
            const BSTTuple<BGSKeyword*, unsigned int>* chances = arFilter.KeywordChanceA.GetData();
            for (unsigned int index = 0; index < count; ++index) {
                BGSKeyword* keyword = chances[index].first;
                if (keyword && chances[index].second >= 100)
                    bpasses = HasNameKeyword(keyword);
                if (!bpasses)
                    index = count;
            }
        }
    }
    return bpasses;
}
}   // namespace f4m_140050810

// @f4 0x140050950
// BGSMod::Template::Item::SetName   bgsmod_template.cpp:451
namespace f4m_140050950 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x4];
	unsigned char u34;
};

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned char u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void Template_Item_SetName(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u28;
	apThis->u34 = 0;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u28 = 0;
	unsigned char v1 = apArg1->u28;
	if ((unsigned char)v1)
	{
	apThis->u34 = (unsigned char)v1;
	unsigned __int64 v2 = apArg1->u18;
	apThis->u28 = v2;
	apArg1->u18 = 0;
	apArg1->u28 = 0;
	}
}
}   // namespace f4m_140050950

// @f4 0x1400509e0
// BGSMod::Template::Item::ClearName   bgsmod_template.cpp:438
namespace f4m_1400509e0 {
struct MemoryManager;
struct InstanceResourceOwner;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
template <class T>
T& ResourceField(InstanceResourceOwner* object, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// src: reasoned name; clears the owned resource and its validity flag.
void ReleaseSecondaryInstanceResource(InstanceResourceOwner* object)
{
    void* resource = ResourceField<void*>(object, 0x28);
    ResourceField<uint8_t>(object, 0x34) = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    ResourceField<void*>(object, 0x28) = 0;
}
}   // namespace f4m_1400509e0

// @f4 0x140050a40
// BGSMod::Template::Item::GetCalcLevelMin   bgsmod_template.cpp:238
namespace f4m_140050a40 {
class BGSKeyword;

namespace BGSMod {
namespace Template {

class Item;

class Items_140050a40 {
public:
    uint8_t pad0[0x8];
    Item** pItems; // +0x8
};

class Item {
public:
    unsigned char GetCalcLevelMin() const;

    const Item* GetParent() const
    {
        if (pParentTemplate && usParent != 0xffff) {
            return pParentTemplate->pItems[usParent];
        }
        return 0;
    }

    uint8_t pad0[0x20];
    Items_140050a40* pParentTemplate; // +0x20
    uint8_t pad28[0x8];
    unsigned short usParent; // +0x30
    unsigned char cLevelMin; // +0x32
    unsigned char cLevelMax; // +0x33
    unsigned char cKeywords; // +0x34
    unsigned char cTierStartLevel; // +0x35
    unsigned char cAltLevelsPerTier; // +0x36
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

unsigned char Item::GetCalcLevelMin() const
{
    int level;
    if (cLevelMin) {
        level = cLevelMin;
    } else {
        const Item* parent = GetParent();
        if (!parent) {
            return 0;
        }
        level = parent->GetCalcLevelMin();
    }
    return static_cast<unsigned char>(level);
}

}
}
}   // namespace f4m_140050a40

// @f4 0x140050a90
// BGSMod::Template::Item::GetCalcLevelMax   bgsmod_template.cpp:246
namespace f4m_140050a90 {
// src: RTTI
class BGSKeyword;

namespace BGSMod {
namespace Template {

// src: PC_PDB_2019 BGSMod::Template::Item
class Item;

class Items_140050a90 {
public:
    char unk00[0x8];
    Item** pItems;
};

// src: PC_PDB_2019 BGSMod::Template::Item
class Item {
public:
    unsigned char GetCalcLevelMax() const;

    const Item* GetParent() const
    {
        if (pParentTemplate && usParent != 0xffff) {
            return pParentTemplate->pItems[usParent];
        }
        return 0;
    }

    char unk00[0x20];
    Items_140050a90* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

// src: PC_PDB_2019 0x140050a90
unsigned char Item::GetCalcLevelMax() const
{
    int level;
    if (cLevelMax) {
        level = cLevelMax;
    } else {
        const Item* parent = GetParent();
        if (!parent) {
            return 0;
        }
        level = parent->GetCalcLevelMax();
    }
    return static_cast<unsigned char>(level);
}

}
}
}   // namespace f4m_140050a90

// @f4 0x140050ae0
// BGSMod::Template::Item::CheckLevel   bgsmod_template.cpp:256
namespace f4m_140050ae0 {
class BGSKeyword;

// src: RTTI; BSFixedString stores the display name.
class TESFullName : public BaseFormComponent {
    BSFixedString fullName;
};

namespace BGSMod {

// src: RTTI; the container stores the mod data and its owning form.
class Container {
    struct Data;
    Data* modData;
    TESForm* owner;
};

namespace Template {

class Item;

// src: reasoned names for the owning form and the template item table.
class Items {
public:
    TESForm* owner;
    Item** pItemA;
};

// src: PC_PDB_2019 0x140050ae0
class Item : public TESFullName, public Container {
public:
    bool CheckLevel(unsigned char aucTestLevel) const;
    unsigned char GetCalcLevelMin() const; // src: PC_PDB_2019 0x140050a40
    unsigned char GetCalcLevelMax() const; // src: PC_PDB_2019 0x140050a90

private:
    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

// src: PC_PDB_2019 0x140050ae0
bool Item::CheckLevel(unsigned char aucTestLevel) const
{
    bool passesLevel = true;
    if (aucTestLevel != 0) {
        const unsigned short noParent = 0xFFFF; // src: reasoned name for the invalid parent index.
        unsigned char minLevel = cLevelMin;
        if (minLevel == 0) {
            const Item* parent = pParentTemplate && usParent != noParent
                ? pParentTemplate->pItemA[usParent]
                : nullptr;
            minLevel = parent ? parent->GetCalcLevelMin() : 0;
        }

        unsigned char maxLevel = cLevelMax;
        if (maxLevel == 0) {
            const Item* parent = pParentTemplate && usParent != noParent
                ? pParentTemplate->pItemA[usParent]
                : nullptr;
            maxLevel = parent ? parent->GetCalcLevelMax() : 0;
        }

        if (maxLevel != 0) {
            passesLevel = aucTestLevel <= maxLevel;
        }
        if (passesLevel && minLevel != 0) {
            passesLevel = aucTestLevel >= minLevel;
        }
    }
    return passesLevel;
}

}
}
}   // namespace f4m_140050ae0

// @f4 0x140050bd0
// BGSMod::Template::Item::GetParentItem   bgsmod_template.cpp:141
namespace f4m_140050bd0 {
// Looks up an element by index; null for a missing table or the sentinel index. // src: reasoned name

struct EntryTable {
    void* unused;
    void** entries;
};

void* LookupElement(void* self)
{
    void* result = 0;
    EntryTable* table = *(EntryTable**)((char*)self + 0x20);
    if (table) {
        unsigned short index = *(unsigned short*)((char*)self + 0x30);
        if (index != 0xffff)
            result = table->entries[index];
    }
    return result;
}
}   // namespace f4m_140050bd0

// @f4 0x140050c00
// BGSMod::Template::Item::IsDescendantOf   bgsmod_template.cpp:149
namespace f4m_140050c00 {
struct Node;
struct NodeTable
{
    uint64_t capacity;
    Node** entries;
};

struct Node
{
    void* dispatch;
    uint32_t references;
    const char* name;
    void* parentObject;
    NodeTable* ancestors;
    uint64_t flags;
    uint16_t parentIndex;

    Node* Parent() const
    {
        NodeTable* table = ancestors;
        Node* parent;
        if (table && parentIndex != 0xffff)
            parent = table->entries[parentIndex];
        else
            parent = 0;
        return parent;
    }
};

bool Template_Item_IsDescendantOf(const Node* node, const Node* ancestor)
{
    bool found = false;
    Node* parent = node->Parent();
    while (parent && !found)
    {
        if (ancestor == parent)
            found = true;
        else
            parent = parent->Parent();
    }
    return found;
}
}   // namespace f4m_140050c00

// @f4 0x140050c80
// BGSMod::Template::Item::Set   bgsmod_template.cpp:169
namespace f4m_140050c80 {
struct Sub_140050c80
{
    char pad[0x10];
};

struct Src_140050c80
{
    char pad0[0x20];
    uint8_t b20;
    uint8_t pad21;
    uint8_t b22;
    uint8_t pad23;
    uint16_t w24;
    uint8_t b26;
    uint8_t b27;
    uint8_t pad28;
    uint8_t b29;
    uint8_t b2a;
};

struct Dst_140050c80
{
    char pad0[0x10];
    Sub_140050c80 sub;
    char pad20[0x30 - 0x20];
    uint16_t w30;
    uint8_t b32;
    uint8_t b33;
    uint8_t pad34;
    uint8_t b35;
    uint8_t b36;
    uint8_t flag0 : 1;
    uint8_t flag1 : 1;

    void Template_Item_Set(Src_140050c80* src);
};

void BGSMod_Container_Set(Sub_140050c80* sub);
void Template_Item_SetName(Dst_140050c80* dst, Src_140050c80* src);

void Dst_140050c80::Template_Item_Set(Src_140050c80* src)
{
    BGSMod_Container_Set(&sub);
    Template_Item_SetName(this, src);
    b32 = src->b20;
    b33 = src->b22;
    w30 = src->w24;
    b35 = src->b26;
    b36 = src->b27;
    flag1 = src->b2a;
    flag0 = src->b29;
}
}   // namespace f4m_140050c80

// @f4 0x140050d00
// BGSMod::Template::Item::Load   bgsmod_template.cpp:355
namespace f4m_140050d00 {
// src: PC_PDB_2019 0x140050d00
// Shared/FormComponents/BGSMod_Template.cpp

class BGSKeyword;

namespace BSStreamer
{
class ScrapStreamer;
}

namespace BGSMod
{
namespace Template
{
class Items;
}

class Container
{
public:
    struct Data
    {
        void* pUnk00;               // 0x00
        void* pUnk08;               // 0x08
        unsigned int uiUnk10;       // 0x10
        unsigned int uiUnk14;       // 0x14

        Data()
        {
            pUnk00 = 0;
            pUnk08 = 0;
            uiUnk10 = 0;
            uiUnk14 = 0;
        }
    };

    void Set(const Data& arData);

protected:
    void LoadMods(BSStreamer::ScrapStreamer& arStream);

public:
    void* pUnk00;                   // 0x00
    void* pUnk08;                   // 0x08
};
} // namespace BGSMod

class TESFullName
{
public:
    void* pUnk00;                   // 0x00
    const char* pName;              // 0x08
};

struct FORM
{
    unsigned int uiType;            // 0x00
    unsigned int uiSize;            // 0x04
    unsigned int uiFlags;           // 0x08
    unsigned int uiFormID;          // 0x0c
    unsigned int uiVersionControl;  // 0x10
    unsigned short usVersion;       // 0x14
    unsigned short usUnknown;       // 0x16
};

struct TESFileMap
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
};

class TESFile
{
public:
    unsigned int m_lastError;           // 0x000
    TESFile* pThreadSafeParent;         // 0x008
    TESFileMap ThreadSafeFileMap;       // 0x010
    void* spPageCache;                  // 0x040
    void* m_pLockedFile;                // 0x048
    void* m_pFile;                      // 0x050
    void* pFormUserDataBitArray;        // 0x058
    void* pFormVersionBitArray;         // 0x060
    void* pFormIDBitArray;              // 0x068
    char m_Filename[260];               // 0x070
    char m_Path[260];                   // 0x174
    char* m_pBuffer;                    // 0x278
    unsigned int m_uiBufferAllocSize;   // 0x280
    unsigned int m_firstCellOffset;     // 0x284
    unsigned int m_currCellOffset;      // 0x288
    unsigned int unk28c;                // 0x28c
    void* m_pCurrCell;                  // 0x290
    unsigned int m_currRefOffset;       // 0x298
    FORM m_currentform;                 // 0x29c
    unsigned int m_currentchunkID;      // 0x2b4
    unsigned int m_actualChunkSize;     // 0x2b8
};

namespace BSStreamer
{
class ScrapStreamer
{
public:
    unsigned long long pBuffer;     // 0x00
    unsigned int uiSize;            // 0x08
    unsigned int uiUnk0C;           // 0x0c
    unsigned char* pCursor;         // 0x10
    unsigned short usVersion;       // 0x18
    unsigned short usUnk1A;         // 0x1a
    unsigned int uiUnk1C;           // 0x1c
};
} // namespace BSStreamer

namespace BGSMod
{
namespace Template
{
class Item : public TESFullName, public BGSMod::Container
{
public:
    struct Data : Container::Data
    {
        BGSKeyword** pNameKeywordA;         // 0x18
        unsigned short usLevelMin;          // 0x20
        unsigned short usLevelMax;          // 0x22
        unsigned short usParent;            // 0x24
        unsigned char cTierStartLevel;      // 0x26
        unsigned char cAltLevelsPerTier;    // 0x27
        unsigned char cKeywords;            // 0x28
        bool bDefault;                      // 0x29
        bool bFullNameEditorOnly;           // 0x2a

        Data()
        {
            pNameKeywordA = 0;
            usLevelMin = 0;
            usLevelMax = 0;
            usParent = 0xffff;
            cTierStartLevel = 0;
            cAltLevelsPerTier = 0;
            cKeywords = 0;
            bDefault = false;
            bFullNameEditorOnly = false;
        }
    };

    Items* pParentTemplate;             // 0x20
    BGSKeyword** pNameKeywordA;         // 0x28
    unsigned short usParent;            // 0x30
    unsigned char cLevelMin;            // 0x32
    unsigned char cLevelMax;            // 0x33
    unsigned char cKeywords;            // 0x34
    unsigned char cTierStartLevel;      // 0x35
    unsigned char cAltLevelsPerTier;    // 0x36
    bool bDefault : 1;                  // 0x37
    bool bFullNameEditorOnly : 1;       // 0x37

protected:
    void Load(TESFile* apFile);
};
} // namespace Template
} // namespace BGSMod

extern "C"
{
    int TESFile_GetTESChunk(TESFile* pFile);
    bool TESFile_NextChunk(TESFile* pFile);
    bool TESFile_GetChunkData(TESFile* pFile, void* pData, unsigned int uiSize);
    void TESFullName_LoadFullNameChunk(void* pFullName, TESFile* pFile);
    void Item_Data_Load(void* pData, BSStreamer::ScrapStreamer* pStream);
    void BGSMod_Container_Set(void* pContainer, const void* pData);
    void BGSMod_Container_LoadMods(void* pContainer, BSStreamer::ScrapStreamer* pStream);
    void BSStreamer_ScrapAllocator_Allocate(BSStreamer::ScrapStreamer* pStream);
    void BSStreamer_ScrapAllocator_Free(BSStreamer::ScrapStreamer* pStream);
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void MemoryManager_Deallocate(char* cbuffer, void* pBlock, bool abUnk);
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
}

void BGSMod::Template::Item::Load(TESFile* apFile)
{
    unsigned int uiChunk = (unsigned int)TESFile_GetTESChunk(apFile);
    Data data;

    if (uiChunk == 0x4d54424f)
    {
        TESFile_GetChunkData(apFile, &data.uiUnk10, 8);
        TESFile_NextChunk(apFile);
        uiChunk = (unsigned int)TESFile_GetTESChunk(apFile);
    }

    if ((unsigned int)TESFile_GetTESChunk(apFile) == 0x4654424f)
    {
        TESFile_NextChunk(apFile);
        data.bFullNameEditorOnly = true;
        uiChunk = (unsigned int)TESFile_GetTESChunk(apFile);
    }

    if (uiChunk == 0x4c4c5546)
    {
        TESFullName_LoadFullNameChunk(this, apFile);
        TESFile_NextChunk(apFile);
        TESFile_GetTESChunk(apFile);
    }

    BSStreamer::ScrapStreamer stream;
    stream.uiSize = apFile->m_actualChunkSize;
    BSStreamer_ScrapAllocator_Allocate(&stream);
    stream.pCursor = (unsigned char*)stream.pBuffer;
    stream.usVersion = apFile->m_currentform.usVersion;
    TESFile_GetChunkData(apFile, stream.pCursor, stream.uiSize);

    Item_Data_Load(&data, &stream);
    BGSMod::Container::Set(data);

    BGSKeyword** pOldKeywords = pNameKeywordA;
    cKeywords = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, pOldKeywords, false);
    pNameKeywordA = 0;

    if (data.cKeywords)
    {
        cKeywords = data.cKeywords;
        data.cKeywords = 0;
        pNameKeywordA = data.pNameKeywordA;
        data.pNameKeywordA = 0;
    }

    cLevelMin = (unsigned char)data.usLevelMin;
    cLevelMax = (unsigned char)data.usLevelMax;
    usParent = data.usParent;
    cTierStartLevel = data.cTierStartLevel;
    cAltLevelsPerTier = data.cAltLevelsPerTier;
    bDefault = data.bDefault;
    bFullNameEditorOnly = data.bFullNameEditorOnly;

    BGSMod::Container::LoadMods(stream);

    if (apFile->m_currentform.usVersion < 0x3e)
        bDefault = false;

    TESFile_NextChunk(apFile);
    BSStreamer_ScrapAllocator_Free(&stream);
}
}   // namespace f4m_140050d00

// @f4 0x140050ef0
// BGSMod::Template::Item::Init   bgsmod_template.cpp:531
namespace f4m_140050ef0 {
class TESFile;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFileContainer
{
public:
    void* pFileA;  // meaning guessed: list of source files
};

class TESForm : public BaseFormComponent
{
public:
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSKeyword : public TESForm
{
};

class BGSLocalizedString
{
public:
    const char* pData;  // meaning guessed
};

class TESFullName : public BaseFormComponent
{
public:
    BGSLocalizedString cFullName;
};

class BSDataBufferHeapAllocator;

template<int N, class Allocator>
class BSTDataBuffer
{
public:
    void* pBuffer;
    unsigned int uiSize;
};

namespace BGSMod
{
    class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator>
    {
    protected:
        void Init(TESForm* apOwner);
    };

    namespace Template
    {
        class Item;

        class Items : public BaseFormComponent
        {
        public:
            Item** ppItemA;  // array data; meaning guessed
        };

        class Item : public TESFullName, public Container
        {
        public:
            Item* GetParentItem() const
            {
                if (pParentTemplate && usParent != 0xffff)
                    return pParentTemplate->ppItemA[usParent];
                return 0;
            }

            unsigned char GetCalcLevelMin() const
            {
                return !cLevelMin ? (GetParentItem() ? GetParentItem()->GetCalcLevelMin() : 0) : cLevelMin;
            }

            unsigned char GetCalcLevelMax() const
            {
                return !cLevelMax ? (GetParentItem() ? GetParentItem()->GetCalcLevelMax() : 0) : cLevelMax;
            }

        protected:
            void Init(TESForm* apOwner);

        public:
            Items* pParentTemplate;
            BGSKeyword** pNameKeywordA;
            unsigned short usParent;
            unsigned char cLevelMin;
            unsigned char cLevelMax;
            unsigned char cKeywords;
            unsigned char cTierStartLevel;
            unsigned char cAltLevelsPerTier;
            bool bDefault : 1;
            bool bFullNameEditorOnly : 1;
        };
    }
}

// src: PC_PDB_2019 0x140050ef0
void BGSMod::Template::Item::Init(TESForm* apOwner)
{
    Container::Init(apOwner);
    cLevelMin = GetCalcLevelMin();
    cLevelMax = GetCalcLevelMax();

    // Keyword slots hold form IDs until the owner is resolved.
    for (unsigned int i = 0; i < cKeywords; ++i)
    {
        BGSKeyword*& rpKeyword = pNameKeywordA[i];
        unsigned int uitempInt = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(rpKeyword));
        if (uitempInt && apOwner)
        {
            TESForm::AddCompileIndex(uitempInt, apOwner->GetFile(-1));
            rpKeyword = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(uitempInt));
        }
    }
}
}   // namespace f4m_140050ef0

// @f4 0x1400510c0
// BGSMod::Template::Items::ClearDataComponent   bgsmod_template.cpp:57
namespace f4m_1400510c0 {
class OwnedItem {
public:
    virtual ~OwnedItem();
};

struct ItemIter {
    OwnedItem** cur;
    bool operator!=(const ItemIter& other) const { return cur != other.cur; }
    ItemIter& operator++() { ++cur; return *this; }
    OwnedItem*& operator*() const { return *cur; }
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    ItemIter begin() { ItemIter i; i.cur = size == 0 ? 0 : (OwnedItem**)data; return i; }
    ItemIter end() { ItemIter i; i.cur = size == 0 ? 0 : (OwnedItem**)data + size; return i; }
};

struct ItemOwner {
    void* field00;
    ItemArray items;
};

void Template_Items_ClearDataComponent(ItemOwner* self)
{
    ItemArray* array = &self->items;
    ItemIter it = array->begin();
    ItemIter last = array->end();
    for (; it != last; ++it) {
        if (*it) {
            delete *it;
        }
    }
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
}
}   // namespace f4m_1400510c0

// @f4 0x140051140
// BGSMod::Template::Items::CopyComponent   bgsmod_template.cpp:86
namespace f4m_140051140 {
// src: PC_PDB_2019 0x140051140
// Shared/FormComponents/BGSMod_Template.cpp

class TESForm;

class BaseFormComponent
{
public:
    virtual void v00();
    virtual int GetComponentType();
    virtual void v02();
    virtual void ClearDataComponent();
    virtual void v04();
};

namespace BGSMod
{
namespace Template
{

class Item
{
public:
    struct Data
    {
        struct ContainerData
        {
            void* pType0;
            void* pType1;
            uint32_t count0;
            uint32_t count1;
        };

        ContainerData container;    // 0x00
        void** nameKeywords;        // 0x18
        uint16_t unk20;             // 0x20
        uint16_t unk22;             // 0x22
        uint16_t unk24;             // 0x24
        uint8_t unk26;              // 0x26
        uint8_t unk27;              // 0x27
        uint8_t nameKeywordCount;   // 0x28
        uint8_t unk29;              // 0x29
        uint8_t unk2a;              // 0x2a
    };

    void* vtable;               // 0x00
    void* name;                 // 0x08
    void* containerData;        // 0x10
    uint32_t containerOffset;   // 0x18
    uint32_t unk1c;             // 0x1c
    void* owner;                // 0x20
    void** nameKeywords;        // 0x28
    uint16_t unk30;             // 0x30
    uint8_t unk32;              // 0x32
    uint8_t unk33;              // 0x33
    uint8_t nameKeywordCount;   // 0x34
    uint8_t unk35;              // 0x35
    uint8_t unk36;              // 0x36
    uint8_t flags;              // 0x37
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);

struct ItemArray
{
    Item** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t unk0c;             // 0x0c
    uint32_t size;              // 0x10
    uint32_t unk14;             // 0x14

    void SetAllocSize(uint32_t count)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(
            reinterpret_cast<BSTArrayHeapAllocator*>(this));
        BSTArrayBase_SetAllocSize(reinterpret_cast<BSTArrayBase*>(&size), allocator,
                      capacity, count, sizeof(Item*));
    }
};

class Items : public BaseFormComponent
{
public:
    ItemArray ItemA;            // 0x08

    virtual void CopyComponent(BaseFormComponent* apCopyFC, TESForm* apOwner);
};

} // namespace Template
} // namespace BGSMod

extern "C"
{
    void BGSMod_Container_GetData(void* container, void* data);
    void* Template_Items_Add(BGSMod::Template::Items* items, BGSMod::Template::Item::Data* data);
    void TESFullName_CopyComponent(void* self, void* copyFC);
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

void BGSMod::Template::Items::CopyComponent(BaseFormComponent* apCopyFC, TESForm* apOwner)
{
    if (!apCopyFC)
        return;

    Items* pCopy = static_cast<Items*>(apCopyFC);
    if (pCopy->GetComponentType() != GetComponentType())
        return;

    ClearDataComponent();

    ItemA.SetAllocSize(pCopy->ItemA.size);

    for (uint32_t i = 0; i < pCopy->ItemA.size; ++i)
    {
        Item::Data copyData;
        copyData.nameKeywords = 0;
        copyData.container.pType0 = 0;
        copyData.container.pType1 = 0;
        copyData.unk20 = 0;
        copyData.unk22 = 0;
        copyData.unk24 = 0xffff;
        copyData.unk26 = 0;
        copyData.unk27 = 0;
        copyData.nameKeywordCount = 0;
        copyData.unk29 = 0;
        copyData.unk2a = 0;
        copyData.container.count0 = 0;
        copyData.container.count1 = 0;

        Item* pItem = pCopy->ItemA.data[i];

        copyData.nameKeywordCount = pItem->nameKeywordCount;
        copyData.nameKeywords = pItem->nameKeywords;
        copyData.unk20 = pItem->unk32;
        copyData.unk22 = pItem->unk33;
        copyData.unk24 = pItem->unk30;
        copyData.unk26 = pItem->unk35;
        copyData.unk27 = pItem->unk36;
        copyData.unk2a = (pItem->flags >> 1) & 1;
        copyData.unk29 = pItem->flags & 1;

        BGSMod_Container_GetData(&pItem->containerData, &copyData);

        if (copyData.nameKeywordCount)
        {
            void** pOld = copyData.nameKeywords;
            copyData.nameKeywords = new void*[copyData.nameKeywordCount];
            for (uint32_t j = 0; j < copyData.nameKeywordCount; ++j)
                copyData.nameKeywords[j] = pOld[j];
        }

        Template_Items_Add(this, &copyData);
        TESFullName_CopyComponent(ItemA.data[i], pCopy->ItemA.data[i]);
    }
}
}   // namespace f4m_140051140

// @f4 0x140051370
// BGSMod::Template::Items::InitComponent   bgsmod_template.cpp:334
namespace f4m_140051370 {
struct TESForm
{
    uint8_t pad00[0x20];
};

struct BGSMod_Template_Item
{
    uint8_t pad00[0x30];
    uint16_t index;
};

void Template_Item_Init(BGSMod_Template_Item* item, TESForm* owner);

namespace BGSMod
{
namespace Template
{
class Items
{
public:
    BGSMod_Template_Item** ItemA;
    uint8_t pad10[8];
    uint32_t ItemACount;

    // src: PC_PDB_2019 0x140051370
    virtual void InitComponent(TESForm* apOwner);
};
}
}

void BGSMod::Template::Items::InitComponent(TESForm* apOwner)
{
    uint32_t count = ItemACount;
    uint32_t index = 0;
    if (count != 0)
    {
        uint16_t sentinel = 0xffff;
        do
        {
            uint16_t oldIndex = ItemA[index]->index;
            if (oldIndex != sentinel && (uint32_t)oldIndex >= count)
                ItemA[index]->index = sentinel;
            Template_Item_Init(ItemA[index], apOwner);
            count = ItemACount;
            ++index;
        } while (index < count);
    }
}
}   // namespace f4m_140051370

// @f4 0x140051600
// BGSMod::Template::Items::Add   bgsmod_template.cpp:75
namespace f4m_140051600 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BSFixedString;
void BGSLocalizedString_ctor(BSFixedString*) throw();

class BSFixedString {
public:
    struct EmptyName {};
    BSFixedString(EmptyName) throw() { BGSLocalizedString_ctor(this); }
private:
    const char* data;
};

class TESFullName {
public:
    TESFullName() throw() : name(BSFixedString::EmptyName()) {}
    virtual const char* GetName();
private:
    BSFixedString name;
};

struct ItemData_140052390
{
    ItemData_140052390() throw()
    {
        field10 = 0;
        field18 = 0;
    }

    void* field10;              // 0x10
    uint32_t field18;           // 0x18
    char pad1c[4];
    void* field20;              // 0x20
    void* field28;              // 0x28
    char pad30[4];
    uint8_t field34;            // 0x34
    uint8_t pad35[2];
    uint8_t flags37;            // 0x37
};

namespace BGSMod
{
namespace Template
{

// src: RTTI (class name)
class Item : public TESFullName, public ItemData_140052390 {
public:
    Item(void* arg) throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    static void operator delete(void*) throw() {}
    virtual void v1();

    void Template_Item_Set(void* arg) throw();
};

Item::Item(void* arg) throw()
{
    field20 = 0;
    field28 = 0;
    flags37 &= 0xfc;
    field34 = 0;
    Template_Item_Set(arg);
}

}
}

struct ItemArray_140051600
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10

    void Add(BGSMod::Template::Item* item)
    {
        uint32_t cap = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, cap, sizeof(void*));
        if (index != 0xffffffff)
            new ((BGSMod::Template::Item**)allocator.data + index) BGSMod::Template::Item*(item);
    }
};

struct Parent_140051600
{
    void* unknown00;
    ItemArray_140051600 items;          // 0x08

    BGSMod::Template::Item* Template_Items_Add(void* arg);
};

BGSMod::Template::Item* Parent_140051600::Template_Items_Add(void* arg)
{
    BGSMod::Template::Item* item = new BGSMod::Template::Item(arg);
    item->field20 = this;
    items.Add(item);
    return item;
}
}   // namespace f4m_140051600

// @f4 0x140051be0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140051be0 {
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
}   // namespace f4m_140051be0

// @f4 0x140051c30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140051c30 {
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
}   // namespace f4m_140051c30

// @f4 0x140051cb0
// <lambda_d914c5b5c728d659041641ad3d24e480>::operator()   bgsmod_template.cpp:59
namespace f4m_140051cb0 {
class VisitedOwnedObject {
public:
    virtual ~VisitedOwnedObject();
};

// src: reasoned name; deletes the supplied object and returns the continue result.
int DeleteOwnedObjectVisitor(void* context, VisitedOwnedObject* object)
{
    (void)context;
    delete object;
    return 1;
}
}   // namespace f4m_140051cb0

// @f4 0x140051ce0
// <lambda_d914c5b5c728d659041641ad3d24e480>::<helper_func_cdecl>   bgsmod_template.cpp:62
namespace f4m_140051ce0 {
class VisitedOwnedObject {
public:
    virtual ~VisitedOwnedObject();
};

// src: reasoned name; deletes the supplied object and returns the continue result.
int DeleteOwnedObjectAndContinue(VisitedOwnedObject* object)
{
    delete object;
    return 1;
}
}   // namespace f4m_140051ce0

// @f4 0x140051d40
// <lambda_00bed3d4bc4d503c5df92f8c14dfc872>::operator()   bgsmod_template.cpp:202
namespace f4m_140051d40 {
struct StatusQueryContext { uint8_t* result; void* subject; };
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    bool HasQueryFlag() const { return ((formFlags >> 15) & 1) != 0; }
};
extern int INSTANCE_FILTER_GetKeywordChance(void* subject);

// src: reasoned name; updates the query result for a form carrying the relevant flag.
uint32_t EvaluateFlaggedFormQuery(StatusQueryContext* context, const TESForm* form)
{
    if (form && form->HasQueryFlag())
        *context->result = INSTANCE_FILTER_GetKeywordChance(context->subject) != 0;
    return *context->result != 0;
}
}   // namespace f4m_140051d40

// @f4 0x140051db0
// <lambda_28742b73ea351b20f55a54f558616c66>::operator()   bgsmod_template.cpp:217
namespace f4m_140051db0 {
struct StatusQueryContext { uint8_t* result; void* subject; };
extern uint8_t Template_Item_HasNameKeyword(void* subject);

// src: reasoned name; updates the query when the object is present and the threshold is reached.
uint32_t EvaluateThresholdStatusQuery(StatusQueryContext* context, const void* object, uint32_t value)
{
    if (object && value >= 100)
        *context->result = Template_Item_HasNameKeyword(context->subject);
    return *context->result != 0;
}
}   // namespace f4m_140051db0

// @f4 0x140051e10
// <lambda_65b5a54b8964b25f612e3b6b1459c04e>::operator()   bgsmod_template.cpp:838
namespace f4m_140051e10 {
// lambda_65b5a54b_op_call
// <lambda_65b5a54b8964b25f612e3b6b1459c04e>::operator()  // src: PDB 1.10.155

namespace BSRandom {
    unsigned int UnsignedInt(unsigned int upper);
}

struct ChoiceData {
    void* holder;
    unsigned int* values;
    void* reserved;
    union {
        unsigned int count;
        unsigned int countReload;
    };
};

struct ChoiceClosure {
    ChoiceData* data;
    void* reserved;
    unsigned int* result;
};

void lambda_65b5a54b_op_call(ChoiceClosure* self) {
    ChoiceData* data = self->data;
    if (self->data->count == 0) {
        *self->result = 0;
        return;
    }
    unsigned int index = BSRandom::UnsignedInt(data->countReload);
    *self->result = data->values[index];
}
}   // namespace f4m_140051e10

// @f4 0x140051e80
// <lambda_eeafc5c1fa8143e09f813514644eefd4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140051e80 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_eeafc5c1_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140051e80

// @f4 0x140051f00
// <lambda_197e5cb6ccacfd7084d66bb438c95a9f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140051f00 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_197e5cb6_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140051f00

// @f4 0x140051f90
// <lambda_cbf8e69cff87c007910f9f0ee86bed68>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140051f90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cbf8e69c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140051f90

// @f4 0x140051fe0
// <lambda_cbf8e69cff87c007910f9f0ee86bed68>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140051fe0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cbf8e69c(ManagedObject* const& object)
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
}   // namespace f4m_140051fe0

// @f4 0x140052060
// <lambda_875ebd440bd9bf59f07cc6cd8a18dd8e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140052060 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_875ebd44_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140052060

// @f4 0x140052080
// <lambda_875ebd440bd9bf59f07cc6cd8a18dd8e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140052080 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_875ebd44(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140052080

// @f4 0x140052110
// BSTArray<BGSMod::Template::Item *,BSTArrayHeapAllocator>::ForEach<<lambda_d914c5b5c728d659041641ad3d24e480> >   bstarray.h:700
namespace f4m_140052110 {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140052110

// @f4 0x140052170
// INSTANCE_FILTER::ForEachKeywordChance<<lambda_28742b73ea351b20f55a54f558616c66> >   tesleveledlist.h:70
namespace f4m_140052170 {
class BGSKeyword;

namespace BGSMod
{
namespace Template
{
class Item
{
public:
    bool HasNameKeyword(BGSKeyword const* keyword) const;
};
}
}

struct KeywordEntry
{
    BGSKeyword const* keyword;
    uint32_t unknown008;
};

struct KeywordList
{
    uint8_t unknown000[0x10];
    KeywordEntry* entries;
    uint8_t unknown018[0x8];
    uint32_t count;
};

struct MatchResult
{
    bool* found;
    BGSMod::Template::Item* item;
};

void INSTANCE_FILTER_ForEachKeywordChance(KeywordList* list, MatchResult* result)
{
    uint32_t index = 0;
    while (index < list->count)
    {
        BGSKeyword const* keyword = list->entries[index].keyword;
        if (keyword && list->entries[index].unknown008 >= 100)
            *result->found = result->item->HasNameKeyword(keyword);
        if (!*result->found)
            index = list->count;
        ++index;
    }
}
}   // namespace f4m_140052170

// @f4 0x1400522d0
// RandomElement<unsigned int,BSScrapArrayAllocator>   bstarrayalg.inl:487
namespace f4m_1400522d0 {
struct ScrapArrayStorage { void* heap; void* data; uint32_t capacity; };
struct ScrapValueArray { ScrapArrayStorage allocator; BSTArrayBase elements; };
extern uint32_t BSRandom_UnsignedInt(uint32_t count);

// src: reasoned name; returns a randomly selected value slot from the array.
uint32_t* ChooseScrapValueSlot(ScrapValueArray* array)
{
    uint32_t index = BSRandom_UnsignedInt(array->elements.size);
    return static_cast<uint32_t*>(array->allocator.data) + index;
}
}   // namespace f4m_1400522d0

// @f4 0x140052320
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::BaseT<BSStreamer::ScrapAllocator>   bsbasicstreamer.h:124
namespace f4m_140052320 {
struct ManagedBufferCursor {
    BSTArrayHeapAllocator storage;
    void* cursor;
    uint16_t state;
};
extern void BSStreamer_ScrapAllocator_Allocate(BSTArrayHeapAllocator* storage);

// src: reasoned name; allocates a buffer and starts its cursor at the beginning.
ManagedBufferCursor* InitializeManagedBufferCursor(ManagedBufferCursor* buffer, uint32_t bytes)
{
    buffer->storage.capacity = bytes;
    BSStreamer_ScrapAllocator_Allocate(&buffer->storage);
    buffer->state = 0;
    buffer->cursor = buffer->storage.data;
    return buffer;
}
}   // namespace f4m_140052320

// @f4 0x140052390
// BGSMod::Template::Item::Item   bgsmod_template.h:142
namespace f4m_140052390 {
class BGSKeyword;

class BGSLocalizedString {
public:
    BGSLocalizedString();
    uint64_t data;
};

class TESFullName {
public:
    virtual void Init();
    BGSLocalizedString fullName;
};

namespace BGSMod {

class Container {
public:
    struct Data {
        uint64_t field00;
        uint64_t field08;
        uint64_t field10;
    };

    Container()
        : pData(0)
        , uiDataSize(0)
    {}

    void* pData;
    uint32_t uiDataSize;
};

namespace Template {

class Items;

class Item : public TESFullName, public Container {
public:
    struct Data : public Container::Data {
        BGSKeyword** pNameKeywordA;
        unsigned short usLevelMin;
        unsigned short usLevelMax;
        unsigned short usParent;
        unsigned char cTierStartLevel;
        unsigned char cAltLevelsPerTier;
        unsigned char cKeywords;
        bool bDefault;
        bool bFullNameEditorOnly;
    };

    Item(Data& arData);
    void Set(Data& arData);

    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

} // namespace Template
} // namespace BGSMod

// src: PC_PDB_2019 0x140052390
BGSMod::Template::Item::Item(BGSMod::Template::Item::Data& arData)
    : pParentTemplate(0)
    , pNameKeywordA(0)
    , cKeywords(0)
    , bDefault(false)
    , bFullNameEditorOnly(false)
{
    Set(arData);
}
}   // namespace f4m_140052390

// @f4 0x1400523f0
// BGSMod::Template::Item::Item   bgsmod_template.h:135
namespace f4m_1400523f0 {
class BGSLocalizedString { public: BGSLocalizedString(); unsigned long long unk00; };
class TESFullName { public: TESFullName() {} virtual ~TESFullName() {} BGSLocalizedString fullName; };
namespace BGSMod
{
    class Container { public: Container() : pAttachments(0), uiCount(0) {} void* pAttachments; unsigned int uiCount; };
    namespace Template
    {
        class Items;
        class BGSKeyword;
        class Item : public TESFullName, public Container
        {
        public:
            Item();
            virtual ~Item() {}
            Items* pParentTemplate;
            BGSKeyword** pNameKeywordA;
            unsigned short usParent;
            unsigned char cLevelMin;
            unsigned char cLevelMax;
            unsigned char cKeywords;
            unsigned char cTierStartLevel;
            unsigned char cAltLevelsPerTier;
            bool bDefault : 1;
            bool bFullNameEditorOnly : 1;
        };
        // src: PC_PDB_2019 0x1400523f0
        Item::Item()
        {
            pParentTemplate = 0;
            pNameKeywordA = 0;
            usParent = 0xffff;
            cLevelMin = 0;
            cLevelMax = 0;
            cKeywords = 0;
            cTierStartLevel = 0;
            cAltLevelsPerTier = 0;
            bDefault = false;
            bFullNameEditorOnly = false;
        }
    }
}
}   // namespace f4m_1400523f0

// @f4 0x140052450
// BSStreamer::ScrapAllocator::ScrapAllocator   bsbasicstreamer.h:81
namespace f4m_140052450 {
struct ManagedByteBuffer { BSTArrayHeapAllocator storage; };
extern void BSStreamer_ScrapAllocator_Allocate(BSTArrayHeapAllocator* storage);

// src: reasoned name; allocates the requested number of buffer bytes.
ManagedByteBuffer* InitializeSizedManagedBuffer(ManagedByteBuffer* buffer, uint32_t bytes)
{
    buffer->storage.capacity = bytes;
    BSStreamer_ScrapAllocator_Allocate(&buffer->storage);
    return buffer;
}
}   // namespace f4m_140052450

// @f4 0x140052470
// BSStreamer::ScrapStreamer::ScrapStreamer   bsbasicstreamer.h:313
namespace f4m_140052470 {
struct ManagedBufferCursor {
    BSTArrayHeapAllocator storage;
    void* cursor;
    uint16_t state;
};
extern void BSStreamer_ScrapAllocator_Allocate(BSTArrayHeapAllocator* storage);

// Allocates this buffer specialization and resets its cursor and state.
ManagedBufferCursor* BSStreamer_ScrapStreamer_ctor(ManagedBufferCursor* buffer, uint32_t bytes)
{
    buffer->storage.capacity = bytes;
    BSStreamer_ScrapAllocator_Allocate(&buffer->storage);
    buffer->state = 0;
    buffer->cursor = buffer->storage.data;
    return buffer;
}
}   // namespace f4m_140052470

// @f4 0x1400524a0
// TESFullName::TESFullName
namespace f4m_1400524a0 {
struct BSFixedStringCS { const char* data; };
extern void BGSLocalizedString_ctor(BSFixedStringCS* string);
class TESFullName {
public:
    TESFullName();
    virtual ~TESFullName();
    BSFixedStringCS fullName;
};

// src: RTTI for TESFullName; initializes its full-name string.
TESFullName::TESFullName()
{
    BGSLocalizedString_ctor(&fullName);
}
}   // namespace f4m_1400524a0

// @f4 0x1400524d0
// BSTArray<BGSMod::Template::Item *,BSTArrayHeapAllocator>::~BSTArray<BGSMod::Template::Item *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1400524d0 {
struct BGSMod_Template_Item;  // BGSMod::Template::Item
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSMod_Template_ItemPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1400524d0

// @f4 0x140052570
// BGSMod::Template::Item::~Item   bgsmod_template.h:151
namespace f4m_140052570 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern const void* DAT_142c4c208[];   // BGSMod::Template::Item vtable
extern const void* DAT_142c4bf38[];   // BaseFormComponent vtable

// Heap array member: data pointer and count.
struct ItemArray {
    void* data;       // 0x00
    uint32_t size;    // 0x08
};

void BSTDataBuffer_FreeBuffer(ItemArray* array);   // ItemArray destructor
void BSFixedStringCS_dtor(void* text);         // string member destructor

// Object template item.  src: RTTI (BGSMod::Template::Item)
struct TemplateItem {
    const void* const* vtable;   // 0x00
    void* name;                  // 0x08
    ItemArray entries;           // 0x10
    void* unk20;                 // 0x20
    void* buffer;                // 0x28
    uint32_t unk30;              // 0x30
    bool bufferUsed;             // 0x34

    void Template_Item_dtor();
};

// Destructor body: frees the buffer, destroys the members, restores the base vtable.
void TemplateItem::Template_Item_dtor()
{
    vtable = DAT_142c4c208;
    void* memory = buffer;
    bufferUsed = false;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
    buffer = 0;
    BSTDataBuffer_FreeBuffer(&entries);
    BSFixedStringCS_dtor(&name);
    vtable = DAT_142c4bf38;
}
}   // namespace f4m_140052570

// @f4 0x140052610
// TESFullName::~TESFullName
namespace f4m_140052610 {
struct BSFixedStringCS;
extern void BSFixedStringCS_dtor(BSFixedStringCS* string);
struct BSFixedStringCS {
    const char* data;
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BSFixedStringCS fullName;
};

// src: reasoned name; destroys the full-name storage and its base component.
void DestroyFullNameStorage(TESFullName* object)
{
    object->fullName.BSFixedStringCS::~BSFixedStringCS();
    object->BaseFormComponent::~BaseFormComponent();
}
}   // namespace f4m_140052610

// @f4 0x140052690
// BGSMod::Template::Item::`scalar deleting destructor'
namespace f4m_140052690 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void Template_Item_dtor(void* object);

void* Template_Item_scalar_deleting_destructor(void* object, unsigned int flags)
{
    Template_Item_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140052690

// @f4 0x1400526f0
// BGSMod::Template::Items::`scalar deleting destructor'
namespace f4m_1400526f0 {
// BGSMod::Template::Items::`scalar deleting destructor'  // src: PDB 1.10.155

// BGSMod::Template::Items vftable  // src: RTTI
extern const unsigned char DAT_142c4c258[];
// BaseFormComponent vftable  // src: RTTI
extern const unsigned char DAT_142c4bf38[];
// MemoryManager::Instance cbuffer and init fence  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// BGSMod::Template::Items::ClearDataComponent  // src: PDB 1.10.155
extern void Template_Items_ClearDataComponent(void* self);
// BSTArrayHeapAllocator::Deallocate  // src: PDB 1.10.155
extern void BSTArrayHeapAllocator_Deallocate(void* self);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern void BSTArrayBase_dtor(void* self);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PDB 1.10.155
extern void BSTArrayHeapAllocator_dtor(void* self);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(unsigned char* buffer, void* block, bool release);

// Heap block and element count of BGSMod::Template::Items::ItemA.  // src: PDB 1.10.155
struct ItemAData {
    void* pBuffer;      // 0x00 (abs 0x08)
    uint32_t capacity;  // 0x08 (abs 0x10)
    uint32_t padding;   // 0x0c (abs 0x14)
    uint32_t iSize;     // 0x10 (abs 0x18)
};

// BGSMod::Template::Items  // src: PDB 1.10.155
struct TemplateItems {
    const unsigned char* vftable; // 0x00
    ItemAData ItemA;              // 0x08
};

TemplateItems* Template_Items_scalar_deleting_destructor(TemplateItems* self, int flags)
{
    self->vftable = DAT_142c4c258;
    Template_Items_ClearDataComponent(self);
    if (self->ItemA.pBuffer != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&self->ItemA);
        self->ItemA.iSize = 0;
    }
    BSTArrayBase_dtor((char*)&self->ItemA + 0x10);
    BSTArrayHeapAllocator_dtor(&self->ItemA);
    self->vftable = DAT_142c4bf38;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1400526f0

// @f4 0x140052790
// TESFullName::`scalar deleting destructor'
namespace f4m_140052790 {
extern "C" {
    void BSFixedStringCS_dtor(void* p);
    extern void* DAT_142c4bf38;
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct Obj { void* vtbl; };

Obj* TESFullName_scalar_deleting_destructor(Obj* self, uint32_t b)
{
    BSFixedStringCS_dtor((char*)self + 8);
    self->vtbl = &DAT_142c4bf38;
    if (b & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140052790

// @f4 0x140052800
// BSTArray<BGSMod::Template::Item *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140052800 {
struct BGSMod_Template_Item;  // BGSMod::Template::Item

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BGSMod_Template_Item* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSMod_Template_ItemPtrArray::BSTArray_Add(BGSMod_Template_Item* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSMod_Template_Item*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSMod_Template_Item**>(data)[index]) BGSMod_Template_Item*(item);
    }
    return index;
}
}   // namespace f4m_140052800

// @f4 0x140052860
// BSTArray<BGSMod::Template::Item *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140052860 {
struct BGSMod_Template_Item;  // BGSMod::Template::Item

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMod_Template_ItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSMod_Template_Item*));
}
}   // namespace f4m_140052860

// @f4 0x1400528a0
// BSTArray<BGSMod::Template::Item *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1400528a0 {
struct BGSMod_Template_Item;  // BGSMod::Template::Item

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSMod_Template_ItemPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400528a0

// @f4 0x1400528d0
// BGSMod::Template::Items::CopyComponent   bgsmod_template.h:347
namespace f4m_1400528d0 {
// Does nothing (an empty override or callback).
void Template_Items_CopyComponent()
{
}
}   // namespace f4m_1400528d0

// @f4 0x1400528e0
// BSTArray<BGSMod::Template::Item *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1400528e0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1400528e0

// @f4 0x1400528f0
// BGSMod::Template::Item::GetData   bgsmod_template.h:155
namespace f4m_1400528f0 {
extern void BGSMod_Container_GetData(void*);

struct S { char pad[0x34]; uint8_t f34; char rest[0x20]; };
struct D {
    char pad[0x18];
    uint64_t f18;
    uint16_t f20;
    uint16_t f22;
    uint16_t f24;
    uint8_t f26;
    uint8_t f27;
    uint8_t f28;
    uint8_t f29;
    uint8_t f2a;
};

D* Template_Item_GetData(S* self, D* dst)
{
    char* src = (char*)self + 0x10;
    dst->f28 = self->f34;
    dst->f18 = *(uint64_t*)(src + 0x18);
    dst->f20 = *(uint8_t*)(src + 0x22);
    dst->f22 = *(uint8_t*)(src + 0x23);
    dst->f24 = *(uint16_t*)(src + 0x20);
    dst->f26 = *(uint8_t*)(src + 0x25);
    dst->f27 = *(uint8_t*)(src + 0x26);
    dst->f2a = (*(uint8_t*)(src + 0x27) >> 1) & 1;
    dst->f29 = *(uint8_t*)(src + 0x27) & 1;
    BGSMod_Container_GetData(src);
    return dst;
}
}   // namespace f4m_1400528f0

// @f4 0x140052960
// BGSMod::Template::Items::GetFormComponentType   bgsmod_template.h:341
namespace f4m_140052960 {
// Template_Items_GetFormComponentType: returns the constant 0x544a424f.
// src: reasoned â€” immediate-return shape.
int Template_Items_GetFormComponentType(void* self) { return 0x544a424f; }
}   // namespace f4m_140052960

// @f4 0x140052970
// TESFile::GetFormVersion   tesfile.h:394
namespace f4m_140052970 {
// An object holding a 16-bit field at offset 0x2B0.
struct Object140052970 {
    uint8_t unk000[0x2B0];
    uint16_t unk2B0;

    uint16_t TESFile_GetFormVersion();
};

// Returns the 16-bit field at 0x2B0.
uint16_t Object140052970::TESFile_GetFormVersion()
{
    return unk2B0;
}
}   // namespace f4m_140052970

// @f4 0x140052980
// TESFullName::GetFullName   tesfullname.h:61
namespace f4m_140052980 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSLocalizedString_QString(void*);

void TESFullName_GetFullName(Object* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m8);
}
}   // namespace f4m_140052980

// @f4 0x140052990
// TESFullName::GetFullNameLength   tesfullname.h:58
namespace f4m_140052990 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern "C" uint32_t BGSLocalizedString_QLength(void*);

void TESFullName_GetFullNameLength(Object* apArg1)
{
    BGSLocalizedString_QLength(&apArg1->m8);
}
}   // namespace f4m_140052990

// @f4 0x1400529a0
// BGSMod::Template::Item::HasNameKeyword   bgsmod_template.h:203
namespace f4m_1400529a0 {
class BGSKeyword;

namespace BGSMod
{
namespace Template
{

class Item;

class Items
{
public:
    Item* At(unsigned int index) const { return pItemA[index]; }

    char pad00[8];
    Item** pItemA;
};

class Item
{
public:
    char pad00[0x20];
    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;

    Item* GetParentItem() const
    {
        return pParentTemplate && usParent != 0xffff ? pParentTemplate->At(usParent) : nullptr;
    }

    bool HasNameKeyword(BGSKeyword const* apKeyword) const;
};

}
}

// src: PC_PDB_2019 0x1400529a0
bool BGSMod::Template::Item::HasNameKeyword(BGSKeyword const* apKeyword) const
{
    bool found = false;

    // Q14: Keep the empty-list check separate from the loop bound.
    if (cKeywords != 0)
    {
        for (unsigned int index = 0; index < cKeywords && !found; ++index)
            found = pNameKeywordA[index] == apKeyword;
    }

    if (!found)
    {
        if (Item* parent = GetParentItem())
            found = parent->HasNameKeyword(apKeyword);
    }

    return found;
}
}   // namespace f4m_1400529a0

// @f4 0x140052a30
// BGSMod::Template::Items::InitializeDataComponent   bgsmod_template.h:343
namespace f4m_140052a30 {
namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}

// src: RTTI and CommonLibF4, BGSMod::Template::Items::InitializeDataComponent, slot 2.
extern "C" void Template_Items_InitializeDataComponent(BGSMod::Template::Items*)
{
}
}   // namespace f4m_140052a30

// @f4 0x140052a40
// BSStreamer::ScrapAllocator::QBuffer   bsbasicstreamer.h:76
namespace f4m_140052a40 {
// src: reasoned; reads the pointer the object starts with.
void* BSStreamer_ScrapAllocator_QBuffer(void* const* self)
{
    return self[0];
}
}   // namespace f4m_140052a40

// @f4 0x140052a50
// BGSMod::Template::Item::QDefault   bgsmod_template.h:253
namespace f4m_140052a50 {
struct Self140052a50 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; int f030; short f034; char f036;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x37
bool Template_Item_QDefault(Self140052a50* self)
{
    if (self->value & 1)
        return true;
    return false;
}
}   // namespace f4m_140052a50

// @f4 0x140052a60
// BSStreamer::ScrapAllocator::QMaxSize   bsbasicstreamer.h:78
namespace f4m_140052a60 {
// src: reasoned; reads the 32-bit field at 8.
uint32_t BSStreamer_ScrapAllocator_QMaxSize(uint32_t const* self)
{
    return self[2];
}
}   // namespace f4m_140052a60

// @f4 0x140052a70
// BGSMod::Template::Item::QParent   bgsmod_template.h:241
namespace f4m_140052a70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
};

unsigned int Template_Item_QParent(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_140052a70

// @f4 0x140052a80
// BGSKeyword::QRestrictedKeyword   bgskeyword.h:124
namespace f4m_140052a80 {
struct Record_140052a80
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char BGSKeyword_QRestrictedKeyword(const Record_140052a80* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 15);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140052a80

// @f4 0x140052a90
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::Reset   bsbasicstreamer.h:129
namespace f4m_140052a90 {
// A cursor that remembers where it started.
struct Cursor140052a90 {
    void* current;
    void* unk08;
    void* saved;

    void BSStreamer_BaseT_Reset();
};

// Saves the current position into the saved slot.
void Cursor140052a90::BSStreamer_BaseT_Reset()
{
    saved = current;
}
}   // namespace f4m_140052a90

// @f4 0x140052aa0
// BSTArray<BGSMod::Template::Item *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140052aa0 {
struct BGSMod_Template_Item;  // BGSMod::Template::Item
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>
struct BGSMod_Template_ItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSMod_Template_ItemPtrArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, sizeof(BGSMod_Template_Item*));
}
}   // namespace f4m_140052aa0

// @f4 0x1429a28d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a28e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a28e0
