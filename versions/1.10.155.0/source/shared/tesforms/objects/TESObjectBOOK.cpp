#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include <string.h>
#include <atomic>
#include "BSFixedString.h"
#include <stddef.h>
#include <xmmintrin.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140335c70
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140335c80 {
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
}   // namespace f4m_140335c80

// @f4 0x140335cc0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140335cd0 {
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
}   // namespace f4m_140335cd0

// @f4 0x140335d10
// BooksRead::RegisterSink   tesobjectbook.cpp:86
namespace f4m_140335d20 {
struct Object;
struct Owner;
Owner* BooksRead_QEventSource(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BooksRead_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(BooksRead_QEventSource(object), object);
}
}   // namespace f4m_140335d20

// @f4 0x140335d40
// BooksRead::UnregisterSink   tesobjectbook.cpp:91
namespace f4m_140335d50 {
struct Object;
struct Owner;
Owner* BooksRead_QEventSource(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BooksRead_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(BooksRead_QEventSource(object), object);
}
}   // namespace f4m_140335d50

// @f4 0x140335d70
// OBJ_BOOK::LoadFrom   tesobjectbook.cpp:561
namespace f4m_140335d80 {
struct Cls_140335d80 {
    uint8_t unk00;
    uint8_t unk01[7];
    uint64_t unk08;
    uint8_t unk10[8];
};

struct Reader_140335d80 {
    uint8_t unk00[0x10];
    uint8_t* pos;
    uint16_t unk18;
};

extern "C" void OBJ_BOOK_LoadFrom(Cls_140335d80* self, Reader_140335d80* reader)
{
    uint32_t local = 0;
    uint8_t* p = reader->pos;
    uint8_t b0 = *p;
    self->unk00 = b0;
    ++reader->pos;

    uint8_t* q = reader->pos;
    uint8_t b1 = *q;
    ++q;
    reader->pos = q;
    ++q;
    *reinterpret_cast<uint8_t*>(&local) = b1;
    uint8_t b2 = *(q - 1);
    reader->pos = q;
    ++q;
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(&local) + 1) = b2;
    uint8_t b3 = *(q - 1);
    reader->pos = q;
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(&local) + 2) = b3;
    uint8_t b4 = *q;
    ++q;
    *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(&local) + 3) = b4;
    reader->pos = q;

    if (reader->unk18 >= 0x81) {
        uint8_t* r = reader->pos;
        self->unk10[0] = *r;
        ++reader->pos;
        uint8_t* r1 = reader->pos;
        self->unk10[1] = *r1;
        ++reader->pos;
        uint8_t* r2 = reader->pos;
        self->unk10[2] = *r2;
        ++reader->pos;
        uint8_t* r3 = reader->pos;
        self->unk10[3] = *r3;
        ++reader->pos;
        uint8_t* r4 = reader->pos;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->unk10[4] = *r4;
        ++reader->pos;
        uint8_t* r5 = reader->pos;
        self->unk10[5] = *r5;
        ++reader->pos;
        uint8_t* r6 = reader->pos;
        self->unk10[6] = *r6;
        ++reader->pos;
        uint8_t* r7 = reader->pos;
        self->unk10[7] = *r7;
        ++reader->pos;
    }

    uint8_t flags = self->unk00;
    if ((flags & 4) != 0 || (flags & 1) != 0 || (flags & 0x10) != 0) {
        self->unk08 = local;
    }
}
}   // namespace f4m_140335d80

// @f4 0x140335e70
// TESObjectBOOK::TESObjectBOOK   tesobjectbook.cpp:104
namespace f4m_140335e80 {
extern void* DAT_142c4c1b8[];
extern void* DAT_142c7c428[];
extern void* DAT_142c7c768[];
extern void* DAT_142c7c7b8[];
extern void* DAT_142c7c818[];
extern void* DAT_142c7c878[];
extern void* DAT_142c7c8b8[];
extern void* DAT_142c7c8f8[];
extern void* DAT_142c7c938[];
extern void* DAT_142c7c978[];
extern void* DAT_142c7c9b8[];
extern void* DAT_142c7c9f8[];
extern void* DAT_142c7ca40[];
extern void* DAT_142c7ca68[];

// Embedded components; each is set up by its own out-of-line routine.
struct Part1401b2cf0 { void* field00; void BGSLocalizedString_ctor(); };
struct Part140052c50 {
    void* field00; void* field08; void* field10; void* field18;
    void* field20; void* field28; void* field30; void* field38;
    void BGSModelMaterialSwap_ctor();
};
struct Part14015aed0 { void* field00; void* field08; void TESIcon_ctor(); };
struct Part140169a30 { void* field00; void* field08; void TESValueForm_ctor(); };
struct Part14016a1e0 { void* field00; void* field08; void TESWeightForm_ctor(); };
struct Part14014fa00 { void* field00; void* field08; void* field10; void TESDescription_ctor(); };
struct Part140139560 { void* field00; void* field08; void BGSDestructibleObjectForm_ctor(); };
struct Part140142540 { void* field00; void* field08; void* field10; void BGSMessageIcon_ctor(); };
struct Part140146df0 { void* field00; void* field08; void* field10; void BGSPickupPutdownSounds_ctor(); };
struct Part140140f00 { void* field00; void* field08; void* field10; void* field18; void BGSKeywordForm_ctor(); };
struct Part140049b10 { void* field00; void* field08; void BGSFeaturedItemMessage_ctor(); };

// Three pointers at 0x170 that start out empty.
struct Values170 {
    void* value00;
    void* value08;
    void* value10;
    void Clear() { value00 = 0; value08 = 0; value10 = 0; }
};

struct Form {
    void* vtable;                 // 0x00
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned short unk18;
    unsigned char type;           // 0x1a
    unsigned char unk1b;
    unsigned unk1c;
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    void* vt068;                  // 0x68
    Part1401b2cf0 part70;
    Part140052c50 part78;
    Part14015aed0 partb8;
    Part140169a30 partc8;
    Part14016a1e0 partd8;
    Part14014fa00 parte8;
    Part140139560 part100;
    Part140142540 part110;
    Part140146df0 part128;
    Part140140f00 part140;
    Part140049b10 part160;
    Values170 values170;          // 0x170
    void* value188;               // 0x188
    Part14014fa00 part190;        // 0x190

    void TESBoundObject_ctor();
    void TESForm_InitializeData();
    Form* TESObjectBOOK_ctor();
};

// Builds a form of type 0x1e: base setup, the embedded components, then the final vtables.
Form* Form::TESObjectBOOK_ctor()
{
    TESBoundObject_ctor();
    vt068 = DAT_142c4c1b8;
    part70.BGSLocalizedString_ctor();
    part78.BGSModelMaterialSwap_ctor();
    partb8.TESIcon_ctor();
    partc8.TESValueForm_ctor();
    partd8.TESWeightForm_ctor();
    parte8.TESDescription_ctor();
    part100.BGSDestructibleObjectForm_ctor();
    part110.BGSMessageIcon_ctor();
    part128.BGSPickupPutdownSounds_ctor();
    part140.BGSKeywordForm_ctor();
    part160.BGSFeaturedItemMessage_ctor();

    vtable = DAT_142c7c428;
    vt068 = DAT_142c7c768;
    part78.field00 = DAT_142c7c7b8;
    partb8.field00 = DAT_142c7c818;
    partc8.field00 = DAT_142c7c878;
    partd8.field00 = DAT_142c7c8b8;
    parte8.field00 = DAT_142c7c8f8;
    part100.field00 = DAT_142c7c938;
    part110.field00 = DAT_142c7c978;
    part128.field00 = DAT_142c7c9b8;
    part140.field00 = DAT_142c7c9f8;
    part140.field08 = DAT_142c7ca40;
    part160.field00 = DAT_142c7ca68;

    part190.TESDescription_ctor();
    type = 0x1e;
    values170.Clear();
    value188 = 0;
    TESForm_InitializeData();
    return this;
}
}   // namespace f4m_140335e80

