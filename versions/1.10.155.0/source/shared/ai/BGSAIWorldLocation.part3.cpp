#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <atomic>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x140001060
// BGSAIWorldLocation::~BGSAIWorldLocation   bgsaiworldlocation.cpp:31
namespace f4m_140001060 {
// The class vftable: IAIWorldLocation's virtual table.
extern void* const DAT_142c489e8[];

struct IAIWorldLocation
{
    void* vfptr;
};

// Sets the object's vftable to the IAIWorldLocation one.
void BGSAIWorldLocation_dtor(IAIWorldLocation* self)
{
    self->vfptr = (void*)DAT_142c489e8;
}
}   // namespace f4m_140001060

// @f4 0x140001080
// BGSAIWorldLocation::RecycleChildren   bgsaiworldlocation.cpp:34
namespace f4m_140001080 {
// BGSAIWorldLocation is a small interface wrapper; only the target member is needed here.
class BGSAIWorldLocation
{
public:
    virtual void RecycleChildren() const;
};

// src: PC_PDB_2019 0x140001080
void BGSAIWorldLocation::RecycleChildren() const
{
}
}   // namespace f4m_140001080

// @f4 0x140001090
// BGSAIWorldLocation::IsInSameSpaceAs   bgsaiworldlocation.cpp:40
namespace f4m_140001090 {
class BGSAIWorldLocation;

// World reference reached through the location getters; only the flag bit at
// offset 0x40 is inspected by this comparison.
struct WorldRef
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t  flags40;
};

void* TESObjectREFR_GetWorldSpace(const BGSAIWorldLocation* location);

class BGSAIWorldLocation
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual WorldRef* GetWorldRef();
    virtual void* GetWorldArea();

    uint64_t unk08;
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
    uint64_t unkA8;
    uint64_t unkB0;
    WorldRef* worldRefB8;

    bool BGSAIWorldLocation_IsInSameSpaceAs(BGSAIWorldLocation* other);
};

// src: RTTI, BGSAIWorldLocation virtual function slot 3 (comparison of two
// world locations through their world references).
bool BGSAIWorldLocation::BGSAIWorldLocation_IsInSameSpaceAs(BGSAIWorldLocation* other)
{
    WorldRef* mine = GetWorldRef();
    if (mine != nullptr && (mine->flags40 & 1) == 0)
        mine = nullptr;

    WorldRef* theirs = other->worldRefB8;
    if (theirs != nullptr && (theirs->flags40 & 1) == 0)
        theirs = nullptr;

    if (theirs != nullptr || mine != nullptr)
        return theirs == mine ? true : false;

    return TESObjectREFR_GetWorldSpace(other) == GetWorldArea() ? true : false;
}
}   // namespace f4m_140001090

// @f4 0x140001110
// BGSAIWorldLocation::IsSpherical   bgsaiworldlocation.cpp:78
namespace f4m_140001110 {
// Returns a fixed byte-sized constant.
unsigned char BGSAIWorldLocation_IsSpherical() { return 1; }
}   // namespace f4m_140001110

// @f4 0x140001120
// BGSAIWorldLocation::GetAsRef   bgsaiworldlocation.cpp:72
namespace f4m_140001120 {
// The engine-wide value the accessor copies out.
extern uint32_t BSUntypedPointerHandle_hNull;

// Copies the current location id into the caller's slot and hands the slot back.  src: RTTI
// (class key, BGSAIWorldLocation virtual function slot 18)
uint32_t& BGSAIWorldLocation_GetAsRef(void* location, uint32_t& id)
{
    id = BSUntypedPointerHandle_hNull;
    return id;
}
}   // namespace f4m_140001120

// @f4 0x140001140
// BGSAIWorldLocation::IsValid   bgsaiworldlocation.cpp:84
namespace f4m_140001140 {
// Interface with two lookups that report whether the object found a location.
struct LocationProvider
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* GetOwner();   // +0x40
    virtual void* GetCell();    // +0x48
};

// True when either lookup finds a location.
bool BGSAIWorldLocation_IsValid(LocationProvider* self)
{
    if (self->GetCell() || self->GetOwner())
        return true;
    return false;
}
}   // namespace f4m_140001140

// @f4 0x140001180
// BGSAIWorldLocation::GetOuterBoundRadius   bgsaiworldlocation.cpp:90
namespace f4m_140001180 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
};


void BGSAIWorldLocation_GetOuterBoundRadius(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s11();
    return;
}
}   // namespace f4m_140001180