// @f4 0x140336040
// TESObjectBOOK::~TESObjectBOOK   tesobjectbook.cpp:113
namespace f4m_140336050 {
struct ActorValueInfo;
struct BGSDestructibleObjectForm;
struct BGSFeaturedItemMessage;
struct BGSKeyword;
struct BGSKeywordForm;
struct BGSLocalizedString;
struct BGSLocalizedStringDL;
struct BGSMaterialSwap;
struct BGSMessage;
struct BGSMessageIcon;
struct BGSMod__Template__Items;
struct BGSModelMaterialSwap;
struct BGSPerk;
struct BGSPickupPutdownSounds;
struct BGSPreviewTransform;
struct BGSSoundDescriptorForm;
struct BGSSoundTagComponent;
struct BGSTransform;
struct BSFixedStringCS;
struct BSResource__ID;
struct BSStringPool__Entry;
struct BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_;
struct DestructibleObjectData;
struct NiNPShortPoint3;
struct OBJ_BOOK;
union OBJ_BOOK__Teaches;
struct SpellItem;
struct TESBoundObject;
struct TESBoundObject__BOUND_DATA;
struct TESDescription;
struct TESFileArray;
struct TESFileContainer;
struct TESIcon;
struct TESObjectBOOK;
struct TESObjectSTAT;
struct TESTexture;
struct TESValueForm;
struct TESWeightForm;
struct BGSDestructibleObjectForm {
    uint8_t pad_0[8];
    DestructibleObjectData *pData;
};
static_assert(sizeof(BGSDestructibleObjectForm) == 16, "size of BGSDestructibleObjectForm");
static_assert(offsetof(BGSDestructibleObjectForm, pData) == 8, "pData offset");
struct BGSFeaturedItemMessage {
    uint8_t pad_0[8];
    BGSMessage *pFeaturedItemMessage;
};
static_assert(sizeof(BGSFeaturedItemMessage) == 16, "size of BGSFeaturedItemMessage");
static_assert(offsetof(BGSFeaturedItemMessage, pFeaturedItemMessage) == 8, "pFeaturedItemMessage offset");
struct BGSKeywordForm {
    uint8_t pad_0[16];
    BGSKeyword **pKeywordsA;
    uint32_t uiNumKeywords;
    uint8_t pad_1c[4];
};
static_assert(sizeof(BGSKeywordForm) == 32, "size of BGSKeywordForm");
static_assert(offsetof(BGSKeywordForm, pKeywordsA) == 16, "pKeywordsA offset");
static_assert(offsetof(BGSKeywordForm, uiNumKeywords) == 24, "uiNumKeywords offset");
struct BSFixedStringCS {
    BSStringPool__Entry *pData;
};
static_assert(sizeof(BSFixedStringCS) == 8, "size of BSFixedStringCS");
static_assert(offsetof(BSFixedStringCS, pData) == 0, "pData offset");
struct BGSLocalizedString {
    BSFixedStringCS StringData;
};
static_assert(sizeof(BGSLocalizedString) == 8, "size of BGSLocalizedString");
static_assert(offsetof(BGSLocalizedString, StringData) == 0, "StringData offset");
struct BGSLocalizedStringDL {
    uint32_t uiID;
};
static_assert(sizeof(BGSLocalizedStringDL) == 4, "size of BGSLocalizedStringDL");
static_assert(offsetof(BGSLocalizedStringDL, uiID) == 0, "uiID offset");
static_assert(sizeof(BSFixedString) == 8, "size of BSFixedString");
static_assert(offsetof(BSFixedString, pData) == 0, "pData offset");
struct TESIcon {
    uint8_t pad_0[8];
    BSFixedString TextureName;
};
static_assert(sizeof(TESIcon) == 16, "size of TESIcon");
static_assert(offsetof(TESIcon, TextureName) == 8, "TextureName offset");
struct BGSMessageIcon {
    uint8_t pad_0[8];
    TESIcon Icon;
};
static_assert(sizeof(BGSMessageIcon) == 24, "size of BGSMessageIcon");
static_assert(offsetof(BGSMessageIcon, Icon) == 8, "Icon offset");
struct BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
static_assert(sizeof(BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_) == 24, "size of BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_");
static_assert(offsetof(BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_, base_BSTArrayHeapAllocator) == 0, "base_BSTArrayHeapAllocator offset");
static_assert(offsetof(BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_, base_BSTArrayBase) == 16, "base_BSTArrayBase offset");
struct BGSMod__Template__Items {
    uint8_t pad_0[8];
    BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_ ItemA;
};
static_assert(sizeof(BGSMod__Template__Items) == 32, "size of BGSMod__Template__Items");
static_assert(offsetof(BGSMod__Template__Items, ItemA) == 8, "ItemA offset");
struct BGSModelMaterialSwap {
    uint8_t pad_0[8];
    BSFixedString cModel;
    BSResource__ID *pTexturesA;
    BSResource__ID *pMaterialsA;
    uint32_t *pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
    uint8_t cFlags;
    uint8_t pad_2d[3];
    BGSMaterialSwap *pSwapForm;
    float fColorRemappingIndex;
    uint8_t pad_3c[4];
};
static_assert(sizeof(BGSModelMaterialSwap) == 64, "size of BGSModelMaterialSwap");
static_assert(offsetof(BGSModelMaterialSwap, cModel) == 8, "cModel offset");
static_assert(offsetof(BGSModelMaterialSwap, pTexturesA) == 16, "pTexturesA offset");
static_assert(offsetof(BGSModelMaterialSwap, pMaterialsA) == 24, "pMaterialsA offset");
static_assert(offsetof(BGSModelMaterialSwap, pAddonsA) == 32, "pAddonsA offset");
static_assert(offsetof(BGSModelMaterialSwap, uiNumTextures) == 40, "uiNumTextures offset");
static_assert(offsetof(BGSModelMaterialSwap, uiNumTexturesSRGB) == 41, "uiNumTexturesSRGB offset");
static_assert(offsetof(BGSModelMaterialSwap, uiNumAddons) == 42, "uiNumAddons offset");
static_assert(offsetof(BGSModelMaterialSwap, NumMaterials) == 43, "NumMaterials offset");
static_assert(offsetof(BGSModelMaterialSwap, cFlags) == 44, "cFlags offset");
static_assert(offsetof(BGSModelMaterialSwap, pSwapForm) == 48, "pSwapForm offset");
static_assert(offsetof(BGSModelMaterialSwap, fColorRemappingIndex) == 56, "fColorRemappingIndex offset");
struct BGSPickupPutdownSounds {
    uint8_t pad_0[8];
    BGSSoundDescriptorForm *pPickupSound;
    BGSSoundDescriptorForm *pPutdownSound;
};
static_assert(sizeof(BGSPickupPutdownSounds) == 24, "size of BGSPickupPutdownSounds");
static_assert(offsetof(BGSPickupPutdownSounds, pPickupSound) == 8, "pPickupSound offset");
static_assert(offsetof(BGSPickupPutdownSounds, pPutdownSound) == 16, "pPutdownSound offset");
struct BGSPreviewTransform {
    uint8_t pad_0[8];
    BGSTransform *pTransform;
};
static_assert(sizeof(BGSPreviewTransform) == 16, "size of BGSPreviewTransform");
static_assert(offsetof(BGSPreviewTransform, pTransform) == 8, "pTransform offset");
struct BGSSoundTagComponent {
    uint8_t pad_0[8];
};
static_assert(sizeof(BGSSoundTagComponent) == 8, "size of BGSSoundTagComponent");
struct NiNPShortPoint3 {
    int16_t x;
    int16_t y;
    int16_t z;
};
static_assert(sizeof(NiNPShortPoint3) == 6, "size of NiNPShortPoint3");
static_assert(offsetof(NiNPShortPoint3, x) == 0, "x offset");
static_assert(offsetof(NiNPShortPoint3, y) == 2, "y offset");
static_assert(offsetof(NiNPShortPoint3, z) == 4, "z offset");
union OBJ_BOOK__Teaches {
    ActorValueInfo *pActorValueToAdvance;
    SpellItem *pSpell;
    BGSPerk *pPerk;
};
static_assert(sizeof(OBJ_BOOK__Teaches) == 8, "size of OBJ_BOOK__Teaches");
static_assert(offsetof(OBJ_BOOK__Teaches, pActorValueToAdvance) == 0, "pActorValueToAdvance offset");
static_assert(offsetof(OBJ_BOOK__Teaches, pSpell) == 0, "pSpell offset");
static_assert(offsetof(OBJ_BOOK__Teaches, pPerk) == 0, "pPerk offset");
struct OBJ_BOOK {
    uint8_t cFlags;
    uint8_t pad_1[7];
    OBJ_BOOK__Teaches uTeaches;
    uint32_t uiTextOffsetX;
    uint32_t uiTextOffsetY;
};
static_assert(sizeof(OBJ_BOOK) == 24, "size of OBJ_BOOK");
static_assert(offsetof(OBJ_BOOK, cFlags) == 0, "cFlags offset");
static_assert(offsetof(OBJ_BOOK, uTeaches) == 8, "uTeaches offset");
static_assert(offsetof(OBJ_BOOK, uiTextOffsetX) == 16, "uiTextOffsetX offset");
static_assert(offsetof(OBJ_BOOK, uiTextOffsetY) == 20, "uiTextOffsetY offset");
struct TESFileContainer {
    TESFileArray *pArray;
};
static_assert(sizeof(TESFileContainer) == 8, "size of TESFileContainer");
static_assert(offsetof(TESFileContainer, pArray) == 0, "pArray offset");
struct TESBoundObject__BOUND_DATA {
    NiNPShortPoint3 BoundMin;
    NiNPShortPoint3 BoundMax;
};
static_assert(sizeof(TESBoundObject__BOUND_DATA) == 12, "size of TESBoundObject__BOUND_DATA");
static_assert(offsetof(TESBoundObject__BOUND_DATA, BoundMin) == 0, "BoundMin offset");
static_assert(offsetof(TESBoundObject__BOUND_DATA, BoundMax) == 6, "BoundMax offset");
struct TESBoundObject {
    uint8_t pad_0[8];
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad_1b[5];
    TESBoundObject__BOUND_DATA BoundData;
    uint8_t pad_2c[4];
    BGSMod__Template__Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};
static_assert(sizeof(TESBoundObject) == 104, "size of TESBoundObject");
static_assert(offsetof(TESBoundObject, SourceFiles) == 8, "SourceFiles offset");
static_assert(offsetof(TESBoundObject, iFormFlags) == 16, "iFormFlags offset");
static_assert(offsetof(TESBoundObject, iFormID) == 20, "iFormID offset");
static_assert(offsetof(TESBoundObject, sInGameFormFlags) == 24, "sInGameFormFlags offset");
static_assert(offsetof(TESBoundObject, cFormType) == 26, "cFormType offset");
static_assert(offsetof(TESBoundObject, BoundData) == 32, "BoundData offset");
static_assert(offsetof(TESBoundObject, ObjectTemplate) == 48, "ObjectTemplate offset");
static_assert(offsetof(TESBoundObject, PreviewTransform) == 80, "PreviewTransform offset");
static_assert(offsetof(TESBoundObject, SoundTagComponent) == 96, "SoundTagComponent offset");
struct TESDescription {
    uint8_t pad_0[8];
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
    uint8_t pad_14[4];
};
static_assert(sizeof(TESDescription) == 24, "size of TESDescription");
static_assert(offsetof(TESDescription, uiFileOffset) == 8, "uiFileOffset offset");
static_assert(offsetof(TESDescription, uiChunkOffset) == 12, "uiChunkOffset offset");
static_assert(offsetof(TESDescription, DescriptionText) == 16, "DescriptionText offset");
struct TESObjectBOOK {
    uint8_t pad_0[8];
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad_1b[5];
    TESBoundObject__BOUND_DATA BoundData;
    uint8_t pad_2c[4];
    BGSMod__Template__Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
    uint8_t pad_68[8];
    BGSLocalizedString strFullName;
    uint8_t pad_78[8];
    BSFixedString cModel;
    BSResource__ID *pTexturesA;
    BSResource__ID *pMaterialsA;
    uint32_t *pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
    uint8_t cFlags;
    uint8_t pad_a5[3];
    BGSMaterialSwap *pSwapForm;
    float fColorRemappingIndex;
    uint8_t pad_b4[12];
    BSFixedString TextureName;
    uint8_t pad_c8[8];
    int32_t iValue;
    uint8_t pad_d4[12];
    float fWeight;
    uint8_t pad_e4[12];
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
    uint8_t pad_fc[12];
    DestructibleObjectData *pData;
    uint8_t pad_110[8];
    TESIcon Icon;
    uint8_t pad_128[8];
    BGSSoundDescriptorForm *pPickupSound;
    BGSSoundDescriptorForm *pPutdownSound;
    uint8_t pad_140[16];
    BGSKeyword **pKeywordsA;
    uint32_t uiNumKeywords;
    uint8_t pad_15c[12];
    BGSMessage *pFeaturedItemMessage;
    OBJ_BOOK Data;
    TESObjectSTAT *pInventoryModel;
    TESDescription ItemCardDescription;
};
static_assert(sizeof(TESObjectBOOK) == 424, "size of TESObjectBOOK");
static_assert(offsetof(TESObjectBOOK, SourceFiles) == 8, "SourceFiles offset");
static_assert(offsetof(TESObjectBOOK, iFormFlags) == 16, "iFormFlags offset");
static_assert(offsetof(TESObjectBOOK, iFormID) == 20, "iFormID offset");
static_assert(offsetof(TESObjectBOOK, sInGameFormFlags) == 24, "sInGameFormFlags offset");
static_assert(offsetof(TESObjectBOOK, cFormType) == 26, "cFormType offset");
static_assert(offsetof(TESObjectBOOK, BoundData) == 32, "BoundData offset");
static_assert(offsetof(TESObjectBOOK, ObjectTemplate) == 48, "ObjectTemplate offset");
static_assert(offsetof(TESObjectBOOK, PreviewTransform) == 80, "PreviewTransform offset");
static_assert(offsetof(TESObjectBOOK, SoundTagComponent) == 96, "SoundTagComponent offset");
static_assert(offsetof(TESObjectBOOK, strFullName) == 112, "strFullName offset");
static_assert(offsetof(TESObjectBOOK, cModel) == 128, "cModel offset");
static_assert(offsetof(TESObjectBOOK, pTexturesA) == 136, "pTexturesA offset");
static_assert(offsetof(TESObjectBOOK, pMaterialsA) == 144, "pMaterialsA offset");
static_assert(offsetof(TESObjectBOOK, pAddonsA) == 152, "pAddonsA offset");
static_assert(offsetof(TESObjectBOOK, uiNumTextures) == 160, "uiNumTextures offset");
static_assert(offsetof(TESObjectBOOK, uiNumTexturesSRGB) == 161, "uiNumTexturesSRGB offset");
static_assert(offsetof(TESObjectBOOK, uiNumAddons) == 162, "uiNumAddons offset");
static_assert(offsetof(TESObjectBOOK, NumMaterials) == 163, "NumMaterials offset");
static_assert(offsetof(TESObjectBOOK, cFlags) == 164, "cFlags offset");
static_assert(offsetof(TESObjectBOOK, pSwapForm) == 168, "pSwapForm offset");
static_assert(offsetof(TESObjectBOOK, fColorRemappingIndex) == 176, "fColorRemappingIndex offset");
static_assert(offsetof(TESObjectBOOK, TextureName) == 192, "TextureName offset");
static_assert(offsetof(TESObjectBOOK, iValue) == 208, "iValue offset");
static_assert(offsetof(TESObjectBOOK, fWeight) == 224, "fWeight offset");
static_assert(offsetof(TESObjectBOOK, uiFileOffset) == 240, "uiFileOffset offset");
static_assert(offsetof(TESObjectBOOK, uiChunkOffset) == 244, "uiChunkOffset offset");
static_assert(offsetof(TESObjectBOOK, DescriptionText) == 248, "DescriptionText offset");
static_assert(offsetof(TESObjectBOOK, pData) == 264, "pData offset");
static_assert(offsetof(TESObjectBOOK, Icon) == 280, "Icon offset");
static_assert(offsetof(TESObjectBOOK, pPickupSound) == 304, "pPickupSound offset");
static_assert(offsetof(TESObjectBOOK, pPutdownSound) == 312, "pPutdownSound offset");
static_assert(offsetof(TESObjectBOOK, pKeywordsA) == 336, "pKeywordsA offset");
static_assert(offsetof(TESObjectBOOK, uiNumKeywords) == 344, "uiNumKeywords offset");
static_assert(offsetof(TESObjectBOOK, pFeaturedItemMessage) == 360, "pFeaturedItemMessage offset");
static_assert(offsetof(TESObjectBOOK, Data) == 368, "Data offset");
static_assert(offsetof(TESObjectBOOK, pInventoryModel) == 392, "pInventoryModel offset");
static_assert(offsetof(TESObjectBOOK, ItemCardDescription) == 400, "ItemCardDescription offset");
struct TESTexture {
    uint8_t pad_0[8];
    BSFixedString TextureName;
};
static_assert(sizeof(TESTexture) == 16, "size of TESTexture");
static_assert(offsetof(TESTexture, TextureName) == 8, "TextureName offset");
struct TESValueForm {
    uint8_t pad_0[8];
    int32_t iValue;
    uint8_t pad_c[4];
};
static_assert(sizeof(TESValueForm) == 16, "size of TESValueForm");
static_assert(offsetof(TESValueForm, iValue) == 8, "iValue offset");
struct TESWeightForm {
    uint8_t pad_0[8];
    float fWeight;
    uint8_t pad_c[4];
};
static_assert(sizeof(TESWeightForm) == 16, "size of TESWeightForm");
static_assert(offsetof(TESWeightForm, fWeight) == 8, "fWeight offset");

extern uint8_t DAT_142c4bf38[];
extern uint8_t DAT_142c7c428[];
extern uint8_t DAT_142c7c768[];
extern uint8_t DAT_142c7c7b8[];
extern uint8_t DAT_142c7c818[];
extern uint8_t DAT_142c7c878[];
extern uint8_t DAT_142c7c8b8[];
extern uint8_t DAT_142c7c8f8[];
extern uint8_t DAT_142c7c938[];
extern uint8_t DAT_142c7c978[];
extern uint8_t DAT_142c7c9b8[];
extern uint8_t DAT_142c7c9f8[];
extern uint8_t DAT_142c7ca40[];
extern uint8_t DAT_142c7ca68[];
extern void BGSFeaturedItemMessage_dtor(BGSFeaturedItemMessage*);
extern void BGSModelMaterialSwap_dtor(BGSModelMaterialSwap*);
extern void BGSDestructibleObjectForm_dtor(BGSDestructibleObjectForm*);
extern void BGSKeywordForm_dtor(BGSKeywordForm*);
extern void BGSMessageIcon_dtor(BGSMessageIcon*);
extern void BGSPickupPutdownSounds_dtor(BGSPickupPutdownSounds*);
extern void TESTexture_dtor(TESTexture*);
extern void TESValueForm_dtor(TESValueForm*);
extern void TESWeightForm_dtor(TESWeightForm*);
extern void TESBoundObject_dtor(TESBoundObject*);
extern void BSFixedStringCS_dtor(BSFixedStringCS*);

void TESObjectBOOK_dtor(TESObjectBOOK *self)
{
  *(uint8_t ***)self = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c428));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x68)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c768));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x78)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c7b8));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0xb8)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c818));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0xc8)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c878));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0xd8)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c8b8));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0xe8)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c8f8));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x100)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c938));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x110)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c978));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x128)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c9b8));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x140)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c9f8));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x148)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7ca40));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x160)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7ca68));
  *(uint8_t ***)&self->ItemCardDescription = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c4bf38));
  BGSFeaturedItemMessage_dtor((BGSFeaturedItemMessage*)((BGSFeaturedItemMessage *)&(*(uint8_t *)((char *)self + 0x160))));
  BGSKeywordForm_dtor((BGSKeywordForm*)((BGSKeywordForm *)&(*(uint8_t *)((char *)self + 0x140))));
  BGSPickupPutdownSounds_dtor((BGSPickupPutdownSounds*)((BGSPickupPutdownSounds *)&(*(uint8_t *)((char *)self + 0x128))));
  BGSMessageIcon_dtor((BGSMessageIcon*)((BGSMessageIcon *)&(*(uint8_t *)((char *)self + 0x110))));
  BGSDestructibleObjectForm_dtor((BGSDestructibleObjectForm*)((BGSDestructibleObjectForm *)&(*(uint8_t *)((char *)self + 0x100))));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0xe8)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c4bf38));
  TESWeightForm_dtor((TESWeightForm*)((TESWeightForm *)&(*(uint8_t *)((char *)self + 0xd8))));
  TESValueForm_dtor((TESValueForm*)((TESValueForm *)&(*(uint8_t *)((char *)self + 0xc8))));
  TESTexture_dtor((TESTexture*)((TESTexture *)&(*(uint8_t *)((char *)self + 0xb8))));
  BGSModelMaterialSwap_dtor((BGSModelMaterialSwap*)((BGSModelMaterialSwap *)&(*(uint8_t *)((char *)self + 0x78))));
  BSFixedStringCS_dtor((BSFixedStringCS*)(&(self->strFullName).StringData));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x68)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c4bf38));
  TESBoundObject_dtor((TESBoundObject*)((TESBoundObject *)self));
  return;
}
}   // namespace f4m_140336050