// @f4 0x140001190
// BGSAIWorldLocation::IsAirborne   bgsaiworldlocation.cpp:96
namespace f4m_140001190 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool BGSAIWorldLocation_IsAirborne()
{
    return false;
}
}   // namespace f4m_140001190

// @f4 0x1400011a0
// BGSAIWorldLocation::GetHeight   bgsaiworldlocation.cpp:102
namespace f4m_1400011a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
};


void BGSAIWorldLocation_GetHeight(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s11();
    return;
}
}   // namespace f4m_1400011a0

// @f4 0x1400011b0
// BGSAIWorldLocation::SaveLocation   bgsaiworldlocation.cpp:110
namespace f4m_1400011b0 {
// src: PC_PDB_2019 0x1400011b0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here and
// SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size to
// SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// bool 0x140006c00; SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 22, QType and SaveGame in slots 23 and 24)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;
};

// src: PDB 1.10.155 (base, the static SaveLocation)
class BGSAIWorldLocation : public IAIWorldLocation
{
public:
    static void SaveLocation(const IAIWorldLocation* apLocation, BGSSaveFormBuffer* apSaveGameBuffer);
};

// Saves whether there is a location and, when there is, its type's name and then the location itself. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void BGSAIWorldLocation::SaveLocation(const IAIWorldLocation* apLocation, BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool bhasLocation = apLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, sizeof(bhasLocation), 0);
    if (bhasLocation)
    {
        apSaveGameBuffer->SaveString(apLocation->QType().QString(), 0);
        apLocation->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_1400011b0

// @f4 0x140001250
// BGSAIWorldLocation::LoadLocation   bgsaiworldlocation.cpp:122
namespace f4m_140001250 {
// BGSAIWorldLocation::LoadLocation: reads the saved location's factory name,
// creates the location through the IAIWorldLocation factory and lets it load itself.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }

    const char* data;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}

// src: PC_PDB_2019 (BGSLoadGameBuffer, reduced)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiCount);
};

// BGSLoadGameBuffer::LoadString (src: PC_PDB_2019)
void BGSLoadGameBuffer_LoadStringA(BGSLoadGameBuffer* apBuffer, BSFixedString& arString);

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class BGSSaveFormBuffer;
class TESObjectREFR;
class TESWorldSpace;
class BGSWorldLocation;

// src: PC_PDB_2019 (IAIWorldLocation; slot names from the BGSAIWorldLocationRefRadius vtable)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();                                         // 00
    virtual IAIWorldLocation* Clone() const = 0;                         // 01
    virtual void RecycleChildren() const = 0;                            // 02
    virtual void Unk_03() = 0;                                           // 03
    virtual void Unk_04() = 0;                                           // 04
    virtual bool IsRefAt(TESObjectREFR* apRef) const = 0;                // 05
    virtual void Unk_06() = 0;                                           // 06
    virtual void Unk_07() = 0;                                           // 07
    virtual void Unk_08() = 0;                                           // 08
    virtual TESWorldSpace* GetWorldSpace() const = 0;                    // 09
    virtual float GetOuterBoundRadius() const = 0;                       // 0a
    virtual void Unk_0B() = 0;                                           // 0b
    virtual bool IsMobile() const = 0;                                   // 0c
    virtual bool GetPathingShouldOrientAtEnd() const = 0;                // 0d
    virtual void Unk_0E() = 0;                                           // 0e
    virtual void Unk_0F() = 0;                                           // 0f
    virtual bool GetWorldLocation(BGSWorldLocation& arLocation) const = 0;   // 10
    virtual void Unk_11() = 0;                                           // 11
    virtual void Unk_12() = 0;                                           // 12
    virtual bool IsValid() const = 0;                                    // 13
    virtual void Unk_14() = 0;                                           // 14
    virtual float GetHeight() const = 0;                                 // 15
    virtual void Unk_16();                                               // 16
    virtual void Unk_17() = 0;                                           // 17
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;    // 18
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) = 0;      // 19
};

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, const IBSTCreator<T>*>)
template <class T>
struct CreatorMapEntry
{
    BSFixedString key;                  // 00
    const IBSTCreator<T>* value;        // 08
    CreatorMapEntry* next;              // 10
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<BSFixedString, const IBSTCreator<T>*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef CreatorMapEntry<IAIWorldLocation> Entry;