// @f4 0x1403361d0
// TESObjectBOOK::InitializeData   tesobjectbook.cpp:119
namespace f4m_1403361e0 {
// Sets a book form's data to its defaults: empty book data and no inventory model, then the form's own defaults.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class ActorValueInfo;
class SpellItem;
class BGSPerk;
class TESObjectSTAT;

struct OBJ_BOOK
{
    union Teaches
    {
        ActorValueInfo* actorValueToAdvance;
        SpellItem* spell;
        BGSPerk* perk;
    };

    int8_t flags;
    Teaches teaches;
    uint32_t textOffsetX;
    uint32_t textOffsetY;
};

class TESForm
{
public:
    void TESForm_InitializeData();                // TESForm::InitializeData
};

// src: RTTI (TESObjectBOOK)
class TESObjectBOOK : public TESForm
{
public:
    void TESObjectBOOK_InitializeData();

    unsigned char unknown000[0x170];
    OBJ_BOOK data;
    TESObjectSTAT* inventoryModel;
};

void TESObjectBOOK::TESObjectBOOK_InitializeData()
{
    memset(&data, 0, sizeof(data));
    inventoryModel = 0;
    TESForm::TESForm_InitializeData();
}
}   // namespace f4m_1403361e0

// @f4 0x140336200
// TESObjectBOOK::ClearData   tesobjectbook.cpp:130
namespace f4m_140336210 {
void TESForm_ClearData();

void TESObjectBOOK_ClearData(void)
{
    TESForm_ClearData();
    return;
}
}   // namespace f4m_140336210