    Entry* Find(const Key& akKey) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)akKey.data, 0);
        if (!pEntries)
            return 0;
        Entry* pEntry = &pEntries[hash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->next)
            return 0;
        Entry* pResult = 0;
        do {
            if (pEntry->key == akKey) {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->next;
        } while (pEntry && pEntry != pSentinel);
        return pResult;
    }

    IAIWorldLocation* Create(const Key& akKey) const
    {
        IAIWorldLocation* pResult = 0;
        Entry* pEntry = Find(akKey);
        if (pEntry && pEntry->value)
            pResult = pEntry->value->Create();
        return pResult;
    }

    char pad00[0xc];                    // 00
    unsigned int uiCapacity;            // 0c
    char pad10[0x8];                    // 10
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 1a0
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> IAIWorldLocationFactory;

// src: PC_PDB_2019 (BGSAIWorldLocation)
class BGSAIWorldLocation
{
public:
    static IAIWorldLocation* LoadLocation(BGSLoadFormBuffer* apLoadGameBuffer) throw();
};

// src: PC_PDB_2019 0x140001250
IAIWorldLocation* BGSAIWorldLocation::LoadLocation(BGSLoadFormBuffer* apLoadGameBuffer) throw()
{
    IAIWorldLocation* pLocation = 0;
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, 1, 1);
    if (bhasLocation) {
        BSFixedString string;
        BGSLoadGameBuffer_LoadStringA(apLoadGameBuffer, string);
        pLocation = BSTSingletonImplicit<IAIWorldLocationFactory>::QInstance().Create(string);
        pLocation->LoadGame(apLoadGameBuffer);
    }
    return pLocation;
}
}   // namespace f4m_140001250

// @f4 0x140001570
// <lambda_04fd3e36ceefd2ed5bb6857edf86b47d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140001570 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_04fd3e36_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140001570

// @f4 0x140001590
// <lambda_04fd3e36ceefd2ed5bb6857edf86b47d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140001590 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_04fd3e36(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140001590

// @f4 0x140001810
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSSta   bstintrusiverbtree.h:547
namespace f4m_140001810 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_140001810