// @f4 0x140336210
// TESObjectBOOK::Load   tesobjectbook.cpp:196
namespace f4m_140336220 {
// src: RTTI (TESObjectBOOK, virtual slot 9). Loads a book record from the
// plugin file: reads every chunk into the form's parts.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

class BookFormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08[12];
};

class BookFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class BookModel
{
public:
    virtual void Unk00();
    uint64_t unk08[5];
    uint64_t unk30;              // +0x30
    float    unk38;              // +0x38
    uint32_t unk3c;
};

class BookIcon
{
public:
    virtual void Unk00();
    uint64_t unk08[5];
};

class BookDescription
{
public:
    virtual void Unk00();
    uint64_t unk08[2];
};

class BookDestructible
{
public:
    virtual void Unk00();
    uint64_t unk08;
};

class BookMessageIcon
{
public:
    virtual void Unk00();
    uint64_t unk08[3];
};

struct TESForm
{
    uint64_t unk00[2];
    uint32_t unk10;
    uint32_t formID;             // +0x14
};

struct BookTeaches
{
    uint8_t  flags;
    uint64_t value;
};

class TESObjectBOOK : public BookFormPart, public BookFullName, public BookModel, public BookIcon,
                      public BookDescription, public BookDestructible, public BookMessageIcon
{
public:
    bool TESObjectBOOK_Load(TESFile* file);

    uint64_t        unk130;      // +0x130
    uint64_t        unk138;      // +0x138
    uint64_t        keywords[4]; // +0x140
    uint64_t        unk160;
    uint64_t        unk168;      // +0x168
    BookTeaches     teaches;     // +0x170
    uint64_t        unk180;
    uint64_t        unk188;      // +0x188
    BookDescription inventoryText; // +0x190
};

uint8_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(TESObjectBOOK* form, TESFile* file);
void    TESForm_SetInitialized(TESObjectBOOK* form, uint32_t value);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData(TESFile* file, void* buffer, uint32_t size);
void    BGSDestructibleObjectForm_LoadChunk(BookDestructible* part, TESFile* file);
void    TESForm_LoadData(TESObjectBOOK* form, TESFile* file, void* buffer, uint32_t size);
void    TESDescription_LoadDescriptionData(BookDescription* description, TESFile* file);
void    TESForm_LoadVMData(TESObjectBOOK* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    TESFullName_LoadFullNameChunk(BookFullName* fullName, TESFile* file);
void    TESFile_GetChunkDataStructStream(TESFile* file, BookTeaches* teaches);
void    TESFile_GetChunkDataStructStream_2(TESFile* file, BookTeaches* teaches);
TESForm* ActorValue_RemapActorValueIndex(uint32_t formID);
void    TESTexture_LoadTextureChunk(BookIcon* icon, TESFile* file);
void    BGSMessageIcon_LoadMessageIcon(BookMessageIcon* icon, TESFile* file);
void    TESModel_LoadModelChunk(BookModel* model, TESFile* file);
void    TESForm_LoadSoundTagComponent(TESObjectBOOK* form, TESFile* file);
void    Template_Items_Load(void* objectTemplate, TESFile* file);
void    BGSKeywordForm_Load(void* keywords, TESFile* file);

bool TESObjectBOOK::TESObjectBOOK_Load(TESFile* file)
{
    if (TESFile_GetTESForm(file) != 0x1e)
        return false;
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, 0);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        switch (chunk) {
        case 'CMAD':
        case 'DTSD':
        case 'TSED':
            BGSDestructibleObjectForm_LoadChunk(static_cast<BookDestructible*>(this), file);
            break;
        case 'CDOM':
            {
                float value = 0.0f;
                TESFile_GetChunkData(file, &value, 4);
                static_cast<BookModel*>(this)->unk38 = value;
            }
            break;
        case 'ATAD':
            if (file->version < 0x3e)
                TESForm_LoadData(this, file, &teaches, 0x18);
            else
                TESForm_LoadData(this, file, 0, 0);
            break;
        case 'CSED':
            TESDescription_LoadDescriptionData(static_cast<BookDescription*>(this), file);
            break;
        case 'DIDE':
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData(file, text, file->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 'DAMV':
            TESForm_LoadVMData(this, file);
            break;
        case 'DMIF':
            {
                uint32_t value = 0;
                if (TESFile_GetChunkData(file, &value, 4))
                    unk168 = value;
            }
            break;
        case 'DNBO':
            LoadBounds(file);
            break;
        case 'LLUF':
            TESFullName_LoadFullNameChunk(static_cast<BookFullName*>(this), file);
            break;
        case 'MANI':
            {
                uint32_t value = 0;
                TESFile_GetChunkData(file, &value, 4);
                unk188 = value;
            }
            break;
        case 'MAND':
            if (file->version < 0x4e) {
                BookTeaches old;
                TESFile_GetChunkDataStructStream(file, &old);
                uint8_t flags = old.flags;
                teaches.flags = flags;
                if (flags & 1) {
                    TESForm* form = ActorValue_RemapActorValueIndex((uint32_t)old.value);
                    teaches.value = form ? form->formID : 0;
                } else if (flags & 4) {
                    teaches.value = old.value;
                }
            } else {
                TESFile_GetChunkDataStructStream_2(file, &teaches);
            }
            break;
        case 'MANC':
            TESDescription_LoadDescriptionData(&inventoryText, file);
            break;
        case 'MANY':
            {
                uint32_t value = 0;
                TESFile_GetChunkData(file, &value, 4);
                unk130 = value;
            }
            break;
        case 'NRTP':
            LoadPattern(file);
            break;
        case 'NOCI':
            TESTexture_LoadTextureChunk(static_cast<BookIcon*>(this), file);
            break;
        case 'MANZ':
            {
                uint32_t value = 0;
                TESFile_GetChunkData(file, &value, 4);
                unk138 = value;
            }
            break;
        case 'OCIM':
            BGSMessageIcon_LoadMessageIcon(static_cast<BookMessageIcon*>(this), file);
            break;
        case 'LDOM':
        case 'DDOM':
        case 'DSOM':
        case 'TDOM':
            TESModel_LoadModelChunk(static_cast<BookModel*>(this), file);
            break;
        case 'SDOM':
            {
                uint32_t value = 0;
                TESFile_GetChunkData(file, &value, 4);
                static_cast<BookModel*>(this)->unk30 = value;
            }
            break;
        case 'PCTS':
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    Template_Items_Load(objectTemplate, file);
            }
            break;
        case 'ZISK':
            BGSKeywordForm_Load(keywords, file);
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    return true;
}
}   // namespace f4m_140336220

// @f4 0x140336780
// TESObjectBOOK::InitItemImpl   tesobjectbook.cpp:136
namespace f4m_140336790 {
// src: RTTI
class TESForm { public: virtual ~TESForm(); unsigned f8,fc,flags,f14; bool IsDeleted()const{return (flags>>3)&1;} void* TESForm_GetFile(int); void TESForm_SetInitialized(bool); };
// src: RTTI
class TESObjectSTAT:public TESForm{};
// src: RTTI
class SpellItem:public TESForm{};
// src: RTTI
class ActorValueInfo:public TESForm{};
// src: RTTI
class BGSPerk:public TESForm{};
void TESForm_AddCompileIndex(unsigned&,void*);TESForm* TESForm_GetFormByNumericID(unsigned);
class Object_FUN_140336790:public TESForm { public: char unknown18[0x158]; unsigned char kind; char unknown171[7]; TESForm* effect; void* p180; TESObjectSTAT* object; void TESObjectBOOK_InitItemImpl(); };
void Object_FUN_140336790::TESObjectBOOK_InitItemImpl() {
 if(IsDeleted()) return;
 unsigned id=(unsigned)(size_t)object;
 if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));object=dynamic_cast<TESObjectSTAT*>(TESForm_GetFormByNumericID(id));}
 if(kind&4){id=(unsigned)(size_t)effect;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));effect=dynamic_cast<SpellItem*>(TESForm_GetFormByNumericID(id));}}
 else if(kind&1){id=(unsigned)(size_t)effect;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));effect=dynamic_cast<ActorValueInfo*>(TESForm_GetFormByNumericID(id));}}
 else if(kind&16){id=(unsigned)(size_t)effect;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));effect=dynamic_cast<BGSPerk*>(TESForm_GetFormByNumericID(id));}}
 TESForm_SetInitialized(true);
}
}   // namespace f4m_140336790

// @f4 0x1403368f0
// TESObjectBOOK::GetDefaultKeyword   tesobjectbook.cpp:554
namespace f4m_140336900 {
// TESObjectBOOK_GetDefaultKeyword: the pointer at +0x760 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140336900 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    void*    value;  // 760
};

Inner_140336900* BSTSingletonImplicit_QInstance();

void* TESObjectBOOK_GetDefaultKeyword()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140336900

// @f4 0x140336930
// TESObjectBOOK::SetActorValueToAdvance   tesobjectbook.cpp:302
namespace f4m_140336940 {
void OBJ_BOOK_SetFlag(void* self, int index, void* arg);

struct Holder_140336940
{
    char pad[0x170];
    uint8_t flags;
    char pad2[7];
    void* target;

    void TESObjectBOOK_SetActorValueToAdvance(void* p);
};

void Holder_140336940::TESObjectBOOK_SetActorValueToAdvance(void* p)
{
    if (p) {
        uint8_t* f = &flags;
        target = p;
        *f |= 1;
        for (int i = 0; i < 5; ++i) {
            if (((i - 2) & ~2) == 0)
                OBJ_BOOK_SetFlag(f, i, 0);
        }
    } else if (flags & 1) {
        target = 0;
        flags &= 0xfe;
    }
}
}   // namespace f4m_140336940

// @f4 0x1403369d0
// TESObjectBOOK::SetTeaches   tesobjectbook.cpp:327
namespace f4m_1403369e0 {
// addr: 0x1403369e0
// src: reasoned from PC_PDB_2019 0x1403369e0 (TESObjectBOOK::SetTeaches)

class SpellItem_1403369e0;

enum BookFlag_1403369e0 { BOOKFLAG_0 = 0, BOOKFLAG_1, BOOKFLAG_2, BOOKFLAG_3, BOOKFLAG_4, BOOKFLAG_COUNT };

struct OBJ_BOOK_1403369e0 {
    uint8_t cFlags;
    uint8_t pad[7];
    SpellItem_1403369e0* pTeaches;
};

// OBJ_BOOK::SetFlag
extern "C" void OBJ_BOOK_SetFlag(OBJ_BOOK_1403369e0* data, BookFlag_1403369e0 eFlag, bool bSet);

struct TESObjectBOOK_1403369e0 {
    uint8_t pad[0x170];
    OBJ_BOOK_1403369e0 Data;
};

void TESObjectBOOK_SetTeaches(TESObjectBOOK_1403369e0* self, SpellItem_1403369e0* apSpell) {
    if (apSpell) {
        self->Data.pTeaches = apSpell;
        self->Data.cFlags |= 4;
        for (int i = 0; i < BOOKFLAG_COUNT; ++i) {
            if (i == BOOKFLAG_0 || i == BOOKFLAG_4) {
                OBJ_BOOK_SetFlag(&self->Data, (BookFlag_1403369e0)i, false);
            }
        }
    } else if (self->Data.cFlags & 4) {
        self->Data.pTeaches = 0;
        self->Data.cFlags &= ~4;
    }
}
}   // namespace f4m_1403369e0

// @f4 0x140336a70
// TESObjectBOOK::SetPerkToAdd   tesobjectbook.cpp:355
namespace f4m_140336a80 {
void OBJ_BOOK_SetFlag(void*,unsigned int,unsigned int);

struct StateController_140336a80 {
    uint8_t unk000[0x170];
    uint8_t stateFlags;          
    uint8_t unk171[0x7];         
    void* pendingTarget;         
};

void TESObjectBOOK_SetPerkToAdd(StateController_140336a80* controller, void* target)
{
    if (target != 0)
    {
        controller->pendingTarget = target;
        controller->stateFlags |= 0x10;
        for (int index = 0; index < 5; ++index)
        {
            if ((index & ~2) == 0)
            {
                OBJ_BOOK_SetFlag(&controller->stateFlags, index, 0);
            }
        }
    }
    else
    {
        uint8_t flags = controller->stateFlags;
        if (flags & 0x10)
        {
            controller->pendingTarget = 0;
            flags &= 0xEF;
            controller->stateFlags = flags;
        }
    }
}
}   // namespace f4m_140336a80

// @f4 0x140336af0
// TESObjectBOOK::Activate   tesobjectbook.cpp:374
namespace f4m_140336b00 {
class TESForm;
class TESBoundObject;
class ExtraDataList;
class TESObjectBOOK;
class TESObjectREFR;
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
};
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void Set(float vx,float vy,float vz,float vw) { x=vx; y=vy; z=vz; w=vw; }
  NiPoint4 &operator=(const NiPoint4 &other) {
    Set(other.x, other.y, other.z, other.w);
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 rows[3];
};
struct NiAVObject {
  char objectState[0x6c];
  float scale;
  NiMatrix3 rotate;
  NiPoint3 translate;
};
class TESForm {
public:
  struct Methods {
    void *formMethods[140];
    NiAVObject *(*Get3D)(TESObjectREFR *);
    void *referenceMethods[95];
    void (*PickUpObject)(TESObjectREFR *, TESObjectREFR *, int, bool);
  };
  virtual ~TESForm();
  Methods *Dispatch() { return *reinterpret_cast<Methods **>(this); }
  char formState[0x12];
  unsigned char formType;
};
struct KeywordForm {
  virtual ~KeywordForm();
  virtual bool HasKeyword(const void *, unsigned) const;
};
class TESObjectREFR : public TESForm {
public:
  char referenceState[0x30];
  KeywordForm keywords;
  char handleAndScripts[0x88];
  TESBoundObject *objectReference;
  char referencePlacement[0x18];
  ExtraDataList *extraList;
  NiAVObject *Get3D() { return Dispatch()->Get3D(this); }
};
struct BookData { unsigned char flags; };
struct TESDescription { void *methods; };
class TESObjectBOOK : public TESForm {
public:
  char objectAndModel[0xc8];
  TESDescription description;
  char components[0x80];
  BookData Data;
  virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
};
struct BookText { char *data; unsigned short length, capacity; BookText():data(0),length(0),capacity(0) {} };
extern const void *DAT_1459d7430;
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern const NiMatrix3 NiMatrix3_ZERO;
extern const NiPoint3 NiPoint3_ZERO;
extern bool ExtraDataList_GetExtraFlag(const ExtraDataList *, int);
extern void *BGSFeaturedItemMessage_GetFeaturedItemMessage(TESForm *);
extern void TESDescription_GetDescription(const TESDescription *, BookText *, const TESForm *);
extern void BookMenu_OpenBookMenu(const BookText &, const ExtraDataList *, TESObjectREFR *, TESObjectBOOK *, NiPoint3, const NiMatrix3 &, float, bool);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(void *, void *, bool);
// src: PC_PDB_2019 0x140336b00
bool TESObjectBOOK::Activate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef, TESBoundObject *, int aiCount) {
  if (apItemActivated && apItemActivated->objectReference) {
    if (!(apItemActivated->keywords.HasKeyword(DAT_1459d7430, 0) &&
          !ExtraDataList_GetExtraFlag(apItemActivated->extraList, 32) &&
          BGSFeaturedItemMessage_GetFeaturedItemMessage(this)) &&
        apActionRef && apActionRef == TESObjectREFR_pPlayerRefr && !(Data.flags & 4)) {
      NiMatrix3 rot(NiMatrix3_ZERO);
      NiPoint3 location(NiPoint3_ZERO);
      float scale = 1.0f;
      if (apItemActivated->Get3D()) {
        location = apItemActivated->Get3D()->translate;
        rot = apItemActivated->Get3D()->rotate;
        scale = apItemActivated->Get3D()->scale;
      }
      BookText booktext;
      TESDescription_GetDescription(&description, &booktext, 0);
      BookMenu_OpenBookMenu(booktext, apItemActivated->extraList, apItemActivated, this, location, rot, scale, true);
      char *buffer = booktext.data;
      if (buffer) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, buffer, false);
      }
    } else {
      if (Data.flags & 2) return false;
      if (apActionRef) {
        TESObjectREFR *actor = apActionRef->formType == 65 ? apActionRef : 0;
        if (actor) actor->Dispatch()->PickUpObject(actor, apItemActivated, aiCount, true);
      }
    }
  }
  return true;
}
}   // namespace f4m_140336b00

// @f4 0x140336df0
// TESObjectBOOK::GetActivateText   tesobjectbook.cpp:419
namespace f4m_140336e00 {
// The object whose flags choose the log label.  src: reasoned name
struct Object
{
    uint8_t pad000[0x170];
    uint8_t field170;   // +0x170
    uint8_t pad171[7];
    void*   field178;   // +0x178
};

// The item being described.  src: reasoned name
struct Item
{
    uint8_t pad000[8];
};

// The log destination.  src: reasoned name
struct Log
{
    uint8_t pad000[8];
};

// The action labels.  src: strings in the executable
extern "C" char* DAT_14372fc08;   // "Take"
extern "C" char* DAT_14372f590;   // "Steal"
extern "C" char* DAT_14372fbd8;   // "Read"

// The line format.  src: string in the executable
extern "C" char DAT_142c72c24[];  // "%s\n%s"

extern "C" bool TESObjectREFR_IsCrimeToActivate(Item* item);
extern "C" char* TESObjectREFR_GetDisplayFullName(Item* item);
extern "C" void BSStringT_SPrintF(Log* log, const char* format, const char* name,
                              const char* action);

// Logs the action that applies to the item.  src: reasoned name
bool TESObjectBOOK_GetActivateText(Object* self, Item* item, Log* log)
{
    if ((self->field170 & 4) != 0 && self->field178 != NULL)
    {
        const char* action = TESObjectREFR_IsCrimeToActivate(item) ? DAT_14372f590 : DAT_14372fc08;
        const char* name = TESObjectREFR_GetDisplayFullName(item);
        BSStringT_SPrintF(log, DAT_142c72c24, name, action);
        return true;
    }

    const char* name = TESObjectREFR_GetDisplayFullName(item);
    BSStringT_SPrintF(log, DAT_142c72c24, name, DAT_14372fbd8);
    return true;
}
}   // namespace f4m_140336e00

// @f4 0x140337130
// TESObjectBOOK::SaveGame   tesobjectbook.cpp:530
namespace f4m_140337140 {
uint64_t TESForm_SaveGame();
uint64_t TESValueForm_SaveGame(uint64_t, uint64_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t TESObjectBOOK_SaveGame(uint64_t arg1, uint64_t arg2)
{
    TESForm_SaveGame();
    const uint64_t callResult311 = TESValueForm_SaveGame(arg1 + 0xc8, arg2);
    const uint8_t value361 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1b);
    if ((value361 & 0x60) == 0) {
        return callResult311;
    } else {
        const uint8_t value471 = *reinterpret_cast<const uint8_t*>(arg1 + 0x170);
        const uint32_t value541 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
        const uint32_t value591 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
        if (!((value541 + 1) <= value591)) {
            BGSSaveGameBuffer_ExpandBuffer(arg2, (value541 + 1));
        }
        const uint32_t value741 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
        const uint64_t value771 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        *reinterpret_cast<uint8_t*>(static_cast<uint64_t>(value741) + value771) = static_cast<uint8_t>(static_cast<uint32_t>(value471));
        *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value541 + 1);
        return value771;
    }
}
}   // namespace f4m_140337140

// @f4 0x1403371a0
// TESObjectBOOK::LoadGame   tesobjectbook.cpp:541
namespace f4m_1403371b0 {
// Types not in shared headers (flagged: Q5)
struct TESValueForm
{
    char pad_0000[0x18];
};

struct OBJ_BOOK
{
    char pad_0000[0x10];
};

struct BGSLoadFormBuffer;

// Callee declarations (from pack.json callees)
void __fastcall TESForm_LoadGame(void *thisPtr, BGSLoadFormBuffer *buffer);  // TESForm::LoadGame
void __fastcall TESValueForm_LoadGame(TESValueForm *thisPtr, BGSLoadFormBuffer *buffer);  // TESValueForm::LoadGame
void __fastcall BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer *buffer, void *dest, uint32_t count, uint32_t elemSize);  // BGSLoadGameBuffer::LoadDataEndian