// @f4 0x140001950
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::   bstintrusiverbtree.h:547
namespace f4m_140001950 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_3(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_4(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_3(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_4(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_140001950

// @f4 0x140001a90
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSSta   bstintrusiverbtree.h:547
namespace f4m_140001a90 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_3(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_2(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_140001a90

// @f4 0x140001bd0
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::   bstintrusiverbtree.h:547
namespace f4m_140001bd0 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_4(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_3(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_4(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_4(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_3(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace f4m_140001bd0

// @f4 0x140002b00
// BShkbHkxDB::DBTraits::ArgsType::ArgsType   bshkbhkxdb.h:137
namespace f4m_140002b00 {
// Slot filled from a shared text body.
struct TextSlotBody
{
    void* data;   // +0x00
};

// Object whose text slot sits at +0x08.
struct TextSlotOwner
{
    void*       unk00;   // +0x00
    TextSlotBody text;   // +0x08
};

void* BShkbHkxDBUtils_QhkxDBDataName();
void BSFixedString_ctor(TextSlotBody* slot, void* source);

// Points the object's text slot at the shared body and hands the object back.
TextSlotOwner* DBTraits_ArgsType_ctor(TextSlotOwner* self)
{
    self->unk00 = 0;
    BSFixedString_ctor(&self->text, BShkbHkxDBUtils_QhkxDBDataName());
    return self;
}
}   // namespace f4m_140002b00

// @f4 0x140002b50
// BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_140002b50 {
// Shared string body: the constructor points this at the interned text.
struct InternedText
{
    void* data;   // +0x00
};

// Object whose name is the shared text at +0x18.
struct NamedTextOwner
{
    void*        unk00;   // +0x00
    void*        unk08;   // +0x08
    void*        unk10;   // +0x10
    InternedText name;    // +0x18
};

void BSFixedString_ctor_2(InternedText* text, const char* source);

// Names the object with the given text and hands it back.
NamedTextOwner* EntryDBTraits_CArgs_ctor(NamedTextOwner* self, const char* name)
{
    BSFixedString_ctor_2(&self->name, name);
    return self;
}
}   // namespace f4m_140002b50

// @f4 0x140002b70
// BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:432
namespace f4m_140002b70 {
extern "C" {
void* BShkbHkxDBUtils_QhkxDBDataName(void* self);
void BSFixedString_ctor(void* member, void* value);
void BSFixedString_ctor_2(void* member);
}

void* FUN_Unknown(void* self)
{
    uint8_t* object = static_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(object) = 0;
    void* value = BShkbHkxDBUtils_QhkxDBDataName(self);
    BSFixedString_ctor(object + 8, value);
    BSFixedString_ctor_2(object + 0x10);
    return self;
}
}   // namespace f4m_140002b70

// @f4 0x140003060
// BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs::~CArgs   bsresourceentrydb.h:442
namespace f4m_140003060 {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};

void BSFixedString_dtor(RefSlot* slot);

// Releases both held references, the second one in tail position.
void EntryDBTraits_CArgs_dtor(RefSlotHolder* self)
{
    BSFixedString_dtor(&self->second);
    return BSFixedString_dtor(&self->first);
}
}   // namespace f4m_140003060

// @f4 0x140003180
// BShkbHkxDB::DBTraits::ArgsType::operator=   bshkbhkxdb.h:147
namespace f4m_140003180 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void BSFixedString_op_assign(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* DBTraits_ArgsType_op_assign(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    BSFixedString_op_assign(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_140003180

// @f4 0x1400031b0
// BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs::operator=   bsresourceentrydb.h:444
namespace f4m_1400031b0 {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn BSFixedString_op_assign;

// The payload of a shared record: a small POD head followed by a counted
// pointer to the shared body.
struct SharedRecord {
    int64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14;
    void* unk18;
};

// Copy assignment: the POD head is copied field by field and the counted
// pointer at 0x18 is assigned.
SharedRecord* EntryDBTraits_CArgs_op_assign(SharedRecord* self, const SharedRecord* rhs)
{
    self->unk00 = rhs->unk00;
    self->unk08 = rhs->unk08;
    self->unk0c = rhs->unk0c;
    self->unk10 = rhs->unk10;
    self->unk14 = rhs->unk14;
    BSFixedString_op_assign((RefPtr*)&self->unk18, (const RefPtr*)&rhs->unk18);
    return self;
}
}   // namespace f4m_1400031b0

// @f4 0x1400031f0
// BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs::operator=   bsresourceentrydb.h:444
namespace f4m_1400031f0 {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn BSFixedString_op_assign;

// A record with two counted pointers.
struct RefPair {
    int64_t unk00;
    void* unk08;
    void* unk10;
};

// Copy assignment: the leading word is copied and both counted pointers are
// assigned one after the other.
RefPair* EntryDBTraits_CArgs_op_assign_2(RefPair* self, const RefPair* rhs)
{
    self->unk00 = rhs->unk00;
    BSFixedString_op_assign((RefPtr*)&self->unk08, (const RefPtr*)&rhs->unk08);
    BSFixedString_op_assign((RefPtr*)&self->unk10, (const RefPtr*)&rhs->unk10);
    return self;
}
}   // namespace f4m_1400031f0

// @f4 0x140003580
// BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs::`scalar deleting destructor'
namespace f4m_140003580 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSResource_EntryBase_dtor(void*);
void BSPrecomputedVisibility_CellVisibilityData_dtor(void*);
void BSFixedString_dtor(void*);
void BSFixedString_op_assign(void*, void*);

struct S { char pad[0x18]; uint64_t f18; };
void* EntryDBTraits_CArgs_scalar_deleting_destructor(S* self, uint32_t flags)
{
    BSFixedString_dtor(&self->f18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140003580

// @f4 0x1400035e0
// BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs::`scalar deleting destructor'
namespace f4m_1400035e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSResource_EntryBase_dtor(void*);
void BSPrecomputedVisibility_CellVisibilityData_dtor(void*);
void BSFixedString_dtor(void*);
void BSFixedString_op_assign(void*, void*);

struct S { char pad[8]; uint64_t f08; uint64_t f10; };
void* EntryDBTraits_CArgs_scalar_deleting_destructor_2(S* self, uint32_t flags)
{
    BSFixedString_dtor(&self->f10);
    BSFixedString_dtor(&self->f08);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1400035e0

// @f4 0x140003780
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>    bsresourcestreamer.h:365
namespace f4m_140003780 {
extern "C" void BSFixedString_op_assign(void* destination, const void* source);

void* BSResource_Streamer_AcquireEntry(uint8_t* base, uint8_t* entry, uint8_t* destination)
{
    void** slot = reinterpret_cast<void**>(entry + 0x38);
    void* value = *slot;

    const uint32_t index = static_cast<uint32_t>(((entry - base) - 0x40000) >> 6);
    const size_t offset = (static_cast<size_t>(index) + 0xe020) << 5;

    *reinterpret_cast<uint64_t*>(destination) =
        *reinterpret_cast<const uint64_t*>(base + offset);
    *reinterpret_cast<uint32_t*>(destination + 0x08) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x08);
    *reinterpret_cast<uint32_t*>(destination + 0x0c) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x0c);
    *reinterpret_cast<uint32_t*>(destination + 0x10) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x10);
    destination[0x14] = base[offset + 0x14];

    BSFixedString_op_assign(destination + 0x18, base + 0x18 + offset);
    *slot = 0;
    return value;
}
}   // namespace f4m_140003780

// @f4 0x140003800
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryD   bsresourcestreamer.h:365
namespace f4m_140003800 {
void BSFixedString_op_assign(void* dst, const void* src);

unsigned __int64 BSResource_Streamer_AcquireEntry_2(char* base, char* elem, char* out) {
    unsigned __int64 old = *(unsigned __int64*)(elem + 0x38);
    unsigned __int64 idx = (unsigned int)(((elem - base - 0x4000) >> 6));
    char* rec = base + idx * 24;
    *(unsigned __int64*)out = *(unsigned __int64*)(rec + 0x1c400);
    BSFixedString_op_assign(out + 8, rec + 0x1c408);
    BSFixedString_op_assign(out + 0x10, rec + 0x1c410);
    *(unsigned __int64*)(elem + 0x38) = 0;
    return old;
}
}   // namespace f4m_140003800

// @f4 0x140004050
// BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::Force   bsresourceentrydb.h:1569
namespace f4m_140004050 {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct PendingHandleWord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

// Result of the lookup: two pointers and a word.
struct LookupFound
{
    void*    pointer00;
    void*    pointer08;
    uint64_t unk10;
};

// Scoped text held while the handle is looked up.
struct LookupText
{
    void* data;
};

// Scratch space of one lookup: the found handle followed by its text.
struct LookupScratch
{
    LookupFound found;
    LookupText  text;
};

// Reference slot released by the shared release routine; it is declared and
// defined in this unit.
struct RefSlot;

typedef void RefReleaseFn(RefSlot* slot);
extern RefReleaseFn BSFixedString_dtor;

// Shape of the shared text constructor.
typedef void TextInitFn(LookupText* text, const char* source);
extern TextInitFn BSFixedString_ctor_2;

void* BSResource_Streamer_PopMatchingEntry(uint8_t* arena, PendingHandleWord* object, LookupFound* found);
void BSResource_EntryDBBase_LoadEntryFromQueue(uint8_t* arena, PendingHandleWord* object, LookupFound* found, bool flag);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t BSResource_EntryDB_Force(uint8_t* arena, PendingHandleWord** slot)
{
    PendingHandleWord* object = *slot;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        uint8_t* handleArena = arena + 0x100;

        LookupScratch scratch;
        BSFixedString_ctor_2((LookupText*)&scratch.text, (const char*)slot);

        if (BSResource_Streamer_PopMatchingEntry(handleArena + 0x100, object, &scratch.found) != nullptr)
            BSResource_EntryDBBase_LoadEntryFromQueue(handleArena, object, &scratch.found, false);

        BSFixedString_dtor((RefSlot*)&scratch.text);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace f4m_140004050

// @f4 0x1400041b0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::ForceLoadEntry   bsresourceentrydb.h:754
namespace f4m_1400041b0 {
extern "C" {
void* BShkbHkxDBUtils_QhkxDBDataName();
void BSFixedString_ctor(uint64_t* state, void* context);
void BSFixedString_ctor_2(uint64_t* state);
void* BSResource_Streamer_PopMatchingEntry_2(void* table, const void* key, void** result);
void BSResource_EntryDBBase_LoadEntryFromQueue_2(void* self, const void* key, void** result, uint32_t flags);
void BSFixedString_dtor(uint64_t* state);
}

void BSResource_EntryDBBase_ForceLoadEntry(void* self, const void* key)
{
    struct {
        void* result;
        uint64_t contextState;
        uint64_t state;
    } locals;

    locals.result = 0;
    BSFixedString_ctor(&locals.contextState, BShkbHkxDBUtils_QhkxDBDataName());
    BSFixedString_ctor_2(&locals.state);

    if (BSResource_Streamer_PopMatchingEntry_2(static_cast<uint8_t*>(self) + 0x100, key, &locals.result)) {
        BSResource_EntryDBBase_LoadEntryFromQueue_2(self, key, &locals.result, 0);
    }

    BSFixedString_dtor(&locals.state);
    BSFixedString_dtor(&locals.contextState);
}
}   // namespace f4m_1400041b0

// @f4 0x1400060a0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>    bsresourcestreamer.h:289
namespace f4m_1400060a0 {
// addr: 0x1400060a0
// src: PC_PDB_2019 0x1400060a0
// src: public symbol name, PC_PDB_2019 0x1400060a0

// BSFixedString
struct BSFixedString_1400060a0
{
    const char* pData;

    ~BSFixedString_1400060a0() { BSFixedString_dtor(); }

    // release
    void BSFixedString_dtor() throw();
};

// BSResource::EntryBase
struct EntryBase_1400060a0;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase_1400060a0* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_1400060a0
{
    EntryBase_1400060a0* pHead;
    EntryBase_1400060a0* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_2(EntryBase_1400060a0* apEntry) throw();
};

// BSResource::EntryDB for static tri shape buffers
struct EntryDB_1400060a0
{
    uint8_t pad00000[0x240700];
    EntryQueue_1400060a0 queues[512];
    uint32_t uiQueueIndex;
};

extern EntryDB_1400060a0* DAT_1438ccfd8;

// BSResource::RHandleType
struct RHandle_1400060a0
{
    EntryBase_1400060a0* pEntry;

    RHandle_1400060a0(EntryBase_1400060a0* apEntry) : pEntry(apEntry) {}

    ~RHandle_1400060a0()
    {
        EntryBase_1400060a0* pOld = pEntry;
        if (pOld)
        {
            EntryDB_1400060a0* pDB = DAT_1438ccfd8;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((EntryQueue_1400060a0*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_2(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct CArgs_1400060a0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint64_t uiFlags;
    BSFixedString_1400060a0 name;
};

// BSResource::StreamerTraits::StreamRequest
struct StreamRequest_1400060a0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint8_t pad10[0x28];
    EntryBase_1400060a0* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct PtrMultiProdCons_1400060a0
{
    StreamRequest_1400060a0* cells[0x8000];
    uint8_t areas[0x200];

    // Add
    void BSTLocklessQueue_PtrMultiProdCons_Add(StreamRequest_1400060a0* apObject) throw();
};

// resource streamer with 16384 request slots
struct Streamer_1400060a0
{
    StreamRequest_1400060a0* pTable[0x8000];
    StreamRequest_1400060a0 objects[0x4000];
    PtrMultiProdCons_1400060a0 freeList;
    PtrMultiProdCons_1400060a0 queue;
    CArgs_1400060a0 cargs[0x4000];

    // ReleaseRequest
    void BSResource_Streamer_ReleaseRequest(StreamRequest_1400060a0* apReq);
};

void Streamer_1400060a0::BSResource_Streamer_ReleaseRequest(StreamRequest_1400060a0* apReq)
{
    RHandle_1400060a0 kHandle(apReq->pEntry);
    apReq->pEntry = 0;

    cargs[static_cast<uint32_t>(apReq - objects)].~CArgs_1400060a0();

    queue.BSTLocklessQueue_PtrMultiProdCons_Add(apReq);
}
}   // namespace f4m_1400060a0

// @f4 0x140006e80
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryDB<BSStaticTriShapeDB::DBTr   bsresourcestreamer.h:133
namespace f4m_140006e80 {
// Private stand-in (Q5 debt): qword flag word behind a 0x28-byte header.
struct Flagged28 {
    char pad0000[0x28];
    unsigned long long flags;    // 0x28
};

// Clears or sets the low flag bit depending on the requested state.
void StreamerTraits_RBTNodeAccess_SetRed(Flagged28* self, bool on)
{
    if (on) {
        self->flags &= ~1ULL;
    } else {
        self->flags |= 1ULL;
    }
}
}   // namespace f4m_140006e80

// @f4 0x140006e90
// BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::   bsresourcestreamer.h:133
namespace f4m_140006e90 {
struct FlagHolder
{
    char     pad[0x28];
    uint64_t flags;
};

void StreamerTraits_RBTNodeAccess_SetRed_2(FlagHolder* self, bool set)
{
    if (set)
        self->flags &= ~uint64_t(1);
    else
        self->flags |= uint64_t(1);
}
}   // namespace f4m_140006e90

// @f4 0x140007230
// noop   bscoremessage.h:216
namespace f4m_140007230 {
void noop()
{
}
}   // namespace f4m_140007230

// @f4 0x14299fdc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_14299fdd0 {
void destroy_MaxKeyValue_4();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_4()
{
    return atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_14299fdd0

// @f4 0x142b515b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b515c0 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b515c0