// BGSLoadFormBuffer: iChangeFlags.iFlags at offset 0x40
struct BGSLoadFormBuffer
{
    char pad_0000[0x40];
    uint8_t iFlags;                  // +0x40 (iChangeFlags.iFlags)
};

// Minimal TESObjectBOOK layout for offsets we need (flagged: Q5)
// TESValueForm at +0xc8, OBJ_BOOK Data at +0x170
struct TESObjectBOOK
{
    char pad_0000[0x170];
    OBJ_BOOK Data;                   // +0x170

    void __fastcall TESObjectBOOK_LoadGame(BGSLoadFormBuffer *buffer);  // TESObjectBOOK::LoadGame  // src: PDB 1.10.155
};

void __fastcall TESObjectBOOK::TESObjectBOOK_LoadGame(BGSLoadFormBuffer *buffer)
{
    TESForm_LoadGame(this, buffer);
    TESValueForm *valueForm = reinterpret_cast<TESValueForm*>(reinterpret_cast<char*>(this) + 0xc8);
    TESValueForm_LoadGame(valueForm, buffer);
    if ((buffer->iFlags & 0x60) != 0)
    {
        BGSLoadGameBuffer_LoadDataEndian(buffer, &this->Data, 1u, 1u);
    }
}
}   // namespace f4m_1403371b0

// @f4 0x140337200
// GetComponentsBOOK   tesobjectbook.cpp:61
namespace f4m_140337210 {
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60;
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

class TESIcon : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESValueForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESWeightForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESDescription : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
};

class BGSFeaturedItemMessage : public BaseFormComponent
{
public:
    uint64_t unk08;
};

// The first part of the class: up to the components this function returns.
class TESObjectBOOK :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESValueForm,
    public TESWeightForm,
    public TESDescription,
    public BGSDestructibleObjectForm,
    public BGSMessageIcon,
    public BGSPickupPutdownSounds,
    public BGSKeywordForm,
    public BGSFeaturedItemMessage
{
};

enum COMPONENT_ID
{
    COMPONENT_ID_FEIM = 0x4d494546   // the featured item message
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a book, or null.
BaseFormComponent* GetComponentsBOOK(TESForm* form, unsigned int componentID)
{
    TESObjectBOOK* const item = static_cast<TESObjectBOOK*>(form);
    if (componentID == COMPONENT_ID_FEIM)
        return static_cast<BGSFeaturedItemMessage*>(item);
    return 0;
}
}   // namespace f4m_140337210

// @f4 0x140337220
// BooksRead::`anonymous namespace'::QEventSource   tesobjectbook.cpp:79
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140337230 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_f;
extern uint32_t DAT_1458e39e8;
extern void QEventSource_2_destroy_evtSource();
extern int atexit_f(void (*cleanup)());

EventSourceState* BooksRead_QEventSource()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e39e8 & initialized) == 0) {
        DAT_1458e39e8 |= initialized;
        evtSource_f.Initialize();
        atexit_f(&QEventSource_2_destroy_evtSource);
    }
    return &evtSource_f;
}
}   // namespace f4m_140337230
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1403372c0
// BooksRead::NotifyOfBookRead   tesobjectbook.cpp:96
namespace f4m_1403372d0 {
struct ObjectFlagRequest {
  void *object;
  bool first;
  bool second;
};
extern void *BooksRead_QEventSource();
extern void BSTEventSource_Notify(void *manager, const ObjectFlagRequest *request);
// src: reasoned — dispatches an object and its two state flags through the
// shared manager.
void DispatchObjectFlagRequest(void *object, bool first, bool second) {
  ObjectFlagRequest request = {object, first, second};
  void *manager = BooksRead_QEventSource();
  BSTEventSource_Notify(manager, &request);
}
}   // namespace f4m_1403372d0

// @f4 0x140337310
// <lambda_f4ae87c7c168396c7d9509f831421a24>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140337320 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f4ae87c7_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140337320

// @f4 0x140337390
// <lambda_006455114f73be7face47f699f51e406>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403373a0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_00645511_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403373a0

// @f4 0x140337410
// <lambda_0ce8b9294a2147bd507b5fe8987a5e7c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140337420 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_0ce8b929_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140337420

// @f4 0x1403374a0
// <lambda_9b236f733ff8767cf54b00e5e611ed47>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403374b0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_9b236f73_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403374b0

// @f4 0x1403374c0
// <lambda_9b236f733ff8767cf54b00e5e611ed47>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403374d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_9b236f73(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1403374d0

// @f4 0x1403374f0
// <lambda_386c627bc6712d8e95e9b5b58407752f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140337500 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_386c627b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140337500

// @f4 0x140337540
// <lambda_386c627bc6712d8e95e9b5b58407752f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140337550 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_386c627b(ManagedObject* const& object)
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
}   // namespace f4m_140337550

// @f4 0x1403375c0
// <lambda_e5f422881474100602e0159fb4f90a9e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403375d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e5f42288_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1403375d0

// @f4 0x140337610
// <lambda_e5f422881474100602e0159fb4f90a9e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140337620 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e5f42288(ManagedObject* const& object)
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
}   // namespace f4m_140337620

// @f4 0x1403376a0
// Find<BSTEventSink<BooksRead::Event> *,ArrayEqualFunctor<BSTEventSink<BooksRead::Event> *,BSTEventSink<BooksRead::Event> *>,BSTArrayHeapAllocator,BSTEventSink<BooksRead::Event> *>   bstarrayalg.h:197
namespace f4m_1403376b0 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BooksRead::Event>*, BSTEventSink<BooksRead::Event>*>: tells whether two items are the same.
struct BSTEventSinkBooksRead_EventEqualFunctor {
    bool operator()(const BSTEventSinkBooksRead_Event* a, const BSTEventSinkBooksRead_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_f(BSTEventSinkBooksRead_EventPtrArray& array, BSTEventSinkBooksRead_Event*& key, uint32_t start, BSTEventSinkBooksRead_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBooksRead_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1403376b0

// @f4 0x1403376f0
// Find<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator,BSTEventSink<BooksRead::Event> *>   bstarrayalg.h:220
namespace f4m_140337700 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_2(BSTEventSinkBooksRead_EventPtrArray& array, BSTEventSinkBooksRead_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBooksRead_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140337700

// @f4 0x1403377c0
// TESFile::GetChunkDataStructStream<OLD_DATA>   tesfile.h:638
namespace f4m_1403377d0 {
struct RecordBuffer
{
    uint8_t* data;        // 00
    uint32_t size;        // 08
    uint8_t* cursor;      // 10
    uint16_t chunkSize;   // 18

    void Read(void* destination, uint32_t count)
    {
        uint8_t* out = static_cast<uint8_t*>(destination);
        for (uint32_t i = 0; i < count; ++i) {
            out[i] = *cursor++;
        }
    }
};

void BSStreamer_ScrapAllocator_Allocate(RecordBuffer* buffer);
void BSStreamer_ScrapAllocator_Free(RecordBuffer* buffer);

struct SavedValue
{
    uint8_t flags;  // 00
    uint8_t pad01;
    uint16_t pad02;
    uint32_t pad04;
    union
    {
        uint32_t value32;
        uint64_t value64;
    };  // 08
};

struct DataSource
{
    uint8_t unk000;
    uint8_t unk001;
    uint16_t unk002;
    uint32_t unk004;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t dataSize;    // 2B0
    uint16_t pad2B2;
    uint32_t pad2B4;
    uint32_t bufferSize;  // 2B8
};

bool TESFile_GetChunkData(DataSource* source, uint8_t* buffer, uint32_t size);

bool TESFile_GetChunkDataStructStream(DataSource* source, SavedValue* result)
{
    RecordBuffer buffer;
    buffer.size = source->bufferSize;
    BSStreamer_ScrapAllocator_Allocate(&buffer);
    buffer.cursor = buffer.data;
    buffer.chunkSize = source->dataSize;

    bool loaded = TESFile_GetChunkData(source, buffer.data, buffer.size);
    if (loaded) {
        uint32_t value = 0;
        buffer.Read(&result->flags, 1);
        buffer.Read(&value, 4);
        if (result->flags & 4) {
            result->value64 = value;
        } else if (result->flags & 1) {
            result->value32 = value;
        }
    }

    BSStreamer_ScrapAllocator_Free(&buffer);
    return loaded;
}
}   // namespace f4m_1403377d0

// @f4 0x1403378a0
// TESFile::GetChunkFormID<BGSMessage>   tesfile.h:600
namespace f4m_1403378b0 {
extern "C" bool TESFile_GetChunkData(void* self, uint32_t* out, uint32_t size);

extern "C" bool TESFile_GetChunkFormID(void* self, uint64_t* out)
{
    uint32_t value = 0;
    bool result = TESFile_GetChunkData(self, &value, 4);
    if (result) {
        *out = value;
    }
    return result;
}
}   // namespace f4m_1403378b0

// @f4 0x140337910
// TESForm::InitItemTT<TESObjectSTAT,TESForm::DefaultFormIDResolver<TESObjectSTAT> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectSTAT_DEFINED")
namespace f4m_140337920 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectSTAT_DEFINED
#define F4_FORM_REFERENCE_TESObjectSTAT_DEFINED
class TESObjectSTAT : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<TESObjectSTAT>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESObjectSTAT*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140337920
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectSTAT_DEFINED")

// @f4 0x140337990
// IsInArray<BSTEventSink<BooksRead::Event> *,ArrayEqualFunctor<BSTEventSink<BooksRead::Event> *,BSTEventSink<BooksRead::Event> *>,BSTArrayHeapAllocator,BSTEventSink<BooksRead::Event> *>   bstarrayalg.h:305
namespace f4m_1403379a0 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BooksRead::Event>*, BSTEventSink<BooksRead::Event>*>: tells whether two items are the same.
struct BSTEventSinkBooksRead_EventEqualFunctor {
    bool operator()(const BSTEventSinkBooksRead_Event* a, const BSTEventSinkBooksRead_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_f(BSTEventSinkBooksRead_EventPtrArray& array, BSTEventSinkBooksRead_Event*& key, BSTEventSinkBooksRead_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBooksRead_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1403379a0

// @f4 0x1403379f0
// IsInArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator,BSTEventSink<BooksRead::Event> *>   bstarrayalg.h:310
namespace f4m_140337a00 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_2(BSTEventSinkBooksRead_EventPtrArray& array, BSTEventSinkBooksRead_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBooksRead_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140337a00

// @f4 0x140337a50
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140337a60 {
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
}   // namespace f4m_140337a60

// @f4 0x140337a90
// BSTEventSource<BooksRead::Event>::BSTEventSource<BooksRead::Event>   bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140337aa0 {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140337aa0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140337b00
// ConcreteFormFactory<TESObjectBOOK,30>::ConcreteFormFactory<TESObjectBOOK,30>   tesform.h:206
namespace f4m_140337b10 {
class TESForm;
class TESObjectBOOK;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectBOOK, 30>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(30, this);
}
}   // namespace f4m_140337b10

// @f4 0x140337b80
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140337b90 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBooksRead_EventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140337b90

// @f4 0x140337be0
// BSTEventSource<BooksRead::Event>::~BSTEventSource<BooksRead::Event>
namespace f4m_140337bf0 {
struct BooksRead_EventSink;  // BSTEventSink<BooksRead::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BooksRead_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BooksRead::Event>
struct BooksRead_EventSource {
    BSSpinLock lock;
    BooksRead_EventSinkPtrArray sinks;
    BooksRead_EventSinkPtrArray pendingRegisters;
    BooksRead_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BooksRead_EventSource::BSTEventSource_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140337bf0

// @f4 0x140337c80
// ConcreteFormFactory<TESObjectBOOK,30>::~ConcreteFormFactory<TESObjectBOOK,30>   tesform.h:207
namespace f4m_140337c90 {
class TESForm;
class TESObjectBOOK;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectBOOK, 30>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(30);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140337c90

// @f4 0x140337d60
// TESForm::DefaultFormIDResolver<TESObjectSTAT>::operator()   tesform.h:1147
namespace f4m_140337d70 {
// src: RTTI
class TESObjectSTAT : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESObjectSTAT.
TESObjectSTAT* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESObjectSTAT*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140337d70

// @f4 0x140337e20
// ConcreteFormFactory<TESObjectBOOK,30>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140337e30 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectBOOK;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectBOOK, 30>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectBOOK, 30>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectBOOK, 30>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140337e30
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140337e90
// ConcreteObjectFormFactory<TESObjectBOOK,30,2,1>::`scalar deleting destructor'
namespace f4m_140337ea0 {
// ConcreteObjectFormFactory_scalar_deleting_destructor: ConcreteObjectFormFactory<TESObjectBOOK, 0x1e, 1, 0>, virtual function slot 0
// (the deleting destructor). Unwinds to ConcreteFormFactory, which unregisters the factory for
// form type 0x1e and runs the factory base teardown, then returns the object to its pool when
// bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

void IFormFactory_UnregisterFormFactory(unsigned char a_formType);
void IFormFactory_dtor(void* a_factory);

class TESObjectBOOK;

template <class T, int FORM_TYPE>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FORM_TYPE);
        IFormFactory_dtor(this);
    }
};

template <class T, int FORM_TYPE, int OBJECT_TYPE, int UNK>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE>
{
public:
    virtual ~ConcreteObjectFormFactory() {}

    ConcreteObjectFormFactory* ConcreteObjectFormFactory_scalar_deleting_destructor(unsigned int a_flags);
};

template <class T, int FORM_TYPE, int OBJECT_TYPE, int UNK>
ConcreteObjectFormFactory<T, FORM_TYPE, OBJECT_TYPE, UNK>*
ConcreteObjectFormFactory<T, FORM_TYPE, OBJECT_TYPE, UNK>::ConcreteObjectFormFactory_scalar_deleting_destructor(unsigned int a_flags)
{
    this->ConcreteObjectFormFactory::~ConcreteObjectFormFactory();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}

template ConcreteObjectFormFactory<TESObjectBOOK, 0x1e, 1, 0>*
ConcreteObjectFormFactory<TESObjectBOOK, 0x1e, 1, 0>::ConcreteObjectFormFactory_scalar_deleting_destructor(unsigned int a_flags);
}   // namespace f4m_140337ea0

// @f4 0x140337f00
// TESObjectBOOK::`scalar deleting destructor'
namespace f4m_140337f10 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESObjectBOOK_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectBOOK_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESObjectBOOK_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140337f10

// @f4 0x140337f60
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140337f70 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BSTEventSinkBooksRead_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBooksRead_EventPtrArray::BSTArray_Add(BSTEventSinkBooksRead_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBooksRead_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBooksRead_Event**>(data)[index]) BSTEventSinkBooksRead_Event*(item);
    }
    return index;
}
}   // namespace f4m_140337f70

// @f4 0x140337fc0
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140337fd0 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBooksRead_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBooksRead_Event*));
}
}   // namespace f4m_140337fd0

// @f4 0x140338010
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140338020 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140338020

// @f4 0x140338040
// ConcreteFormFactory<TESObjectBOOK,30>::Create   tesform.h:210
namespace f4m_140338050 {
class MemoryManager;
class TESObjectBOOK;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectBOOK* TESObjectBOOK_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectBOOK, static_cast<ENUM_FORM_ID>(30)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectBOOK* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectBOOK* ConcreteFormFactory<TESObjectBOOK, static_cast<ENUM_FORM_ID>(30)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1a8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESObjectBOOK_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140338050

// @f4 0x140338090
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_1403380a0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_1403380a0

// @f4 0x1403380a0
// TESObjectBOOK::GetAddsPerk   tesobjectbook.h:252
namespace f4m_1403380b0 {
// An object with packed flags at +0x170.  src: reasoned name
struct Flags {
    char unknown000[0x170];
    uint8_t bits;

    uint32_t TESObjectBOOK_GetAddsPerk() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::TESObjectBOOK_GetAddsPerk() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_1403380b0

// @f4 0x1403380b0
// TESObjectBOOK::GetAdvancesActorValue   tesobjectbook.h:240
namespace f4m_1403380c0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAt170By1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[368]) & 0x1;
}
}   // namespace f4m_1403380c0

// @f4 0x1403380c0
// TESObjectBOOK::GetCantTake   tesobjectbook.h:233
namespace f4m_1403380d0 {
// An object with packed flags at +0x170.  src: reasoned name
struct Flags {
    char unknown000[0x170];
    uint8_t bits;

    uint32_t TESObjectBOOK_GetCantTake() const;
};

// The 1-bit field at bit 1.
uint32_t Flags::TESObjectBOOK_GetCantTake() const
{
    return (bits >> 1) & 1;
}
}   // namespace f4m_1403380d0

// @f4 0x1403380d0
// ConcreteFormFactory<TESObjectBOOK,30>::GetFormID   tesform.h:219
namespace f4m_1403380e0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectBOOK factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectBOOKFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1e);
}
}   // namespace f4m_1403380e0

// @f4 0x1403380e0
// ConcreteFormFactory<TESObjectBOOK,30>::GetFormName   tesform.h:215
namespace f4m_1403380f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403380f0

// @f4 0x1403380f0
// TESObjectBOOK::GetHasBeenRead   tesobjectbook.h:257
namespace f4m_140338100 {
// An object with packed flags at +0x170.  src: reasoned name
struct Flags {
    char unknown000[0x170];
    uint8_t bits;

    uint32_t TESObjectBOOK_GetHasBeenRead() const;
};

// The 1-bit field at bit 3.
uint32_t Flags::TESObjectBOOK_GetHasBeenRead() const
{
    return (bits >> 3) & 1;
}
}   // namespace f4m_140338100

// @f4 0x140338100
// ConcreteObjectFormFactory<TESObjectBOOK,30,2,1>::GetObjectCategory   tesform.h:235
namespace f4m_140338110 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectBOOK factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectBOOKFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_140338110

// @f4 0x140338110
// ConcreteObjectFormFactory<TESObjectBOOK,30,2,1>::GetObjectName   tesform.h:233
namespace f4m_140338120 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140338120

// @f4 0x140338120
// ConcreteObjectFormFactory<TESObjectBOOK,30,2,1>::GetObjectType   tesform.h:234
namespace f4m_140338130 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESObjectBOOK factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(2);
}
}   // namespace f4m_140338130

// @f4 0x140338130
// TESObjectBOOK::GetTeachesSpell   tesobjectbook.h:247
namespace f4m_140338140 {
// An object with packed flags at +0x170.  src: reasoned name
struct Flags {
    char unknown000[0x170];
    uint8_t bits;

    uint32_t TESObjectBOOK_GetTeachesSpell() const;
};

// The 1-bit field at bit 2.
uint32_t Flags::TESObjectBOOK_GetTeachesSpell() const
{
    return (bits >> 2) & 1;
}
}   // namespace f4m_140338140

// @f4 0x140338140
// TESObjectBOOK::GetText   tesobjectbook.h:307
namespace f4m_140338150 {
void TESDescription_GetDescription(unsigned __int64, unsigned __int64, unsigned int);

void TESObjectBOOK_GetText(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	TESDescription_GetDescription(auiArg0 + 0xe8, auiArg1, 0);
}
}   // namespace f4m_140338150

// @f4 0x140338150
// OBJ_BOOK::IsFlagSet   tesobjectbook.h:116
namespace f4m_140338160 {
bool OBJ_BOOK_IsFlagSet(uint8_t* flags, uint32_t bit)
{
    return (*flags & (1 << bit)) != 0;
}
}   // namespace f4m_140338160

// @f4 0x140338170
// OLD_DATA::IsFlagSet   tesobjectbook.cpp:179
namespace f4m_140338180 {
bool OLD_DATA_IsFlagSet(uint8_t* flags, uint32_t bit)
{
    return (*flags & (1 << bit)) != 0;
}
}   // namespace f4m_140338180

// @f4 0x140338190
// OBJ_BOOK::IsTeachingFlag   tesobjectbook.h:134
namespace f4m_1403381a0 {
// src: reasoned — recognizes the three even operation codes at the start of the
// range.
bool IsInitialEvenOperation(uint32_t operation) {
  bool supported = false;
  switch (operation) {
  case 0:
  case 2:
  case 4:
    supported = true;
  }
  return supported;
}
}   // namespace f4m_1403381a0

// @f4 0x1403381b0
// OLD_DATA::LoadFrom   tesobjectbook.cpp:182
namespace f4m_1403381c0 {
// A buffer being read byte by byte.
struct ReadBuffer {
    // Copies the next bytes of the buffer into the value.
    template <class Type>
    void Read(Type& value)
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
        for (uint32_t i = 0; i < sizeof(Type); ++i) {
            bytes[i] = *cursor++;
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    const uint8_t* cursor;
};

// A flagged id: flag 4 keeps it as a 64-bit value, flag 1 as a 32-bit one.
struct FlaggedId {
    void OLD_DATA_LoadFrom(ReadBuffer& buffer);

    uint8_t flags;
    union {
        uint64_t wide;
        uint32_t narrow;
    } id;
};

// Reads the flags byte and a 32-bit id from the buffer and stores the id in the form the flags ask for.
void FlaggedId::OLD_DATA_LoadFrom(ReadBuffer& buffer)
{
    buffer.Read(flags);
    uint32_t value = 0;
    buffer.Read(value);
    if (flags & 4) {
        id.wide = value;
    } else if (flags & 1) {
        id.narrow = value;
    }
}
}   // namespace f4m_1403381c0

// @f4 0x140338230
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_140338240 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBooksRead_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBooksRead_Event*));
}
}   // namespace f4m_140338240

// @f4 0x140338260
// BSTEventSource<BooksRead::Event>::Notify   bstevent.h:207
namespace f4m_140338270 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140338270Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140338270Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140338270;
class Unknown140338270;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140338270 {
public:
    virtual ~UnknownSink140338270();
    virtual int ProcessEvent(const UnknownEvent140338270* event, Unknown140338270* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140338270 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140338270*> sinks;
    BSTArray<UnknownSink140338270*> pendingRegisters;
    BSTArray<UnknownSink140338270*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140338270* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140338270::BSTEventSource_Notify(const UnknownEvent140338270* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140338270

// @f4 0x140338560
// BSTEventSource<BooksRead::Event>::RegisterSink   bstevent.h:131
namespace f4m_140338570 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140338570

// @f4 0x140338710
// BSTArray<BSTEventSink<BooksRead::Event> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140338720 {
struct BSTEventSinkBooksRead_Event;  // BSTEventSink<BooksRead::Event>

// BSTArray<BSTEventSink<BooksRead::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBooksRead_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBooksRead_EventPtrArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBooksRead_Event*));
    size -= count;
}
}   // namespace f4m_140338720

// @f4 0x140338770
// TESObjectBOOK::SetAddsPerk   tesobjectbook.h:253
namespace f4m_140338780 {
// Per-object channel state; the flags byte comes first.
struct ChannelBlock
{
    uint8_t flags;
};

void OBJ_BOOK_SetFlag(ChannelBlock* block, int channel, uint64_t value);

// Object owning the channel state at 0x170.
struct ChannelOwner
{
    uint8_t pad000[0x170];
    ChannelBlock channels;  // 0x170

    void TESObjectBOOK_SetAddsPerk(bool enable);
};

// Sets or clears flag 0x10; when setting it, resets channels 0 and 2.
void ChannelOwner::TESObjectBOOK_SetAddsPerk(bool enable)
{
    ChannelBlock* block = &channels;
    if (enable)
    {
        block->flags |= 0x10;
        for (int channel = 0; channel < 5; ++channel)
        {
            if (channel == 0 || channel == 2)
                OBJ_BOOK_SetFlag(block, channel, 0);
        }
    }
    else
    {
        block->flags &= ~0x10;
    }
}
}   // namespace f4m_140338780

// @f4 0x1403387c0
// TESObjectBOOK::SetAdvancesActorValue   tesobjectbook.h:243
namespace f4m_1403387d0 {
extern "C" void OBJ_BOOK_SetFlag(void* self, uint32_t index, uint32_t flag);

extern "C" void TESObjectBOOK_SetAdvancesActorValue(void* self, uint8_t flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x170;
    if (flag) {
        *p |= 1;
        for (int i = 0; i < 5; ++i) {
            if ((i - 2) == 0 || (i - 2) == 2) {
                OBJ_BOOK_SetFlag(p, i, 0);
            }
        }
    } else {
        *p &= 0xfe;
    }
}
}   // namespace f4m_1403387d0

// @f4 0x140338820
// TESObjectBOOK::SetDoesNotTeach   tesobjectbook.h:262
namespace f4m_140338830 {
void OBJ_BOOK_SetFlag(void* group, unsigned int slot, unsigned int value);

struct SlotOwner {
    char unk00[0x170];
    char groups[0x08];

    void TESObjectBOOK_SetDoesNotTeach();
};

void SlotOwner::TESObjectBOOK_SetDoesNotTeach()
{
    for (int slot = 0; slot < 5; ++slot) {
        switch (slot) {
        case 0:
        case 2:
        case 4:
            OBJ_BOOK_SetFlag(&this->groups, slot, 0);
            break;
        }
    }
}
}   // namespace f4m_140338830

// @f4 0x140338860
// OBJ_BOOK::SetFlag   tesobjectbook.h:121
namespace f4m_140338870 {
void OBJ_BOOK_SetFlag(uint8_t* flags, int index, uint8_t set)
{
    if (set)
    {
        *flags |= 1 << index;
        if ((index & 0xfffffff9) == 0 && index != 6)
        {
            for (int other = 0; other < 5; ++other)
            {
                if ((other & 0xfffffff9) == 0 && other != 6 && other != index)
                    OBJ_BOOK_SetFlag(flags, other, 0);
            }
        }
    }
    else
    {
        *flags &= ~(1 << index);
    }
}
}   // namespace f4m_140338870

// @f4 0x140338900
// TESObjectBOOK::SetTeachesSpell   tesobjectbook.h:250
namespace f4m_140338910 {
extern "C" void OBJ_BOOK_SetFlag(void* self, int index, int value);

extern "C" void TESObjectBOOK_SetTeachesSpell(void* self, uint8_t flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x170;
    if (flag) {
        *p |= 4;
        for (int i = 0; i < 5; ++i) {
            if ((i & 0xfffffffb) == 0) {
                OBJ_BOOK_SetFlag(p, i, 0);
            }
        }
    } else {
        *p &= 0xfb;
    }
}
}   // namespace f4m_140338910

// @f4 0x140338950
// OBJ_BOOK::TurnOffTeachingFlagsExcept   tesobjectbook.h:153
namespace f4m_140338960 {
struct ModeFlags
{
    uint8_t enabled;
};

void OBJ_BOOK_SetFlag(ModeFlags* flags, int32_t mode, bool enable);

void OBJ_BOOK_TurnOffTeachingFlagsExcept(ModeFlags* flags, int32_t keepMode)
{
    for (int32_t mode = 0; mode < 5; ++mode)
    {
        if ((mode == 0 || mode == 2 || mode == 4) && mode != keepMode)
            OBJ_BOOK_SetFlag(flags, mode, false);
    }
}
}   // namespace f4m_140338960

// @f4 0x1403389a0
// BSTEventSource<BooksRead::Event>::UnregisterSink   bstevent.h:166
namespace f4m_1403389b0 {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_1403389b0

// @f4 0x1429c58a0
// `anonymous namespace'::`dynamic initializer for 'BOOKregister''   tesobjectbook.cpp:72
namespace f4m_1429c58b0 {
extern unsigned char DAT_1458e3960[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsBOOK_f();

void init_BOOKregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e3960, 0x1e, GetComponentsBOOK_f);
}
}   // namespace f4m_1429c58b0

// @f4 0x1429c58c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c58d0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c58d0

// @f4 0x1429c58e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c58f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c58f0

// @f4 0x1429c5900
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c5910 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c5910

// @f4 0x1429c5910
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c5920 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c5920

// @f4 0x1429c5930
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c5940 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c5940

// @f4 0x1429c5950
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c5960 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c5960

// @f4 0x1429c5970
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c5980 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c5980

// @f4 0x1429c5990
// `anonymous namespace'::`dynamic initializer for 'sBookFactory''   tesobjectbook.cpp:71
namespace f4m_1429c59a0 {
extern void* sBookFactory_f;
extern void* DAT_142c7caf8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sBookFactory();
int atexit_f(void (*apFunc)());

void init_sBookFactory()
{
	IFormFactory_RegisterFormFactory(0x1e, &sBookFactory_f);
	sBookFactory_f = DAT_142c7caf8;
	atexit_f(destroy_sBookFactory);
}
}   // namespace f4m_1429c59a0

// @f4 0x1429c59c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c59d0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e3984;
extern "C" float DAT_1458e3988;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e3984 = v;
    DAT_1458e3988 = v;
}
}   // namespace f4m_1429c59d0

// @f4 0x1429c59f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c5a00 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e3974;
extern "C" float DAT_1458e3978;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e3974 = v;
    DAT_1458e3978 = v;
}
}   // namespace f4m_1429c5a00

// @f4 0x142b64e80
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b64e90 {
class BSHandleRefObject
{
public:
    virtual void Unknown00();
    virtual void DeleteThis();

    volatile long refCount;
};

struct HandleTableEntry
{
    BSHandleRefObject* object;
    uint64_t handleData;
};

extern HandleTableEntry DAT_1438cd038[0x200000];

// src: reasoned name (exit-time destructor: releases every object reference in the handle table, back to front)
void ReleaseHandleTableReferences_142b64e90()
{
    int i = 0x1fffff;
    HandleTableEntry* entry = &DAT_1438cd038[0x200000];
    for (; i >= 0; --i) {
        --entry;
        BSHandleRefObject* object = entry->object;
        if (object) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace f4m_142b64e90

// @f4 0x142b64f10
// `BooksRead::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142b64f20 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_1458e39c8;
extern ElementArray DAT_1458e39b0;
extern ElementArray DAT_1458e3998;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_1458e39c8);
    DestroyArray(&DAT_1458e39b0);
    DestroyArray(&DAT_1458e3998);
}
}   // namespace f4m_142b64f20
