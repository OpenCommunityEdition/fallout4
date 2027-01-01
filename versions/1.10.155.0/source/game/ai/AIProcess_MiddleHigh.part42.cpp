#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <type_traits>
#include "BSFaceGenAnimationData.h"
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <float.h>
#include "BSSimpleList.h"
#include "BSScrapArray.h"
#include <cstdint>
#include "BaseFormComponent.h"

// @f4 0x140e6e800
// EquippedItem::SaveGame   aiprocess_middlehigh.cpp:663
namespace f4m_140e6e810 {
// src: PC_PDB_2019 0x140e6e810 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases, slots, layouts, the save helpers' layering)

class BGSLoadFormBuffer;
class EquippedItem;
class TESForm;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveData overload
// used here and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any
// other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0, SaveSimpleData<unsigned int> 0x140041a70)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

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

// src: PDB 1.10.155 (the virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PDB 1.10.155 (base)
class BGSEquipSlot : public TESForm
{
};

// src: PDB 1.10.155 (SaveGame; the size, 0x10)
class BGSObjectInstance
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (SaveGame; the size, 0x4)
class BGSEquipIndex
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x4];
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, SaveGame, LoadGame and GetObjectType in slots 0 to 4; the
// size, 0x10)
class EquippedItemData
{
public:
    virtual ~EquippedItemData();
    virtual void DeleteThis();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const EquippedItem& arItem) const = 0;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, const EquippedItem& arItem) = 0;
    virtual unsigned int GetObjectType() const = 0;

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (member, the conversion to the pointer, operator->)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x28)
class EquippedItem
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};

// Saves the item, its equip slot and index, then the type of its extra data (0 when there is none) and, when it has
// some, the data itself. The metadata argument is unused by these writes and the game's code shows no value for it:
// written 0.
void EquippedItem::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    Item.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(pEquipSlot, 0);
    EquipIndex.SaveGame(apSaveGameBuffer);
    unsigned int uidataType = spData ? spData->GetObjectType() : 0;
    apSaveGameBuffer->SaveData(&uidataType, sizeof(uidataType), 0);
    if (uidataType)
        spData->SaveGame(apSaveGameBuffer, *this);
}
}   // namespace f4m_140e6e810

// @f4 0x140e6ec80
// EquippedWeaponData::~EquippedWeaponData   aiprocess_middlehigh.cpp:722
namespace f4m_140e6ec90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    uint8_t pad41[0x17];
    Object4* m58; // +0x58
    Object3* m60; // +0x60
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object4
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d42758[];
extern unsigned char DAT_1438cc980[];
void* AimModel_dtor(void*);
void* DeferredDeleter_Add(void*);
void* DeferredDeleter_Add_2(void*);
void* EquippedWeaponData_StopLoopingFireSounds(Object*);
void* BSTArray_dtor(void*);
void* MuzzleFlash_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* EquippedWeaponData_dtor(Object* apArg1)
{
    void* value = apArg1->m20;
    apArg1->m0 = DAT_142d42758;
    if (value != 0)
    {
        AimModel_dtor(value);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    }
    void* value9 = apArg1->m28;
    if (apArg1->m28 != 0)
    {
        void* value5 = apArg1->m28;
        MuzzleFlash_dtor(apArg1->m28);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value5, 0);
        value9 = value5;
    }
    if (apArg1->m58 != 0)
    {
        DeferredDeleter_Add(&apArg1->m58);
    }
    if (apArg1->m60 != 0)
    {
        DeferredDeleter_Add(&apArg1->m60);
    }
    if (apArg1->m68 != 0)
    {
        DeferredDeleter_Add_2(&apArg1->m68);
    }
    EquippedWeaponData_StopLoopingFireSounds(apArg1);
    if (apArg1->m68 != 0)
    {
        Object2* value14 = apArg1->m68;
        long count0 = _InterlockedDecrement((long*)&apArg1->m68->m8);
        if (count0 == 0)
        {
            value14->vf1();
        }
    }
    if (apArg1->m60 != 0)
    {
        Object3* value16 = apArg1->m60;
        if (_InterlockedDecrement((long*)&apArg1->m60->m30) == 0)
        {
            value16->vf0(1);
        }
    }
    if (apArg1->m58 != 0)
    {
        Object4* value18 = apArg1->m58;
        if (_InterlockedDecrement((long*)&apArg1->m58->m30) == 0)
        {
            value18->vf0(1);
        }
    }
    BSTArray_dtor(&apArg1->m40);
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    return DAT_142c4cc38;
}
}   // namespace f4m_140e6ec90

// @f4 0x140e6ede0
// EquippedWeaponData::GetFireLocationData   aiprocess_middlehigh.cpp:742
namespace f4m_140e6edf0 {
template <class T>
struct BSTPoint2 {
    T x, y;
};

template <class T>
class AnimationStanceFireLocationData {
public:
    T FireLocation;
    BSTPoint2<char> GridExtents;
    BSTPoint2<float> GridStart;
    BSTPoint2<float> GridSize;
    T* pFireLocationGridArray;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) const { return ((T*)this->data)[i]; }
    uint32_t GetSize() const { return size; }
    template <class K>
    uint32_t Find(const K& key) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i) {
            if (key == (*this)[i].first)
                uiIndex = i;
        }
        return uiIndex;
    }
};

class EquippedItemData {
public:
    virtual ~EquippedItemData();
    void* pad08;
};

class EquippedWeaponData : public EquippedItemData {
public:
    const AnimationStanceFireLocationData<NiPoint3>* GetFireLocationData(unsigned int auiStanceKey) const;

    void* pAmmo;
    unsigned int uiAmmoCount;
    void* pAimModel;
    void* pMuzzleFlash;
    void* pFireNode;
    int eAttackState;
    BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> > > FireLocationArray;
};

// src: PC_PDB_2019 0x140e6edf0
const AnimationStanceFireLocationData<NiPoint3>* EquippedWeaponData::GetFireLocationData(unsigned int auiStanceKey) const
{
    const unsigned int uiIndex = FireLocationArray.Find(auiStanceKey);
    return uiIndex < FireLocationArray.GetSize() ? &FireLocationArray[uiIndex].second : 0;
}
}   // namespace f4m_140e6edf0

// @f4 0x140e6f0f0
// EquippedWeaponData::ClearFireLocationData   aiprocess_middlehigh.cpp:776
namespace f4m_140e6f100 {
struct Object_140e6f100;
struct Object2_140e6f100;
struct Object3_140e6f100;

struct Object_140e6f100
{
    uint8_t pad0[0x40];
    Object3_140e6f100* m40; // +0x40
};

struct Object2_140e6f100
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object3_140e6f100
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void AnimationStanceFireLocationData_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object2_140e6f100*);

void EquippedWeaponData_ClearFireLocationData(Object_140e6f100* apArg1)
{
    void* value7 = apArg1->m40;
    Object2_140e6f100* value8 = (Object2_140e6f100*)&apArg1->m40;
    if (apArg1->m40 != 0)
    {
        Object2_140e6f100* sub = (Object2_140e6f100*)&apArg1->m40;
        void* value6 = apArg1->m40;
        if (sub->m10 != 0)
        {
            void* value2 = &apArg1->m40->m8;
            int value3 = sub->m10;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                AnimationStanceFireLocationData_dtor(cur);
                cur = (uint8_t*)cur + 0x30;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value7 = value6;
        value8 = sub;
    }
}
}   // namespace f4m_140e6f100

// @f4 0x140e6f2b0
// EquippedWeaponData::SetupFireSounds   aiprocess_middlehigh.cpp:807
namespace f4m_140e6f2c0 {
class ScrapHeap;                       // src: PDB 1.10.155
class BGSKeyword;                      // src: PDB 1.10.155
class Actor;                           // src: PDB 1.10.155
class TESObjectWEAP;                   // src: PDB 1.10.155
struct BGSSoundKeywordMapping;         // src: PDB 1.10.155

extern "C" const unsigned char DAT_142c49db8[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155
extern "C" unsigned __int64 TESObjectREFR_pPlayerRefr;       // TESObjectREFR::pPlayerRefr  // src: PDB 1.10.155

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator {
    ScrapHeap* pScrapHeap;   // +0x00
    void* pBuffer;           // +0x08
    uint32_t uiAllocSize;    // +0x10
};

// BSScrapArray<BGSKeyword const*>  // src: PDB 1.10.155
struct BSScrapArray_BGSKeyword {
    BSScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x18
};

// Allocation functor for BSScrapArrayAllocator-backed arrays  // src: PDB 1.10.155
struct BSScrapAllocatorFunctor {
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;

    BSScrapAllocatorFunctor(BSScrapArrayAllocator* apAllocator)
        : vftable(DAT_142c49db8), pAllocator(apAllocator) {}
};

// BGSObjectInstanceT<TESObjectWEAP>  // src: PDB 1.10.155
struct BGSObjectInstance {
    TESObjectWEAP* pObject;    // +0x00
    void* pInstanceData;       // +0x08
};

// EquippedWeaponData: the sound data slot used here  // src: PDB 1.10.155
struct EquippedWeaponData {
    char pad0[0x98];
    const BGSSoundKeywordMapping* pAttackSoundData;  // +0x98
};

extern "C" void TESObjectWEAP_CollectSoundKeywords(TESObjectWEAP* pWeapon, BSScrapArray_BGSKeyword* pKeywords, void* pInstanceData);  // TESObjectWEAP::CollectSoundKeywords
extern "C" void BGSAudio_KeywordListToSoundData(BSScrapArray_BGSKeyword* pKeywords, const BGSSoundKeywordMapping** appMapping);     // BGSAudio::KeywordListToSoundData
extern "C" BGSKeyword* BGSAudio_QPlayerSoundKeyword();                                                                         // BGSAudio::QPlayerSoundKeyword
extern "C" void BSTArrayBase_ctor(__int64 aBase);                                                                   // BSTArrayBase::BSTArrayBase
extern "C" void BSTArrayBase_dtor(__int64 aBase);                                                                   // BSTArrayBase::~BSTArrayBase
extern "C" void BSScrapArrayAllocator_Deallocate(__int64 aAllocator);                                                              // BSScrapArrayAllocator::Deallocate

// Builds the attack sound data from the weapon's sound keywords.  // src: PDB 1.10.155
extern "C" void EquippedWeaponData_SetupFireSounds(
    EquippedWeaponData* thisPtr,
    const Actor* arFiringActor,
    const BGSObjectInstance* arWeapon)
{
    BSScrapArray_BGSKeyword keywordA;

    keywordA.allocator.pScrapHeap = nullptr;
    keywordA.allocator.pBuffer = nullptr;
    keywordA.allocator.uiAllocSize = 0;
    BSTArrayBase_ctor((__int64)&keywordA.base);

    TESObjectWEAP_CollectSoundKeywords(arWeapon->pObject, &keywordA, arWeapon->pInstanceData);

    if ((unsigned __int64)arFiringActor == TESObjectREFR_pPlayerRefr) {
        BGSKeyword* pKeyword = BGSAudio_QPlayerSoundKeyword();
        if (pKeyword != nullptr) {
            BSScrapAllocatorFunctor functor(&keywordA.allocator);
            uint32_t capacity = keywordA.allocator.uiAllocSize;
            uint32_t index = keywordA.base.AddUninitialized(
                *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
                capacity, 8u);
            if (index != 0xFFFFFFFF) {
                BGSKeyword** pSlot =
                    (BGSKeyword**)keywordA.allocator.pBuffer + index;
                if (pSlot != nullptr) {
                    *pSlot = pKeyword;
                }
            }
        }
    }

    const BGSSoundKeywordMapping* pMapping = nullptr;
    BGSAudio_KeywordListToSoundData(&keywordA, &pMapping);
    thisPtr->pAttackSoundData = pMapping;

    if (keywordA.allocator.pBuffer != nullptr) {
        BSScrapArrayAllocator_Deallocate((__int64)&keywordA.allocator);
        keywordA.base.size = 0;
    }
    BSTArrayBase_dtor((__int64)&keywordA.base);
}
}   // namespace f4m_140e6f2c0

// @f4 0x140e6f3b0
// EquippedWeaponData::PlayFireSounds   aiprocess_middlehigh.cpp:887
namespace f4m_140e6f3c0 {
class BGSSoundDescriptorForm;
class BGSSoundKeywordMapping;
class BSCloneReserver;
class MuzzleFlash;
class NiCollisionObject;
class NiExtraData;
class NiNode;
class NiTimeController;
class QueuedFile;
class TESAmmo;
class TESObjectWEAP;
class AimModel;
template <class T> class BGSObjectInstanceT;

// src: reasoned scene graph layout
class NiObjectNET : public NiRefObject {
    BSFixedString name;
    NiTimeController* controllers;
    NiExtraData** extraData;
    uint16_t extraDataSize;
    uint16_t extraDataCapacity;
};

class NiTransform {
public:
    float rotation[3][3];
    NiPoint3 translate;
    float scale;
};

class NiAVObject : public NiObjectNET {
    NiNode* parent;
    uint32_t parentIndex;
    NiCollisionObject* collisionObject;
    NiTransform local;
    NiTransform world;

public:
    const NiPoint3& GetWorldTranslate() const { return world.translate; }
};

// src: TESObjectREFR::Get3D symbols and virtual dispatch
class TESObjectREFR : public TESForm {
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();

public:
    virtual NiAVObject* Get3D() const;
    bool IsPlayerRef() const;
};

class Actor : public TESObjectREFR {};

// src: RTTI and the singleton comparison
class PlayerCharacter : public Actor {
public:
    static const PlayerCharacter* GetSingleton();
};

// src: reasoned name for a reference-counted scene or form pointer
template <class T>
class NiPointer {
public:
    T* get() const { return object; }

private:
    T* object;
};

extern "C" NiPointer<PlayerCharacter> TESObjectREFR_pPlayerRefr;

inline const PlayerCharacter* PlayerCharacter::GetSingleton()
{
    return TESObjectREFR_pPlayerRefr.get();
}

inline bool TESObjectREFR::IsPlayerRef() const
{
    const TESObjectREFR* player = PlayerCharacter::GetSingleton();
    const TESObjectREFR* reference = this;
    // Q14: Compare the stored representations of the two reference pointers.
    return memcmp(&reference, &player, sizeof(reference)) == 0;
}

class VATS {
public:
    float GetUpdateMult(const TESObjectREFR* reference) const;
};

class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3& position) const;
};

// src: BSSoundHandle symbols and handle initialization
class BSSoundHandle {
public:
    bool IsPlaying() const;
    bool FadeOutAndRelease(uint16_t milliseconds);
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;

    void Reset()
    {
        soundID = UINT32_MAX;
        assumeSuccess = false;
        state = 0;
    }
};

extern "C" BSAudioManager* BSAudioManager_QInstance();
extern "C" bool BGSSoundDescriptorForm_GetIsLoop(const BGSSoundDescriptorForm* descriptor);
extern "C" uint8_t BSSoundHandle_IsValid(const BSSoundHandle* handle);

extern "C" VATS* DAT_1458e2a30;
extern "C" const float BSTimer_fGlobalTimeMultiplierTarget;

namespace TESAudio {
bool GetAttackDescriptor(const BGSSoundKeywordMapping& mapping, float updateMult,
                         const BGSSoundDescriptorForm*& descriptor, bool& altSound);
}

// src: RTTI and the derived class layout
class EquippedItemData {
public:
    virtual ~EquippedItemData();

private:
    const TESForm* equippedForm;
};

// src: PC_PDB_2019 class layout
class EquippedWeaponData : public EquippedItemData {
public:
    void PlayFireSounds(const Actor& arFiringActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);

protected:
    void RefreshAttackHandle(const BGSSoundDescriptorForm& descriptor, float distance, NiAVObject* node,
                             const BGSObjectInstanceT<TESObjectWEAP>& weapon);
    void RefreshReverbHandle(float distance, NiAVObject* node, const BGSObjectInstanceT<TESObjectWEAP>& weapon);
    void PlayAttackHandle();
    void PlayReverbHandle();

private:
    TESAmmo* pAmmo;
    unsigned int uiAmmoCount;
    AimModel* pAimModel;
    MuzzleFlash* pMuzzleFlash;
    NiAVObject* pFireNode;
    int eAttackState;
    struct FireLocations : BSTArrayHeapAllocator, BSTArrayBase {} FireLocationArray;
    QueuedFile* spWeaponPreload;
    QueuedFile* spProjectilePreload;
    BSCloneReserver* spReserveProjectileClones;
    BSSoundHandle hIdleSound;
    BSSoundHandle hAttackSound;
    BSSoundHandle hReverbSound;
    BSSoundHandle hPrevAttack;
    BSSoundHandle hPrevReverb;
    const BGSSoundKeywordMapping* pAttackSoundData;
    bool bReverbSoundIsTail;
};

// src: PC_PDB_2019 0x140e6f3c0
void EquippedWeaponData::PlayFireSounds(const Actor& arFiringActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    if (!pAttackSoundData) {
        return;
    }

    const float updateScale = BSTimer_fGlobalTimeMultiplierTarget;
    bool baltSound = false;
    const BGSSoundDescriptorForm* pattackDesc = nullptr;
    if (!TESAudio::GetAttackDescriptor(*pAttackSoundData, DAT_1458e2a30->GetUpdateMult(&arFiringActor) * updateScale,
                                      pattackDesc, baltSound)) {
        return;
    }

    NiAVObject* fireNode = pFireNode;
    if (!fireNode || arFiringActor.IsPlayerRef()) {
        fireNode = arFiringActor.Get3D();
    }

    float listenerDistance;
    if (!arFiringActor.IsPlayerRef() && fireNode) {
        listenerDistance = BSAudioManager_QInstance()->GetListenerDistance(fireNode->GetWorldTranslate());
    } else {
        listenerDistance = 0.0f;
    }

    if (BGSSoundDescriptorForm_GetIsLoop(pattackDesc)) {
        if (!BSSoundHandle_IsValid(&hAttackSound)) {
            RefreshAttackHandle(*pattackDesc, listenerDistance, fireNode, arWeapon);
        }
        if (!baltSound && !BSSoundHandle_IsValid(&hReverbSound)) {
            RefreshReverbHandle(listenerDistance, fireNode, arWeapon);
        }
        if (!hAttackSound.IsPlaying()) {
            PlayAttackHandle();
        }
        if (baltSound) {
            hPrevReverb.FadeOutAndRelease(500);
        } else if (!bReverbSoundIsTail && !hReverbSound.IsPlaying()) {
            PlayReverbHandle();
        }
    } else {
        RefreshAttackHandle(*pattackDesc, listenerDistance, fireNode, arWeapon);
        if (!baltSound) {
            RefreshReverbHandle(listenerDistance, fireNode, arWeapon);
        }
        PlayAttackHandle();
        if (baltSound) {
            hPrevReverb.FadeOutAndRelease(500);
        } else {
            PlayReverbHandle();
        }
        hAttackSound.Reset();
        hReverbSound.Reset();
    }
}
}   // namespace f4m_140e6f3c0

// @f4 0x140e6f5c0
// EquippedWeaponData::StopLoopingFireSounds   aiprocess_middlehigh.cpp:940
namespace f4m_140e6f5d0 {
struct HandleSlot_140e6f5d0 {
    uint32_t value;
    uint8_t unk04;
    uint8_t unk04_hi;
};

struct Object_140e6f5d0 {
    uint8_t unk00[0x78];
    HandleSlot_140e6f5d0 slots[5];
    uint8_t flagA0;
};

extern uint64_t BSSoundHandle_NullHandle;

extern "C" bool BSSoundHandle_IsPlaying(HandleSlot_140e6f5d0* slot);
extern "C" uint32_t BSSoundHandle_GetLoopType(HandleSlot_140e6f5d0* slot);
extern "C" void BSSoundHandle_Stop(HandleSlot_140e6f5d0* slot);
extern "C" void BSSoundHandle_Play(HandleSlot_140e6f5d0* slot);
extern "C" void BSSoundHandle_FadeOutAndRelease(HandleSlot_140e6f5d0* slot, uint32_t count);

void EquippedWeaponData_StopLoopingFireSounds(Object_140e6f5d0* object)
{
    if (!BSSoundHandle_IsPlaying(&object->slots[0]))
        return;
    if (!BSSoundHandle_GetLoopType(&object->slots[0]))
        return;
    BSSoundHandle_Stop(&object->slots[0]);

    object->slots[0].value = 0xffffffff;
    object->slots[0].unk04 = 0x0; object->slots[0].unk04_hi = 0x0;

    uint64_t global = BSSoundHandle_NullHandle;
    HandleSlot_140e6f5d0* slot = &object->slots[1];

    if ((uint32_t)global == slot->value)
        return;

    if (object->flagA0)
    {
        if ((uint32_t)global != object->slots[3].value)
            BSSoundHandle_FadeOutAndRelease(&object->slots[3], 500);
        BSSoundHandle_Play(slot);
        object->slots[3] = *slot;
    }
    else
    {
        BSSoundHandle_Stop(slot);
    }

    slot->unk04 = 0x0; slot->unk04_hi = 0x0;
    slot->value = 0xffffffff;
}
}   // namespace f4m_140e6f5d0

// @f4 0x140e6f6d0
// EquippedWeaponData::SaveGame   aiprocess_middlehigh.cpp:979
namespace f4m_140e6f6e0 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct EquippedWeaponSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(EquippedWeaponSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void EquippedWeaponWrite(EquippedWeaponSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

void BGSSaveGameBuffer_SaveFormID(EquippedWeaponSaveBuffer* buffer, void* form, int unk);  // writes a form reference
void BGSSaveGameBuffer_SaveDataEndian(EquippedWeaponSaveBuffer* buffer, const void* data, uint32_t size, uint32_t writeSize, int unk);  // writes raw bytes

// src: RTTI (.?AVEquippedWeaponData@@); fields from this function
struct EquippedWeaponDataSaveView {
    void* vtable;
    void* unk08;
    void* form;        // 10
    uint32_t unk18;    // 18
    uint8_t unk1C[0x38 - 0x1c];
    uint32_t unk38;    // 38
};

// src: RTTI (slot 2 of EquippedWeaponData's vtable); the function's name is not known. Saves the weapon form, the
// value at +0x18 and the value at +0x38.
void EquippedWeaponData_SaveGame(EquippedWeaponDataSaveView* data, EquippedWeaponSaveBuffer* buffer)
{
    BGSSaveGameBuffer_SaveFormID(buffer, data->form, 0);
    EquippedWeaponWrite(buffer, data->unk18);
    BGSSaveGameBuffer_SaveDataEndian(buffer, &data->unk38, 4, 4, 0);
}
}   // namespace f4m_140e6f6e0

// @f4 0x140e6f8a0
// EquippedWeaponData::GetObjectType   aiprocess_middlehigh.cpp:1003
namespace f4m_140e6f8b0 {
extern unsigned int DAT_145ac7a04;
extern unsigned int DAT_145ac7a00;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A EquippedWeaponData type object's CRC getter (it does not use the object).
struct EquippedWeaponData_140e6f8b0 {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "EquippedWeaponData", cached in a function-local static)
unsigned int EquippedWeaponData_140e6f8b0::GetTypeCRC() const
{
    if (!(DAT_145ac7a04 & 1))
    {
        DAT_145ac7a04 |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC(&crc, "EquippedWeaponData", 0, 0);
        DAT_145ac7a00 = crc;
    }
    return DAT_145ac7a00;
}
}   // namespace f4m_140e6f8b0

// @f4 0x140e6fa00
// EquippedWeaponData::PlayAttackHandle   aiprocess_middlehigh.cpp:859
namespace f4m_140e6fa10 {
extern "C" uint64_t BSSoundHandle_NullHandle;
extern "C" void BSSoundHandle_FadeOutAndRelease(void* self, int value);
extern "C" void BSSoundHandle_Play(void* self);

struct Cls_140e6fa10 {
    uint8_t unk00[0x78];
    uint64_t field78;
    uint8_t unk80[0x8];
    uint64_t field88;
};

extern "C" void EquippedWeaponData_PlayAttackHandle(Cls_140e6fa10* self)
{
    uint64_t value = BSSoundHandle_NullHandle;
    uint64_t* p78 = &self->field78;
    if (static_cast<uint32_t>(value) == *reinterpret_cast<uint32_t*>(p78)) {
        return;
    }
    uint64_t* p88 = &self->field88;
    if (static_cast<uint32_t>(value) != *reinterpret_cast<uint32_t*>(p88)) {
        BSSoundHandle_FadeOutAndRelease(p88, 0x1f4);
    }
    BSSoundHandle_Play(p78);
    *p88 = *p78;
}
}   // namespace f4m_140e6fa10

// @f4 0x140e6fa60
// EquippedWeaponData::PlayReverbHandle   aiprocess_middlehigh.cpp:873
namespace f4m_140e6fa70 {
extern "C" uint64_t BSSoundHandle_NullHandle;
extern "C" void BSSoundHandle_FadeOutAndRelease(void* self, int value);
extern "C" void BSSoundHandle_Play(void* self);

struct Cls_140e6fa70 {
    uint8_t unk00[0x80];
    uint64_t field80;
    uint8_t unk88[0x8];
    uint64_t field90;
};

extern "C" void EquippedWeaponData_PlayReverbHandle(Cls_140e6fa70* self)
{
    uint64_t id = BSSoundHandle_NullHandle;
    if (static_cast<uint32_t>(id) == *reinterpret_cast<uint32_t*>(&self->field80)) {
        return;
    }
    if (static_cast<uint32_t>(id) != *reinterpret_cast<uint32_t*>(&self->field90)) {
        BSSoundHandle_FadeOutAndRelease(&self->field90, 0x1f4);
    }
    BSSoundHandle_Play(&self->field80);
    self->field90 = self->field80;
}
}   // namespace f4m_140e6fa70

// @f4 0x140e6fe60
// AIProcess::SetTargetForPackage   aiprocess_middlehigh.cpp:1339
namespace f4m_140e6fe70 {
class TESForm
{
public:
	virtual ~TESForm();

	bool IsDeleted() const { return (formFlags >> 5) & 1; }
	bool IsFlag21() const { return (formFlags >> 21) & 1; }

	void* sourceFiles;
	uint32_t formFlags;
	uint32_t formID;
	uint16_t inGameFormFlags;
	uint8_t formType;
};

class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
	uint32_t QRefCount() const { return refCount & 0x3FF; }
	void DecRefCount()
	{
		if ((_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) & 0x3FF) == 0)
		{
			DeleteThis();
		}
	}
};

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
	uint8_t pad30[0xd0 - 0x30];
	NiPoint3 location;
	uint8_t padDC[0x100 - 0xdc];
	ExtraDataList* extraList;
};

class Actor;

extern uint32_t BSUntypedPointerHandle_hNull;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() { handle.handle = BSUntypedPointerHandle_hNull; }
	BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
	operator bool() const { return handle.handle != 0; }

	Handle handle;
};

template <class T>
class NiPointer
{
public:
	NiPointer() : object(0) {}
	T* get() const { return object; }

	T* object;
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
	static BSPointerHandle<T> CreateHandle(T* ptr);
	static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& ptr);
	static BSPointerHandle<T> GetHandle(T* ptr)
	{
		if (ptr && ptr->QRefCount() == 0)
		{
			return BSPointerHandle<T>();
		}
		return CreateHandle(ptr);
	}
};

class ExtraDataList
{
public:
	BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
};

class TESPackage
{
public:
	uint8_t pad00[0x24];
	uint8_t packageType;
	uint8_t pad25[0x40 - 0x25];
	void* packData;
};

class MiddleHighProcessData
{
public:
	uint8_t pad00[0xe8];
	NiPoint3 targetLocation;
};

class AIProcess
{
public:
	void ClearTarget();
	void SetTarget(Actor* actor, BSPointerHandle<TESObjectREFR> target);
	bool SetTargetForPackage(Actor* actor);

private:
	void GetTargetForPackage(Actor* actor, TESPackage* package, NiPointer<TESObjectREFR>& target);

public:
	void* middleLow;
	MiddleHighProcessData* middleHigh;
	void* high;
	void* packageLock;
	TESPackage* package;
};

TESPackage* AIProcess_GetPackageThatIsRunning(AIProcess* process);
void TESObjectREFR_SetTargeted(TESObjectREFR* ref, bool update);

// src: PC_PDB_2019 0x140e6fe70
bool AIProcess::SetTargetForPackage(Actor* actor)
{
	if (middleHigh)
	{
		ClearTarget();
		TESPackage* currentPackage = AIProcess_GetPackageThatIsRunning(this);
		if (currentPackage && (currentPackage->packData || currentPackage->packageType == 12 || currentPackage->packageType == 13))
		{
			BSPointerHandle<TESObjectREFR> handle;
			NiPointer<TESObjectREFR> target;
			BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(handle, target);
			GetTargetForPackage(actor, currentPackage, target);
			TESObjectREFR* ref = target.get();
			SetTarget(actor, BSPointerHandleManagerInterface<TESObjectREFR>::GetHandle(ref));
			bool result;
			if (ref)
			{
				if (ref->IsFlag21())
				{
					ClearTarget();
					result = false;
				}
				else
				{
					if (ref->IsDeleted())
					{
						BSPointerHandle<TESObjectREFR> container = ref->extraList->GetContainerReferenceHandle();
						if (container)
						{
							SetTarget(actor, container);
						}
					}
					middleHigh->targetLocation = ref->location;
					TESObjectREFR_SetTargeted(ref, true);
					result = true;
				}
				ref->DecRefCount();
			}
			else
			{
				result = false;
			}
			return result;
		}
	}
	else
	{
		TESPackage* currentPackage = package;
		BSPointerHandle<TESObjectREFR> handle;
		NiPointer<TESObjectREFR> target;
		BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(handle, target);
		GetTargetForPackage(actor, currentPackage, target);
		TESObjectREFR* ref = target.get();
		SetTarget(actor, BSPointerHandleManagerInterface<TESObjectREFR>::GetHandle(ref));
		if (ref)
		{
			ref->DecRefCount();
			return true;
		}
		return false;
	}
	return false;
}
}   // namespace f4m_140e6fe70

// @f4 0x140e70090
// AIProcess::ProcessRemoveWorn   aiprocess_middlehigh.cpp:1384
namespace f4m_140e700a0 {
class BipedAnim;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer;
class TESBoundObject;
class TESObjectREFR;

// src: PC_PDB_2019 (TESForm::formType at +0x1a; FormType 0x2d = NPC_)
class TESForm
{
public:
    char unk00[0x1a];
    unsigned char formType;  // 1a
};

class TESNPC
{
public:
    void InitParts(TESObjectREFR* apRef, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped, bool abForce);
};

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESObjectREFR
{
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetCurrentBiped() const;  // slot 162

    void InitDefaultWorn(bool abForce, bool abFirstPerson);

    char unk008[0xe0 - 0x8];
    TESForm* pObjectReference;  // e0  (data.objectReference)
};

class MiddleHighProcessData
{
public:
    char unk000[0x496];
    unsigned short usUpdateFlags;  // 496
};

class TESPackage : public TESForm
{
public:
    char unk1b[0x24 - 0x1b];
    unsigned char ePackType;  // 24
};

// src: PC_PDB_2019 (struct ActorPackage: lock, package, ..., the package flags copied from the base package)
struct ActorPackage
{
    BSSpinLock PackageLock;      // 00
    TESPackage* pPackage;        // 08
    char unk10[0x24 - 0x10];
    unsigned int uiPackageFlags;  // 24

    bool IsPackageFlagSet(unsigned int auiFlag) const { return (uiPackageFlags >> auiFlag) & 1; }
};

class Actor;

// src: PC_PDB_2019 (class AIProcess)
class AIProcess
{
public:
    void* pMiddleLow;                     // 00
    MiddleHighProcessData* pMiddleHigh;   // 08
    void* pHigh;                          // 10
    ActorPackage CurrentPackage;          // 18

    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);
    void ProcessRemoveWorn(Actor* apActor, bool abInterateIndex);
};

class Actor : public TESObjectREFR
{
public:
    char unk0e8[0x300 - 0xe8];
    AIProcess* pCurrentProcess;  // 300
};

enum
{
    FORM_TYPE_NPC = 0x2d,
    PACKAGE_TYPE_SLEEP = 4,
    PACKAGE_FLAG_KEEP_WORN = 21,
};

// src: PC_PDB_2019 0x140e700a0
void AIProcess::ProcessRemoveWorn(Actor* apActor, bool abInterateIndex)
{
    if (!apActor) {
        return;
    }
    TESForm* pBase = apActor->pObjectReference;
    if (!pBase || pBase->formType != FORM_TYPE_NPC) {
        return;
    }
    if (pMiddleHigh) {
        TESPackage* pPackage = CurrentPackage.pPackage;
        ActorPackage* pActorPackage = pPackage ? &CurrentPackage : 0;
        bool bForce = true;
        if (pPackage) {
            if (pPackage->ePackType == PACKAGE_TYPE_SLEEP) {
                bForce = false;
            } else if (pActorPackage && pActorPackage->IsPackageFlagSet(PACKAGE_FLAG_KEEP_WORN)) {
                bForce = false;
            }
        }
        apActor->InitDefaultWorn(bForce, true);
        MiddleHighProcessData* pData = apActor->pCurrentProcess->pMiddleHigh;
        if (pData) {
            pData->usUpdateFlags |= 1;
        }
    } else {
        ((TESNPC*)pBase)->InitParts(apActor, apActor->GetCurrentBiped(), true);
    }
    if (abInterateIndex) {
        AddToProcedureIndexRunning(apActor, 1);
    }
}
}   // namespace f4m_140e700a0

// @f4 0x140e70520
// AIProcess::GetCurrentAmmo   aiprocess_middlehigh.cpp:1536
namespace f4m_140e70530 {
class AIProcess;
class TESAmmo;

// Which hand an equipped item is in.  src: modding community (CommonLibF4 BGSEquipIndex)
struct BGSEquipIndex {
    uint32_t index;
};

// A reference-counted object (Gamebryo): the count at 0x8, slot 1 deletes it.  src: Gamebryo NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

// A smart pointer to a reference-counted object.  src: Gamebryo NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }
    T* operator->() const { return object; }

    T* object;
};

// The data of an equipped weapon: its ammunition at 0x10.  src: modding community (CommonLibF4 EquippedWeaponData)
class EquippedWeaponData : public NiRefObject {
public:
    TESAmmo* ammo;
};

bool AIProcess_GetEquippedWeaponData(const AIProcess* process, BGSEquipIndex index, NiPointer<EquippedWeaponData>* data) throw();

// An actor's AI process.  src: modding community (CommonLibF4 AIProcess)
class AIProcess {
public:
    TESAmmo* GetCurrentAmmo(BGSEquipIndex index, void* unused) const;
};

// The ammunition loaded in the weapon in a hand, if there is one.  src: modding community (CommonLibF4 + Address Library)
TESAmmo* AIProcess::GetCurrentAmmo(BGSEquipIndex index, void* unused) const
{
    TESAmmo* ammo = 0;
    NiPointer<EquippedWeaponData> data;
    if (AIProcess_GetEquippedWeaponData(this, index, &data)) {
        ammo = data->ammo;
    }
    return ammo;
}
}   // namespace f4m_140e70530

// @f4 0x140e70570
// AIProcess::GetCurrentAmmoCount   aiprocess_middlehigh.cpp:1636
namespace f4m_140e70580 {
class BGSEquipIndex {
public:
	unsigned int uiIndex;
};

// Reference-counted weapon data; the count is at +8 and the ammo count at +0x18.
class EquippedWeaponData {
public:
	virtual ~EquippedWeaponData();
	virtual void DeleteThis();
	volatile long refCount;
	unsigned int pad0c;
	unsigned long long pad10;
	unsigned int ammoCount;
};

template <class T>
class NiPointer {
public:
	T* ptr;
	NiPointer() : ptr(0) {}
	~NiPointer() throw()
	{
		if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
			ptr->DeleteThis();
	}
};

class AIProcess {
public:
	bool GetEquippedWeaponData(BGSEquipIndex aEquipIndex, NiPointer<EquippedWeaponData>& out) const throw();
	unsigned int GetCurrentAmmoCount(BGSEquipIndex aEquipIndex, int unused) const;
};

// src: PC_PDB_2019 0x140e70580
unsigned int AIProcess::GetCurrentAmmoCount(BGSEquipIndex aEquipIndex, int unused) const
{
	NiPointer<EquippedWeaponData> spequippedWeaponData;
	if (!GetEquippedWeaponData(aEquipIndex, spequippedWeaponData))
		return 0;
	return spequippedWeaponData.ptr->ammoCount;
}
}   // namespace f4m_140e70580

// @f4 0x140e70840
// AIProcess::SetCurrentAmmoCount   aiprocess_middlehigh.cpp:1645
namespace f4m_140e70850 {
uint64_t AIProcess_GetEquippedWeaponData(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140e70850_3b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t AIProcess_SetCurrentAmmoCount(uint64_t arg1, uint64_t arg2, uint32_t arg3)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult231 = AIProcess_GetEquippedWeaponData(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value281 = outputValue1;
    if (!(static_cast<uint8_t>(callResult231) == 0)) {
        *reinterpret_cast<uint32_t*>(value281 + 0x18) = arg3;
    }
    if (value281 == 0) {
        return callResult231;
    } else {
        const uint32_t atomicValue451 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (atomicValue451 != 0) {
            return callResult231;
        } else {
            const uint64_t value511 = outputValue1;
            const uint64_t value561 = *reinterpret_cast<const uint64_t*>(value511);
            const uint64_t callResult591 = reinterpret_cast<DispatchInterface140e70850_3b*>(value511)->Invoke();
            return callResult591;
        }
    }
}
}   // namespace f4m_140e70850

// @f4 0x140e70a50
// AIProcess::ForceEquipmentWornQueue   aiprocess_middlehigh.cpp:1690
namespace f4m_140e70a60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
};

struct Object2
{
    uint8_t pad0[0x220];
    void* m220;
};

struct Object3
{
    void* m0;
    void* m8;
    int m10;
    int m14;
    void* m18;
    uint8_t pad20[0x9];
    unsigned char m29;
    unsigned char m2a;
    unsigned char m2b;
    unsigned char m2c;
    uint8_t pad2d[0x3];
    Object5* m30;
    unsigned char m38;
};

struct Object4
{
    virtual void* vf0(int);
    int m8;
};

struct Object5
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct StackObj60
{
    uint8_t pad0[0x8];
    Object4* m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1459d75c8;
void* BGSObjectInstance_ctor(void*, void*, int);
void* ActorEquipManager_EquipObject(void*, void*, void*, int, int, void*, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void AIProcess_ForceEquipmentWornQueue(Object* apArg1, void* apArg2)
{
    StackObj60 tmp;
    if (apArg1->m8 != 0 && apArg1->m8->m220 != 0)
    {
        Object2* value = apArg1->m8;
        Object3* cur = (Object3*)value->m220;
        while (cur != 0)
        {
            value->m220 = cur->m0;
            if (cur->m38 != 0)
            {
                BGSObjectInstance_ctor(&tmp, cur->m8, 0);
                ActorEquipManager_EquipObject(DAT_1459d75c8, apArg2, &tmp, cur->m10, cur->m14, cur->m18, 0, cur->m29, cur->m2a, cur->m2b, cur->m2c);
                if (tmp.m8 != 0)
                {
                    Object4* value5 = tmp.m8;
                    long count0 = _InterlockedDecrement((long*)&tmp.m8->m8);
                    if (count0 == 0)
                    {
                        value5->vf0(1);
                    }
                }
                if (cur->m30 != 0)
                {
                    Object5* value7 = cur->m30;
                    if (_InterlockedDecrement((long*)&cur->m30->m30) == 0)
                    {
                        value7->vf0(1);
                    }
                }
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(DAT_1438cc980, cur, 0);
            }
            cur = (Object3*)value->m220;
        }
    }
}
}   // namespace f4m_140e70a60

// @f4 0x140e70bb0
// AIProcess::AddQueuedItem   aiprocess_middlehigh.cpp:1720
namespace f4m_140e70bc0 {
class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

extern __declspec(thread) uint32_t etMemContextS;

class TESForm;

struct SavedContext {
    uint32_t value;
};

struct HandleKey {
    uint32_t id;
    uint32_t count;
    uint64_t handle;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t unk1a;
    uint8_t unk1b;
    uint8_t unk1c;
    uint8_t unk1d;

    HandleKey() : id(0xFFFFFFFF), count(1), handle(0), unk10(0), unk18(0), unk1a(1), unk1b(0), unk1c(0), unk1d(0) {}
};

struct QueuedNode {
    QueuedNode* next;
    TESForm* form;
    HandleKey key;
    void* unk30;
    uint8_t loaded;

    QueuedNode() : next(0), form(0), unk30(0), loaded(0) {}
    void QueuedItem_QueueFiles(void* target);
};

class QueueOwner;

struct Stand {
    void* unk00;
    QueueOwner* owner;

    void AIProcess_AddQueuedItem(void* target, uint8_t loaded, TESForm* form, const HandleKey& key);
};

// Queues a load request for the form unless an equal request (same loaded flag, form, id and handle) is already in
// the owner's list; the new node is appended at the tail.
void Stand::AIProcess_AddQueuedItem(void* target, uint8_t loaded, TESForm* form, const HandleKey& key)
{
    if (owner) {
        SavedContext saved = { etMemContextS };
        etMemContextS = 0x6e;
        QueuedNode** link = reinterpret_cast<QueuedNode**>(reinterpret_cast<uint8_t*>(owner) + 0x220);
        bool found = false;
        QueuedNode* node = *link;
        while (node && !found) {
            found = node->loaded == loaded && node->form == form && key.id == node->key.id && key.handle == node->key.handle;
            link = &node->next;
            node = *link;
        }
        if (!found) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(QueuedNode), 0, false);
            QueuedNode* created = memory ? new (memory) QueuedNode() : 0;
            created->form = form;
            created->loaded = loaded;
            created->key = key;
            created->QueuedItem_QueueFiles(target);
            *link = created;
        }
        etMemContextS = saved.value;
    }
}
}   // namespace f4m_140e70bc0

// @f4 0x140e70d40
// AIProcess::RemoveQueuedItem   aiprocess_middlehigh.cpp:1747
namespace f4m_140e70d50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
};

struct Object2
{
    uint8_t pad0[0x220];
    unsigned char m220;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x1c];
    Object5* m30;
};

struct Object5
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    long m30;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* pIOManager;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void* IOManager_TryCancelTask(void*, void*, int);

void AIProcess_RemoveQueuedItem(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m8 != 0)
    {
        Object3* list = (Object3*)&apArg1->m8->m220;
        Object4* cur = (Object4*)list->m0;
        bool found = false;
        while (cur != 0)
        {
            if (found)
            {
                break;
            }
            if ((void*)cur->m8 == apArg2 && apArg3 == cur->m10)
            {
                Object5* task = cur->m30;
                found = true;
                if (task != 0)
                {
                    IOManager_TryCancelTask(pIOManager, task, 0);
                }
                list->m0 = cur->m0;
                Object5* task2 = cur->m30;
                if (task2 != 0)
                {
                    long count0 = _InterlockedDecrement(&task2->m30);
                    if (count0 == 0)
                    {
                        task2->vf0(1);
                    }
                }
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(DAT_1438cc980, cur, 0);
            }
            else
            {
                found = false;
                list = (Object3*)cur;
            }
            cur = (Object4*)list->m0;
        }
    }
}
}   // namespace f4m_140e70d50

// @f4 0x140e70e30
// AIProcess::RemoveAllQueuedItems   aiprocess_middlehigh.cpp:1771
namespace f4m_140e70e40 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void* pIOManager;

void MemoryManager_UpdateInitState(void* manager, int* state);
void IOManager_TryCancelTask(void* registry, void* object, int flag);

inline long AtomicDecrement(volatile long* v)
{
	long count = _InterlockedDecrement(v);
	return count;
}

class RefCounted_140e70e40
{
public:
	virtual void DeleteThis(int flag);
	char pad[0x28];
	volatile long refCount;         // 0x30 (object at 0x00)
};

struct Node_140e70e40
{
	Node_140e70e40* next;           // 0x00
	char pad08[0x28];
	void* tracked;                  // 0x30
};

struct Owner_140e70e40
{
	char pad00[0x220];
	Node_140e70e40* head;           // 0x220
};

class Holder_140e70e40
{
public:
	char pad00[8];
	Owner_140e70e40* owner;         // 0x08

	void AIProcess_RemoveAllQueuedItems();
};

void Holder_140e70e40::AIProcess_RemoveAllQueuedItems()
{
	Owner_140e70e40* o = owner;
	if (!o)
		return;
	Node_140e70e40* node = o->head;
	while (node) {
		if (node->tracked)
			IOManager_TryCancelTask(pIOManager, node->tracked, 0);
		o->head = node->next;
		RefCounted_140e70e40* ref = (RefCounted_140e70e40*)node->tracked;
		if (ref && AtomicDecrement(&ref->refCount) == 0)
			ref->DeleteThis(1);
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		((MemoryManager*)&DAT_1438cc980)->Deallocate(node, false);
		node = o->head;
	}
}
}   // namespace f4m_140e70e40

// @f4 0x140e70ee0
// AIProcess::GetWeaponBone   aiprocess_middlehigh.cpp:1802
namespace f4m_140e70ef0 {
struct Value_140e70ef0
{
    uint32_t value;
};

struct Target_140e70ef0
{
    char pad00[8];
    void* handle;           // 0x08
};

struct Source_140e70ef0
{
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void* GetThing();
};

void* ActorUtils_GetWeaponBoneName(void* a, uint32_t b);
int BSUtilities_GetObjectByName(void* a, void* b, bool c, bool d);

struct Owner_140e70ef0
{
    int AIProcess_GetWeaponBone(Source_140e70ef0* source, Target_140e70ef0** target, Value_140e70ef0 value);
};

int Owner_140e70ef0::AIProcess_GetWeaponBone(Source_140e70ef0* source, Target_140e70ef0** target, Value_140e70ef0 value)
{
    void* thing = ActorUtils_GetWeaponBoneName(source->GetThing(), value.value);
    if (*target)
        return BSUtilities_GetObjectByName((*target)->handle, thing, true, true);
    return 0;
}
}   // namespace f4m_140e70ef0

// @f4 0x140e70fd0
// AIProcess::GetAnimationEventResponse   aiprocess_middlehigh.cpp:1837
namespace f4m_140e70fe0 {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class Actor;
class BSFixedString;
template <class Event> class DoNothingUnhandledPolicy
{
public:
    virtual ~DoNothingUnhandledPolicy();
};

struct BSIntrusiveRefCounted
{
    mutable volatile long refCount;

    long IncRefCount() const { return _InterlockedIncrement(&refCount); }
    long DecRefCount() const { return _InterlockedDecrement(&refCount); }
};

template <class Event, class Receiver, class Argument, template <class> class UnhandledPolicy>
class BSResponse : public BSIntrusiveRefCounted, public UnhandledPolicy<Event>
{
public:
    virtual ~BSResponse();
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* object) { object->IncRefCount(); }
    template <class T> static void Release(T* object)
    {
        if (object->DecRefCount() == 0)
            delete object;
    }
};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* next = other.pointer;
        T* old = pointer;
        if (next != old) {
            if (next)
                Policy::Acquire(next);
            pointer = next;
            if (old)
                Policy::Release(old);
        }
        return *this;
    }
    operator bool() const { return pointer != 0; }
private:
    T* pointer;
};

typedef BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy> AnimationResponse;
typedef BSTSmartPointer<AnimationResponse, BSTSmartPointerIntrusiveRefCount> AnimationResponsePtr;

struct MiddleHighProcessData
{
    const AnimationResponsePtr& Response() const { return FieldAt<AnimationResponsePtr>(this, 0x100); }
};

struct MiddleLowProcessData;

class AIProcess
{
public:
    bool GetAnimationEventResponse(AnimationResponsePtr& response) const;
private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e70fe0
bool AIProcess::GetAnimationEventResponse(AnimationResponsePtr& response) const
{
    return pMiddleHigh && (response = pMiddleHigh->Response());
}
}   // namespace f4m_140e70fe0

// @f4 0x140e71030
// AIProcess::SetAnimationEventResponse   aiprocess_middlehigh.cpp:1846
namespace f4m_140e71040 {
// src: reasoned (a reference-counted object, deleting destructor in slot 0)
struct Object_140e71040
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: reasoned
struct Target_140e71040
{
    uint8_t           unk000[0x100];
    Object_140e71040* current; // 0x100
};

// src: reasoned
struct Owner_140e71040
{
    bool AIProcess_SetAnimationEventResponse(Object_140e71040* const* object);

    uint64_t          unk00;
    Target_140e71040* target; // 0x08
};

// Makes the object the target's current object; false when there is no target.
bool Owner_140e71040::AIProcess_SetAnimationEventResponse(Object_140e71040* const* object)
{
    Target_140e71040* t = target;
    if (t)
    {
        Object_140e71040* created = *object;
        Object_140e71040* old = t->current;
        if (created != old)
        {
            if (created)
                _InterlockedIncrement(&created->refCount);
            t->current = created;
            if (old && _InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0)
                old->DeleteThis(1);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140e71040

// @f4 0x140e71090
// AIProcess::GetAnimationGraphManager   aiprocess_middlehigh.cpp:1860
namespace f4m_140e710a0 {
struct Cls_140e710a0 {
    uint8_t unk00[8];
    void* unk08;
};

struct RefCounted_140e710a0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool AIProcess_GetAnimationGraphManager(Cls_140e710a0* self, void** slot)
{
    void* rax = self->unk08;
    void* rcx = *slot;
    if (rax != nullptr) {
        rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x258);
        if (rax != rcx) {
            if (rax != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_140e710a0*>(rax)->refCount);
            }
            *slot = rax;
            if (rcx != nullptr) {
                if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140e710a0*>(rcx)->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(rcx);
                    reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
                }
            }
        }
    } else {
        if (rcx != nullptr) {
            *slot = nullptr;
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_140e710a0*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    return *slot != nullptr;
}
}   // namespace f4m_140e710a0

// @f4 0x140e71120
// AIProcess::SetAnimationGraphManager   aiprocess_middlehigh.cpp:1873
namespace f4m_140e71130 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x258];
    Object3* m258; // +0x258
    void* m260; // +0x260
};

struct Object3
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x7c];
    unsigned char m88; // +0x88
};


void* MiddleHighUtil_ClearAnimationInfo(void*);

bool AIProcess_SetAnimationGraphManager(Object* apArg1, Object4* apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8->m258;
        if (apArg1->m8->m258 != 0)
        {
            void* value = apArg1->m8->m258;
            _InterlockedIncrement((long*)&apArg1->m8->m258->m8);
            value2 = (Object3*)value;
        }
        if ((void*)apArg2->m0 != (void*)apArg1->m8->m258)
        {
            void* value6 = apArg2->m0;
            Object2* value7 = apArg1->m8;
            Object3* value8 = apArg1->m8->m258;
            if (apArg2->m0 != 0)
            {
                void* value3 = apArg1->m8;
                void* value4 = apArg2->m0;
                void* value5 = apArg1->m8->m258;
                _InterlockedIncrement((long*)&apArg2->m0->m8);
                value6 = value4;
                value7 = (Object2*)value3;
                value8 = (Object3*)value5;
            }
            value7->m258 = (Object3*)value6;
            if (value8 != 0)
            {
                long result = _InterlockedExchangeAdd((long*)&value8->m8, -1);
                if ((result - 1) == 0)
                {
                    value8->vf0(1);
                }
            }
        }
        if (apArg2->m0 != 0)
        {
            apArg1->m8->m260 = &apArg2->m0->m88;
        }
        else
        {
            if (value2 == 0)
            {
                return true;
            }
            apArg1->m8->m260 = 0;
            MiddleHighUtil_ClearAnimationInfo(apArg1->m8);
        }
        if (value2 != 0)
        {
            if (_InterlockedDecrement((long*)&value2->m8) == 0)
            {
                value2->vf0(1);
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140e71130

// @f4 0x140e71240
// AIProcess::ClearDefaultAndWeaponAnimationSubGraphs   aiprocess_middlehigh.cpp:1901
namespace f4m_140e71250 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* pMiddleHigh;
};

struct Object2
{
    uint8_t pad0[0x2b8];
    Object3* subgraphs;
    uint8_t pad2c0[0x10];
    int flags0;
    uint8_t pad2d4[0x4];
    void* ptr0;
    uint8_t pad2e0[0x8];
    int count0;
    uint8_t pad2ec[0x4];
    int flags1;
    uint8_t pad2f4[0x4];
    void* ptr1;
    uint8_t pad300[0x8];
    int count1;
    uint8_t pad30c[0x4];
    int flags2;
    uint8_t pad314[0x4];
    void* ptr2;
    uint8_t pad320[0x8];
    int count2;
    uint8_t pad32c[0x4];
    int flags3;
    uint8_t pad334[0x4];
    void* ptr3;
    uint8_t pad340[0x8];
    int count3;
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

struct Object4
{
    int flags;
    uint8_t pad4[0x4];
    void* ptr;
    uint8_t pad10[0x8];
    int count;
};

extern "C" void BGSAnimationSystemUtils_ReleaseSubGraph(void*, void*, int);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);

static inline void ReleaseArray(Object4* arr)
{
    void* p;
    if ((arr->flags & 0x80000000) != 0)
    {
        p = (uint8_t*)arr + 8;
    }
    else
    {
        p = arr->ptr;
    }
    if (p != 0)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(arr);
        arr->count = 0;
    }
}

void AIProcess_ClearDefaultAndWeaponAnimationSubGraphs(Object* apArg1, void* arActor)
{
    Object* self = apArg1;
    void* actor = arActor;
    Object2* data = self->pMiddleHigh;
    if (data != 0)
    {
        BGSAnimationSystemUtils_ReleaseSubGraph(actor, data->subgraphs, 0);
        data = self->pMiddleHigh;
        BGSAnimationSystemUtils_ReleaseSubGraph(actor, (uint8_t*)data->subgraphs + 0x40, 0);
        data = self->pMiddleHigh;
        ReleaseArray((Object4*)((uint8_t*)data + 0x2d0));
        data = self->pMiddleHigh;
        ReleaseArray((Object4*)((uint8_t*)data + 0x2f0));
        data = self->pMiddleHigh;
        ReleaseArray((Object4*)((uint8_t*)data + 0x310));
        data = self->pMiddleHigh;
        ReleaseArray((Object4*)((uint8_t*)data + 0x330));
    }
}
}   // namespace f4m_140e71250

// @f4 0x140e71380
// AIProcess::AddSubGraphIdleManagerRoot   aiprocess_middlehigh.cpp:1928
namespace f4m_140e71390 {
// addr: 0x140e71390
// src: public symbols, PC_PDB_2019 0x140e71390 (AIProcess::AddSubGraphIdleManagerRoot)

struct BSFixedString_140e71390
{
    void* pData;
};

struct SubgraphIdentifier_140e71390
{
    uint64_t ulIdentifier;
};

struct SubGraphIdleRootData_140e71390
{
    BSFixedString_140e71390 root;             // 00
    SubgraphIdentifier_140e71390 identifier;  // 08
    uint8_t count;                            // 10
};

struct SubGraphIdleRootArray_140e71390 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    SubGraphIdleRootData_140e71390* items() { return static_cast<SubGraphIdleRootData_140e71390*>(data); }
    SubGraphIdleRootData_140e71390& operator[](uint32_t i) { return items()[i]; }
};

// SubGraphIdleRootData identifier comparison
bool CompareSubGraphIdleRootDataByID_f(SubGraphIdleRootData_140e71390* apData, const SubgraphIdentifier_140e71390& arIdentifier);

// BSTArray<SubGraphIdleRootData>::Add(identifier, root, forFirst)
uint32_t BSTArray_Add(SubGraphIdleRootArray_140e71390* apArray, const SubgraphIdentifier_140e71390& arIdentifier, const BSFixedString_140e71390& arBehaviorRoot, bool abForFirst);

struct MiddleHighProcessData_140e71390
{
    __forceinline uint32_t FindSubGraphIdleRoot(const SubgraphIdentifier_140e71390& arIdentifier)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t n = SubGraphIdleRoots.size;
        for (uint32_t i = 0; i < n && index == 0xFFFFFFFF; i++) {
            if (CompareSubGraphIdleRootDataByID_f(&SubGraphIdleRoots[i], arIdentifier))
                index = i;
        }
        return index;
    }

    uint8_t unk000[0x268];
    SubGraphIdleRootArray_140e71390 SubGraphIdleRoots;  // 268
};

struct AIProcess_140e71390
{
    bool AIProcess_AddSubGraphIdleManagerRoot(const BSFixedString_140e71390& arBehaviorRoot, bool abForFirst, const SubgraphIdentifier_140e71390& arIdentifier);

    void* pMiddleLow;                              // 00
    MiddleHighProcessData_140e71390* pMiddleHigh;  // 08
};

// AIProcess::AddSubGraphIdleManagerRoot
bool AIProcess_140e71390::AIProcess_AddSubGraphIdleManagerRoot(const BSFixedString_140e71390& arBehaviorRoot, bool abForFirst, const SubgraphIdentifier_140e71390& arIdentifier)
{
    MiddleHighProcessData_140e71390* pMH = pMiddleHigh;
    if (pMH) {
        uint32_t index = pMH->FindSubGraphIdleRoot(arIdentifier);
        if (index == 0xFFFFFFFF)
            index = BSTArray_Add(&pMH->SubGraphIdleRoots, arIdentifier, arBehaviorRoot, abForFirst);
        if (index < pMiddleHigh->SubGraphIdleRoots.size) {
            pMiddleHigh->SubGraphIdleRoots[index].count++;
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_140e71390

// @f4 0x140e71480
// AIProcess::ActivateSubGraphIdleManagerRoot   aiprocess_middlehigh.cpp:1949
namespace f4m_140e71490 {
// src: PC_PDB_2019 0x140e71490
struct Actor;
struct SubgraphIdentifier { unsigned __int64 ulIdentifier; };

struct IdleRootData {
    char pad[0x11];
    unsigned char count;
    char pad2[6];
};

struct SubgraphData {
    char pad0[0x268];
    IdleRootData* m_pData;
    char pad1[8];
    unsigned int m_uiCount;
};

extern "C" bool CompareSubGraphIdleRootDataByID_f(IdleRootData* p, SubgraphIdentifier const& id);
extern "C" void AIProcess_SetupSubgraphData(void* p, Actor const& a, SubgraphIdentifier const& i);

class AIProcess {
public:
    void* pMiddleLow;
    void* pMiddleHigh;
    bool ActivateSubGraphIdleManagerRoot(Actor const& arActor, SubgraphIdentifier const& arIdentifier);
};

bool AIProcess::ActivateSubGraphIdleManagerRoot(Actor const& arActor, SubgraphIdentifier const& arIdentifier)
{
    SubgraphData* pData = (SubgraphData*)pMiddleHigh;
    bool result = false;
    if (0 != pData)
    {
        unsigned int count = (&pData->m_uiCount)[0];
        uint32_t index;
        index = 0xffffffff;
        unsigned int i = 0;
        while (i < count && index == 0xffffffff)
        {
            IdleRootData* __restrict base = (&pData->m_pData)[0];
            IdleRootData* __restrict entry = &base[i];
            if (CompareSubGraphIdleRootDataByID_f(entry, arIdentifier))
                index = i;
            ++i;
        }
        if (index < (&pData->m_uiCount)[0])
        {
            unsigned __int64 offset = 24 * (unsigned __int64)index;
            IdleRootData* base = pData->m_pData;
            auto t1 = (char*)base;
            IdleRootData* __restrict entry = (IdleRootData*)(t1 + offset);
            if (!(&entry->count)[0])
                AIProcess_SetupSubgraphData(this, arActor, arIdentifier);
            auto t2 = (SubgraphData*)pMiddleHigh;
            ++(t2)->m_pData[index].count;
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140e71490

// @f4 0x140e717e0
// AIProcess::ClearActiveButUnusedSubGraphIdleManagerRoot   aiprocess_middlehigh.cpp:2324
namespace f4m_140e717f0 {
struct SubGraphIdleRootVtbl {
  void (*OnRemove)(void*, uint32_t);
  void (*OnShift)(void*, uint32_t, uint32_t);
  void (*OnCleanup)(void*);
};

struct SubGraphIdleRootData {
  SubGraphIdleRootVtbl* vtbl;
  uint64_t manager;
  uint64_t root;
  uint32_t flags;
  uint32_t state;
};

struct SubGraphIdleRootArray {
  SubGraphIdleRootData* data;
  uint32_t capacity;
  uint32_t size;
};

struct IdleRootPredicate {
  bool operator()(const SubGraphIdleRootData& item) const {
    return item.manager == 0 && item.root == 0 && (item.flags & 1) != 0;
  }
};

void BSTArray_ConditionalRemove(SubGraphIdleRootArray* arr, const IdleRootPredicate& pred, bool ordered)
{
  uint32_t i = 0;
  while (i < arr->size) {
    SubGraphIdleRootData& cur = arr->data[i];
    if (pred(cur)) {
      if (cur.vtbl) {
        switch (cur.state) {
        case 0:
          cur.vtbl->OnRemove(&cur, 0);
          break;
        case 1:
          cur.vtbl->OnRemove(&cur, 1);
          cur.vtbl->OnCleanup(&cur);
          break;
        case 2:
          cur.vtbl->OnShift(&cur, i, arr->size);
          cur.vtbl->OnRemove(&cur, 2);
          break;
        case 3:
          cur.vtbl->OnCleanup(&cur);
          cur.vtbl->OnShift(&cur, i, arr->capacity);
          break;
        default:
          cur.vtbl->OnRemove(&cur, cur.state);
          break;
        }
      }
      uint32_t last = arr->size - 1;
      if (ordered) {
        if (i < last) {
          memmove(&arr->data[i], &arr->data[i + 1], (size_t)(last - i) * sizeof(SubGraphIdleRootData));
          for (uint32_t j = i; j < last; ++j) {
            if (arr->data[j].vtbl) {
              arr->data[j].vtbl->OnShift(&arr->data[j], j, last);
            }
          }
        }
      } else {
        if (i < last) {
          arr->data[i] = arr->data[last];
          if (arr->data[i].vtbl) {
            arr->data[i].vtbl->OnShift(&arr->data[i], i, last);
          }
        }
      }
      memset(&arr->data[last], 0, sizeof(SubGraphIdleRootData));
      arr->size = last;
    } else {
      ++i;
    }
  }
}

struct MiddleLowProcess {
  uint8_t pad[0x268];
  SubGraphIdleRootArray idleRoots;
};

struct AIProcessHolder {
  uint8_t pad[8];
  MiddleLowProcess* middleLow;
};

void AIProcess_ClearActiveButUnusedSubGraphIdleManagerRoot(AIProcessHolder* self)
{
  MiddleLowProcess* middleLow = self->middleLow;
  if (middleLow) {
    BSTArray_ConditionalRemove(&middleLow->idleRoots, IdleRootPredicate(), true);
  }
}
}   // namespace f4m_140e717f0

// @f4 0x140e71810
// AIProcess::GetSubGraphIdleManagerRoots   aiprocess_middlehigh.cpp:2005
namespace f4m_140e71820 {
// src: PC_PDB_2019 0x140e71820 (Game/AI/AIProcess_MiddleHigh.cpp)
// AIProcess::GetSubGraphIdleManagerRoots: collects (remapped) the idle manager roots of the active sub graphs for the
// first or third person, newest first; returns whether any was found.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRHS) throw();
    ~BSFixedString() throw();

    void* pData;
};

namespace BehaviorNameRemappingSingleton
{
    bool GetRemappedBehaviorName(BSFixedString& arName) throw();
}

class AIProcess;

struct BSTObjectArenaScrapAlloc
{
};

// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>, reduced)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena
{
    friend class AIProcess;

    void* Reserve() throw();
};

// src: PC_PDB_2019 (sub graph data of MiddleHighProcessData, reduced: 0x18 bytes)
struct SubGraphData
{
    void* pGraph;                      // +0x00
    BSFixedString IdleManagerRoot;     // +0x08
    unsigned char ucActiveCount;       // +0x10
    bool bUnk11;                       // +0x11
    bool bFirstPerson;                 // +0x12
};

// BSTArray<SubGraphData>
struct SubGraphArray140e71820 : BSTArrayHeapAllocator, BSTArrayBase
{
    SubGraphData& operator[](unsigned int i) { return ((SubGraphData*)data)[i]; }
};

// src: PC_PDB_2019 (MiddleHighProcessData, reduced)
struct MiddleHighProcessData
{
    char unk000[0x268];
    SubGraphArray140e71820 SubGraphA;   // +0x268
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    bool GetSubGraphIdleManagerRoots(bool abForFirst,
                                     BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arBehaviorRootA) const
        throw();

    void* pMiddleLow;                    // +0x00
    MiddleHighProcessData* pMiddleHigh;  // +0x08
};

bool AIProcess::GetSubGraphIdleManagerRoots(bool abForFirst,
                                            BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arBehaviorRootA)
    const throw()
{
    bool bFound = false;
    if (pMiddleHigh)
    {
        for (int i = pMiddleHigh->SubGraphA.size - 1; i >= 0; --i)
        {
            if (pMiddleHigh->SubGraphA[i].bFirstPerson == abForFirst && pMiddleHigh->SubGraphA[i].ucActiveCount > 0)
            {
                BSFixedString idleRootName(pMiddleHigh->SubGraphA[i].IdleManagerRoot);
                BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);
                new (arBehaviorRootA.Reserve()) BSFixedString(idleRootName);
                bFound = true;
            }
        }
    }
    return bFound;
}
}   // namespace f4m_140e71820

// @f4 0x140e71fd0
// AIProcess::ApplyLoadedButToBeReplacedRootData   aiprocess_middlehigh.cpp:2122
namespace f4m_140e71fe0 {
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase() throw();
    ~BSTObjectArenaScrapAllocBase() throw();
    void *pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void *Allocate(unsigned auiSize) const throw();
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page *next;
    };
    struct iterator {
        T *cur;
        Page *page;
        iterator(const iterator &o) : cur(o.cur), page(o.page) {}
        iterator(T *c, Page *p) : cur(c), page(p) {}
        bool operator!=(const iterator &o) const { return cur != o.cur; }
        T &operator*() const { return *cur; }
        void operator++() {
            ++cur;
            if (cur >= page->items + N) {
                page = page->next;
                if (page)
                    cur = page->items;
            }
        }
    };

    BSTObjectArena() : head(0), tailNext(&head), tail(0), freePages(0), pEnd(0), pBegin(0), size(0) {}
    ~BSTObjectArena() { Clear(true); }
    void Clear(bool) throw();

    T *EndCursor() const {
        T *e = pEnd;
        if (tail && e >= tail->items + N) {
            Page *n = tail->next;
            if (n)
                e = n->items;
        }
        return e;
    }
    iterator end() const { return iterator(EndCursor(), 0); }
    iterator begin() const { return pBegin == pEnd ? iterator(EndCursor(), 0) : iterator(head ? pBegin : 0, head); }
    __forceinline void Push(const T &arValue) {
        if (!tail || pEnd == tail->items + N) {
            Page *p = freePages;
            if (p)
                freePages = p->next;
            else
                p = static_cast<Page *>(this->Allocate(sizeof(Page)));
            if (p) {
                p->next = 0;
                *tailNext = p;
                tailNext = &p->next;
                tail = p;
            } else {
                tail = 0;
            }
            pEnd = reinterpret_cast<T *>(tail);
            if (!pBegin)
                pBegin = pEnd;
        }
        T *slot = pEnd++;
        ++size;
        new (slot) T(arValue);
    }

    Page *head;
    Page **tailNext;
    Page *tail;
    Page *freePages;
    T *pEnd;
    T *pBegin;
    unsigned size;
};

struct SubGraphData {
    unsigned char animationData[0x50];
    unsigned type;
    unsigned char attachmentData[0x1c];
    SubGraphData(const SubGraphData &) throw();
};
struct SubgraphIdentifier {
    unsigned __int64 value;
    SubgraphIdentifier(unsigned __int64) throw();
};
struct SubgraphHandle;
template <class T>
struct SubgraphArray {
    unsigned capacity;
    union {
        T *heap;
        unsigned __int64 local[2];
    };
    unsigned size;
    T *data() { return capacity & 0x80000000u ? reinterpret_cast<T*>(local) : heap; }
};
typedef BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32> SubgraphArena;
struct MiddleHighProcessData {
    char processState[0x2b8];
    SubgraphArray<SubgraphHandle> *subGraphHandles;
    char arrayState[0x10];
    SubgraphArray<SubgraphIdentifier> currentDefaultSubGraphID, requestedDefaultSubGraphID, currentWeaponSubGraphID, requestedWeaponSubGraphID;
};
class Actor;
class BSAnimationGraphManager;
extern void BGSAnimationSystemUtils_SwapSubGraphContainers(void *, void *) throw();
extern bool BGSAnimationSystemUtils_RequestAnimationSubGraph(const Actor &, const BSAnimationGraphManager &, const SubgraphArena &, const int &, SubgraphArray<SubgraphHandle> &) throw();
extern bool BSTArray_CopyTo(void *, void *) throw();
extern bool BSTArray_SetSize(void *, unsigned) throw();
class AIProcess {
    void *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
public:
    bool ApplyLoadedButToBeReplacedRootData(const Actor &, const BSAnimationGraphManager &, const SubgraphArena &);
};
// src: PC_PDB_2019 0x140e71fe0
bool AIProcess::ApplyLoadedButToBeReplacedRootData(const Actor &arActor, const BSAnimationGraphManager &arAnimationGraphManagerC,
                                                   const SubgraphArena &arSavedLoadedButToBeReplacedSubgraphDataA) {
    if (pMiddleHigh && arSavedLoadedButToBeReplacedSubgraphDataA.size) {
        SubgraphArena savedActiveButReleasedMTSubgraphDataA;
        SubgraphArena savedActiveButReleasedWeaponSubgraphDataA;
        for (const auto &entry : arSavedLoadedButToBeReplacedSubgraphDataA) {
            switch (entry.type) {
                case 0: savedActiveButReleasedMTSubgraphDataA.Push(entry); break;
                case 1: savedActiveButReleasedWeaponSubgraphDataA.Push(entry); break;
            }
        }
        if (savedActiveButReleasedMTSubgraphDataA.size && pMiddleHigh->subGraphHandles[0].size) {
            BGSAnimationSystemUtils_SwapSubGraphContainers(&pMiddleHigh->subGraphHandles[1], &pMiddleHigh->subGraphHandles[0]);
            if (BGSAnimationSystemUtils_RequestAnimationSubGraph(arActor, arAnimationGraphManagerC, savedActiveButReleasedMTSubgraphDataA, 0, pMiddleHigh->subGraphHandles[0])) {
                BSTArray_CopyTo(&pMiddleHigh->currentDefaultSubGraphID, &pMiddleHigh->requestedDefaultSubGraphID);
                BSTArray_SetSize(&pMiddleHigh->currentDefaultSubGraphID, pMiddleHigh->subGraphHandles[0].size);
                for (unsigned i = 0; i < pMiddleHigh->currentDefaultSubGraphID.size; ++i)
                    pMiddleHigh->currentDefaultSubGraphID.data()[i] = SubgraphIdentifier(0);
            } else {
                BGSAnimationSystemUtils_SwapSubGraphContainers(&pMiddleHigh->subGraphHandles[1], &pMiddleHigh->subGraphHandles[0]);
            }
        }
        if (savedActiveButReleasedWeaponSubgraphDataA.size && pMiddleHigh->subGraphHandles[2].size) {
            BGSAnimationSystemUtils_SwapSubGraphContainers(&pMiddleHigh->subGraphHandles[3], &pMiddleHigh->subGraphHandles[2]);
            if (BGSAnimationSystemUtils_RequestAnimationSubGraph(arActor, arAnimationGraphManagerC, savedActiveButReleasedWeaponSubgraphDataA, 0, pMiddleHigh->subGraphHandles[2])) {
                BSTArray_CopyTo(&pMiddleHigh->currentWeaponSubGraphID, &pMiddleHigh->requestedWeaponSubGraphID);
                BSTArray_SetSize(&pMiddleHigh->currentWeaponSubGraphID, pMiddleHigh->subGraphHandles[2].size);
                for (unsigned i = 0; i < pMiddleHigh->currentDefaultSubGraphID.size; ++i)
                    pMiddleHigh->currentWeaponSubGraphID.data()[i] = SubgraphIdentifier(0);
            } else {
                BGSAnimationSystemUtils_SwapSubGraphContainers(&pMiddleHigh->subGraphHandles[3], &pMiddleHigh->subGraphHandles[2]);
            }
        }
    }
    return false;
}
}   // namespace f4m_140e71fe0

// @f4 0x140e72490
// AIProcess::SetupSubgraphData   aiprocess_middlehigh.cpp:2176
namespace f4m_140e724a0 {
struct RefCounted_140e724a0 {
    virtual void unk00(uint32_t freeMemory);
    uint32_t refCount;
};

struct Holder_140e724a0 {
    uint8_t unk000[0x350];
    RefCounted_140e724a0* attached;
};

struct Owner_140e724a0 {
    uint8_t unk00[8];
    Holder_140e724a0* holder;
};

bool AnimationStanceDataSingleton_GetStanceDataForSubgraph(RefCounted_140e724a0** source, RefCounted_140e724a0** out);
void AIProcess_GenerateStanceData(Owner_140e724a0* owner, void* arg);

void AIProcess_SetupSubgraphData(Owner_140e724a0* owner, void* arg, RefCounted_140e724a0** source)
{
    Holder_140e724a0* holder = owner->holder;
    if (holder == 0)
        return;

    RefCounted_140e724a0* saved = 0;
    RefCounted_140e724a0* original = holder->attached;
    if (original != 0)
        _InterlockedIncrement(reinterpret_cast<long*>(&original->refCount));

    if (*source != 0 && AnimationStanceDataSingleton_GetStanceDataForSubgraph(source, &saved))
    {
        Holder_140e724a0* current = owner->holder;
        RefCounted_140e724a0* previous = current->attached;
        RefCounted_140e724a0* incoming = saved;
        if (incoming != previous)
        {
            if (incoming != 0)
                _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
            current->attached = incoming;
            if (previous != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0)
                previous->unk00(1);
        }
    }
    else
    {
        Holder_140e724a0* current = owner->holder;
        RefCounted_140e724a0* previous = current->attached;
        if (previous != 0)
        {
            current->attached = 0;
            if (_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0)
                previous->unk00(1);
        }
    }

    if (original != owner->holder->attached)
        AIProcess_GenerateStanceData(owner, arg);

    if (original != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&original->refCount)) == 0)
        original->unk00(1);

    RefCounted_140e724a0* local = saved;
    if (local != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&local->refCount)) == 0)
        local->unk00(1);
}
}   // namespace f4m_140e724a0

// @f4 0x140e72810
// AIProcess::GetStanceData   aiprocess_middlehigh.cpp:2234
namespace f4m_140e72820 {
// src: RTTI
class IAnimationStanceData
{
public:
    virtual ~IAnimationStanceData() throw();

    long refCount;  // src: Intrusive reference count used by stance data owners.
};

// src: PC_PDB_2019 0x140e72820
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* ptr) throw()
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }

    template <class T>
    static void Release(T* ptr) throw()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

// src: PC_PDB_2019 0x140e72820
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pPtr(nullptr) {}

    BSTSmartPointer(const BSTSmartPointer& other) throw()
    {
        T* ptr = other.pPtr;
        pPtr = ptr;
        RefCount::Acquire(ptr);
    }

    ~BSTSmartPointer() throw()
    {
        RefCount::Release(pPtr);
    }

    BSTSmartPointer& operator=(BSTSmartPointer&& other) throw()
    {
        if (pPtr != other.pPtr)
        {
            T* previous = pPtr;
            pPtr = other.pPtr;
            other.pPtr = previous;
        }
        return *this;
    }

    operator bool() const throw() { return pPtr != nullptr; }

private:
    T* pPtr;
};

class MiddleLowProcessData;

// src: PC_PDB_2019 0x140e72820
struct MiddleHighProcessData
{
    std::aligned_storage<0x350, 8>::type precedingProcessData;  // src: Opaque layout before the stance data member.
    BSTSmartPointer<IAnimationStanceData> spStanceData;  // src: Stance data retrieved by AIProcess.
};

// src: PC_PDB_2019 0x140e72820
class AIProcess
{
public:
    bool GetStanceData(BSTSmartPointer<IAnimationStanceData>& arspStanceData) const throw();

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e72820
bool AIProcess::GetStanceData(BSTSmartPointer<IAnimationStanceData>& arspStanceData) const throw()
{
    arspStanceData = pMiddleHigh
        ? BSTSmartPointer<IAnimationStanceData>(pMiddleHigh->spStanceData)
        : BSTSmartPointer<IAnimationStanceData>();
    return static_cast<bool>(arspStanceData);
}
}   // namespace f4m_140e72820

// @f4 0x140e728e0
// AIProcess::GetNodeLocationData   aiprocess_middlehigh.cpp:2243
namespace f4m_140e728f0 {
struct Entry_140e728f0
{
    uint32_t key;
    uint32_t field04;
    uint64_t field08;
    int64_t field10;
    uint64_t field18;
    uint64_t field20;
};

struct Inner_140e728f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk50;
    uint64_t unk48;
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
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    Entry_140e728f0* elements;
    uint64_t unk360;
    uint32_t count;
};

struct Container_140e728f0
{
    uint64_t pad0;
    Inner_140e728f0* inner;
    uint64_t unk00;
    uint32_t* AIProcess_GetNodeLocationData(uint32_t key);
};

uint32_t* Container_140e728f0::AIProcess_GetNodeLocationData(uint32_t key)
{
    uint32_t* result = 0;
    Inner_140e728f0* inner = this->inner;
    if (inner != 0)
    {
        uint32_t count = inner->count;
        uint32_t found = UINT32_MAX;
        for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i)
        {
            if (key == inner->elements[i].key)
                found = i;
        }
        if (found < count)
            result = &inner->elements[found].field04;
    }
    return result;
}
}   // namespace f4m_140e728f0

// @f4 0x140e72970
// AIProcess::GetStanceHeight   aiprocess_middlehigh.cpp:2264
namespace f4m_140e72980 {
// src: reasoned name — reads a paired response value from a per-form response table.
struct ResponseKey {
    uint8_t category;
    uint8_t subCategory;
};

struct ResponseRecord {
    uint32_t key;
    uint32_t weight;
};

struct ResponseBlock {
    ResponseRecord records[110]; // paired response records, 0x370 bytes
    float values[2];
};

struct ResponseTableHolder {
    void* unk00;
    ResponseBlock* block;
};

float GetCombatResponseValue(ResponseTableHolder* self, const ResponseKey* key)
{
    ResponseBlock* block = self->block;
    if (block) {
        const size_t index = (size_t)key->category * 2 + (size_t)key->subCategory;
        return block->values[index];
    }
    return 0.0f;
}
}   // namespace f4m_140e72980

// @f4 0x140e72a40
// AIProcess::ForceWeaponDrawnSheathed   aiprocess_middlehigh.cpp:2341
namespace f4m_140e72a50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void* vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void* vf145();
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void* vf45(unsigned char);
};

extern unsigned char FixedStrings_strLightOn[];
extern unsigned char FixedStrings_strNifRound[];
void* BipedAnim_GetBipedObjectEquipIndex(void*, void*, unsigned int);
void* ActorUtils_GetWeaponBoneName(void*, int);
void* AIProcess_GetCurrentAmmo(Object*, int);
int AIProcess_GetCurrentAmmoCount(Object*, int);
Object5* BSUtilities_GetObjectByName(void*, void*, unsigned char, bool);

void AIProcess_ForceWeaponDrawnSheathed(Object* apArg1, Object3* apArg2, Object2* apArg3)
{
    int weaponEquipIndex;
    void* weaponBoneName;
    Object5* weaponNode;
    Object4* rootNode;
    Object5* result2;
    bool value;

    if (apArg1->m8 != 0)
    {
        BipedAnim_GetBipedObjectEquipIndex(&weaponEquipIndex, apArg3, 0);
        weaponBoneName = ActorUtils_GetWeaponBoneName(apArg3->vf145(), weaponEquipIndex);
        if (apArg2->m0 != 0)
        {
            weaponNode = BSUtilities_GetObjectByName(apArg2->m0->m8, weaponBoneName, 1, true);
        }
        else
        {
            weaponNode = 0;
        }
        rootNode = apArg2->m0;
        if (rootNode == 0)
        {
            rootNode = (Object4*)apArg3->vf140();
        }
        else
        {
            rootNode = (Object4*)rootNode->m8;
            if (rootNode == 0)
            {
                rootNode = (Object4*)apArg3->vf140();
            }
        }
        if (weaponNode != 0 && rootNode != 0)
        {
            result2 = BSUtilities_GetObjectByName(rootNode, FixedStrings_strNifRound, 1, true);
            if (result2 != 0)
            {
                if (AIProcess_GetCurrentAmmo(apArg1, weaponEquipIndex) == 0 || AIProcess_GetCurrentAmmoCount(apArg1, weaponEquipIndex) == 0)
                {
                    value = true;
                }
                else
                {
                    value = false;
                }
                result2->vf45(value);
            }
            result2 = BSUtilities_GetObjectByName(rootNode, FixedStrings_strLightOn, 1, true);
            if (result2 != 0)
            {
                result2->vf45(1);
            }
        }
    }
}
}   // namespace f4m_140e72a50

// @f4 0x140e72bc0
// AIProcess::SetRunOncePackage   aiprocess_middlehigh.cpp:2439
namespace f4m_140e72bd0 {
uint64_t TESPackage_ComputeInitialTarget(uint64_t, uint64_t);
uint64_t ActorPackage_InitFromPackage(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t AIProcess_ClearMovementStopped(uint64_t);
uint64_t AIProcess_ClearRunOncePackage(uint64_t, uint64_t);
uint64_t AIProcess_ClearTarget(uint64_t);

void AIProcess_SetRunOncePackage(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 == 0)) {
        if (!(arg2 != 0)) {
            const uint64_t callResult1 = AIProcess_ClearRunOncePackage(arg1, arg3);
            const uint64_t callResult2 = AIProcess_ClearTarget(arg1);
            const uint64_t callResult3 = AIProcess_ClearMovementStopped(arg1);
            return;
        }
        const uint64_t callResult1 = TESPackage_ComputeInitialTarget(arg2, arg3);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t callResult2 = ActorPackage_InitFromPackage((value3 + 0x60), arg2, callResult1, arg3);
        const uint64_t callResult3 = AIProcess_ClearMovementStopped(arg1);
        return;
    }
    return;
}
}   // namespace f4m_140e72bd0

// @f4 0x140e72d40
// AIProcess::GetCharController   aiprocess_middlehigh.cpp:2507
namespace f4m_140e72d50 {
// The part's value at +0x3e0.  src: reasoned name
struct Part {
    char unknown000[0x3e0];
    void* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* AIProcess_GetCharController() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetCharController() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e72d50

// @f4 0x140e72d60
// AIProcess::SetCharController   aiprocess_middlehigh.cpp:2536
namespace f4m_140e72d70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x3e0];
    Object5* m3e0; // +0x3e0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1(Object3*, void*);
    int m8; // +0x8
};



void AIProcess_SetCharController(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m8 != 0 && (void*)apArg1->m8->m3e0 != (void*)apArg2->m0)
    {
        void* value4 = apArg2->m0;
        Object2* value5 = apArg1->m8;
        Object5* value6 = apArg1->m8->m3e0;
        if (apArg2->m0 != 0)
        {
            void* value = apArg1->m8;
            void* value2 = apArg1->m8->m3e0;
            void* value3 = apArg2->m0;
            _InterlockedIncrement((long*)&apArg2->m0->m8);
            value4 = value3;
            value5 = (Object2*)value;
            value6 = (Object5*)value2;
        }
        value5->m3e0 = (Object5*)value4;
        if (value6 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value6->m8);
            if (count0 == 0)
            {
                value6->vf1(apArg2, value5);
            }
        }
    }
    if (apArg2->m0 != 0)
    {
        Object4* value8 = apArg2->m0;
        if (_InterlockedDecrement((long*)&apArg2->m0->m8) == 0)
        {
            value8->vf1();
        }
    }
}
}   // namespace f4m_140e72d70

// @f4 0x140e72dd0
// AIProcess::SetRagdollPenetrationUtil   aiprocess_middlehigh.cpp:2527
namespace f4m_140e72de0 {
struct RefCounted_140e72de0
{
    virtual void unk00(int flags) = 0;

    long refCount;              
};

struct Owner
{
    uint64_t unk00;
    void* unk08;
};

struct Container_140e72de0
{
    char unk000[0x3e8];
    RefCounted_140e72de0* item;           
};

void AIProcess_SetRagdollPenetrationUtil(Owner* owner, RefCounted_140e72de0** source)
{
    Container_140e72de0* container = (Container_140e72de0*)owner->unk08;
    if (container == 0)
        return;

    RefCounted_140e72de0* incoming = *source;
    RefCounted_140e72de0* previous = container->item;
    if (incoming == previous)
        return;

    if (incoming != 0)
        _InterlockedIncrement(&incoming->refCount);

    container->item = incoming;

    if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
        previous->unk00(1);
}
}   // namespace f4m_140e72de0

// @f4 0x140e73c00
// AIProcess::KnockParalyze   aiprocess_middlehigh.cpp:3877
namespace f4m_140e73c10 {
class AIProcess;
class BSAnimationGraphManager;
class BSFixedString;
class NiAVObject;
class TESBoundObject;
class TESObjectCELL;
class bhkWorld;
class hknpBSWorld;
struct MiddleLowProcessData;
struct MiddleHighProcessData;

enum SIT_SLEEP_STATE {
    kNotSittingOrSleeping
}; // src: reasoned name

enum KNOCK_STATE {
    kKnockNormal,
    kKnockOut = 3,
    kKnockQueued = 6
}; // src: reasoned name

// src: modding community
enum COL_LAYER {
    kLayerBiped = 8
};

namespace bhkUtilFunctions {
namespace AttachCollisionObjectsMassMode {
enum Enum {
    kRestoreMass = 1
}; // src: reasoned name
}
void SetLayerAndGroup(NiAVObject* object, COL_LAYER layer, unsigned int group);
void AttachCollisionObjects(NiAVObject* object, AttachCollisionObjectsMassMode::Enum massMode);
}

// src: PC_PDB_2019 0x140d961b0
class CFilter {
public:
    unsigned short GetGroup() const { return group; }

private:
    unsigned short layerAndFlags;
    unsigned short group;
};

// src: RTTI
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

private:
    long refCount;
};

// src: RTTI
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    void Reset() {
        T* object = pointer;
        if (object) {
            object->DecRef();
        }
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: RTTI
namespace RagdollSystemUtils {
struct SetPhysicsWorldFunctor {
    bhkWorld* world;
    bool defer;
};
struct AddRagdollToWorldFunctor { bool added; };
struct UpdateRagdollConstraints { bool updated; };
struct RemoveAttachmentsFromWorldFunctor { bool removed; };
struct RestoreOriginalMassInRagdollFunctor { bool restored; };
}

class BSAnimationGraphManager : public BSIntrusiveRefCounted {
public:
    template <class Functor>
    void ForEachAnimationGraph(Functor& functor);
};

// src: RTTI
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& event);
    virtual bool GetGraphVariableImpl(const BSFixedString& name, int& value) const;
    virtual bool GetGraphVariableImpl(const BSFixedString& name, float& value) const;
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& manager) const;

    template <class Functor>
    void ForEachAnimationGraph(Functor& functor) {
        BSTSmartPointer<BSAnimationGraphManager> manager;
        if (GetAnimationGraphManagerImpl(manager)) {
            manager->ForEachAnimationGraph(functor);
        }
        manager.Reset();
    }
};

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: reasoned names from event source registration and notification
template <class Event>
class BSTEventSource {
    template <class Item>
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    SinkArray<BSTEventSink<Event>*> sinks;
    SinkArray<BSTEventSink<Event>*> pendingRegisters;
    SinkArray<BSTEventSink<Event>*> pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
struct BGSActorCellEvent;

// src: RTTI
class TESForm {
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void Save();
    virtual void LoadHeader();
    virtual void Sort();
    virtual void CreateDuplicateForm();
    virtual bool AddChange(int changeFlags);

private:
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class BSHandleRefObject : public BSIntrusiveRefCounted {};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: modding community
class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<BGSActorCellEvent> {
public:
    virtual NiAVObject* Get3D() const;

    TESObjectCELL* parentCell;
    TESBoundObject* objectReference;
    NiPoint3 angle;
    NiPoint3 location;
    void* loadedData;
    void* extraList;
    void* inventoryList;
    void* activationData;
    void* referenceLighting;
    void* referenceAnimation;
};

// src: RTTI
class MagicTarget {
public:
    virtual ~MagicTarget();

    void* deferredEffects;
    unsigned char flags;
};

// src: RTTI
class ActorState {
public:
    virtual ~ActorState();
    virtual unsigned short DoGetMoveMode() const;
    virtual unsigned short DoGetMoveModeBits() const;
    virtual bool DoSetMoveMode(unsigned short mode);
    virtual bool DoSetMoveModeBits(unsigned short mode);
    virtual bool DoClearMoveModeBits(unsigned short mode);
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetMovementHeading() const;
    virtual void DoGetPathingLocation() const;
    virtual bool DoGetCurrentMaxSpeeds() const;
    virtual float DoGetMovementHeight() const;
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual bool DoMakeDefaultMovementParameters() const;
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetFlightAngleGain() const;
    virtual bool DoCanRotate() const;
    virtual void DoGetFaceTargetSource() const;
    virtual bool DoShouldDecelerateToStop() const;
    virtual void DoGetMaxAngles() const;
    virtual void DoGetDirectionVector() const;
    virtual void DoGetDirectionAngles() const;
    virtual void DoGetRotation() const;
    virtual void DoGetTransform() const;
    virtual void DoGetCCRotation() const;
    virtual void DoGetCCTransform() const;
    virtual float DoGetMinSpeed() const;
    virtual float DoGetMaxSpeed() const;
    virtual void DoGetMaxRotationSpeed() const;
    virtual void DoGetCurrentWalkRunPercent() const;
    virtual bool SetWeaponMagicDrawn(bool drawn);
    virtual bool SetSneaking(bool sneaking);
    virtual bool SetInIronSightsImpl(bool inSights);
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE state);
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;

    KNOCK_STATE GetKnockState() const { return static_cast<KNOCK_STATE>(knockState); }
    void SetKnockState(KNOCK_STATE state) { knockState = static_cast<unsigned int>(state); }

private:
    unsigned int movementAndLifeState : 21;
    unsigned int knockState : 4;
    unsigned int combatState : 7;
    unsigned int additionalState;
};

struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};
namespace PerkValueEvents {
struct PerkValueChangedEvent;
struct PerkEntryUpdatedEvent;
}
struct MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;

// src: PC_PDB_2019 0x140e73c10
class Actor :
    public TESObjectREFR,
    public MagicTarget,
    public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>,
    public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>,
    public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>,
    public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor,
    public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent> {
public:
    void StopInteractingQuick(bool stopAnimation, bool clearInteraction, bool force);
    void InterruptCast(bool refund);
    CFilter GetCollisionFilter() const;
    NiAVObject* GetRoot3D() const;

    bool CanRagdoll() const { return canRagdoll; } // src: reasoned name

private:
    unsigned int actorFlags : 31;
    unsigned int canRagdoll : 1;
};

// src: PC_PDB_2019 0x140e73c10
class AIProcess {
public:
    void KnockParalyze(Actor& arActor);

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x1403b49a0
class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

// src: reasoned names for the scene and simulation data owned by the physics world
class bhkWorld {
public:
    hknpBSWorld* GetWorld() const { return world; }

private:
    virtual ~bhkWorld();

    void* scene;
    void* collisionFilter;
    void* stepListeners;
    void* contactListeners;
    void* bodyListeners;
    void* worldOriginData;
    void* worldGravityData;
    void* systems;
    void* constraints;
    void* collisionObjects;
    void* worldSignals;
    hknpBSWorld* world;
};

struct KnockParalyzeEquippedItem;

extern "C" {
void AIProcess_ForEachEquippedItem(AIProcess* process, unsigned char equipIndex, const KnockParalyzeEquippedItem& callback);
bool IAnimationGraphManagerHolder_SetGraphVariable(IAnimationGraphManagerHolder* holder, const BSFixedString& variable, int value);
void DoKnockAction_f(Actor& actor);
void hknpBSWorld_markForWrite(hknpBSWorld* world);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
void hknpBSWorld_unmarkForRead(hknpBSWorld* world);
extern const BSFixedString FixedStrings_strGetUpType;
}

extern "C" __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks; // Physics command deferral flag.

// src: reasoned name for the scoped Havok access mode
class PhysicsWorldLock {
public:
    enum Mode {
        kRead,
        kWrite,
        kDeferred
    };

    explicit PhysicsWorldLock(bhkWorld* wrapper, Mode access) : mode(access) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (wrapper) {
                world = wrapper->GetWorld();
                if (world) {
                    hknpBSWorld_markForWrite(world);
                }
            } else {
                world = nullptr;
            }
        } else {
            mode = kDeferred;
            world = nullptr;
        }
    }

    void Unlock() {
        if (world) {
            if (mode == kRead) {
                hknpBSWorld_unmarkForRead(world);
            } else {
                hknpBSWorld_unmarkForWrite(world);
            }
        }
    }

private:
    hknpBSWorld* world;
    Mode mode;
};

// src: reasoned name for the equipped-item visitor's reference capture
struct KnockParalyzeEquippedItemState {
    bool alreadyProcessed;
};

struct KnockParalyzeEquippedItem {
    bool* alreadyProcessed;
};

// src: PC_PDB_2019 0x140e73c10
void AIProcess::KnockParalyze(Actor& arActor) {
    const KNOCK_STATE knockState = arActor.GetKnockState();
    if (pMiddleHigh && arActor.CanRagdoll() &&
        (knockState == kKnockNormal || knockState == kKnockQueued)) {
        if (arActor.DoGetSitSleepState() != kNotSittingOrSleeping) {
            arActor.StopInteractingQuick(true, true, false);
        }
        arActor.InterruptCast(false);

        KnockParalyzeEquippedItemState itemState = {};
        const KnockParalyzeEquippedItem visitEquippedItem = {&itemState.alreadyProcessed};
        AIProcess_ForEachEquippedItem(this, 43, visitEquippedItem);
        arActor.AddChange(4);

        bhkWorld* world = arActor.parentCell ? arActor.parentCell->GetHavokWorld() : nullptr;
        RagdollSystemUtils::SetPhysicsWorldFunctor setWorldFunc = {world, false};
        arActor.ForEachAnimationGraph(setWorldFunc);
        arActor.SetKnockState(kKnockOut);

        PhysicsWorldLock lock(world, PhysicsWorldLock::kWrite);
        const unsigned int group = arActor.GetCollisionFilter().GetGroup();
        bhkUtilFunctions::SetLayerAndGroup(arActor.TESObjectREFR::Get3D(), kLayerBiped, group);

        RagdollSystemUtils::AddRagdollToWorldFunctor addRagdollFunc = {false};
        arActor.ForEachAnimationGraph(addRagdollFunc);
        RagdollSystemUtils::UpdateRagdollConstraints updateRagdollConstraintsFunc = {false};
        arActor.ForEachAnimationGraph(updateRagdollConstraintsFunc);
        RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor removeAttachmentsFunc = {false};
        arActor.ForEachAnimationGraph(removeAttachmentsFunc);
        RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor restoreOriginalMassInRagdollFunc = {false};
        arActor.ForEachAnimationGraph(restoreOriginalMassInRagdollFunc);

        bhkUtilFunctions::AttachCollisionObjects(arActor.GetRoot3D(),
                                                bhkUtilFunctions::AttachCollisionObjectsMassMode::kRestoreMass);
        IAnimationGraphManagerHolder_SetGraphVariable(&arActor, FixedStrings_strGetUpType, 1);
        DoKnockAction_f(arActor);
        lock.Unlock();
    }
}
}   // namespace f4m_140e73c10

// @f4 0x140e73f30
// AIProcess::KnockExplosion   aiprocess_middlehigh.cpp:3938
namespace f4m_140e73f40 {
struct Point_140e73f40
{
    float x;
    float y;
    float z;
};

extern void* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueActorKnockExplosion(void* manager, void* a, float x, float y, float z, float w);

struct Object_140e73f40
{
    void AIProcess_KnockExplosion(void* a, const Point_140e73f40* point, float w);

    void* unk00;
    void* unk08; // 0x08
};

void Object_140e73f40::AIProcess_KnockExplosion(void* a, const Point_140e73f40* point, float w)
{
    if (unk08)
    {
        TaskQueueInterface_QueueActorKnockExplosion(TaskQueueInterface_pInstance, a, point->x, point->y, point->z, w);
    }
}
}   // namespace f4m_140e73f40

// @f4 0x140e74700
// AIProcess::GetUpFromKnock   aiprocess_middlehigh.cpp:4188
namespace f4m_140e74710 {
extern "C" void BSAnimationGraphManager_ForEachAnimationGraph(void* self, void* out);
extern "C" void DoGetUp(void* self, uint8_t flag);

struct RefCounted_140e74710 {
    void* vtable;
    volatile long refCount;
};

extern "C" void AIProcess_GetUpFromKnock(void* self, uint8_t* obj)
{
    void** vtbl = *reinterpret_cast<void***>(obj + 0x48);
    void* result;
    uint8_t flag;
    flag = 0;
    result = nullptr;
    typedef bool (*Fn)(void*, void**);
    bool ok = reinterpret_cast<Fn>(vtbl[4])(obj + 0x48, &result);
    if (ok) {
        BSAnimationGraphManager_ForEachAnimationGraph(result, &flag);
    }
    void* ptr = result;
    if (ptr != nullptr) {
        RefCounted_140e74710* rc = reinterpret_cast<RefCounted_140e74710*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** v = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }
    DoGetUp(obj, flag);
}
}   // namespace f4m_140e74710

// @f4 0x140e75390
// AIProcess::GetOccupiedFurniture   aiprocess_middlehigh.cpp:4722
namespace f4m_140e753a0 {
// A 32-bit handle with a copy constructor.
struct Handle {
    uint32_t value;

    Handle(const Handle& other) : value(other.value) {}
};

extern const Handle BSUntypedPointerHandle_hNull;  // the empty handle

struct Owner {
    uint64_t unk00;
    char* linked;

    Handle AIProcess_GetOccupiedFurniture() const;
};

// AIProcess_GetOccupiedFurniture: the handle at +0x3a8 of the linked object, or the empty handle when nothing is linked.  src: reasoned name (placeholder kept)
Handle Owner::AIProcess_GetOccupiedFurniture() const
{
    const Handle* source = linked ? (const Handle*)(linked + 0x3a8) : &BSUntypedPointerHandle_hNull;
    return *source;
}
}   // namespace f4m_140e753a0

// @f4 0x140e768e0
// AIProcess::UpdateSleepTimer   aiprocess_middlehigh.cpp:9752
namespace f4m_140e768f0 {
// Seconds since the last update.
extern float DAT_145b5b6d0;

// The first part of the actor.
class ActorFirstPart {
public:
    virtual ~ActorFirstPart();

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
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
};

// The state part of the actor; only the function that gives the current state is used here.
class ActorStatePart {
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
    virtual int32_t GetState();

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
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint32_t unk438;
    uint32_t unk43C_0 : 8;
    uint32_t waiting : 1;
    uint32_t unk43C_9 : 8;
    uint32_t finished : 1;
};

struct Actor : ActorFirstPart, ActorStatePart {};

// What holds the countdown.
struct CountdownOwner {
    uint64_t unk00;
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
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    float remaining;
};

// Counts a timer down while the actor is in state 7.
struct CountdownTask {
    void AIProcess_UpdateSleepTimer(Actor* actor);

    uint64_t unk00;
    CountdownOwner* owner;
};

// While the actor is in state 7, takes the elapsed time off the owner's timer; when it runs out, clears the
// actor's waiting flag and sets its finished flag.
void CountdownTask::AIProcess_UpdateSleepTimer(Actor* actor)
{
    if (owner && actor->GetState() == 7) {
        if (owner->remaining > 0.0f) {
            owner->remaining -= DAT_145b5b6d0;
            if (owner->remaining <= 0.0f) {
                actor->waiting = 0;
                actor->finished = 1;
            }
        }
    }
}
}   // namespace f4m_140e768f0

// @f4 0x140e76ef0
// AIProcess::CalculateDynamicLightValue   aiprocess_middlehigh.cpp:5409
namespace f4m_140e76f00 {
void AIProcess_ForEachEquippedItem_2(void* object, char id, void* arguments);

// Asks the object for value 0x2b, written through a pointer chain to a float.
float AIProcess_CalculateDynamicLightValue(void* object)
{
    float   result = 0.0f;
    float*  out = &result;
    float** arguments = &out;
    AIProcess_ForEachEquippedItem_2(object, 0x2b, &arguments);
    return result;
}
}   // namespace f4m_140e76f00

// @f4 0x140e77510
// AIProcess::ClearCurrentDataforProcess   aiprocess_middlehigh.cpp:5519
namespace f4m_140e77520 {
// Resets an actor's movement/package state: clears the queued entries and
// owned lists, releases the current owners and, when an actor is given and
// the state data exists, restarts its processing.

extern int DAT_1438cce00;
extern int BSUntypedPointerHandle_hNull;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);

static inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

struct Owner_140e33e70;
Owner_140e33e70* ReleaseOwner(Owner_140e33e70* owner, unsigned int flags);

struct SharedData {
    ~SharedData() { ExtraDataList_dtor(); }
    void ExtraDataList_dtor();
    long refCount;
    static void operator delete(void* memory) { HeapFree(memory); }
};

struct QueuedEntry {
    ~QueuedEntry()
    {
        if (shared && _InterlockedDecrement(&shared->refCount) == 0)
            delete shared;
    }
    static void operator delete(void* memory) { HeapFree(memory); }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    SharedData* shared;                     // +0x18
};

struct EntryNode {
    void BSSimpleList_dtor();
    static void operator delete(void* memory) { HeapFree(memory); }
    QueuedEntry* item;
    EntryNode* next;
};

struct EntryList {
    bool IsEmpty() const { return !head.next && !head.item; }
    void Remove(QueuedEntry* entry)
    {
        EntryNode* first = head.next;
        if (!first && !head.item)
            return;
        EntryNode* node = &head;
        EntryNode* prev = &head;
        while (node) {
            if (node->item == entry) {
                if (node == &head) {
                    if (first) {
                        head.next = first->next;
                        head.item = first->item;
                        first->next = 0;
                        first->BSSimpleList_dtor();
                        HeapFree(first);
                    } else {
                        head.item = 0;
                    }
                } else {
                    prev->next = node->next;
                    node->next = 0;
                    node->BSSimpleList_dtor();
                    HeapFree(node);
                }
                return;
            }
            prev = node;
            node = node->next;
        }
    }
    void BSSimpleList_Remove(Owner_140e33e70** owner, uint64_t a3, uint64_t a4);
    EntryNode head;
};

struct OwnedNode {
    ~OwnedNode() { BSSimpleList_RemoveAll(0, 0); }
    void BSSimpleList_RemoveAll(uint64_t a2, uint64_t a3);
    static void operator delete(void* memory) { HeapFree(memory); }
    uint64_t unk00;
    OwnedNode* next;                        // +0x08
};

struct OwnedList {
    void Clear()
    {
        while (head) {
            OwnedNode* next = head->next;
            head->next = 0;
            delete head;
            head = next;
        }
        count = 0;
    }
    uint64_t count;
    OwnedNode* head;                        // +0x08
};

struct MoveData {
    uint64_t unk000[21];
    OwnedList owned;                        // +0xa8
    uint32_t unk0B8[187];
    int32_t unk3A4;                         // +0x3a4
    uint64_t unk3A8;
    uint64_t unk3B0;                        // +0x3b0
    uint64_t unk3B8[3];
    uint64_t unk3D0;                        // +0x3d0
    uint64_t unk3D8[23];
    uint32_t unk490;
    uint16_t unk494;                        // +0x494
    uint16_t unk496;
    uint32_t unk498;
    uint8_t unk49C;                         // +0x49c
    uint8_t unk49D[6];
    uint8_t unk4A3;                         // +0x4a3
    uint8_t unk4A4;                         // +0x4a4
    uint8_t unk4A5[6];
    uint8_t unk4AB;                         // +0x4ab
};

struct OwnerRef {
    void Release()
    {
        if (ptr) {
            ReleaseOwner(ptr, 1);
            ptr = 0;
        }
    }
    Owner_140e33e70* ptr;
};

struct StateFlags {
    void Clear(uint32_t mask) { bits &= ~mask; }
    uint32_t bits;
};

class ActorState {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
    virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual int V24();
    StateFlags flags;                       // +0x08
};

struct Actor {
    bool Actor_IsInActiveCombat();
    void Actor_ClearLookAtTarget();
    uint64_t unk000[37];
    ActorState state;                       // +0x128
};

struct MoveController {
    void AIProcess_ClearCurrentDataforProcess(Actor* actor);

    void AIProcess_StopCurrentIdle(Actor* actor, uint64_t a3, bool a4);
    void AIProcess_SetCurrentActionComplete(uint64_t a2);
    void AIProcess_ClearTarget();
    void AIProcess_ClearMovementStopped();
    void AIProcess_SetPackageIdleDone(uint64_t a2);
    void AIProcess_SetTargetActivated(uint64_t a2);
    void MiddleHighUtil_ClearReservation(MoveData* data);
    void AIProcess_ClearFurniture(Actor* actor, int type);
    void AIProcess_ClearProcedureHeadTrackTarget(Actor* actor, bool a3);

    uint64_t unk000;
    MoveData* data;                         // +0x08
    uint64_t unk010[11];
    EntryList entries;                      // +0x68
    OwnedList owned;                        // +0x78
    OwnerRef owner;                         // +0x88
    Owner_140e33e70* pendingOwner;          // +0x90
    uint64_t unk098[5];
    int32_t unkC0;                          // +0xc0
};

void MoveController::AIProcess_ClearCurrentDataforProcess(Actor* actor)
{
    if (data) {
        data->unk494 = 2;
        if (actor && data && data->unk4AB) {
            AIProcess_StopCurrentIdle(actor, 0, true);
            if (data)
                data->unk4AB = 0;
        }
        AIProcess_SetCurrentActionComplete(0);
        AIProcess_ClearTarget();
        AIProcess_ClearMovementStopped();
        AIProcess_SetPackageIdleDone(0);
        data->unk3D0 = 0;
        if (owner.ptr)
            ReleaseOwner(owner.ptr, 1);
        owner.ptr = 0;
        data->unk49C = 0;
        EntryNode* list = &entries.head;
        while (list->next || list->item) {
            QueuedEntry* entry = list->item;
            if (entry) {
                SharedData* shared = entry->shared;
                if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
                    shared->ExtraDataList_dtor();
                    HeapFree(shared);
                }
                HeapFree(entry);
                EntryNode* first = list->next;
                if (first || list->item) {
                    EntryNode* node = &entries.head;
                    EntryNode* prev = &entries.head;
                    while (node) {
                        if (node->item == entry) {
                            if (node == list) {
                                if (first) {
                                    list->next = first->next;
                                    list->item = first->item;
                                    first->next = 0;
                                    first->BSSimpleList_dtor();
                                    HeapFree(first);
                                } else {
                                    list->item = 0;
                                }
                            } else {
                                prev->next = node->next;
                                node->next = 0;
                                node->BSSimpleList_dtor();
                                HeapFree(node);
                            }
                            break;
                        }
                        prev = node;
                        node = node->next;
                    }
                }
            }
        }
        data->unk3B0 = 0;
        data->unk4A3 = 0;
        data->unk4A4 = 0;
        OwnedList* dataOwned = &data->owned;
        while (dataOwned->head) {
            OwnedNode* next = dataOwned->head->next;
            dataOwned->head->next = 0;
            OwnedNode* dead = dataOwned->head;
            if (dead) {
                dead->BSSimpleList_RemoveAll(0, 0);
                HeapFree(dead);
            }
            dataOwned->head = next;
        }
        dataOwned->count = 0;
        while (owned.head) {
            OwnedNode* next = owned.head->next;
            owned.head->next = 0;
            OwnedNode* dead = owned.head;
            if (dead) {
                dead->BSSimpleList_RemoveAll(0, 0);
                HeapFree(dead);
            }
            owned.head = next;
        }
        owned.count = 0;
        unkC0 = BSUntypedPointerHandle_hNull;
        if (actor && !actor->Actor_IsInActiveCombat()) {
            MiddleHighUtil_ClearReservation(data);
            actor->Actor_ClearLookAtTarget();
            ActorState* state = &actor->state;
            state->flags.Clear(0x40000000);
            if (state->V24() == 0) {
                const int& value = data ? data->unk3A4 : BSUntypedPointerHandle_hNull;
                if (value != 0)
                    AIProcess_ClearFurniture(actor, 9);
            }
        }
        AIProcess_ClearProcedureHeadTrackTarget(actor, true);
    } else {
        AIProcess_SetCurrentActionComplete(0);
        AIProcess_SetPackageIdleDone(0);
        AIProcess_SetTargetActivated(0);
        AIProcess_ClearTarget();
        unkC0 = 0;
        owner.Release();
        if (pendingOwner) {
            entries.BSSimpleList_Remove(&pendingOwner, 0, 0);
            if (pendingOwner)
                ReleaseOwner(pendingOwner, 1);
            pendingOwner = 0;
        }
        EntryNode* list = &entries.head;
        while (list->next || list->item) {
            QueuedEntry* entry = list->item;
            if (entry) {
                SharedData* shared = entry->shared;
                if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
                    shared->ExtraDataList_dtor();
                    HeapFree(shared);
                }
                HeapFree(entry);
                EntryNode* first = list->next;
                if (first || list->item) {
                    EntryNode* node = &entries.head;
                    EntryNode* prev = &entries.head;
                    while (node) {
                        if (node->item == entry) {
                            if (node == list) {
                                if (first) {
                                    list->next = first->next;
                                    list->item = first->item;
                                    first->next = 0;
                                    first->BSSimpleList_dtor();
                                    HeapFree(first);
                                } else {
                                    list->item = 0;
                                }
                            } else {
                                prev->next = node->next;
                                node->next = 0;
                                node->BSSimpleList_dtor();
                                HeapFree(node);
                            }
                            break;
                        }
                        prev = node;
                        node = node->next;
                    }
                }
            }
        }
        while (owned.head) {
            OwnedNode* next = owned.head->next;
            owned.head->next = 0;
            OwnedNode* dead = owned.head;
            if (dead) {
                dead->BSSimpleList_RemoveAll(0, 0);
                HeapFree(dead);
            }
            owned.head = next;
        }
        owned.count = 0;
    }
}
}   // namespace f4m_140e77520

// @f4 0x140e77b90
// AIProcess::SetCommandingActor   aiprocess_middlehigh.cpp:5601
namespace f4m_140e77ba0 {
class Actor;
class TESObjectREFR;

extern unsigned BSUntypedPointerHandle_hNull;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();
};
class AIProcess;
class ActiveEffect;
class Actor : public TESObjectREFR {
public:
  char refData[0x300 - 0x30];
  AIProcess *currentProcess;
  char actorData[0x43c - 0x308];
  unsigned uiFlags;
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
struct CommandedActorData {
  ActorHandle hActor;
  ActiveEffect *pEffect;
  CommandedActorData(ActiveEffect *apEffect) : pEffect(apEffect) {}
};
struct MiddleHighProcessData {
  char data[0x3b8];
  ActorHandle hCommandingActor;
};
struct SaveLoadManager {
  char saveLoadState[0x360];
  unsigned iGlobalFlags;
  bool GetFlag(unsigned bit) const { return ((iGlobalFlags >> bit) & 1) != 0; }
};
extern SaveLoadManager *pSaveLoadGame;
extern BSSpinLock DAT_145ac79b0;
class AIProcess {
public:
  void *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  void SetCommandingActor(ActorHandle ahCommandingActor, Actor *apProcessOwner, ActiveEffect *apCommandEffect);
private:
  void RemoveCommandedActor(CommandedActorData &arCommandedActorData) throw();
  void AddCommandedActor(CommandedActorData &arCommandedActorData, Actor *apProcessOwner) throw();
};
// src: PC_PDB_2019 0x140e77ba0
void AIProcess::SetCommandingActor(ActorHandle ahCommandingActor, Actor *apProcessOwner, ActiveEffect *apCommandEffect) {
  if (pMiddleHigh) {
    BSAutoLock<BSSpinLock> lock(DAT_145ac79b0);
    if (pMiddleHigh->hCommandingActor.iBits != ahCommandingActor.iBits || pSaveLoadGame->GetFlag(1)) {
      CommandedActorData cad(apCommandEffect);
      cad.hActor = apProcessOwner ? ActorHandle(apProcessOwner->GetHandle()) : *reinterpret_cast<const ActorHandle *>(&BSUntypedPointerHandle_hNull);
      NiPointer<Actor> spoldCommander;
      ActorManager::GetSmartPointer(pMiddleHigh->hCommandingActor, spoldCommander);
      if (spoldCommander && spoldCommander->currentProcess)
        spoldCommander->currentProcess->RemoveCommandedActor(cad);
      if (ahCommandingActor.iBits != BSUntypedPointerHandle_hNull)
        apProcessOwner->uiFlags |= 0x10000;
      else
        apProcessOwner->uiFlags &= ~0x10000;
      pMiddleHigh->hCommandingActor = ahCommandingActor;
      NiPointer<Actor> spnewCommander;
      ActorManager::GetSmartPointer(ahCommandingActor, spnewCommander);
      if (spnewCommander && spnewCommander->currentProcess)
        spnewCommander->currentProcess->AddCommandedActor(cad, spnewCommander);
    }
  }
}
}   // namespace f4m_140e77ba0

// @f4 0x140e77d80
// AIProcess::InvalidateCommandedActorEffect   aiprocess_middlehigh.cpp:5725
namespace f4m_140e77d90 {
// addr: 0x140e77d90

// src: PC_PDB_2019 0x140e77d90
// src: public symbol name, PC_PDB_2019 0x140e77d90 AIProcess::InvalidateCommandedActorEffect

class ActiveEffect;

// One commanded-actor entry: the actor that is commanded and the effect that commands it.
// src: PC_PDB_2019 (element size 0x10, the effect pointer at +8)
struct CommandedActorData_140e77d90 {
    uint32_t hActor;
    uint32_t uiUnused;
    ActiveEffect* pEffect;
};

class CommandedActorDataArray_140e77d90 {
public:
    typedef CommandedActorData_140e77d90* iterator;
    CommandedActorData_140e77d90* data;
    uint32_t uiCapacity;
    uint32_t uiUnused;
    uint32_t size;
    bool empty() const { return size == 0; }
    iterator begin() { return empty() ? 0 : data; }
    iterator end() { return empty() ? 0 : data + size; }
};

class MiddleHighProcessData_140e77d90 {
public:
    unsigned char ucUnused[0x108];
    CommandedActorDataArray_140e77d90 CommandedActors;
};

class AIProcess_140e77d90 {
public:
    unsigned char ucUnused[8];
    MiddleHighProcessData_140e77d90* pMiddleHigh;
public:
    void AIProcess_InvalidateCommandedActorEffect(ActiveEffect* apCommandEffect);
};

extern BSSpinLock DAT_145ac79b0;

void AIProcess_140e77d90::AIProcess_InvalidateCommandedActorEffect(ActiveEffect* apCommandEffect)
{
    if (pMiddleHigh)
    {
        BSAutoLock<BSSpinLock> lock(DAT_145ac79b0);
        CommandedActorDataArray_140e77d90& rArray = pMiddleHigh->CommandedActors;
        CommandedActorDataArray_140e77d90::iterator it = rArray.begin();
        CommandedActorDataArray_140e77d90::iterator itEnd = rArray.end();
        for (; it != itEnd; ++it)
        {
            if (it->pEffect == apCommandEffect)
                it->pEffect = 0;
        }
    }
}
}   // namespace f4m_140e77d90

// @f4 0x140e78020
// AIProcess::ShouldCheckFlare   aiprocess_middlehigh.cpp:5830
namespace f4m_140e78030 {
// src: PC_PDB_2019 0x140e78030
class EffectSetting;
class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
};

namespace MagicSystem
{
    enum FlareType { kNone = 0 };
    FlareType CheckEffectFlares(const EffectSetting* apEffect);
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class T> class EffectArray_140e78030
{
public:
    T* begin() const { return size == 0 ? NULL : data; }
    T* end() const { return size == 0 ? NULL : data + size; }
    T* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

class ActiveEffectList
{
public:
    EffectArray_140e78030<BSTSmartPointer<ActiveEffect> > DataA; // +0x00
    unsigned char ucIterating;                                 // +0x18
};

struct MiddleHighProcessData
{
    char pad[0x48c];
    unsigned int uiFlareFlags;   // +0x48c
    char pad490[0xf];
    bool bFlaresDirty;           // +0x49f
};

class AIProcess
{
public:
    bool ShouldCheckFlare(ActiveEffectList* apList, MagicSystem::FlareType aeFlareType);
    void* pMiddleLow;                      // +0x00
    MiddleHighProcessData* pMiddleHigh;    // +0x08
};

bool AIProcess::ShouldCheckFlare(ActiveEffectList* apList, MagicSystem::FlareType aeFlareType)
{
    bool bResult = false;
    if (pMiddleHigh)
    {
        unsigned int uiFlags = pMiddleHigh->uiFlareFlags;
        if (pMiddleHigh->bFlaresDirty && apList)
        {
            ++apList->ucIterating;
            for (BSTSmartPointer<ActiveEffect>* it = apList->DataA.begin(), *last = apList->DataA.end(); it != last; ++it)
                uiFlags |= MagicSystem::CheckEffectFlares((*it)->QEffectSetting());
            --apList->ucIterating;
            pMiddleHigh->bFlaresDirty = false;
        }
        pMiddleHigh->uiFlareFlags = uiFlags;
        bResult = (aeFlareType & uiFlags) > 0;
    }
    return bResult;
}
}   // namespace f4m_140e78030

// @f4 0x140e78190
// AIProcess::CreateMuzzleFlash   aiprocess_middlehigh.cpp:9950
namespace f4m_140e781a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x250];
    int m250; // +0x250
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    uint8_t pad8[0x20];
    void* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x1c];
    void* m28; // +0x28
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void AIProcess_GetEquippedWeaponData(void*, int, void*);
void* MuzzleFlash_ctor(void*, void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AIProcess_CreateMuzzleFlash(void* apArg1, Object* apArg2, void* apArg3)
{
    Object2* tmp;
    int value = apArg2->m250;
    tmp = 0;
    AIProcess_GetEquippedWeaponData(apArg1, value, &tmp);
    void* value13 = 0;
    void* value14 = tmp;
    if (tmp != 0)
    {
        void* value9 = 0;
        Object4* value10 = (Object4*)tmp;
        if (tmp->m28 == 0)
        {
            Object3* value5 = (Object3*)tmp;
            if (DAT_1438cce00 != 2)
            {
                void* value3 = tmp;
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                value5 = (Object3*)value3;
            }
            void* result3 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x40, 0, 0);
            void* value8 = 0;
            if (result3 != 0)
            {
                void* result4 = MuzzleFlash_ctor(result3, apArg2, apArg3);
                value8 = result4;
            }
            value5->m28 = value8;
            value9 = value8;
            value10 = (Object4*)value5;
        }
        void* value11 = value10->m28;
        long count0 = _InterlockedDecrement((long*)&value10->m8);
        if (count0 == 0)
        {
            tmp->vf1();
        }
        value13 = value11;
        value14 = value10;
    }
    return value13;
}
}   // namespace f4m_140e781a0

// @f4 0x140e78290
// AIProcess::ClearMuzzleFlash   aiprocess_middlehigh.cpp:9962
namespace f4m_140e782a0 {
extern "C" {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
}

struct ResultObject_140e782a0
{
    virtual void unk00();
    virtual void unk08();
    long refCount;      
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
    void* allocation;   
};

bool AIProcess_GetEquippedWeaponData(void* source, void* context, void** out);
void MuzzleFlash_dtor(void* allocation);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

void AIProcess_ClearMuzzleFlash(void* source, void* context, void* extra)
{
    void* raw = 0;
    bool ok = AIProcess_GetEquippedWeaponData(source, context, &raw);
    ResultObject_140e782a0* result = (ResultObject_140e782a0*)raw;
    if (ok)
    {
        void* allocation = result->allocation;
        if (allocation)
        {
            MuzzleFlash_dtor(allocation);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, allocation, 0);
        }
        result->allocation = 0;
    }
    if (result && _InterlockedDecrement(&result->refCount) == 0)
        ((ResultObject_140e782a0*)raw)->unk08();
}
}   // namespace f4m_140e782a0

// @f4 0x140e78330
// AIProcess::ClearMuzzleFlashes   aiprocess_middlehigh.cpp:9973
namespace f4m_140e78340 {
extern "C" void AIProcess_ForEachEquippedItem(void* object, uint8_t count, void** items);

void AIProcess_ClearMuzzleFlashes(void* object)
{
    void* items[1];
    uint8_t data[1] = {};
    items[0] = data;
    AIProcess_ForEachEquippedItem(object, 0x2b, items);
}
}   // namespace f4m_140e78340

// @f4 0x140e783b0
// AIProcess::StoreNodes   aiprocess_middlehigh.cpp:5908
namespace f4m_140e783c0 {
class NiAVObject
{
};

class NiNode : public NiAVObject
{
};
class BGSBodyPart;
class MiddleHighProcessData;

namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_TORSO = 0,
    LIMB_HEAD1 = 1,
    LIMB_FACE_TARGET_SOURCE = 0x19
};
}

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM limb) const;
};

namespace ActorUtils
{
NiAVObject* GetBodyPart3D(const BGSBodyPartData* bodyPartData, NiAVObject& root, const BGSBodyPartDefs::LIMB_ENUM& limb, bool searchRoot);
}

// Stores each body part's damage root node into the process data (src: symbol map, `anonymous namespace'::DamageRootNodeSetter).
struct DamageRootNodeSetter
{
    MiddleHighProcessData* data;
    NiNode* root;
};

// BGSBodyPartData::ForEachPart<DamageRootNodeSetter> (the functor type lives in an anonymous namespace).
void BGSBodyPartData_ForEachPart(BGSBodyPartData* bodyPartData, DamageRootNodeSetter& setter);


class MiddleHighProcessData
{
public:
    char pad0[0x1f8];
    NiAVObject* headNode;               // 1f8
    NiAVObject* torsoNode;              // 200
    NiAVObject* faceTargetSourceNode;   // 208
};

class AIProcess
{
public:
    void StoreNodes(NiNode* root, BGSBodyPartData* bodyPartData);

    char pad0[0x8];
    MiddleHighProcessData* middleHigh;   // 08
};

// src: symbol map (?StoreNodes@AIProcess@@QEAAXPEAVNiNode@@PEAVBGSBodyPartData@@@Z)
void AIProcess::StoreNodes(NiNode* root, BGSBodyPartData* bodyPartData)
{
    if (middleHigh && root && bodyPartData)
    {
        DamageRootNodeSetter setter = { middleHigh, root };
        BGSBodyPartData_ForEachPart(bodyPartData, setter);
        middleHigh->headNode = ActorUtils::GetBodyPart3D(bodyPartData, *root, BGSBodyPartDefs::LIMB_HEAD1, true);
        middleHigh->torsoNode = ActorUtils::GetBodyPart3D(bodyPartData, *root, BGSBodyPartDefs::LIMB_TORSO, true);
        if (bodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_FACE_TARGET_SOURCE))
            middleHigh->faceTargetSourceNode = ActorUtils::GetBodyPart3D(bodyPartData, *root, BGSBodyPartDefs::LIMB_FACE_TARGET_SOURCE, false);
    }
}
}   // namespace f4m_140e783c0

// @f4 0x140e78570
// AIProcess::TryReserveProjectileClones   aiprocess_middlehigh.cpp:5966
namespace f4m_140e78580 {
extern "C" void AIProcess_ForEachEquippedItem_3(void* object, uint8_t count, void** items);

void AIProcess_TryReserveProjectileClones(void* object)
{
    void* items[1];
    uint8_t data[1] = {};
    items[0] = data;
    AIProcess_ForEachEquippedItem_3(object, 0x2b, items);
}
}   // namespace f4m_140e78580

// @f4 0x140e785c0
// AIProcess::GetArchetypeChangeType   aiprocess_middlehigh.cpp:3672
namespace f4m_140e785d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x499.  src: reasoned name
struct Part {
    char unknown000[0x499];
    bool flag;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    bool AIProcess_GetArchetypeChangeType() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_GetArchetypeChangeType() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e785d0

// @f4 0x140e78af0
// AIProcess::CheckCachedValueFlags   aiprocess_middlehigh.cpp:6113
namespace f4m_140e78b00 {
struct FlagObject {
    uint8_t pad0[0x2C];
    uint32_t flags; // 0x2C
};

struct VTable58 {
    void* unk0;
    float (*func8)(void* self, void* arg);
    float (*func10)(void* self, void* arg);
};

struct Obj58 {
    VTable58* vtbl;
};

struct Param2 {
    uint8_t pad0[0x58];
    Obj58 obj58;       // 0x58
    uint8_t pad60[0x100 - 0x60];
    void* ptr100;      // 0x100
};

struct ThisType {
    uint8_t pad0[0x8];
    void* ptr8;        // 0x08
    uint8_t pad10[0x58 - 0x10];
    FlagObject* flagObj; // 0x58
};

struct Singleton {
    uint8_t pad0[0xD8];
    void* fieldD8; // 0xD8
};

extern Singleton* BSTSingletonImplicit_QInstance();
extern bool ExtraDataList_GetGhost(void* arg);

// AIProcess_CheckCachedValueFlags
void AIProcess_CheckCachedValueFlags(ThisType* self, Param2* param) {
    if (self->ptr8 == 0) {
        return;
    }

    void* rbx = BSTSingletonImplicit_QInstance()->fieldD8;
    void* rdi = BSTSingletonImplicit_QInstance()->fieldD8;

    float first = param->obj58.vtbl->func8(&param->obj58, rbx);
    float second = param->obj58.vtbl->func10(&param->obj58, rdi);

    bool above = second > first;

    FlagObject* flagObj = self->flagObj;
    if (flagObj != 0) {
        if (above) {
            flagObj->flags |= 0x200000;
        } else {
            flagObj->flags &= ~0x200000u;
        }
    }

    bool result = ExtraDataList_GetGhost(param->ptr100);

    FlagObject* flagObj2 = self->flagObj;
    if (flagObj2 != 0) {
        if (result) {
            flagObj2->flags |= 0x100000;
        } else {
            flagObj2->flags &= ~0x100000u;
        }
    }
}
}   // namespace f4m_140e78b00

// @f4 0x140e78c60
// AIProcess::CloseEyesInstantly   aiprocess_middlehigh.cpp:1480
namespace f4m_140e78c70 {
class BSFaceGenNiNode
{
public:
    // Face node state flags at +0x17C.
    uint16_t& FaceFlags() { return *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(this) + 0x17C); }
};

class Actor
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
};

class AIProcess
{
public:
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& arActor);
    void CloseEyesInstantly(Actor& arActor);
};

// Puts the face animation into its dead state at once and marks the skinned face node.
// src: PC_PDB_2019 0x140e78c70
void AIProcess::CloseEyesInstantly(Actor& arActor)
{
    BSFaceGenAnimationData* pFaceData = GetFaceAnimationData(arActor);
    if (pFaceData)
        pFaceData->SetDead(true, true);
    BSFaceGenNiNode* pFaceNode = arActor.GetFaceNodeSkinned();
    if (pFaceNode)
        pFaceNode->FaceFlags() |= 0x100;
}
}   // namespace f4m_140e78c70

// @f4 0x140e78cf0
// AIProcess::GetCurrentEmotionalExpression   aiprocess_middlehigh.cpp:1507
namespace f4m_140e78d00 {
extern "C" void* AIProcess_GetFaceAnimationData();
extern "C" void* BSFaceGenAnimationData_GetEmotionalExpression(void* self);
extern "C" void BSFixedString_ctor(void* self, void* name);
extern "C" void atexit_f(void* self);
extern "C" uint32_t DAT_1458d4178;
extern "C" char DAT_1458d4170;
extern "C" char DAT_142c4bb83;
extern "C" char QEmptyString_2_destroy_empty;

extern "C" void* AIProcess_GetCurrentEmotionalExpression()
{
    void* result = AIProcess_GetFaceAnimationData();
    if (result != nullptr) {
        return BSFaceGenAnimationData_GetEmotionalExpression(result);
    }
    uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4178 = flags | 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }
    return &DAT_1458d4170;
}
}   // namespace f4m_140e78d00

// @f4 0x140e78dc0
// AIProcess::GetReactedToDeadBody   aiprocess_middlehigh.cpp:6124
namespace f4m_140e78dd0 {
class Actor;
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return value == other.value; }
private:
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    int Find(const T& value) const
    {
        int found = -1;
        for (uint32_t i = 0; i < size && found == -1; ++i) {
            if (static_cast<const T*>(data)[i] == value)
                found = i;
        }
        return found;
    }
};

struct MiddleLowProcessData;
struct MiddleHighProcessData
{
    char middleHighState[0x90];
    BSTArray<ActorHandle> reactedToDeadBodies;
};

class AIProcess
{
public:
    bool GetReactedToDeadBody(ActorHandle deadBody) const;
private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e78dd0
bool AIProcess::GetReactedToDeadBody(ActorHandle deadBody) const
{
    return pMiddleHigh && pMiddleHigh->reactedToDeadBodies.Find(deadBody) != -1;
}
}   // namespace f4m_140e78dd0

// @f4 0x140e78e30
// AIProcess::AddActorToDeadBodyArray   aiprocess_middlehigh.cpp:6130
namespace f4m_140e78e40 {
// src: reasoned name — an array of 32-bit values.
class IntArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: reasoned name — the owner of the array.
struct SomeObject
{
    uint8_t m_auGap00[0x90];
    IntArray m_kArray;  // 0x90
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[8];
    SomeObject* m_pField08;  // 0x08
};

// src: reasoned name — appends one value when the owner exists.
void AIProcess_AddActorToDeadBodyArray(Self* self, int32_t* value)
{
    SomeObject* object = self->m_pField08;
    if (!object)
        return;

    IntArray* array = &object->m_kArray;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, capacity, 4);
    if (index != (uint32_t)-1)
    {
        int32_t* slot = (int32_t*)((char*)array->data + (size_t)index * 4);
        if (slot)
            *slot = *value;
    }
}
}   // namespace f4m_140e78e40

// @f4 0x140e78f40
// AIProcess::ReleaseDefaultPoseBoundShape   aiprocess_middlehigh.cpp:9782
namespace f4m_140e78f50 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// A static hkRefPtr (one reference-counted Havok object pointer).
extern hkReferencedObject* DAT_145ac79b8;

// src: reasoned name (drops the static pointer's reference and clears it)
void ReleaseHavokReference_140e78f50()
{
    if (DAT_145ac79b8)
        DAT_145ac79b8->removeReference();
    DAT_145ac79b8 = 0;
}
}   // namespace f4m_140e78f50

// @f4 0x140e79130
// AIProcess::ClearClothExtraDataCache   aiprocess_middlehigh.cpp:10149
namespace f4m_140e79140 {
uint64_t AIProcess_AccessClothExtraDataCache();
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

void AIProcess_ClearClothExtraDataCache()
{
    const uint64_t callResult1 = AIProcess_AccessClothExtraDataCache();
    if (callResult1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1);
    if (value2 == 0) {
        return;
    }
    BSTArrayHeapAllocator_Deallocate(callResult1);
    *reinterpret_cast<uint32_t*>(callResult1 + 0x10) = 0;
    return;
}
}   // namespace f4m_140e79140

// @f4 0x140e79180
// AIProcess::SetWeaponIdleSound   aiprocess_middlehigh.cpp:10024
namespace f4m_140e79190 {
uint64_t AIProcess_GetEquippedWeaponData(uint64_t, uint64_t, uint64_t, uint64_t);
class DispatchInterface140e79190_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void AIProcess_SetWeaponIdleSound(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult231 = AIProcess_GetEquippedWeaponData(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1), arg4);
    const uint64_t value281 = outputValue1;
    if (!(static_cast<uint8_t>(callResult231) == 0)) {
        const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg3);
        *reinterpret_cast<uint64_t*>(value281 + 0x70) = value371;
    }
    if (!(value281 == 0)) {
        const uint32_t atomicValue491 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value281 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue491 != 0)) {
            const uint64_t value551 = outputValue1;
            const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value551);
            reinterpret_cast<DispatchInterface140e79190_3f*>(value551)->Invoke();
        }
    }
}
}   // namespace f4m_140e79190

// @f4 0x140e791d0
// AIProcess::GetWeaponIdleSound   aiprocess_middlehigh.cpp:10012
namespace f4m_140e791e0 {
// src: PC_PDB_2019 0x140e791e0
struct BGSEquipIndex
{
    uint32_t uiIndex;
};

struct BSSoundHandle
{
    uint32_t iSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

struct EquippedWeaponData
{
    virtual void Slot0();
    virtual void Release();
    int32_t refCount;
    uint8_t pad_0C[4];
    uint8_t pad_10[0x60];
    BSSoundHandle soundHandle;
};

class AIProcess
{
public:
    void GetWeaponIdleSound(BGSEquipIndex aEquipIndex, BSSoundHandle& arhResult) const;
};


extern bool AIProcess_GetEquippedWeaponData(const AIProcess* self, BGSEquipIndex aEquipIndex, EquippedWeaponData** ppData);
void AIProcess::GetWeaponIdleSound(BGSEquipIndex aEquipIndex, BSSoundHandle& arhResult) const
{
    struct { EquippedWeaponData* p; uint64_t pad; } holder;
    holder.p = NULL;
    if (AIProcess_GetEquippedWeaponData(this, aEquipIndex, &holder.p))
    {
        arhResult = holder.p->soundHandle;
    }
    else
    {
        arhResult.iSoundID = 0xffffffff;
        arhResult.bAssumeSuccess = false;
        arhResult.eState = 0;
    }
    if (holder.p && _InterlockedDecrement((long*)&holder.p->refCount) == 0)
    {
        holder.p->Release();
    }
}
}   // namespace f4m_140e791e0

// @f4 0x140e79230
// AIProcess::SetupFireSounds   aiprocess_middlehigh.cpp:10035
namespace f4m_140e79240 {
uint64_t AIProcess_GetEquippedWeaponData(uint64_t, uint32_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140e79240_55 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t EquippedWeaponData_SetupFireSounds(uint64_t, uint64_t, uint64_t);

uint64_t AIProcess_SetupFireSounds(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult381 = AIProcess_GetEquippedWeaponData(arg1, static_cast<uint32_t>(arg4), reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value431 = outputValue1;
    if (static_cast<uint8_t>(callResult381) == 0) {
        if (value431 == 0) {
            return callResult381;
        } else {
            const uint32_t atomicValue711 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value431)->value));
            if (atomicValue711 != 0) {
                return callResult381;
            } else {
                const uint64_t value771 = outputValue1;
                const uint64_t value821 = *reinterpret_cast<const uint64_t*>(value771);
                const uint64_t callResult851 = reinterpret_cast<DispatchInterface140e79240_55*>(value771)->Invoke();
                return callResult851;
            }
        }
    } else {
        const uint64_t callResult611 = EquippedWeaponData_SetupFireSounds(value431, arg2, arg3);
        if (value431 == 0) {
            return callResult611;
        } else {
            const uint32_t atomicValue711 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value431)->value));
            if (atomicValue711 != 0) {
                return callResult611;
            } else {
                const uint64_t value771 = outputValue1;
                const uint64_t value821 = *reinterpret_cast<const uint64_t*>(value771);
                const uint64_t callResult851 = reinterpret_cast<DispatchInterface140e79240_55*>(value771)->Invoke();
                return callResult851;
            }
        }
    }
}
}   // namespace f4m_140e79240

// @f4 0x140e792a0
// AIProcess::PlayFireSounds   aiprocess_middlehigh.cpp:10045
namespace f4m_140e792b0 {
// src: PC_PDB_2019 0x140e792b0 AIProcess::PlayFireSounds
class Actor;
class TESForm;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    volatile long refCount;
};
class BGSEquipIndex { public: uint32_t index; };
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data) throw();
    ~BGSObjectInstance() throw() { TBO_InstanceData* d = data; if (d) { if (_InterlockedDecrement(&d->refCount) == 0) delete d; } }
    TESForm* form;
    TBO_InstanceData* data;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT() throw() : BGSObjectInstance(0, 0) {}
};
class EquippedWeaponData {
public:
    virtual void Unknown0();
    virtual void DeleteThis() throw();
    volatile long refCount;
    void PlayFireSounds(const Actor& arFiringActor, const BGSObjectInstanceT<TESObjectWEAP>& aObject) throw();
};
class EquippedWeapon : public BGSObjectInstanceT<TESObjectWEAP> {
public:
    EquippedWeapon() throw() : a(0), idx(0xFFFFFFFF), data(0) {}
    ~EquippedWeapon() throw() { EquippedWeaponData* d = data; if (d) { if (_InterlockedDecrement(&d->refCount) == 0) d->DeleteThis(); } }
    void* a;
    uint32_t idx;
    EquippedWeaponData* data;
};
class AIProcess {
public:
    bool GetEquippedWeapon(BGSEquipIndex aEquipIndex, EquippedWeapon& arWeapon) const throw();
    void PlayFireSounds(const Actor& arFiringActor, BGSEquipIndex aEquipIndex) const throw();
};
void AIProcess::PlayFireSounds(const Actor& arFiringActor, BGSEquipIndex aEquipIndex) const throw()
{
    EquippedWeapon weapon;
    if (GetEquippedWeapon(aEquipIndex, weapon) && weapon.data) {
        weapon.data->PlayFireSounds(arFiringActor, weapon);
    }
}
}   // namespace f4m_140e792b0

// @f4 0x140e796d0
// AIProcess::HandleExtraArrow3DUpdate   aiprocess_middlehigh.cpp:6274
namespace f4m_140e796e0 {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
extern "C" void Actor_UpdateExtraArrows3D(void* self, int a);

struct Cls_140e796e0 {
    uint8_t unk00[8];
    void* unk08;
};

struct Cls_140e796e0_ctx {
    uint8_t unk00[0x480];
    unsigned long long unk480;
};

extern "C" void AIProcess_HandleExtraArrow3DUpdate(Cls_140e796e0* self, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    unsigned long long now = GetTickCount64();
    void* r8 = self->unk08;
    unsigned long long limit;
    if (r8 != nullptr) {
        limit = reinterpret_cast<Cls_140e796e0_ctx*>(r8)->unk480;
    } else {
        limit = 0xFFFFFFFFFFFFFFFFULL;
    }
    if (now >= limit) {
        Actor_UpdateExtraArrows3D(arg, 0);
        void* rcx = self->unk08;
        if (rcx != nullptr) {
            reinterpret_cast<Cls_140e796e0_ctx*>(rcx)->unk480 = now + 0x3e8ULL;
        }
    }
}
}   // namespace f4m_140e796e0

// @f4 0x140e79750
// AIProcess::GetPerkRank   aiprocess_middlehigh.cpp:6291
namespace f4m_140e79760 {
extern "C" void* DAT_142d10ec8;
extern "C" void Actor_ForEachPerk(void* self, void* visitor);

struct FindPerkInRanksVisitor_140e79760 {
    void* vtable;
    void* unk08;
    void* unk10;
};

extern "C" uint8_t AIProcess_GetPerkRank(void* self, void* a2, void* a3)
{
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8) != nullptr) {
        FindPerkInRanksVisitor_140e79760 visitor;
        visitor.vtable = &DAT_142d10ec8;
        visitor.unk08 = a3;
        visitor.unk10 = nullptr;
        Actor_ForEachPerk(a2, &visitor);
        void* result = visitor.unk10;
        if (result != nullptr) {
            return *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 8);
        }
    }
    return 0;
}
}   // namespace f4m_140e79760

// @f4 0x140e798f0
// AIProcess::RemovePerkEntry   aiprocess_middlehigh.cpp:6325
namespace f4m_140e79900 {
class Form
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual int32_t GetKind();  // 20

	uint64_t unk08;     // 08
	uint8_t  formType;  // 10
};

class FormArray
{
public:
	void BSTArray_Remove(uint32_t a_index, uint32_t a_count);  // remove range

	uint32_t IndexOf(Form* const& a_item) const
	{
		uint32_t index = static_cast<uint32_t>(-1);
		for (uint32_t i = 0; i < size && index == static_cast<uint32_t>(-1); ++i) {
			if (data[i] == a_item)
				index = i;
		}
		return index;
	}

	Form**   data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
	uint32_t size;      // 10
	uint32_t pad14;     // 14
};

struct FormStorage
{
	uint8_t    unk000[0x400];
	FormArray* arrays;  // 400
};

class FormRegistry
{
public:
	void AIProcess_RemovePerkEntry(Form* a_form);

	uint64_t     unk00;    // 00
	FormStorage* storage;  // 08
};

void FormRegistry::AIProcess_RemovePerkEntry(Form* a_form)
{
	if (storage && storage->arrays && a_form && a_form->GetKind() == 2 && a_form->formType < 0x9E) {
		FormArray& array = storage->arrays[a_form->formType];
		uint32_t index = array.IndexOf(a_form);
		if (index < array.size)
			array.BSTArray_Remove(index, 1);
	}
}
}   // namespace f4m_140e79900

// @f4 0x140e79a20
// AIProcess::ApplyPerksFromBase   aiprocess_middlehigh.cpp:6363
namespace f4m_140e79a30 {
uint64_t Actor_GetActorBase(uint64_t);
uint64_t BGSPerkRankArray_ForEachPerk(uint64_t, uint64_t);

extern unsigned char DAT_142d10ee8[];

void AIProcess_ApplyPerksFromBase(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = Actor_GetActorBase(arg2);
    if (callResult1 == 0) {
        return;
    }
    localState1.value2 = arg2;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142d10ee8);
    BGSPerkRankArray_ForEachPerk(callResult1 + 0x188, reinterpret_cast<uintptr_t>(&localState1));
    return;
}
}   // namespace f4m_140e79a30

// @f4 0x140e79b80
// AIProcess::AddDeferredKill   aiprocess_middlehigh.cpp:6426
namespace f4m_140e79b90 {
// A 4-byte value passed by value as the last argument of the action setup.
struct ActionValue140e79b90 {
    float value;

    ActionValue140e79b90(float initial) : value(initial) {}
};

// An event-name string handle: set up and released by out-of-line helpers.
struct Name140e79b90 {
    void BSFixedString_ctor_2();
    void BSFixedString_dtor();

    void* data;
};

extern const char DAT_142c4a270[];   // the BGSActionData vtable
extern const char DAT_142c4a2a8[];   // the TESActionData vtable

// Action data built on the stack: the ActionInput part is set up and torn down by out-of-line helpers.
struct ActionData140e79b90 {
    void ActionInput_ctor(uint32_t kind, void* subject, void* action, void* target, ActionValue140e79b90 value);
    void ActionInput_dtor();

    const void* vtable;
    char input08[0x28 - 0x08];
    Name140e79b90 animEvent;
    Name140e79b90 targetEvent;
    uint32_t unk38;
    __m128i unk40;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
};

void TESActionData_DoIt(ActionData140e79b90* data);

struct Counter140e79b90 {
    char pad00[0x488];
    int32_t count;
};

// Runs a one-off action the first time the counter of the owner's target is raised past 1.
struct Owner140e79b90 {
    void* AnimationSystemUtils_GetDefaultObjectForActionDeferredKill();
    void AIProcess_AddDeferredKill(void* subject);

    void* vtable;
    Counter140e79b90* target;
};

void Owner140e79b90::AIProcess_AddDeferredKill(void* subject)
{
    if (!target || !target->count)
        return;
    if (target->count == 1) {
        ActionValue140e79b90 value(0.0f);
        void* action = AnimationSystemUtils_GetDefaultObjectForActionDeferredKill();
        ActionData140e79b90 data;
        data.ActionInput_ctor(2, subject, action, 0, value);
        data.animEvent.BSFixedString_ctor_2();
        data.targetEvent.BSFixedString_ctor_2();
        data.unk38 = 0;
        data.unk40 = _mm_setzero_si128();
        data.unk50 = 0;
        data.unk58 = 0;
        data.vtable = DAT_142c4a2a8;
        TESActionData_DoIt(&data);
        data.vtable = DAT_142c4a270;
        data.targetEvent.BSFixedString_dtor();
        data.animEvent.BSFixedString_dtor();
        data.ActionInput_dtor();
    }
    ++target->count;
}
}   // namespace f4m_140e79b90

// @f4 0x140e7a350
// AIProcess::LoadCharController   aiprocess_middlehigh.cpp:6722
namespace f4m_140e7a360 {
// src: PC_PDB_2019 0x140e7a360  AIProcess::LoadCharController (Game/AI/AIProcess_MiddleHigh.cpp)

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
};
class CCVec4 {  // src: reasoned (stand-in for hkVector4f)
public:
    __m128 m_quad;
    CCVec4() {}
    CCVec4(const NiPoint3& p) { m_quad.m128_f32[0] = p.x; m_quad.m128_f32[1] = p.y; m_quad.m128_f32[2] = p.z; m_quad.m128_f32[3] = 0.0f; }
    CCVec4(const NiPoint3& p, float scale_) {
        const float scale = scale_;
        m_quad.m128_f32[0] = scale * p.x;
        m_quad.m128_f32[1] = scale * p.y;
        m_quad.m128_f32[2] = p.z * scale;
        m_quad.m128_f32[3] = 0.0f;
    }
};

class hknpCharacterState {
public:
    enum hknpCharacterStateType { };
};

class bhkCharacterController {
public:
    virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
    virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7();
    virtual void VSlot8(); virtual void VSlot9(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual void VSlot36(); virtual void VSlot37(); virtual void VSlot38(); virtual void VSlot39();
    virtual void VSlot40(); virtual void VSlot41(); virtual void VSlot42(); virtual void VSlot43();
    virtual void VSlot44(); virtual void VSlot45(); virtual void VSlot46(); virtual void VSlot47();
    virtual void VSlot48(); virtual void VSlot49(); virtual void VSlot50(); virtual void VSlot51();
    virtual void VSlot52(); virtual void VSlot53(); virtual void VSlot54(); virtual void VSlot55();
    virtual void VSlot56(); virtual void VSlot57();
    virtual void SetLinearVelocityImpl(const CCVec4& v);   // slot 58 (+0x1d0)  // src: reasoned

    void SetTrueState(hknpCharacterState::hknpCharacterStateType s);
    void SetPosition(const NiPoint3& p);
    void SetBumperEnabled(bool b);

    char pad008[0x160 - 8];
    char unk160[0x10];      // +0x160
    char pad170[0x10];
    char unk180[0x10];      // +0x180
    char pad190[0x1e0 - 0x190];
    CCVec4 unk1e0;      // +0x1e0
    char pad1f0[0x250 - 0x1f0];
    char unk250[0xc];       // +0x250
    char pad25c[0x300 - 0x25c];
    uint32_t flags;         // +0x300
    uint32_t wantState;     // +0x304
    char pad308[0x324 - 0x308];
    float f324;
    float f328;
    float f32c;
    float f330;
    float f334;
    float f338;
    float f33c;
};

class MiddleHighProcessData {
public:
    char pad[0x3e0];
    bhkCharacterController* pCharController;   // +0x3e0
};

class ActorStateSub {
public:
    virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
    virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7();
    virtual void VSlot8(); virtual void VSlot9(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual int GetKnockState();   // slot 36 (+0x120)  // src: reasoned
};

class Actor {
public:
    virtual void VSlot0();
    void SetChaseBip(bool b);
    char pad008[0x128 - 8];
    ActorStateSub state;    // +0x128
};

class Actor_V {   // vtable view of Actor for slot 90 (+0x2d0)
public:
    virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
    virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7();
    virtual void VSlot8(); virtual void VSlot9(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual void VSlot36(); virtual void VSlot37(); virtual void VSlot38(); virtual void VSlot39();
    virtual void VSlot40(); virtual void VSlot41(); virtual void VSlot42(); virtual void VSlot43();
    virtual void VSlot44(); virtual void VSlot45(); virtual void VSlot46(); virtual void VSlot47();
    virtual void VSlot48(); virtual void VSlot49(); virtual void VSlot50(); virtual void VSlot51();
    virtual void VSlot52(); virtual void VSlot53(); virtual void VSlot54(); virtual void VSlot55();
    virtual void VSlot56(); virtual void VSlot57(); virtual void VSlot58(); virtual void VSlot59();
    virtual void VSlot60(); virtual void VSlot61(); virtual void VSlot62(); virtual void VSlot63();
    virtual void VSlot64(); virtual void VSlot65(); virtual void VSlot66(); virtual void VSlot67();
    virtual void VSlot68(); virtual void VSlot69(); virtual void VSlot70(); virtual void VSlot71();
    virtual void VSlot72(); virtual void VSlot73(); virtual void VSlot74(); virtual void VSlot75();
    virtual void VSlot76(); virtual void VSlot77(); virtual void VSlot78(); virtual void VSlot79();
    virtual void VSlot80(); virtual void VSlot81(); virtual void VSlot82(); virtual void VSlot83();
    virtual void VSlot84(); virtual void VSlot85(); virtual void VSlot86(); virtual void VSlot87();
    virtual void VSlot88(); virtual void VSlot89();
    virtual bool IsInAir();   // slot 90 (+0x2d0)  // src: reasoned
};

class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apBuffer, unsigned int auiSize, unsigned int auiElemSize);
    char pad[40];
};

class BGSLoadFormData {
public:
    Actor* GetActor();
    char pad[40];
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};

class AIProcess {
public:
    void LoadCharController(BGSLoadFormBuffer* apLoadGameBuffer);
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

extern const float fBS2HkScaleSC_f;        // fBS2HkScaleSC
extern const CCVec4 DAT_143828470;
extern const __m128 DAT_142c66a90;

void AIProcess::LoadCharController(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor* pActor = apLoadGameBuffer->GetActor();
    if (pMiddleHigh) {
        bhkCharacterController* pController = pMiddleHigh->pCharController;
        if (pController) {
            unsigned char cstate = 0;
            apLoadGameBuffer->LoadDataEndian(&cstate, 1, 1);
            pController->SetTrueState((hknpCharacterState::hknpCharacterStateType)cstate);

            unsigned char cwantState = 0;
            apLoadGameBuffer->LoadDataEndian(&cwantState, 1, 1);
            pController->wantState = cwantState;

            uint32_t iflags = 0;
            apLoadGameBuffer->LoadDataEndian(&iflags, 4, 4);
            pController->flags &= 0x40000000;
            pController->flags |= iflags;
            if (iflags & 0x800) {
                NiPoint3 pos;
                apLoadGameBuffer->LoadDataEndian(&pos, 12, 4);
                pController->SetPosition(pos);
            }

            if (pActor && pActor->state.GetKnockState() == 0)
                pActor->SetChaseBip(false);

            apLoadGameBuffer->LoadDataEndian(pController->unk160, 16, 4);
            apLoadGameBuffer->LoadDataEndian(pController->unk180, 16, 4);
            apLoadGameBuffer->LoadDataEndian(pController->unk250, 12, 4);

            NiPoint3 linearVelocity;
            apLoadGameBuffer->LoadDataEndian(&linearVelocity, 12, 4);
            pController->SetLinearVelocityImpl(CCVec4(linearVelocity, fBS2HkScaleSC_f));

            float ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            if (pActor) {
                pController->f324 = ftemp;
                apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
                pController->f328 = ftemp;
            } else {
                pController->f330 = ftemp;
            }
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->f32c = ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->f334 = ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->f33c = ftemp;
            apLoadGameBuffer->LoadDataEndian(&ftemp, 4, 4);
            pController->f338 = ftemp;

            bool btemp;
            apLoadGameBuffer->LoadDataEndian(&btemp, 1, 1);
            pController->SetBumperEnabled(btemp);

            if (pActor) {
                int knock = pActor->state.GetKnockState();
                if (knock == 3 || knock == 7) {
                    pController->SetTrueState((hknpCharacterState::hknpCharacterStateType)(((Actor_V*)pActor)->IsInAir() ? 6 : 0));
                    pController->SetLinearVelocityImpl(DAT_143828470);
                    pController->unk1e0.m_quad = DAT_142c66a90;
                }
            }
        }
    }
}
}   // namespace f4m_140e7a360

// @f4 0x140e7a820
// AIProcess::UpdateWeaponCullState   aiprocess_middlehigh.cpp:9909
namespace f4m_140e7a830 {
extern "C" void SetWeaponBonesCulledHelper(void* self, uint8_t flag);

struct FUN_140e7a830_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" void AIProcess_UpdateWeaponCullState(FUN_140e7a830_Struct* self, void* param_rdx)
{
    uint8_t* ptr = self->unk08;
    uint32_t flag;
    if (ptr != nullptr && ptr[0x498] <= 0) {
        flag = 0;
    } else {
        flag = 1;
    }
    SetWeaponBonesCulledHelper(param_rdx, (uint8_t)flag);
}
}   // namespace f4m_140e7a830

// @f4 0x140e7a8f0
// AIProcess::InitiateCombatInterruptOverridePackage_MiddleHigh   aiprocess_middlehigh.cpp:3468
namespace f4m_140e7a900 {
// src: PC_PDB_2019 0x140e7a900

class Actor;
class TESPackage;
class AIProcess;

// The two interrupt slots of a package's interrupt data list.
enum PACK_INTERRUPT_SLOT {
    kInterruptSlot_Reference = 4
};

// A typed reference handle: the raw number handed out by the handle manager.
struct BSPointerHandle {
    unsigned int iBits;
};

class BGSPackageDataList {
};

struct BGSPackageData {
    unsigned char m_pad00[8];
    BGSPackageDataList m_interruptData;
};

struct PACKAGE_DATA {
    unsigned char m_pad00[4];
    unsigned char cPackType;
};

class TESPackage {
public:
    unsigned char m_pad00[0x20];
    PACKAGE_DATA PackData;
};

class AIProcess {
public:
    unsigned char m_pad00[0x28];
    BGSPackageData* m_packageData;

    void InitiateCombatInterruptOverridePackage_MiddleHigh(Actor& arActor, TESPackage& arPackage,
                                                           TESObjectREFR* apTarget);
};

class Actor {
public:
    unsigned char m_pad00[0x300];
    AIProcess* pCurrentProcess;
    unsigned char m_pad308[0x134];
    unsigned int uiFlags;
};

extern "C" unsigned int TESPackage_QInterruptOverrideType(TESPackage* a_package);
extern "C" void TESPackage_SetInterruptOverrideType(TESPackage* a_package, int a_type);
extern "C" void Actor_EndInterruptPackage(Actor* a_actor, bool a_end);
extern "C" void TESPackage_InitializeChosenPackage(TESPackage* a_package, Actor* a_actor);
extern "C" void AIProcess_StartNewPackage(AIProcess* a_this, Actor* a_actor, TESPackage* a_package);
extern "C" void AIProcess_SetCurrentPackage(AIProcess* a_this, TESPackage* a_package, Actor* a_actor);
extern "C" void BSPointerHandleManagerInterface_CreateHandle(BSPointerHandle* a_handle, TESObjectREFR* a_refr);
extern "C" void BGSPackageDataList_RemapInterruptData(BGSPackageDataList* a_list, unsigned int a_target,
                             unsigned int a_location, BSPointerHandle* a_handle);

extern unsigned int BSUntypedPointerHandle_hNull;

// AIProcess::InitiateCombatInterruptOverridePackage_MiddleHigh  // src: PC_PDB_2019 0x140e7a900
void AIProcess::InitiateCombatInterruptOverridePackage_MiddleHigh(Actor& arActor, TESPackage& arPackage,
                                                                 TESObjectREFR* apTarget)
{
    if (TESPackage_QInterruptOverrideType(&arPackage) != kInterruptSlot_Reference)
        TESPackage_SetInterruptOverrideType(&arPackage, kInterruptSlot_Reference);
    arActor.uiFlags &= ~1u;
    Actor_EndInterruptPackage(&arActor, false);

    if (TESPackage_QInterruptOverrideType(&arPackage) != kInterruptSlot_Reference)
        TESPackage_SetInterruptOverrideType(&arPackage, kInterruptSlot_Reference);
    arActor.uiFlags &= ~1u;
    Actor_EndInterruptPackage(&arActor, false);

    AIProcess* pCurrentProcess = arActor.pCurrentProcess;
    if (pCurrentProcess != nullptr)
    {
        TESPackage_InitializeChosenPackage(&arPackage, &arActor);
        AIProcess_StartNewPackage(this, &arActor, &arPackage);
        AIProcess_SetCurrentPackage(this, &arPackage, &arActor);
        if (arPackage.PackData.cPackType == 18)
        {
            BGSPackageData* pData = pCurrentProcess->m_packageData;
            if (pData != nullptr)
            {
                BSPointerHandle htarget;
                unsigned int iBits;
                if (apTarget != nullptr && (apTarget->m_uiRefCount & 0x3FF) == 0)
                    iBits = BSUntypedPointerHandle_hNull;
                else
                {
                    BSPointerHandleManagerInterface_CreateHandle(&htarget, apTarget);
                    iBits = htarget.iBits;
                }
                htarget.iBits = iBits;
                BGSPackageDataList_RemapInterruptData(&pData->m_interruptData, kInterruptSlot_Reference,
                              kInterruptSlot_Reference, &htarget);
            }
        }
    }
}
}   // namespace f4m_140e7a900

// @f4 0x140e7aa00
// AIProcess::SetupCharacterControllerForSitSleep   aiprocess_middlehigh.cpp:9691
namespace f4m_140e7aa10 {
class NiAVObject;
class bhkWorld;
class TESObjectCELL;
class MiddleHighProcessData;

enum COL_LAYER { COL_LAYER_30 = 30, COL_LAYER_33 = 33 };

class CFilter {
public:
    CFilter() : uiFilter(0) {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    COL_LAYER GetLayer() const { return static_cast<COL_LAYER>(uiFilter & 0x7f); }
    unsigned int uiFilter;
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const throw();
};

struct hknpMotionPropertiesId {
    enum Preset { STATIC, DYNAMIC, KEYFRAMED };
};
enum BIPED_PART { BIPED_PART_20 = 20 };

class TaskQueueInterface {
public:
    void QueueHavokMotionChange(NiAVObject *__restrict ap3D, hknpMotionPropertiesId::Preset aeType, bool abForce) throw();
    void QueueHavokCollisionFilterChange(bhkNPCollisionObject *apColObj, unsigned int auiFilter) throw();
    void QueueHavokCollisionLayerGroupChange(NiAVObject *__restrict ap3D, COL_LAYER aeLayer, unsigned int aiGroup) throw();
    void QueueHavokAdd(NiAVObject *__restrict ap3D, bhkWorld *apWorld, unsigned int auiGroup, BIPED_PART aIgnorePart) throw();
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;

class RagdollFurnitureModifier {
public:
    void SetRagdollInFurnitureForScene(NiAVObject &arObject, bool abInFurniture) throw();
};
extern RagdollFurnitureModifier *DAT_1459d6df8;

namespace RagdollSystemUtils {
struct SetPhysicsWorldFunctor {
    bhkWorld *pWorld;
    bool bAdd;
};
}

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager() throw();
    template <class F> void ForEachAnimationGraph(F &arFunctor) throw();
    long refCount;
};

struct ManagerPtr {
    BSAnimationGraphManager *ptr;
    ManagerPtr() : ptr(0) {}
    BSAnimationGraphManager *operator->() const { return ptr; }
    ~ManagerPtr() {
        BSAnimationGraphManager *object = ptr;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    }
};

class IAnimationGraphManagerHolder {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr &arManager) const;
    bool GetAnimationGraphManager(ManagerPtr &arManager) const throw() {
        bool bResult = GetAnimationGraphManagerImpl(arManager);
        return bResult;
    }
};

class TESObjectREFR;
class Actor;
extern NiAVObject *TESObjectREFR_Get3D(TESObjectREFR const *self) throw();
extern bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self) throw();

class TESObjectREFR {
public:
    char pad00[0x1a];
    unsigned char formType;
    char pad1b[0x48 - 0x1b];
    IAnimationGraphManagerHolder animHolder;
    char pad50[0xb8 - 0x50];
    TESObjectCELL *parentCell;
};

class Actor : public TESObjectREFR {
public:
    char padc0[0x43c - 0xc0];
    unsigned int uiFlags43c;
    bool GetFlag(unsigned int bit) const { return ((uiFlags43c >> bit) & 1) != 0; }
    CFilter GetCollisionFilter() const throw();
};

static __forceinline Actor *AsActor(TESObjectREFR *p) { return p->formType == 0x41 ? static_cast<Actor *>(p) : 0; }

class MiddleHighProcessData {
public:
    char pad[0x3e0];
    bhkNPCollisionObject *pCharController;
};

class AIProcess {
public:
    void *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
    bool ShouldDisableCharController(const TESObjectREFR *apFurnitureRef, unsigned int aiFurnitureNum) const throw();
    void SetupCharacterControllerForSitSleep(Actor &arActor, TESObjectREFR *apFurniture, unsigned int aiFurnitureID);
};

// src: PC_PDB_2019 0x140e7aa10
void AIProcess::SetupCharacterControllerForSitSleep(Actor &arActor, TESObjectREFR *apFurniture, unsigned int aiFurnitureID) {
    if (pMiddleHigh) {
        Actor *pFurnitureActor = apFurniture ? AsActor(apFurniture) : 0;
        bool bActorFurniture = pFurnitureActor ? pFurnitureActor->GetFlag(1) : false;
        NiAVObject *p3D = TESObjectREFR_Get3D(&arActor);
        if (bActorFurniture || ShouldDisableCharController(apFurniture, aiFurnitureID)) {
            bhkWorld *pWorld = arActor.parentCell ? TESObjectCELL_GetbhkWorld(arActor.parentCell) : 0;
            unsigned int uiGroup = arActor.GetCollisionFilter().GetSystemGroup();
            if (bActorFurniture)
                uiGroup = AsActor(apFurniture)->GetCollisionFilter().GetSystemGroup();
            if (p3D)
                DAT_1459d6df8->SetRagdollInFurnitureForScene(*p3D, true);
            RagdollSystemUtils::SetPhysicsWorldFunctor setWorldFunc;
            setWorldFunc.pWorld = 0;
            setWorldFunc.bAdd = false;
            {
                ManagerPtr spManager;
                if (arActor.animHolder.GetAnimationGraphManager(spManager))
                    spManager->ForEachAnimationGraph(setWorldFunc);
            }
            TaskQueueInterface_pInstance->QueueHavokMotionChange(p3D, hknpMotionPropertiesId::KEYFRAMED, false);
            bhkNPCollisionObject *pColObj = pMiddleHigh ? pMiddleHigh->pCharController : 0;
            if (pColObj) {
                CFilter filter = pColObj->GetCollisionFilterInfo();
                if (filter.GetLayer() == COL_LAYER_30)
                    filter.uiFilter |= 0x8000;
                TaskQueueInterface_pInstance->QueueHavokCollisionFilterChange(pColObj, filter.uiFilter);
            }
            TaskQueueInterface_pInstance->QueueHavokCollisionLayerGroupChange(p3D, COL_LAYER_33, uiGroup);
            TaskQueueInterface_pInstance->QueueHavokAdd(p3D, pWorld, 0, BIPED_PART_20);
        }
    }
}
}   // namespace f4m_140e7aa10

// @f4 0x140e7c030
// AIProcess::RemoveCommandedActor   aiprocess_middlehigh.cpp:5681
namespace f4m_140e7c040 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // The index of the first element equal to the item, or -1.
    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = static_cast<uint32_t>(-1);
        for (uint32_t i = 0; i < size && uiIndex == static_cast<uint32_t>(-1); ++i)
        {
            if (static_cast<const T*>(Allocator::data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    // Removes elements by moving the last ones into their place (the order is not kept).
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (CommandedActorData, 16 bytes: the commanded actor's handle first)
struct CommandedActorData
{
    uint32_t uiActorHandle;   // 0x00
    uint32_t uiPad04;
    void* pCommand;           // 0x08

    bool operator==(const CommandedActorData& arOther) const { return uiActorHandle == arOther.uiActorHandle; }
};

// src: PC_PDB_2019 (MiddleHighProcessData: its commanded actors at 0x108)
struct MiddleHighProcessData
{
    char cData00[0x108];
    BSTArray<CommandedActorData> CommandedActors;   // 0x108
};

// src: PC_PDB_2019 (AIProcess: the middle-high data at 0x08)
class AIProcess
{
private:
    void RemoveCommandedActor(CommandedActorData& arCommandedActorData);

    void* pCachedValues;                       // 0x00
    MiddleHighProcessData* pMiddleHigh;        // 0x08
};

// Removes the actor from the ones this process commands.
// src: PC_PDB_2019 0x140e7c040
void AIProcess::RemoveCommandedActor(CommandedActorData& arCommandedActorData)
{
    if (pMiddleHigh)
    {
        const uint32_t uiIndex = pMiddleHigh->CommandedActors.Find(arCommandedActorData);
        if (uiIndex < pMiddleHigh->CommandedActors.size)
            pMiddleHigh->CommandedActors.RemoveFast(uiIndex);
    }
}
}   // namespace f4m_140e7c040

// @f4 0x140e7c990
// AIProcess::UpdateAnimGraphEventTimeout   aiprocess_middlehigh.cpp:7835
namespace f4m_140e7c9a0 {
struct MiddleHighProcessData;
struct AnimGraphEventInterface;

struct MiddleHighProcessData
{
    uint8_t pad0[0x440];
    float fAnimGraphEventTimeout;
};

struct AnimGraphEventInterface
{
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
    virtual void vf35();
    virtual unsigned int vf36();
};

struct Actor
{
    uint8_t pad0[0x128];
    AnimGraphEventInterface animGraphEventInterface;
};

class AIProcess
{
public:
    uint8_t pad0[8];
    MiddleHighProcessData* pMiddleHigh;
};

extern "C" void Actor_StopInteractingQuick(Actor*, bool, bool, bool);
extern "C" void Actor_HandleFailedInteractionPackage(Actor*);

// src: PC_PDB_2019 0x140e7c9a0  AIProcess::UpdateAnimGraphEventTimeout(Actor&, float)
void AIProcess_UpdateAnimGraphEventTimeout(AIProcess* self, Actor& arActor, float afDeltaTime)
{
    Actor* actor = &arActor;
    AIProcess* process = self;
    MiddleHighProcessData* data = process->pMiddleHigh;
    if (data)
    {
        float timeout = data->fAnimGraphEventTimeout;
        if (timeout > 0.0f)
        {
            timeout -= afDeltaTime;
            if (!(timeout > 0.0f))
            {
                timeout = 0.0f;
                Actor_HandleFailedInteractionPackage(actor);
                int index = (int)(actor->animGraphEventInterface.vf36() - 1);
                if ((unsigned int)index <= 7)
                {
                    switch (index)
                    {
                    case 0: Actor_StopInteractingQuick(actor, true, true, true); break;
                    case 1: Actor_StopInteractingQuick(actor, true, true, true); break;
                    case 2: break;
                    case 3: Actor_StopInteractingQuick(actor, true, true, true); break;
                    case 4: Actor_StopInteractingQuick(actor, true, true, true); break;
                    case 5: Actor_StopInteractingQuick(actor, true, true, true); break;
                    case 6: break;
                    case 7: Actor_StopInteractingQuick(actor, true, true, true); break;
                    }
                }
            }
            process->pMiddleHigh->fAnimGraphEventTimeout = timeout;
        }
    }
}
}   // namespace f4m_140e7c9a0

// @f4 0x140e7cde0
// AIProcess::CullWeapons   aiprocess_middlehigh.cpp:9811
namespace f4m_140e7cdf0 {
extern unsigned int WeaponCullBooleanNumBits_f;
extern unsigned char WeaponCullBooleanMask_f;

enum WEAPON_CULL_TYPE {
    WEAPON_CULL_TYPE_REFCOUNT = 0
};

struct MiddleHighProcessData {
    unsigned char pad0[0x498];
    unsigned char ucWeaponCull;
};

class AIProcess {
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;

    bool AreWeaponsCulled() const {
        return !pMiddleHigh || pMiddleHigh->ucWeaponCull > 0;
    }

    bool CullWeapons(WEAPON_CULL_TYPE aWeaponCullType);
};

// src: PC_PDB_2019 0x140e7cdf0
bool AIProcess::CullWeapons(WEAPON_CULL_TYPE aWeaponCullType) {
    bool bResult = !AreWeaponsCulled();
    if (pMiddleHigh) {
        if (aWeaponCullType == WEAPON_CULL_TYPE_REFCOUNT) {
            unsigned char count = pMiddleHigh->ucWeaponCull >> WeaponCullBooleanNumBits_f;
            pMiddleHigh->ucWeaponCull = (unsigned char)((pMiddleHigh->ucWeaponCull & WeaponCullBooleanMask_f) | ((unsigned char)(count + 1) << WeaponCullBooleanNumBits_f));
        } else {
            pMiddleHigh->ucWeaponCull |= (unsigned char)aWeaponCullType;
        }
        bResult &= (pMiddleHigh->ucWeaponCull > 0);
    }
    return bResult;
}
}   // namespace f4m_140e7cdf0

// @f4 0x140e7ce70
// AIProcess::UncullWeapons   aiprocess_middlehigh.cpp:9832
namespace f4m_140e7ce80 {
enum WEAPON_CULL_TYPE { kCountedCull = 0 };
extern unsigned int WeaponCullBooleanNumBits_f;
extern uint8_t WeaponCullBooleanMask_f;

struct MiddleHighProcessData {
    uint8_t& WeaponCullCode()
    {
        return *(reinterpret_cast<uint8_t*>(this) + 0x498);
    }
};
class AIProcess {
public:
    bool WeaponsCulled() const { return !pMiddleHigh || pMiddleHigh->WeaponCullCode() > 0; }
private:
    bool UncullWeapons(WEAPON_CULL_TYPE type);
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e7ce80
bool AIProcess::UncullWeapons(WEAPON_CULL_TYPE type)
{
    bool changed = WeaponsCulled();
    if (pMiddleHigh) {
        uint8_t& code = pMiddleHigh->WeaponCullCode();
        if (type == kCountedCull) {
            uint8_t count = code >> static_cast<uint8_t>(WeaponCullBooleanNumBits_f);
            if (count > 0) {
                --count;
                code = (count << WeaponCullBooleanNumBits_f) | (code & WeaponCullBooleanMask_f);
            }
        } else {
            code &= ~static_cast<uint8_t>(type);
        }
        changed &= pMiddleHigh->WeaponCullCode() == 0;
    }
    return changed;
}
}   // namespace f4m_140e7ce80

// @f4 0x140e7cf30
// AIProcess::UpdateDeferredKillTimer   aiprocess_middlehigh.cpp:6524
namespace f4m_140e7cf40 {
struct MiddleHigh {
    uint8_t unk00[0x454];
    float timer454;
    uint8_t unk458[0x30];
    uint32_t unk488;
    uint8_t unk48c[0x29];
    uint8_t unk4b5;
};

struct AIProcess {
    uint8_t unk00[8];
    MiddleHigh* middleHigh;
};

struct Actor {
    uint8_t unk00[0x130];
    uint32_t flags130;
};

extern "C" void AIProcess_EndDeferredKill(AIProcess* self, uint32_t unk, Actor* actor);

// src: PC_PDB_2019 0x140e7cf40
void target_140e7cf40(AIProcess* self, Actor* actor, float dt) {
    MiddleHigh* mh = self->middleHigh;
    if (!mh || mh->unk488 <= 0) {
        return;
    }
    if ((actor->flags130 & 0x1c000) != 0) {
        return;
    }
    if (mh->unk4b5 != 0) {
        return;
    }
    mh->timer454 -= dt;
    if (self->middleHigh->timer454 <= 0.0f) {
        self->middleHigh->timer454 = 0.0f;
        AIProcess_EndDeferredKill(self, 0, actor);
    }
}
}   // namespace f4m_140e7cf40

// @f4 0x140e7cfa0
// AIProcess::UpdateKillMoveTimer   aiprocess_middlehigh.cpp:6552
namespace f4m_140e7cfb0 {
void AIProcess_UpdateKillMoveTimer(uint64_t arg1, uint64_t arg2, float arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const float value2 = *reinterpret_cast<const float*>(value1 + 0x458);
    if (!(value2 > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return;
    }
    *reinterpret_cast<float*>(value1 + 0x458) = (value2 - arg3);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const float value5 = *reinterpret_cast<const float*>(value4 + 0x458);
    if (!(_mm_cvtss_f32(_mm_setzero_ps()) >= value5)) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value4 + 0x458) = 0;
    *reinterpret_cast<uint32_t*>(arg2 + 0x43c) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x43c) & 0xffffbfffu);
    return;
}
}   // namespace f4m_140e7cfb0

// @f4 0x140e7cff0
// AIProcess::UpdateStaggerTimer   aiprocess_middlehigh.cpp:6578
namespace f4m_140e7d000 {
void AIProcess_UpdateStaggerTimer(uint64_t arg1, uint64_t arg2, float arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const float value2 = *reinterpret_cast<const float*>(value1 + 0x45c);
    if (!(value2 > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return;
    }
    *reinterpret_cast<float*>(value1 + 0x45c) = (value2 - arg3);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const float value5 = *reinterpret_cast<const float*>(value4 + 0x45c);
    if (!(_mm_cvtss_f32(_mm_setzero_ps()) >= value5)) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value4 + 0x45c) = 0;
    *reinterpret_cast<uint32_t*>(arg2 + 0x134) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x134) & 0xfffffdffu);
    return;
}
}   // namespace f4m_140e7d000

// @f4 0x140e7d040
// AIProcess::UpdateMountDismountTimer   aiprocess_middlehigh.cpp:6633
namespace f4m_140e7d050 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
	void DecRefCount()
	{
		if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
			DeleteThis();
	}
};

class NiPointerActor_FUN_140e7d050;

class Actor : public TESForm, public BSHandleRefObject
{
public:
	bool Actor_GetMount(NiPointerActor_FUN_140e7d050& arMount) const throw();   // Actor::GetMount
	void Actor_SetMountDismount(bool abFlag) throw();                                    // Actor::SetMountDismount
	bool Actor_IsDismountable() throw();                                               // Actor::IsDismountable
};

class NiPointerActor_FUN_140e7d050
{
public:
	NiPointerActor_FUN_140e7d050() throw() : m_pObject(0) {}
	~NiPointerActor_FUN_140e7d050() throw()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
	Actor* operator->() const throw() { return m_pObject; }

	Actor* m_pObject;
};

struct MiddleHighProcessData
{
	char pad[0x460];
	float fMountDismountTimer;
};

class AIProcess
{
public:
	void UpdateMountDismountTimer(Actor& arActor, float afDelta);
	void* pMiddleLow;
	MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e7d050
void AIProcess::UpdateMountDismountTimer(Actor& arActor, float afDelta)
{
	if (!pMiddleHigh)
		return;
	if (0.0f >= pMiddleHigh->fMountDismountTimer)
		return;
	NiPointerActor_FUN_140e7d050 spmount;
	if (!arActor.Actor_GetMount(spmount) || spmount->Actor_IsDismountable())
		pMiddleHigh->fMountDismountTimer -= afDelta;
	if (pMiddleHigh->fMountDismountTimer <= 0.0f) {
		pMiddleHigh->fMountDismountTimer = -FLT_MAX;
		arActor.Actor_SetMountDismount(false);
	}
}
}   // namespace f4m_140e7d050

// @f4 0x140e7e520
// AIProcess::ProcessFollow_MiddleHigh   aiprocess_middlehigh.cpp:2543
namespace f4m_140e7e530 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
  public:
    NiPoint3A(float xValue, float yValue, float zValue) {
        x = xValue;
        y = yValue;
        z = zValue;
    }
    float SqrLength() const {
        __m128 v = _mm_load_ps(&x);
        v = _mm_mul_ps(v, v);
        __m128 yz = _mm_shuffle_ps(v, v, 0x99);
        v = _mm_add_ss(v, yz);
        yz = _mm_shuffle_ps(yz, yz, 0x55);
        return _mm_cvtss_f32(_mm_add_ss(v, yz));
    }
};
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    class TESBoundObject *pObjectReference;
};
class TESObjectCELL;
class TESWorldSpace;
class BSHandleRefObject : public NiRefObject {
  public:
    void ReleaseHandleRef() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
  public:
    unsigned handle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle : public Handle {};
template <class T> class NiPointer {
  public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->ReleaseHandleRef();
    }
    NiPointer &operator=(T *other) {
        if (ptr != other) {
            T *old = ptr;
            if (other)
                other->IncRefCount();
            ptr = other;
            if (old)
                old->ReleaseHandleRef();
        }
        return *this;
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    char refBases[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
    float GetDistanceSqFromReference(const TESObjectREFR *, bool, bool, bool) const;
    TESWorldSpace *GetWorldspace();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
  public:
    static bool GetSmartPointer(BSPointerHandle<T> &, NiPointer<T> &);
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
    unsigned bits = aHandle.handle;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
        spSmartPointerOut = static_cast<T *>(entry.pointer);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
            aHandle.handle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.ptr != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ReferenceHandles;
class ActorState {};
extern bool ActorState_DoSetMoveMode(ActorState *, unsigned short);
class Actor : public TESObjectREFR {
  public:
    char actorComponents[0x128 - sizeof(TESObjectREFR)];
    ActorState actorState;
};
class PlayerCharacter : public Actor {
  public:
    bool IsPlayerFollower(Actor *);
    int GetNumberOfFollowers();
};
extern PlayerCharacter *pPlayer;
extern int DAT_14371af28;
extern float DAT_14371afb8;
enum PACK_LOC_TYPE {};
class PackageLocation {
  public:
    PACK_LOC_TYPE GetLocType() const;
};
struct PACKAGE_DATA {
    unsigned iPackFlags;
    char cPackType, cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags, iPackageSpecificFlags;
};
class TESPackage : public TESForm {
  public:
    virtual bool IsActorAtLocation(Actor *, bool, float, bool);
    PACKAGE_DATA PackData;
    class TESPackageData *pPackData;
    PackageLocation *pPackLoc;
    void SetWaiting(bool);
    bool GetIsCreated() const;
    float GetPackageRadiusActorToRefTarget(Actor *, bool);
};
class ActorPackage {
  public:
    BSSpinLock PackageLock;
    TESPackage *pPackage;
    void Clear(Actor &);
};
class MiddleHighProcessData {
  public:
    char packageState[0x60];
    ActorPackage RunOncePackage;
    char followState[0xe8 - 0x70];
    NiPoint3 lastSeenPosition;
};
class AIProcess {
  public:
    class MiddleLowProcessData *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
    char packageState[0xbc - 0x10];
    BSPointerHandle<TESObjectREFR> hTarget;
    TESPackage *AIProcess_GetPackageThatIsRunning();
    bool SetTargetForPackage(Actor *);
    void AddToProcedureIndexRunning(Actor *, int);
    void SetEvalTimer(float);
    void SetProcedureEvalTimer(float);
    void SetupNewPackage();
    bool CheckforNewPackage(Actor *, bool);
    void ClearCurrentPackage(Actor &);

  private:
    bool SetupPathFinding(Actor *, const NiPoint3 &, TESObjectCELL *, TESWorldSpace *);
    void ProcessFollow_MiddleHigh(Actor *apActor, bool abflag, int emovemode) throw();
};
extern bool Actor_IsPathingComplete(const Actor *);
// src: PC_PDB_2019 0x140e7e530
void AIProcess::ProcessFollow_MiddleHigh(Actor *apActor, bool abflag, int emovemode) throw() {
    TESPackage *package = AIProcess_GetPackageThatIsRunning();
    NiPointer<TESObjectREFR> sptarget;
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (package && ((package->PackData.iPackFlags >> 16) & 1)) {
        if (!pPlayer->IsPlayerFollower(apActor)) {
            int limit = DAT_14371af28;
            if (pPlayer->GetNumberOfFollowers() < limit)
                package->SetWaiting(false);
            else
                return;
        } else
            return;
    }
    if (!sptarget.ptr || sptarget.ptr->IsDeleted()) {
        SetTargetForPackage(apActor);
        ReferenceHandles::GetSmartPointer(hTarget, sptarget);
        if (sptarget.ptr)
            pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
    }
    if (sptarget.ptr) {
        if (package && package->PackData.cPackType == 1 && package->pPackLoc &&
            package->pPackLoc->GetLocType() < 2 && package->IsActorAtLocation(apActor, false, -1.0f, false)) {
            if (abflag) {
                AddToProcedureIndexRunning(apActor, 1);
                if (package->GetIsCreated()) {
                    if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage) {
                        TESPackage *previous = pMiddleHigh->RunOncePackage.pPackage;
                        pMiddleHigh->RunOncePackage.Clear(*apActor);
                        SetEvalTimer(0);
                        SetProcedureEvalTimer(0);
                        if (previous)
                            SetupNewPackage();
                    } else
                        ClearCurrentPackage(*apActor);
                    CheckforNewPackage(apActor, false);
                } else
                    Actor_IsPathingComplete(apActor);
            }
        } else {
            float distance = apActor->GetDistanceSqFromReference(sptarget.ptr, false, false, true);
            float radius = 0.0f;
            if (package)
                radius = package->GetPackageRadiusActorToRefTarget(apActor, false);
            const NiPoint3 &from = pMiddleHigh->lastSeenPosition;
            const NiPoint3 &to = sptarget.ptr->data.Location;
            NiPoint3A delta(from.x - to.x, from.y - to.y, from.z - to.z);
            if (delta.SqrLength() > DAT_14371afb8 * DAT_14371afb8 ||
                (distance > radius * radius && Actor_IsPathingComplete(apActor))) {
                ActorState_DoSetMoveMode(&apActor->actorState, static_cast<unsigned short>(emovemode));
                TESObjectCELL *cell = sptarget.ptr->pParentCell;
                TESWorldSpace *world = sptarget.ptr->GetWorldspace();
                if (SetupPathFinding(apActor, sptarget.ptr->data.Location, cell, world))
                    pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
            }
        }
    } else if (abflag)
        AddToProcedureIndexRunning(apActor, 1);
}
}   // namespace f4m_140e7e530

// @f4 0x140e7e8a0
// AIProcess::ProcessFollowOneHour_MiddleHigh   aiprocess_middlehigh.cpp:9396
namespace f4m_140e7e8b0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(float xValue, float yValue, float zValue) {
    x = xValue;
    y = yValue;
    z = zValue;
  }
  float SqrLength() const {
    __m128 v = _mm_load_ps(&x);
    v = _mm_mul_ps(v, v);
    __m128 yz = _mm_shuffle_ps(v, v, 0x99);
    v = _mm_add_ss(v, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    return _mm_cvtss_f32(_mm_add_ss(v, yz));
  }
};
struct OBJ_REFR {
  NiPoint3A Angle;
  NiPoint3A Location;
  class TESBoundObject *pObjectReference;
};
class TESObjectCELL;
class TESWorldSpace;
class BSHandleRefObject : public NiRefObject {
public:
  void ReleaseHandleRef() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->ReleaseHandleRef();
  }
  NiPointer &operator=(T *other) {
    if (ptr != other) {
      T *old = ptr;
      if (other)
        other->IncRefCount();
      ptr = other;
      if (old)
        old->ReleaseHandleRef();
    }
    return *this;
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refBases[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
  float GetDistanceSqFromReference(const TESObjectREFR *, bool, bool,
                                   bool) const;
  TESWorldSpace *GetWorldspace();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &, NiPointer<T> &);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  unsigned bits = aHandle.handle;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
    spSmartPointerOut = static_cast<T *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
      aHandle.handle = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceHandles;
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
  bool IsPlayerFollower(Actor *);
  int GetNumberOfFollowers();
};
extern PlayerCharacter *pPlayer;
extern int DAT_14371af28;
extern float DAT_14371afb8;
enum PACK_LOC_TYPE {};
class PackageLocation {
public:
  PACK_LOC_TYPE GetLocType() const;
};
struct PACKAGE_DATA {
  unsigned iPackFlags;
  char cPackType, cInterruptOverrideType;
  unsigned char ucMaxSpeed;
  unsigned short iFOBehaviorFlags, iPackageSpecificFlags;
};
class TESPackage : public TESForm {
public:
  virtual bool IsActorAtLocation(Actor *, bool, float, bool);
  PACKAGE_DATA PackData;
  class TESPackageData *pPackData;
  PackageLocation *pPackLoc;
  void SetWaiting(bool);
  bool GetIsCreated() const;
  float GetPackageRadiusActorToRefTarget(Actor *, bool);
};
class ActorPackage {
public:
  BSSpinLock PackageLock;
  TESPackage *pPackage;
  void Clear(Actor &);
};
class MiddleHighProcessData {
public:
  char packageState[0x60];
  ActorPackage RunOncePackage;
  char followState[0xe8 - 0x70];
  NiPoint3 lastSeenPosition;
};
class AIProcess {
public:
  class MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  char packageState[0xbc - 0x10];
  BSPointerHandle<TESObjectREFR> hTarget;
  TESPackage *AIProcess_GetPackageThatIsRunning();
  bool SetTargetForPackage(Actor *);
  void AddToProcedureIndexRunning(Actor *, int);
  void SetEvalTimer(float);
  void SetProcedureEvalTimer(float);
  void SetupNewPackage();
  bool CheckforNewPackage(Actor *, bool);
  void ClearCurrentPackage(Actor &);

private:
  bool SetupPathFinding(Actor *, const NiPoint3 &, TESObjectCELL *,
                        TESWorldSpace *);
  bool ProcessFollowOneHour_MiddleHigh(Actor *apActor,
                                       bool abInterateIndex) throw();
};
extern bool Actor_IsPathingComplete(const Actor *);
// src: PC_PDB_2019 0x140e7e8b0
bool AIProcess::ProcessFollowOneHour_MiddleHigh(Actor *apActor,
                                                bool abInterateIndex) throw() {
  TESPackage *package = AIProcess_GetPackageThatIsRunning();
  if (package && ((package->PackData.iPackFlags >> 16) & 1)) {
    if (!pPlayer->IsPlayerFollower(apActor)) {
      int limit = DAT_14371af28;
      if (pPlayer->GetNumberOfFollowers() < limit)
        package->SetWaiting(false);
      else
        return false;
    } else
      return false;
  }
  NiPointer<TESObjectREFR> sptarget;
  ReferenceHandles::GetSmartPointer(hTarget, sptarget);
  if (!sptarget.ptr || sptarget.ptr->IsDeleted()) {
    SetTargetForPackage(apActor);
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (sptarget.ptr)
      pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
  }
  if (sptarget.ptr) {
    if (package) {
      if (package->PackData.cPackType == 1 && package->pPackLoc &&
          package->pPackLoc->GetLocType() < 2 &&
          package->IsActorAtLocation(apActor, false, -1.0f, false)) {
        if (abInterateIndex) {
          AddToProcedureIndexRunning(apActor, 1);
          if (package->GetIsCreated()) {
            if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage) {
              TESPackage *previous = pMiddleHigh->RunOncePackage.pPackage;
              pMiddleHigh->RunOncePackage.Clear(*apActor);
              SetEvalTimer(0);
              SetProcedureEvalTimer(0);
              if (previous)
                SetupNewPackage();
            } else
              ClearCurrentPackage(*apActor);
            CheckforNewPackage(apActor, false);
          } else
            Actor_IsPathingComplete(apActor);
        }
      } else {
        float distance = apActor->GetDistanceSqFromReference(
            sptarget.ptr, false, false, true);
        float radius =
            package->GetPackageRadiusActorToRefTarget(apActor, false);
        const NiPoint3 &from = pMiddleHigh->lastSeenPosition;
        const NiPoint3 &to = sptarget.ptr->data.Location;
        NiPoint3A delta(from.x - to.x, from.y - to.y, from.z - to.z);
        if (delta.SqrLength() > DAT_14371afb8 * DAT_14371afb8 ||
            (distance > radius * radius && Actor_IsPathingComplete(apActor))) {
          TESObjectCELL *cell = sptarget.ptr->pParentCell;
          TESWorldSpace *world = sptarget.ptr->GetWorldspace();
          if (!SetupPathFinding(apActor, sptarget.ptr->data.Location, cell,
                                world))
            return true;
          pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
        }
      }
    }
  } else if (abInterateIndex)
    AddToProcedureIndexRunning(apActor, 1);
  return false;
}
}   // namespace f4m_140e7e8b0

// @f4 0x140e80640
// AIProcess::CheckforNewPackage_MiddleHigh   aiprocess_middlehigh.cpp:6812
namespace f4m_140e80650 {
class Actor;
class TESObjectREFR : public TESForm {
public:
  void InitDefaultWorn(bool, bool);
};
struct SitSleepMethods {
  void *movementMethods[36];
  unsigned (*DoGetSitSleepState)(const class ActorState *);
};
class ActorState {
public:
  SitSleepMethods *methods;
  unsigned GetSitSleepState() const {
    return methods->DoGetSitSleepState(this);
  }
};
class TESPackage : public TESForm {
public:
  struct {
    unsigned iPackFlags;
    unsigned char cPackType;
  } PackData;
};
class Actor : public TESObjectREFR {
public:
  char referenceState[0x128 - sizeof(TESObjectREFR)];
  ActorState State;
  bool IsinDialogue();
  bool IsAlarmed();
  bool IsRunningRunOnce();
  TESPackage *GetCurrentPackage() const;
  void RememberPackageStartLocation();
};
class Calendar;
extern Calendar *DAT_1458d0ac0;
extern float Calendar_GetHour(const Calendar *);
struct ObjectstoAcquire;
extern void *ObjectstoAcquire_scalar_deleting_destructor(ObjectstoAcquire *, unsigned);
extern void BSSimpleList_dtor(BSSimpleList<ObjectstoAcquire *> *);
class ActorPackageData;
class ActorPackage {
public:
  BSSpinLock PackageLock;
  TESPackage *pPackage;
  ActorPackageData *pData;
  unsigned hTarget;
  int iCurrentProcedureIndex;
  float fPackageStartTime;
  unsigned iModifiedPackageFlag;
  unsigned short iModifiedInterruptFlag;
  unsigned char ucActorPackageFlags, ucPreferredSpeed;
  void Clear(Actor &);
  bool HasFlag(unsigned bit) const { return (iModifiedPackageFlag >> bit) & 1; }
};
class MiddleHighProcessData {
public:
  char inventoryState[0x60];
  ActorPackage RunOncePackage;
  char animationState[0x494 - 0x90];
  short iAnimActionSuccess;
};
struct MiddleLowProcessData {
  int iHourPackageEvaluated;
};
template <class T> void ReleaseNode(BSSimpleList<T> *node) {
  node->m_pkNext = 0;
  BSSimpleList_dtor(node);
  MemoryManager::Instance().Deallocate(node, false);
}
template <class T> void RemoveHead(BSSimpleList<T> *head) {
  BSSimpleList<T> *next = head->m_pkNext;
  if (next) {
    head->m_pkNext = next->m_pkNext;
    head->m_item = next->m_item;
    ReleaseNode(next);
  } else
    head->m_item = 0;
}
template <class T>
__forceinline void RemoveItem(BSSimpleList<T> *head, const T &item) {
  BSSimpleList<T> *node = 0, *predecessor = 0;
  if (head->m_pkNext || head->m_item) {
    node = head;
    predecessor = head;
  }
  for (; node; node = node->m_pkNext) {
    if (node->m_item == item)
      break;
    predecessor = node;
  }
  if (node) {
    if (node == head) {
      RemoveHead(head);
    } else {
      predecessor->m_pkNext = node->m_pkNext;
      ReleaseNode(node);
    }
  }
}

class HighProcessData;
class AIProcess {
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  ActorPackage CurrentPackage;
  char cachedState[0x68 - 0x48];
  BSSimpleList<ObjectstoAcquire *> ObjectList;
  ActorPackage *GetCurrentActorPackage() {
    return CurrentPackage.pPackage ? &CurrentPackage : 0;
  }
  bool CheckforNewPackage_Priv(Actor *, bool);
  bool CheckforNewPackage_MiddleHigh(Actor *, bool);

public:
  void SetEvalTimer(float);
  void SetProcedureEvalTimer(float);
  void SetupNewPackage();
  void SetContinuingPackage(bool);
  void SetCurrentActionComplete(bool);
};
extern void AIProcess_SetPackageIdleDone(AIProcess *, bool);
extern void AIProcess_SetTargetActivated(AIProcess *, bool);
// src: PC_PDB_2019 0x140e80650
bool AIProcess::CheckforNewPackage_MiddleHigh(Actor *apActor, bool abFlag) {
  if (apActor->IsinDialogue() || apActor->IsAlarmed() ||
      apActor->IsRunningRunOnce())
    return false;
  switch (apActor->State.GetSitSleepState()) {
  case 0:
  case 3:
  case 7:
    break;
  default:
    return false;
  }
  if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage) {
    TESPackage *previous = pMiddleHigh->RunOncePackage.pPackage;
    pMiddleHigh->RunOncePackage.Clear(*apActor);
    SetEvalTimer(0);
    SetProcedureEvalTimer(0);
    if (previous)
      SetupNewPackage();
  }
  float hour = Calendar_GetHour(DAT_1458d0ac0);
  TESPackage *package = apActor->GetCurrentPackage();
  ActorPackage *current = GetCurrentActorPackage();
  bool wasSleeping = package && (package->PackData.cPackType == 4 ||
                                 (current && current->HasFlag(21)));
  bool changed = CheckforNewPackage_Priv(apActor, abFlag);
  pMiddleLow->iHourPackageEvaluated = static_cast<int>(hour);
  if (changed) {
    pMiddleHigh->iAnimActionSuccess = 2;
    SetContinuingPackage(false);
    SetCurrentActionComplete(false);
    AIProcess_SetPackageIdleDone(this, false);
    AIProcess_SetTargetActivated(this, false);
    BSSimpleList<ObjectstoAcquire *> *head = &ObjectList;
    while (head->m_pkNext || head->m_item) {
      ObjectstoAcquire *item = head->m_item;
      if (item) {
        ObjectstoAcquire_scalar_deleting_destructor(item, 1);
        RemoveItem(&ObjectList, item);
      }
    }
    if (wasSleeping) {
      current = GetCurrentActorPackage();
      apActor->InitDefaultWorn(!(current && current->HasFlag(21)), true);
    }
    apActor->RememberPackageStartLocation();
  }
  return changed;
}
}   // namespace f4m_140e80650

// @f4 0x140e80930
// AIProcess::ProcessFleeNonCombat_MiddleHigh   aiprocess_middlehigh.cpp:8104
namespace f4m_140e80940 {
class TESObjectCELL;
class TESWorldSpace;
class BSHandleRefObject : public NiRefObject {
public:
    void ReleaseHandleRef() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned handle;
};
template<class T, class Handle = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) { handle = rhs.handle; }
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->ReleaseHandleRef(); }
    NiPointer& operator=(T* other) {
        if (ptr != other) {
            T* old = ptr;
            if (other) other->IncRefCount();
            ptr = other;
            if (old) old->ReleaseHandleRef();
        }
        return *this;
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    float GetDistanceSqFromReference(const TESObjectREFR*, bool, bool, bool) const;
    TESWorldSpace* GetWorldspace();
};
template<class T,class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> GetHandle(T*);
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
// @f4-second-body 0x14000ab60
template<class T,class Manager>
bool BSPointerHandleManagerInterface<T,Manager>::GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    unsigned bits = aHandle.handle;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
        spSmartPointerOut = static_cast<T*>(entry.pointer);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
            aHandle.handle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.ptr != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> ReferenceHandles;
class Actor : public TESObjectREFR {
public:
    void InitiateFlee(TESObjectREFR* fleeRef, bool runOnce, bool knows, bool combat, TESObjectCELL* cell,
                      TESObjectREFR* destination, float fromDistance, float toDistance) {
        struct VTable {
            void* precedingMethods[248];
            void (*InitiateFlee)(Actor*, TESObjectREFR*, bool, bool, bool, TESObjectCELL*, TESObjectREFR*, float, float);
        };
        (*reinterpret_cast<VTable**>(this))->InitiateFlee(this, fleeRef, runOnce, knows, combat, cell, destination, fromDistance, toDistance);
    }
};
class PackageTarget {
public:
    int GetTargValue() const;
};
class TESPackage : public TESForm {
public:
    virtual bool IsActorAtLocation(Actor*, bool, float, bool);
    char packageData[0x20];
    PackageTarget* pPackTarg;
    unsigned GetLocationRadius(Actor*);
    const NiPoint3 GetLocationCoord(Actor*);
};
class FleePackage : public TESPackage {
public:
    void AddAvoidedRef(BSPointerHandle<TESObjectREFR>);
};
class AIProcess {
    char processData[0xbc];
    BSPointerHandle<TESObjectREFR> hTarget;
public:
    bool SetTargetForPackage(Actor*);
    TESObjectREFR* SetLocationForPackage(Actor*, bool);
    void SetActorsAnimation(Actor*, int, bool);
private:
    bool SetupPathFinding(Actor*, const NiPoint3&, TESObjectCELL*, TESWorldSpace*);
    void ProcessFleeNonCombat_MiddleHigh(Actor* apActor) throw();
};
extern TESPackage* AIProcess_GetPackageThatIsRunning(AIProcess*);
extern TESObjectCELL* TESPackage_GetLocationCell(TESPackage*, Actor*);
extern bool Actor_IsPathingComplete(const Actor*);

// src: PC_PDB_2019 0x140e80940
void AIProcess::ProcessFleeNonCombat_MiddleHigh(Actor* apActor) throw()
{
    TESPackage* package = AIProcess_GetPackageThatIsRunning(this);
    NiPointer<TESObjectREFR> sptarget;
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (!sptarget.ptr) {
        SetTargetForPackage(apActor);
        ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    }
    SetLocationForPackage(apActor, false);
    float radius = package->pPackTarg ? static_cast<float>(package->pPackTarg->GetTargValue()) :
                                        static_cast<float>(package->GetLocationRadius(apActor));
    if ((sptarget.ptr && apActor->GetDistanceSqFromReference(sptarget.ptr, false, false, true) > radius * radius) ||
        (!sptarget.ptr && !package->IsActorAtLocation(apActor, false, -1.0f, false))) {
        if (sptarget.ptr) {
            apActor->InitiateFlee(apActor, true, true, true, 0, 0, -1.0f, -1.0f);
            FleePackage* flee = dynamic_cast<FleePackage*>(AIProcess_GetPackageThatIsRunning(this));
            Actor* targetActor = sptarget.ptr->cFormType == 0x41 ? static_cast<Actor*>(sptarget.ptr) : 0;
            if (flee && targetActor)
                flee->AddAvoidedRef(ReferenceHandles::GetHandle(targetActor));
        } else {
            TESObjectCELL* cell = TESPackage_GetLocationCell(package, apActor);
            NiPoint3 point = package->GetLocationCoord(apActor);
            if (Actor_IsPathingComplete(apActor))
                SetupPathFinding(apActor, point, cell, apActor->GetWorldspace());
            else
                SetActorsAnimation(apActor, 0x81, true);
        }
    } else {
        Actor_IsPathingComplete(apActor);
    }
}
}   // namespace f4m_140e80940

// @f4 0x140e82770
// AIProcess::ProcessEat_MiddleHigh   aiprocess_middlehigh.cpp:8295
namespace f4m_140e82780 {
class Actor;
class TESIdleForm;
class HandleManager;
class MiddleLowProcessData;
class AIProcess;
class TESPackage;

// src: Reasoned names for the idle used by the eat procedure and the furniture states.
enum DEFAULT_OBJECT { kDefaultEatIdle = 0x35 };
enum SIT_SLEEP_STATE { kNotSitting = 0, kSitting = 3, kExitFurniture = 9 };

// src: PC_PDB_2019, reference handle template names and arguments.
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
protected:
    explicit BSUntypedPointerHandle(unsigned int value) : handle(value) {}
    unsigned int handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    explicit BSPointerHandle(unsigned int value) : Handle(value) {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->handle = other.handle;
        return *this;
    }

    bool IsValid() const { return this->handle != 0; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern unsigned int BSUntypedPointerHandle_hNull;

// src: RTTI, the reference-counted base of an object reference.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int GetRefCount() const { return NiRefObject::GetRefCount() & 0x3ff; }

    void DecRefCount()
    {
        const long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019, GetOwner and the TESObjectREFR base classes.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESForm* GetOwner() const;

private:
    // Unresolved reference data preceding the next Actor base.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static ObjectRefHandle CreateHandle(T* object);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

// src: Reasoned name for the reference slot written by GetSmartPointer.
struct FurnitureReferenceOutput
{
    TESObjectREFR* object;
};

// src: PC_PDB_2019, GetSmartPointer updates the reference owned by the output pointer.
bool BSPointerHandleManagerInterface_GetSmartPointer(ObjectRefHandle& handle, FurnitureReferenceOutput& output);

// src: Reasoned name. A reference with no live handles cannot be assigned a handle.
inline ObjectRefHandle MakeFurnitureHandle(TESObjectREFR* furniture)
{
    if (furniture && furniture->BSHandleRefObject::GetRefCount() == 0)
        return ObjectRefHandle(BSUntypedPointerHandle_hNull);
    return ObjectRefHandleManager::CreateHandle(furniture);
}

typedef BSSimpleList<TESObjectREFR*> FurnitureList;
typedef void (*FurnitureListCallback)(FurnitureList*, void*);

void BSSimpleList_Remove_2(FurnitureList* list, TESObjectREFR* const& item, FurnitureListCallback callback, void* context);
void BSSimpleList_RemoveAll(FurnitureList* list, FurnitureListCallback callback, void* context);

// src: Reasoned name for deleting one detached list node.
inline void DeleteFurnitureNode(FurnitureList* node)
{
    if (node)
    {
        BSSimpleList_RemoveAll(node, nullptr, nullptr);
        MemoryManager::Instance().Deallocate(node, false);
    }
}

// src: Reasoned names for the list operations on the embedded head.
inline bool IsFurnitureListEmpty(const FurnitureList& list)
{
    return !list.m_pkNext && !list.m_item;
}

inline int CountFurniture(const FurnitureList* node)
{
    int count = 0;
    for (; node; node = node->m_pkNext)
    {
        if (node->m_item)
            ++count;
    }
    return count;
}

inline TESObjectREFR* GetFurnitureAt(const FurnitureList* node, int index)
{
    for (int current = 0; current < index; ++current)
        node = node->m_pkNext;
    return node->m_item;
}

// src: PC_PDB_2019, the process data type. Member names describe their use in the eat procedure.
struct MiddleHighProcessData
{
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    FurnitureList furnitureCandidates;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint32_t : 32;
    ObjectRefHandle hCurrentFurniture;
};

// src: PC_PDB_2019, Actor base names and positions.
class MagicTarget
{
protected:
    virtual ~MagicTarget();
    uint64_t : 64;
    uint64_t : 64;
};

class ActorState
{
protected:
    virtual ~ActorState();
    virtual void UnresolvedSlot01();
    virtual void UnresolvedSlot02();
    virtual void UnresolvedSlot03();
    virtual void UnresolvedSlot04();
    virtual void UnresolvedSlot05();
    virtual void UnresolvedSlot06();
    virtual void UnresolvedSlot07();
    virtual void UnresolvedSlot08();
    virtual void UnresolvedSlot09();
    virtual void UnresolvedSlot10();
    virtual void UnresolvedSlot11();
    virtual void UnresolvedSlot12();
    virtual void UnresolvedSlot13();
    virtual void UnresolvedSlot14();
    virtual void UnresolvedSlot15();
    virtual void UnresolvedSlot16();
    virtual void UnresolvedSlot17();
    virtual void UnresolvedSlot18();
    virtual void UnresolvedSlot19();
    virtual void UnresolvedSlot20();
    virtual void UnresolvedSlot21();
    virtual void UnresolvedSlot22();
    virtual void UnresolvedSlot23();
    virtual void UnresolvedSlot24();
    virtual void UnresolvedSlot25();
    virtual void UnresolvedSlot26();
    virtual void UnresolvedSlot27();
    virtual void UnresolvedSlot28();
    virtual void UnresolvedSlot29();
    virtual void UnresolvedSlot30();
    virtual void UnresolvedSlot31();
    virtual void UnresolvedSlot32();
    virtual void UnresolvedSlot33();
    virtual void UnresolvedSlot34();
    virtual void UnresolvedSlot35();
public:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
};

// src: PC_PDB_2019, Actor bases and called members.
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    TESBoundObject* GetBestFoodItem() const;
    void Eat(TESBoundObject* food, unsigned int count);
    void StopSneaking();
};

TESPackage* AIProcess_GetPackageThatIsRunning(AIProcess* process);
bool Actor_DidPathingFail(const Actor* actor);

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int maximum);
}

// src: PC_PDB_2019, called members and process data fields.
class AIProcess
{
public:
    bool GetCurrentActionComplete() const;
    bool SetupSpecialIdle(Actor& actor, DEFAULT_OBJECT idle, TESIdleForm* idleForm,
                          bool play, TESObjectREFR* target);
    void SetTarget(Actor* actor, ObjectRefHandle target);
    void SetSitSleepState(Actor* actor, SIT_SLEEP_STATE state);
    void ClearFurniture(Actor& actor, SIT_SLEEP_STATE state);
    void SetCurrentActionComplete(bool complete);

private:
    void ProcessEat_MiddleHigh(Actor& arActor);
    void FindBedChairs(Actor* actor, bool findChairs, TESObjectREFR* target);
    bool ProcessActivate_MiddleHigh(Actor* actor, bool activate);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e82780
void AIProcess::ProcessEat_MiddleHigh(Actor& arActor)
{
    AIProcess_GetPackageThatIsRunning(this);
    TESBoundObject* food = arActor.GetBestFoodItem();
    if (GetCurrentActionComplete())
    {
        SetupSpecialIdle(arActor, kDefaultEatIdle, nullptr, true, nullptr);
        return;
    }

    FurnitureReferenceOutput spcurrentFurniture = { nullptr };
    BSPointerHandleManagerInterface_GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
    const SIT_SLEEP_STATE sitSleepState = arActor.DoGetSitSleepState();
    if (sitSleepState == kNotSitting && !spcurrentFurniture.object &&
        IsFurnitureListEmpty(pMiddleHigh->furnitureCandidates))
    {
        FindBedChairs(&arActor, true, nullptr);
    }

    BSPointerHandleManagerInterface_GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
    FurnitureReferenceOutput currentFurniture;
    bool readyToEat;
    if (sitSleepState == kSitting)
    {
        currentFurniture = spcurrentFurniture;
        readyToEat = true;
    }
    else
    {
        currentFurniture = spcurrentFurniture;
        if (!currentFurniture.object && CountFurniture(&pMiddleHigh->furnitureCandidates) != 0)
        {
            pMiddleHigh->hCurrentFurniture = MakeFurnitureHandle(pMiddleHigh->furnitureCandidates.m_item);
            BSPointerHandleManagerInterface_GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
            currentFurniture = spcurrentFurniture;
            if (currentFurniture.object->GetOwner())
            {
                TESObjectREFR* const removedFurniture = currentFurniture.object;
                BSSimpleList_Remove_2(&pMiddleHigh->furnitureCandidates, removedFurniture, nullptr, nullptr);
            }
            else
            {
                const int count = CountFurniture(&pMiddleHigh->furnitureCandidates);
                int index = static_cast<int>(BSRandom::UnsignedInt(UINT32_MAX) % count);
                if (index >= count)
                    index = count;
                pMiddleHigh->hCurrentFurniture =
                    MakeFurnitureHandle(GetFurnitureAt(&pMiddleHigh->furnitureCandidates, index));
                BSPointerHandleManagerInterface_GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
                currentFurniture = spcurrentFurniture;
            }
        }

        SetTarget(&arActor, pMiddleHigh->hCurrentFurniture);
        if (pMiddleHigh->hCurrentFurniture.IsValid())
            ProcessActivate_MiddleHigh(&arActor, false);

        if (Actor_DidPathingFail(&arActor))
        {
            SetSitSleepState(&arActor, kNotSitting);
            ClearFurniture(arActor, kExitFurniture);
        }
        readyToEat = !currentFurniture.object && IsFurnitureListEmpty(pMiddleHigh->furnitureCandidates);
    }

    if (readyToEat)
    {
        if (food)
            arActor.Eat(food, 0);
        SetCurrentActionComplete(true);
        FurnitureList& list = pMiddleHigh->furnitureCandidates;
        while (list.m_pkNext)
        {
            FurnitureList* next = list.m_pkNext->m_pkNext;
            list.m_pkNext->m_pkNext = nullptr;
            DeleteFurnitureNode(list.m_pkNext);
            list.m_pkNext = next;
        }
        list.m_item = nullptr;
    }

    SetupSpecialIdle(arActor, kDefaultEatIdle, nullptr, true, nullptr);
    arActor.StopSneaking();
    if (currentFurniture.object)
        currentFurniture.object->DecRefCount();
}
}   // namespace f4m_140e82780

// @f4 0x140e833d0
// AIProcess::ProcessDialogueActivate_MiddleHigh   aiprocess_middlehigh.cpp:8830
namespace f4m_140e833e0 {
// src: PC_PDB_2019 0x140e833e0
// AIProcess::ProcessDialogueActivate_MiddleHigh

class Actor;
class TESObjectREFR;
class AIProcess;
class TESPackage;
class BGSLocation;
class BGSStoryEventManager;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class ObjectstoAcquire;
class CachedValues;
class TESBoundObject;
class HandleManager;

// The handle types and the smart pointer the handle manager fills
template <unsigned int BITS_PER_INDEX, unsigned int BITS_PER_HANDLE>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : _ptr(nullptr) {}

    T* _ptr;
};

// Without aliasing: the callers of the game keep the resolved pointer in a register across their later calls
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& a_handle, NiPointer<T>& a_ptr);
};

// A reference can also be resolved through a handle the caller may change
template <class Manager>
class BSPointerHandleManagerInterface<TESObjectREFR, Manager>
{
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<TESObjectREFR>& a_handle, NiPointer<TESObjectREFR>& a_ptr);
};

// The handle reference count every reference object carries
class BSHandleRefObject
{
public:
    virtual void Destroy();   // slot 0
    virtual void DeleteThis();   // slot 1

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;   // 0x8
};

class TESObjectREFR : public TESForm
{
public:
    BSHandleRefObject handleRefObject;   // 0x20

    BGSLocation* GetCurrentLocation() const;
};

struct ActorVTable
{
    void* unused000[0xf5];
    bool (*InitiateDialogue)(TESObjectREFR* apThis, Actor* apTarget, void* apFirst, void* apSecond);   // slot 0xf5
    void (*EndDialogue)(TESObjectREFR* apThis);   // slot 0xf6
};

class Actor : public TESObjectREFR {};

struct TESPackageVTable
{
    void* unused000[0x4a];
    bool (*IsActorAtLocation)(TESPackage* apThis, Actor* apActor, bool abIgnoreDistance, float afExtraRadius, bool abInFurniture);   // slot 0x4a
};

class TESPackage
{
public:
    const TESPackageVTable* vtable;   // 0x0
    unsigned char unused008[0x1c];
    unsigned char type;   // 0x24
    unsigned char unused025[0xb7];
    float fEventWaitTimer;   // 0xdc
};

struct ActorPackage { unsigned char unused000[0x30]; };
struct AITimer { unsigned char unused000[8]; };

class AIProcess
{
private:
    bool ProcessDialogueActivate_MiddleHigh(Actor* apActor);

public:
    bool SetTargetForPackage(Actor* apActor);
    void AddToProcedureIndexRunning(Actor* apActor, int aiProcedureIndex);
    void ProcessTravel(Actor* apActor, bool abFirst, bool abSecond, int aiProcedureIndex, bool abLast);

    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    ActorPackage CurrentPackage;   // 0x18
    float fHourLastProcessed;   // 0x48
    float fTimeAdjustmentsMade;   // 0x4c
    unsigned int iDateLastProcessed;   // 0x50
    CachedValues* pCachedValues;   // 0x58
    int iNumberItemsActivate;   // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;   // 0x98
    float fDeathTime;   // 0x9c
    float fTrackedDamage;   // 0xa0
    TESBoundObject* pItemBeingUsed;   // 0xa8
    AITimer fCombatDelayTimer;   // 0xb0
    BSPointerHandle<TESObjectREFR> hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR> hTarget;   // 0xbc
};

// A dialogue between two references at a location
class BGSDialogueEvent
{
public:
    BGSDialogueEvent() {}
    BGSDialogueEvent(BGSLocation* apLocation, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget);

    BGSLocation* pLocation;   // 0x0
    BSPointerHandle<TESObjectREFR> hSpeaker;   // 0x8
    BSPointerHandle<TESObjectREFR> hTarget;   // 0xc
};

class BGSStoryEventManager
{
protected:
    friend class AIProcess;
    unsigned int AddEvent(unsigned int auiIndex, const void* apEvent);
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

extern TESObjectREFR* pPlayer;   // the player
extern const float DAT_142c4b1f0;   // extra radius
extern float DAT_14371a9b8;   // wait timer
extern unsigned int BGSDialogueEvent_uiIndex;   // event index

// Functions of the game that the shared map does not name yet
TESPackage* AIProcess_GetPackageThatIsRunning(AIProcess* apThis);   // AIProcess::GetPackageThatIsRunning
BSPointerHandle<Actor>* DialoguePackage_GetActorStartedConversation(const TESPackage* apThis, BSPointerHandle<Actor>* apTarget);   // DialoguePackage::GetTargetOfConversation

// Hands the actor's current target to whoever started a conversation with it: a dialogue
// package re-checks its own location, anything else starts or ends the dialogue.
bool AIProcess::ProcessDialogueActivate_MiddleHigh(Actor* apActor)
{
    BGSDialogueEvent actordialogueevent;
    NiPointer<TESObjectREFR> sptarget;
    NiPointer<Actor> pstartedconversation;
    TESPackage* pRunningPackage = AIProcess_GetPackageThatIsRunning(this);

    sptarget._ptr = nullptr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);

    if (sptarget._ptr == nullptr)
    {
        SetTargetForPackage(apActor);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    }

    if (sptarget._ptr != nullptr)
    {
        TESObjectREFR* pTarget = sptarget._ptr;

        if (pRunningPackage != nullptr)
        {
            if (pRunningPackage->type == 28)
            {
                BSPointerHandle<Actor> startedConversationHandle;
                BSPointerHandle<Actor>* pStartedHandle = DialoguePackage_GetActorStartedConversation(pRunningPackage, &startedConversationHandle);

                pstartedconversation._ptr = nullptr;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(*pStartedHandle, pstartedconversation);
                Actor* pStartedActor = pstartedconversation._ptr;

                if (apActor == pStartedActor)
                {
                    if (!pRunningPackage->vtable->IsActorAtLocation(pRunningPackage, pStartedActor, false, DAT_142c4b1f0, true))
                    {
                        ProcessTravel(apActor, false, false, -1, false);
                    }
                    else
                    {
                        AddToProcedureIndexRunning(apActor, 1);

                        if (pTarget != pPlayer)
                        {
                            BGSDialogueEvent dialogueEvent(apActor->GetCurrentLocation(), apActor, pTarget);
                            BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(BGSDialogueEvent_uiIndex, &dialogueEvent);
                            pRunningPackage->fEventWaitTimer = DAT_14371a9b8;
                        }
                    }
                }

                if (pStartedActor != nullptr)
                {
                    pStartedActor->handleRefObject.DecRefHandle();
                    pTarget = sptarget._ptr;
                }
            }
            else if (pTarget == pPlayer)
            {
                ProcessTravel(apActor, false, false, -1, false);
            }
            else
            {
                Actor* pDialogueTarget = nullptr;
                if (pTarget != nullptr && pTarget->cFormType == 65)
                    pDialogueTarget = static_cast<Actor*>(pTarget);
                (*reinterpret_cast<const ActorVTable* const*>(apActor))->InitiateDialogue(apActor, pDialogueTarget, nullptr, nullptr);
            }
        }
        else
        {
            (*reinterpret_cast<const ActorVTable* const*>(apActor))->EndDialogue(apActor);
        }

        if (pTarget != nullptr)
            pTarget->handleRefObject.DecRefHandle();
    }
    else
    {
        (*reinterpret_cast<const ActorVTable* const*>(apActor))->EndDialogue(apActor);
    }

    return true;
}
}   // namespace f4m_140e833e0

// @f4 0x140e839d0
// AIProcess::AccessClothExtraDataCache   aiprocess_middlehigh.cpp:10174
namespace f4m_140e839e0 {
extern "C" bool TESObjectREFR_GetEditorDead(void* self);
extern "C" void* NiObjectNET_GetExtraData(void* self, void* type);
extern "C" void* DAT_145ac79d0;

struct Cls_140e839e0 {
    uint8_t unk00[8];
    uint8_t* unk08;
};

struct Vtbl_140e839e0 {
    uint8_t unk00[0x458];
    void* (*unk458)(void* self, int a);
};

extern "C" void* AIProcess_AccessClothExtraDataCache(Cls_140e839e0* self, void* arg)
{
    uint8_t* rbx = self->unk08;
    if (rbx != nullptr) {
        rbx += 0x2a0;
        if (rbx != nullptr) {
            return rbx;
        }
    }
    if (!TESObjectREFR_GetEditorDead(arg)) {
        return rbx;
    }
    Vtbl_140e839e0* vtbl = *reinterpret_cast<Vtbl_140e839e0**>(arg);
    void* rax = vtbl->unk458(arg, 0);
    if (rax == nullptr) {
        return rbx;
    }
    void* result = NiObjectNET_GetExtraData(rax, &DAT_145ac79d0);
    if (result == nullptr) {
        return rbx;
    }
    return reinterpret_cast<uint8_t*>(result) + 0x18;
}
}   // namespace f4m_140e839e0

// @f4 0x140e84940
// MiddleHighProcessData::~MiddleHighProcessData   aiprocess_middlehigh.cpp:1159
namespace f4m_140e84950 {
struct MiddleHighProcessData;
namespace PendingHeadTrackQueue {
void RemovePending(MiddleHighProcessData *) throw();
}
namespace MiddleHighUtil {
void ClearAnimationInfo(MiddleHighProcessData &) throw();
void ClearPerks(MiddleHighProcessData &) throw();
} // namespace MiddleHighUtil
class TESObjectREFR;
class IOManager;
class IOTask;
static inline void FreeStorage(void *) throw();
class HitData {
public:
  static void operator delete(void *ptr) throw() { FreeStorage(ptr); }

public:
  ~HitData() throw();
};
extern void BSTEventSource_UnregisterSink_2(void *, void *) throw();
extern void BSTEventSource_UnregisterSink_3(void *, void *) throw();
extern void BSSimpleList_RemoveAll(void *, void *, void *) throw();
extern void BSSimpleList_dtor_2(void *) throw();
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void MemoryManager_Deallocate(void *, void *, bool) throw();
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern IOManager *pIOManager;
extern void IOManager_CancelTask(IOManager *, IOTask *, void *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *) throw();
extern void BSTArray_dtor_2(void *) throw();
extern void BSTArray_dtor_3(void *) throw();
extern void BSTArray_dtor_4(void *) throw();
extern void ActiveEffectList_Revert(void *, void *) throw();
extern void BSTArray_dtor_5(void *) throw();
extern void BSTEventSource_dtor(void *) throw();
static inline void FreeStorage(void *p) throw() {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  MemoryManager_Deallocate(DAT_1438cc980, p, false);
}
struct NiObject {
  virtual ~NiObject();
  virtual void DeleteThis();
  long count;
  void Release() throw() {
    unsigned newRefCount = _InterlockedDecrement(&count);
    if (newRefCount == 0)
      DeleteThis();
  }
};
struct IntrusiveObject {
  virtual ~IntrusiveObject();
  long count;
  long DecRef() { return _InterlockedDecrement(&count); }
};
class IOTask {
public:
  virtual ~IOTask();
  char taskState[0x28];
  long count;
  long DecRef() { return _InterlockedDecrement(&count); }
};
template <class T> struct OwnedPtr {
  T *ptr;
  void clear() throw() {
    T *old = ptr;
    if (old) {
      ptr = 0;
      old->Release();
    }
  }
  ~OwnedPtr() throw() {
    if (ptr)
      ptr->Release();
  }
};
template <class T> struct CountedPtr {
  T *ptr;
  ~CountedPtr() throw() {
    T *p = ptr;
    if (p && p->DecRef() == 0)
      delete p;
  }
};
struct EventSinkOwner {
  char body[0x150];
  char moveFinished[0x10];
  char stateChanged[8];
};
class bhkCharacterController : public NiObject {
public:
  char characterState[0x30 - 0x10];
  char moveFinishSource[0xb0];
  char stateChangeSource[0x300];
  EventSinkOwner *owner;
  void ReleaseCachedCollisionObjects() throw();
};
class ActorPackage {
public:
  void *lock;
  void *package;
  char state[0x20];
  void NullOut() throw();
  ~ActorPackage() throw();
};
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Clear() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  ~HeapArray() throw() {
    Clear();
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
struct SmallAllocator {
  unsigned capacity;
  union {
    char local[16];
    void *heap;
  };
  void *GetData() {
    return capacity & 0x80000000u ? static_cast<void *>(local) : heap;
  }
};
struct GraphIDs : SmallAllocator, BSTArrayBase {
  ~GraphIDs() throw() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct ChairList : BSSimpleList<TESObjectREFR *> {
  __forceinline void Clear() throw() {
    while (m_pkNext) {
      BSSimpleList<TESObjectREFR *> *next = m_pkNext->m_pkNext;
      m_pkNext->m_pkNext = 0;
      BSSimpleList<TESObjectREFR *> *node = m_pkNext;
      if (node) {
        BSSimpleList_RemoveAll(node, 0, 0);
        FreeStorage(node);
      }
      m_pkNext = next;
    }
    m_item = 0;
  }
  __forceinline ~ChairList() throw() {
    while (m_pkNext) {
      BSSimpleList<TESObjectREFR *> *next = m_pkNext->m_pkNext;
      m_pkNext->m_pkNext = 0;
      BSSimpleList<TESObjectREFR *> *node = m_pkNext;
      if (node) {
        BSSimpleList_dtor_2(node);
        FreeStorage(node);
      }
      m_pkNext = next;
    }
    m_item = 0;
  }
};
struct DeferredHideLimb {
  static void operator delete(void *ptr) throw() { FreeStorage(ptr); }
  void *limb;
  OwnedPtr<NiObject> node, object;
  DeferredHideLimb *next;
};
struct QueuedItem {
  static void operator delete(void *ptr) throw() { FreeStorage(ptr); }
  QueuedItem *next;
  char state[0x28];
  CountedPtr<IOTask> task;
};
struct ActiveEffectList {
  char data[0x20];
  ~ActiveEffectList() throw() {
    ActiveEffectList_Revert(this, 0);
    BSTArray_dtor_5(this);
  }
};
struct EquippedArray {
  char data[24];
  ~EquippedArray() throw() { BSTArray_dtor_3(this); }
};
struct IdleRootArray {
  char data[24];
  ~IdleRootArray() throw() { BSTArray_dtor_4(this); }
};
struct GraphHandleArray {
  char data[24];
  ~GraphHandleArray() throw() { BSTArray_dtor_2(this); }
};
struct ItemArray {
  char data[24];
  ~ItemArray() throw();
};
struct InventoryEvents {
  char data[0x58];
  ~InventoryEvents() throw() { BSTEventSource_dtor(this); }
};
struct MiddleHighProcessData {
  InventoryEvents InventoryEventSource;
  OwnedPtr<NiObject> spPoseBound;
  ActorPackage RunOncePackage;
  HeapArray DeadDetectList;
  ChairList RefListChairBed;
  char motion[0x100 - 0xb8];
  CountedPtr<IntrusiveObject> spAnimResponse;
  HeapArray CommandedActorsA;
  char nodes[0x210 - 0x120];
  void *pFaceNodeSkinned;
  OwnedPtr<NiObject> pLightingProperty;
  QueuedItem *pListItemstoEquipUnequip;
  HitData *pLastHitData;
  DeferredHideLimb *pHeadDeferredHideLimb;
  ActiveEffectList ActiveEffects;
  CountedPtr<IntrusiveObject> spAnimationGraphManager;
  void *pAnimationVariableCache;
  IdleRootArray SubGraphIdleManagerRootA;
  BSSpinLock EquippedItemsLock;
  EquippedArray EquippedItems;
  HeapArray ClothExtraDataCacheA;
  GraphHandleArray SubGraphHandleA;
  GraphIDs CurrentDefaultSubGraphID, RequestedDefaultSubGraphID,
      CurrentWeaponSubGraphID, RequestedWeaponSubGraphID;
  CountedPtr<IntrusiveObject> spStanceData;
  ItemArray NodeLocationArray;
  char animation[0x3c8 - 0x370];
  void *pFaceAnimationData;
  char equipment[16];
  OwnedPtr<bhkCharacterController> spCharController;
  CountedPtr<IntrusiveObject> spPenetrationDetectUtil;
  CountedPtr<IOTask> spBodyPartPreload;
  ~MiddleHighProcessData() throw();
};
// src: PC_PDB_2019 0x140e84950
MiddleHighProcessData::~MiddleHighProcessData() throw() {
  CommandedActorsA.Clear();
  PendingHeadTrackQueue::RemovePending(this);
  if (spCharController.ptr) {
    spCharController.ptr->ReleaseCachedCollisionObjects();
    EventSinkOwner *owner = spCharController.ptr->owner;
    if (owner) {
      BSTEventSource_UnregisterSink_2(spCharController.ptr->moveFinishSource,
                    owner->moveFinished);
      BSTEventSource_UnregisterSink_3(spCharController.ptr->stateChangeSource,
                    owner->stateChanged);
    }
  }
  spCharController.clear();
  if (RunOncePackage.package)
    RunOncePackage.NullOut();
  DeadDetectList.Clear();
  pLightingProperty.clear();
  RefListChairBed.Clear();
  for (DeferredHideLimb *limb = pHeadDeferredHideLimb; limb;) {
    DeferredHideLimb *old = limb;
    limb = limb->next;
    delete old;
  }
  delete pLastHitData;
  pFaceNodeSkinned = 0;
  pFaceAnimationData = 0;
  MiddleHighUtil::ClearAnimationInfo(*this);
  MiddleHighUtil::ClearPerks(*this);
  while (QueuedItem *item = pListItemstoEquipUnequip) {
    if (item->task.ptr)
      IOManager_CancelTask(pIOManager, item->task.ptr, 0);
    pListItemstoEquipUnequip = item->next;
    delete item;
  }
}
}   // namespace f4m_140e84950

// @f4 0x140e84f20
// MiddleHighUtil::ClearAnimationInfo   aiprocess_middlehigh.cpp:394
namespace f4m_140e84f30 {
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* array);

struct ArrayField_140e84f30 {
    uint32_t flags;      
    uint32_t unk04;      
    void* data;          
    uint32_t unk10;      
    uint32_t unk14;      
    uint32_t size;       
    uint32_t unk1c;      
};

struct Container_140e84f30 {
    uint8_t unk000[0x2d0];          
    ArrayField_140e84f30 field0;    
    ArrayField_140e84f30 field1;    
    ArrayField_140e84f30 field2;    
    ArrayField_140e84f30 field3;    
};

static inline void ClearArray_140e84f30(ArrayField_140e84f30* field)
{
    void* data;
    if (field->flags & 0x80000000)
        data = (void*)((uint8_t*)field + 8);
    else
        data = field->data;

    if (data != 0) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(field);
        field->size = 0;
    }
}

void MiddleHighUtil_ClearAnimationInfo(Container_140e84f30* container)
{
    ClearArray_140e84f30(&container->field0);
    ClearArray_140e84f30(&container->field1);
    ClearArray_140e84f30(&container->field2);
    ClearArray_140e84f30(&container->field3);
}
}   // namespace f4m_140e84f30

// @f4 0x140e85010
// MiddleHighUtil::AddActorWeaponsToTargetKeywords   aiprocess_middlehigh.cpp:416
namespace f4m_140e85020 {
// src: PC_PDB_2019 0x140e85020

class IKeywordFormBase;
class TESObjectWEAP;

class BSScrapArrayAllocator {
public:
    void* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
    uint32_t m_uiPad;
    void Deallocate();
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
};

struct RefCountedBase {
    void** vtbl;
    volatile long refCount;
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    ~BSTSmartPointer() throw() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&((RefCountedBase*)p)->refCount) == 0)
            ((void (*)(RefCountedBase*, int))((RefCountedBase*)p)->vtbl[0])((RefCountedBase*)p, 1);
    }
};

class BGSObjectInstance {
public:
    void* pObject;
    BSTSmartPointer<void> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

struct MiddleHighProcessData {
    char pad000[0x280];
    BSSpinLock kEquippedLock;
    char kEquippedItems[0x18];
};

struct AIProcess {
    char pad00[0x8];
    MiddleHighProcessData* pMiddleHigh;
};

class Actor {
public:
    char pad000[0x300];
    AIProcess* pCurrentProcess;
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const throw();
};

struct LambdaCapture {
    BSScrapArray<IKeywordFormBase const*>* arKeywordBaseA;
};

extern "C" bool BSTArrayBase_SetAllocSize(void* self, BSTArrayBase::IAllocatorFunctor const& allocator, uint32_t capacity, uint32_t minCount, uint32_t itemSize) throw();
extern "C" bool BSTArray_ForEach_2(void* equippedItems, LambdaCapture const& lambda) throw();

namespace MiddleHighUtil {
    void AddItemToTargetKeywords(BGSObjectInstance const& arItem, BSScrapArray<IKeywordFormBase const*>& arKeywordBaseA) throw();
    void AddActorWeaponsToTargetKeywords(Actor const& arActor, BSScrapArray<IKeywordFormBase const*>& arKeywordBaseA) throw();
}

// src: PC_PDB_2019 0x140e85020
void MiddleHighUtil::AddActorWeaponsToTargetKeywords(Actor const& arActor, BSScrapArray<IKeywordFormBase const*>& arKeywordBaseA) throw()
{
    uint32_t needed = arKeywordBaseA.size + 2;
    if (needed > arKeywordBaseA.m_uiCapacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)&arKeywordBaseA);
        BSTArrayBase_SetAllocSize((BSTArrayBase*)&arKeywordBaseA, functor, arKeywordBaseA.m_uiCapacity, needed, 8);
    }

    AIProcess* process = arActor.pCurrentProcess;
    uint32_t oldSize = arKeywordBaseA.size;

    {
        MiddleHighProcessData* mid = process->pMiddleHigh;
        LambdaCapture cap = { &arKeywordBaseA };
        BSAutoLock<BSSpinLock> lock(mid ? &mid->kEquippedLock : 0);
        MiddleHighProcessData* mid2 = process->pMiddleHigh;
        void* items = mid2 ? &mid2->kEquippedItems : 0;
        if (items) {
            BSTArray_ForEach_2(items, cap);
        }
    }

    if (arKeywordBaseA.size == oldSize) {
        AddItemToTargetKeywords(arActor.GetUnarmedWeapon(), arKeywordBaseA);
    }
}
}   // namespace f4m_140e85020

// @f4 0x140e85140
// MiddleHighUtil::ClearShootingAction   aiprocess_middlehigh.cpp:449
namespace f4m_140e85150 {
struct Object;

struct Object
{
	char pad00[0x49b];
	unsigned char u49b;
};

unsigned __int64 Actor_ClearLookAtTarget(unsigned __int64);

void MiddleHighUtil_ClearShootingAction(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = Actor_ClearLookAtTarget(auiArg1);
	unsigned __int64 v0 = r0;
	apThis->u49b = 0;
}
}   // namespace f4m_140e85150

// @f4 0x140e85240
// MiddleHighUtil::ClearPerks   aiprocess_middlehigh.cpp:437
namespace f4m_140e85250 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t*, int*);
void MemoryManager_Deallocate(uint64_t*, void*, int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

struct Element_140e85250 {
    BSTArrayHeapAllocator allocator;   
    uint32_t unk10;                    
    uint32_t unk14;                    
};

struct Owner_140e85250 {
    uint8_t unk00[0x400];              
    Element_140e85250* elements;       
};

void MiddleHighUtil_ClearPerks(Owner_140e85250* owner)
{
    if (owner->elements == 0)
        return;

    for (uint32_t i = 0; i < 0x9e; ++i) {
        Element_140e85250* elem = &owner->elements[i];
        if (elem->allocator.data != 0) {
            elem->allocator.Deallocate();
            elem->unk10 = 0;
        }
    }

    Element_140e85250* base = owner->elements;
    if (base != 0) {
        Element_140e85250* elem = base + 0x9e;
        for (int i = 0x9d; i >= 0; --i) {
            --elem;
            if (elem->allocator.data != 0) {
                elem->allocator.Deallocate();
                elem->unk10 = 0;
            }
            BSTArrayBase_dtor(&elem->unk10);
            BSTArrayHeapAllocator_dtor(elem);
        }

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, base, 0);
    }
    owner->elements = 0;
}
}   // namespace f4m_140e85250

// @f4 0x140e85340
// MiddleHighUtil::ClearCommandedActors   aiprocess_middlehigh.cpp:466
namespace f4m_140e85350 {
// A BSTArray: the heap block first, then the element count.  src: modding community (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void MiddleHighUtil_ClearCommandedActors();
};

// Frees the array's block and empties it.
template <class T>
void BSTArray<T>::MiddleHighUtil_ClearCommandedActors()
{
    if (data) {
        Deallocate();
        size = 0;
    }
}

struct Element;
template class BSTArray<Element*>;
}   // namespace f4m_140e85350

// @f4 0x140e85370
// MiddleHighUtil::SaveQueuedItems   aiprocess_middlehigh.cpp:490
namespace f4m_140e85380 {
extern "C" void BGSSaveGameBuffer_SaveFormID(void* self, void* a, uint32_t b);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void ObjectEquipParams_SaveGame(void* self, void* writer);

struct Cls_140e85380 {
    Cls_140e85380* next;
    void* unk08;
    uint32_t unk10;
    uint8_t unk14[0x24];
    uint8_t unk38;
};

struct Writer_140e85380 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t unk14;
};

extern "C" uint32_t MiddleHighUtil_SaveQueuedItems(Cls_140e85380* self, Writer_140e85380* writer)
{
    uint32_t count = 0;
    if (self != nullptr) {
        do {
            BGSSaveGameBuffer_SaveFormID(writer, self->unk08, 0);
            uint32_t edi = writer->unk14 + 4;
            uint32_t r15d = self->unk10;
            if (edi > writer->capacity) {
                BGSSaveGameBuffer_ExpandBuffer(writer, edi);
            }
            uint32_t ecx = writer->unk14;
            uint8_t* rax = writer->data;
            *reinterpret_cast<uint32_t*>(rax + ecx) = r15d;
            writer->unk14 = edi;
            uint8_t r15b = self->unk38;
            ++edi;
            if (edi > writer->capacity) {
                BGSSaveGameBuffer_ExpandBuffer(writer, edi);
            }
            uint32_t r8d = writer->unk14;
            uint8_t* rdx = writer->data;
            *reinterpret_cast<uint8_t*>(rdx + r8d) = r15b;
            writer->unk14 = edi;
            ObjectEquipParams_SaveGame(&self->unk10, writer);
            self = self->next;
            ++count;
        } while (self != nullptr);
    }
    return count;
}
}   // namespace f4m_140e85380

// @f4 0x140e85430
// MiddleHighUtil::LoadQueuedItems   aiprocess_middlehigh.cpp:502
namespace f4m_140e85440 {
class BGSLoadFormBuffer;

class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int formID);
};
class TESBoundObject : public TESForm {};

class BGSLoadGameBuffer {
public:
    bool LoadFormID(unsigned int& formID);
    void LoadDataEndian(void* data, unsigned int size, unsigned int endian);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};

class ObjectEquipParams {
public:
    void LoadGame(BGSLoadFormBuffer* buffer);
    unsigned int formID;    // +0x00 in params (item +0x10)
    unsigned int count;     // +0x04
    unsigned __int64 unk08; // +0x08
    unsigned __int64 unk10; // +0x10
    unsigned int unk18;     // +0x18
    unsigned short unk1c;   // +0x1c
    char pad1e[2];
};

class QueuedItem {
public:
    QueuedItem* pNext;              // +0x00
    TESBoundObject* pObject;        // +0x08
    ObjectEquipParams EquipParams;  // +0x10 (0x20 bytes)
    unsigned __int64 spQueuedFiles; // +0x30
    bool bEquip;                    // +0x38
};

extern "C" void MemoryManager_UpdateInitState(char* manager, int* state);

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_1436cb140;
extern char DAT_1436cecb8;

class MiddleHighUtil {
public:
    static void LoadQueuedItems(QueuedItem*& arpItem, unsigned int auiCount, BGSLoadFormBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x140e85440
void MiddleHighUtil::LoadQueuedItems(QueuedItem*& arpItem, unsigned int auiCount, BGSLoadFormBuffer* apLoadGameBuffer)
{
    QueuedItem* head = arpItem;
    QueuedItem* item = head;

    if (auiCount != 0)
    {
        unsigned int remaining = auiCount;
        BGSLoadFormBuffer* buf = apLoadGameBuffer;
        do
        {
            --remaining;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

            QueuedItem* p = static_cast<QueuedItem*>(reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(0x40, 0, false));
            if (p)
            {
                p->pNext = 0;
                p->pObject = 0;
                p->EquipParams.formID = 0xffffffff;
                p->EquipParams.count = 1;
                p->EquipParams.unk08 = 0;
                p->EquipParams.unk10 = 0;
                p->EquipParams.unk18 = 0x10000;
                p->EquipParams.unk1c = 0;
                p->spQueuedFiles = 0;
                p->bEquip = 0;
                item = p;
            }
            else
                item = 0;

            unsigned int formID = 0;
            buf->LoadFormID(formID);
            TESForm* form = TESForm::GetFormByNumericID(formID);
            item->pObject = static_cast<TESBoundObject*>(__RTDynamicCast(form, 0,
                &DAT_1436cb140, &DAT_1436cecb8, 0));
            buf->LoadDataEndian(&item->EquipParams, 4, 4);
            buf->LoadDataEndian(&item->bEquip, 1, 1);
            item->EquipParams.LoadGame(buf);
            item->pNext = head;
            head = item;
        } while (remaining != 0);
    }

    arpItem = head;
}
}   // namespace f4m_140e85440

// @f4 0x140e85590
// MiddleHighUtil::InitLoadGame_QueuedItems   aiprocess_middlehigh.cpp:515
namespace f4m_140e855a0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

class Payload_140e855a0
{
public:
    virtual void Destroy(uint32_t flags);

    char pad08[0x28];
    volatile long refCount;             // 0x30
};

struct Node_140e855a0
{
    Node_140e855a0* next;               // 0x00
    uint64_t pending;                   // 0x08
    char pad10[0x20];
    Payload_140e855a0* payload;         // 0x30
};

struct Source_140e855a0
{
    char pad00[0x28];
    char target[8];                     // 0x28
};

void* BGSLoadFormData_GetActor(void* target) throw();
void QueuedItem_QueueFiles(Node_140e855a0* node, void* value) throw();

void MiddleHighUtil_InitLoadGame_QueuedItems(Node_140e855a0** link, Source_140e855a0* source)
{
    Node_140e855a0* node = *link;
    while (node)
    {
        if (node->pending == 0)
        {
            *link = node->next;
            Payload_140e855a0* payload = node->payload;
            if (payload && AtomicDecrement(&payload->refCount) == 0)
                payload->Destroy(1);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(node, false);
        }
        else
        {
            QueuedItem_QueueFiles(node, BGSLoadFormData_GetActor(source->target));
            link = &node->next;
        }
        node = *link;
    }
}
}   // namespace f4m_140e855a0

// @f4 0x140e85af0
// MiddleHighUtil::AddItemToTargetKeywords   aiprocess_middlehigh.cpp:405
namespace f4m_140e85b00 {
struct BSTArrayAllocatorFunctor_140e85b00 {
    void* m_o0;
    void* m_o8;
};

struct S1_140e85b00 {
    void* m_o0;
    void* m_o8;
};

struct S2_140e85b00 {
    uint8_t m_o0[8];
    void** m_o8;
    uint32_t m_o10;
    uint8_t m_o14[4];
    uint8_t m_o18;
};

extern void* DAT_142c49db8;
extern void* BGSKeywordForm_GetFormAsKeywordForm(void*);
extern void* BGSKeywordForm_GetInstanceKeywordData(void*, void*);
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

void MiddleHighUtil_AddItemToTargetKeywords(S1_140e85b00* a1, S2_140e85b00* a2) {
    void* v1 = BGSKeywordForm_GetFormAsKeywordForm(a1->m_o0);
    if (v1) {
        void* v2 = BGSKeywordForm_GetInstanceKeywordData(v1, a1->m_o8);
        if (v2) {
            void* v3 = (char*)v2 + 8;
            if (v3) {
                BSTArrayAllocatorFunctor_140e85b00 functor;
                functor.m_o0 = &DAT_142c49db8;
                functor.m_o8 = a2;
                uint32_t idx = BSTArrayBase_AddUninitialized(&a2->m_o18, &functor, a2->m_o10, 8);
                if (idx != (uint32_t)-1) {
                    void** slot = &a2->m_o8[idx];
                    if (slot) {
                        *slot = v3;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140e85b00

// @f4 0x140e85b90
// <lambda_9c73b281a42b8a557e536febecfc1c3d>::operator()   aiprocess_middlehigh.cpp:423
namespace f4m_140e85ba0 {
extern "C" void MiddleHighUtil_AddItemToTargetKeywords(void* self, void* obj, uint32_t val);

struct FUN_140e85ba0_Param {
    uint8_t unk00[0x38];
    uint32_t flags;
};

struct FUN_140e85ba0_Obj {
    uint8_t unk00[0x10];
    FUN_140e85ba0_Param* param;
};

extern "C" int lambda_9c73b281_op_call(void* self, FUN_140e85ba0_Obj* obj)
{
    FUN_140e85ba0_Param* param = obj->param;
    uint32_t val = param->flags >> 2;
    if ((val & 1) != 0) {
        void* rdx_val = *(void**)self;
        MiddleHighUtil_AddItemToTargetKeywords(obj, rdx_val, val);
    }
    return 1;
}
}   // namespace f4m_140e85ba0

// @f4 0x140e85c10
// QueuedItem::QueueFiles   aiprocess_middlehigh.cpp:538
namespace f4m_140e85c20 {
extern void *AllocateDefaultAlignedBytes(unsigned __int64 size) throw();

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 0 };

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY priority, QueuedFile *parent, bool queued) throw();
  virtual ~QueuedFile() throw();
  void QueueMe() throw();
  static void *operator new(unsigned __int64 size) { return AllocateDefaultAlignedBytes(size); }
  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
  T *operator->() const { return ptr; }
  BSTSmartPointer &operator=(T *next) {
    if (ptr != next) {
      T *old = ptr;
      if (next)
        _InterlockedIncrement(&next->refCount);
      ptr = next;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *ptr;
};

class TESModel {
public:
  char data[8];
};

struct BSModelDB {
  struct DBTraits {
    struct ArgsType {
      int lod;
      unsigned loadLevel;
      unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1,
          createFadeNode : 1, loadTextures : 1;
      ArgsType(int aLod = 0, unsigned aLoadLevel = 0, bool aPrepare = true, bool aFaceGen = false,
               bool aErrorMarker = true, bool aProcess = true, bool aFade = false, bool aTextures = true)
          : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare), faceGenModel(aFaceGen),
            useErrorMarker(aErrorMarker), performProcess(aProcess), createFadeNode(aFade),
            loadTextures(aTextures) {}
    };
  };
};

namespace TESModelDB {
class TESQueuedHandles : public QueuedFile {
public:
  void AddRequest(TESModel *apTESModel, const BSModelDB::DBTraits::ArgsType &arArgs) throw();
};
} // namespace TESModelDB

template <class T> class BSAutoQueuedResourceCollection {
public:
  explicit BSAutoQueuedResourceCollection(QueuedFile *aParent, unsigned priority)
      : spHandles(), parent(aParent), flags(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spHandles.ptr)
      spHandles.ptr->QueueMe();
  }
  T &operator*() throw();
  const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &operator->() throw();
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spHandles;
  QueuedFile *parent;
  unsigned flags;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles {};
} // namespace AnimationSystemUtils
typedef BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> ModelQueue;
class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm {};
class TESRace;
class Actor : public TESObjectREFR {
public:
  char actorData[0x418 - sizeof(TESForm)];
  TESRace *pRace;
};
class BGSObjectInstanceExtra;
class ExtraDataList;
class BGSInventoryItem;
class TESObjectARMA;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
struct RangedData {
  TESBoundObject *pOverrideProjectile;
};
class WeaponInstanceData : public TBO_InstanceData {
public:
  char weaponSettings[0x98 - sizeof(TBO_InstanceData)];
  RangedData *pRangedData;
};
class TESObjectWEAP : public TESBoundObject {
public:
  char weaponComponents[0x198 - sizeof(TESBoundObject)];
  TESBoundObject *GetOverrideProjectile(const WeaponInstanceData *data) const {
    if (data && data->pRangedData)
      return data->pRangedData->pOverrideProjectile;
    if (WeaponData.pRangedData)
      return WeaponData.pRangedData->pOverrideProjectile;
    return 0;
  }
  WeaponInstanceData WeaponData;
};
class TESAmmo : public TESBoundObject {
public:
  char ammoComponents[0x160 - sizeof(TESBoundObject)];
  TESBoundObject *pProjectile;
};
class TESObjectARMO : public TESBoundObject {
public:
  char armorComponents[0x2a8 - sizeof(TESBoundObject)];
  struct Addon {
    unsigned short index;
    TESObjectARMA *pArmorAddon;
  } *addons;
  unsigned capacity;
  unsigned allocationState;
  unsigned count;
};
namespace ModelLoader {
class BoundObjectInfo {
public:
  TESModel *model;
  int eLODFadeMult;
  bool bUseFirstPersonModelIfAvailable;
  BoundObjectInfo(TESBoundObject *, TESObjectREFR *, bool) throw();
};
} // namespace ModelLoader
extern Actor *TESObjectREFR_pPlayerRefr;
extern BGSInventoryItem const *TESObjectREFR_GetInventoryItem(TESObjectREFR const *, TESBoundObject const *) throw();
extern ExtraDataList *BGSInventoryItem_GetExtraDataAt(BGSInventoryItem const *, unsigned) throw();
extern BGSObjectInstanceExtra *ExtraDataList_GetExtraData(ExtraDataList const *, unsigned char) throw();
extern TBO_InstanceData *ExtraDataList_GetInstanceData(ExtraDataList const *) throw();
extern bool TESObjectARMA_UseModel(TESObjectARMA *, TESRace *) throw();
extern int Actor_GetSex(Actor const *) throw();
extern TESModel *TESObjectARMA_GetBipedTESModel(TESObjectARMA *, int) throw();
extern unsigned BGSObjectInstanceExtra_Queue(BGSObjectInstanceExtra const *, TESModelDB::TESQueuedHandles &,
                              BSModelDB::DBTraits::ArgsType &, bool) throw();
class QueuedItem {
public:
  QueuedItem *pNext;
  TESBoundObject *pObject;
  struct {
    unsigned uiStackID;
    char equipState[28];
  } EquipParams;
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spQueuedFiles;
  bool bEquip;
  bool QueueFiles(Actor *) throw();
};
// src: PC_PDB_2019 0x140e85c20
bool QueuedItem::QueueFiles(Actor *apActor) throw() {
  if (!apActor || !pObject || !bEquip)
    return false;
  int type = pObject->cFormType;
  if (type != 29 && type != 34 && type != 43 && type != 44)
    return false;
  IO_TASK_PRIORITY priority = static_cast<IO_TASK_PRIORITY>(apActor != TESObjectREFR_pPlayerRefr);
  spQueuedFiles = new QueuedFile(priority, 0, true);
  ModelQueue queued(spQueuedFiles.ptr, priority);
  ModelLoader::BoundObjectInfo info(pObject, apActor, false);
  BSModelDB::DBTraits::ArgsType args(info.eLODFadeMult);
  const BGSInventoryItem *item = TESObjectREFR_GetInventoryItem(apActor, pObject);
  BGSObjectInstanceExtra *extra = 0;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerGamebryoRefCount> instance;
  if (item) {
    ExtraDataList *list = BGSInventoryItem_GetExtraDataAt(item, EquipParams.uiStackID);
    extra = list ? ExtraDataList_GetExtraData(list, 0x35) : 0;
    if (list)
      instance = ExtraDataList_GetInstanceData(list);
  }
  TESBoundObject *object = pObject;
  if (object->cFormType == 34) {
    queued->AddRequest(info.model, args);
  } else if (object->cFormType == 43) {
    args.createFadeNode = true;
    queued->AddRequest(info.model, args);
    TESObjectWEAP *weapon = static_cast<TESObjectWEAP *>(pObject);
    WeaponInstanceData *data = static_cast<WeaponInstanceData *>(instance.ptr);
    if (TESBoundObject *projectile = weapon->GetOverrideProjectile(data)) {
      ModelLoader::BoundObjectInfo projinfo(projectile, apActor, false);
      queued->AddRequest(info.model, args);
    }
  } else if (object->cFormType == 44) {
    queued->AddRequest(info.model, args);
    TESBoundObject *projectile = static_cast<TESAmmo *>(pObject)->pProjectile;
    if (projectile) {
      ModelLoader::BoundObjectInfo projinfo(projectile, apActor, false);
      queued->AddRequest(info.model, args);
    }
  } else {
    TESRace *race = apActor->pRace;
    BSModelDB::DBTraits::ArgsType armorargs(info.eLODFadeMult, 0, false);
    TESObjectARMO *armor = static_cast<TESObjectARMO *>(object);
    for (unsigned i = 0; i < armor->count; ++i) {
      TESObjectARMA *addon = armor->addons[i].pArmorAddon;
      if (TESObjectARMA_UseModel(addon, race))
        queued->AddRequest(TESObjectARMA_GetBipedTESModel(addon, Actor_GetSex(apActor)), armorargs);
    }
  }
  if (extra)
    BGSObjectInstanceExtra_Queue(extra, *queued, args, apActor == TESObjectREFR_pPlayerRefr);
  return true;
}
}   // namespace f4m_140e85c20

// @f4 0x140e86160
// <lambda_b16b6260333e268f8acbbaf987841c6a>::operator()   aiprocess_middlehigh.cpp:1987
namespace f4m_140e86170 {
struct TargetStruct
{
    uint8_t unk00[0x10];
    uint8_t unk10;
    uint8_t unk11;
};

extern "C" bool lambda_b16b6260_op_call(void* rcx, TargetStruct* rdx)
{
    if (rdx->unk10 != 0 && rdx->unk11 != 0)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_140e86170

// @f4 0x140e86180
// <lambda_b16b6260333e268f8acbbaf987841c6a>::<helper_func_cdecl>   aiprocess_middlehigh.cpp:1987
namespace f4m_140e86190 {
struct TargetStruct
{
    uint8_t unk00[0x10];
    uint8_t unk10;
    uint8_t unk11;
};

extern "C" bool lambda_b16b6260(TargetStruct* self)
{
    if (self->unk10 != 0 && self->unk11 != 0)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_140e86190

// @f4 0x140e861c0
// <lambda_13756b5e0cef6223bd1f8b6d42647e90>::operator()   aiprocess_middlehigh.cpp:2090
namespace f4m_140e861d0 {
extern "C" void* BSTObjectArena_Reserve(void* a);

extern "C" int lambda_13756b5e_op_call(void** a, void** b)
{
    void* result = BSTObjectArena_Reserve(*a);
    if (result)
        *(void**)result = *b;
    return 1;
}
}   // namespace f4m_140e861d0

// @f4 0x140e86200
// <lambda_78bb82ffefafb1a28a9ebec808b74b2a>::operator()   aiprocess_middlehigh.cpp:2098
namespace f4m_140e86210 {
uint64_t BSTObjectArena_Reserve(uint64_t);

uint32_t lambda_78bb82ff_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = BSTObjectArena_Reserve(value1);
    if (!(callResult1 == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(callResult1) = value3;
        return 1;
    }
    return 1;
}
}   // namespace f4m_140e86210

// @f4 0x140e86240
// <lambda_c5ad06f00d0798807c6c638cc3de9be8>::operator()   aiprocess_middlehigh.cpp:2204
namespace f4m_140e86250 {
struct A { void* p0; };
struct B { uint8_t unknown0[0x18]; uint32_t f18; void* f20; };
void EquippedWeaponData_GenerateFireLocationData(void* a, void* b, B* c, uint32_t d);
// Dispatches the pair through the resolver.
int lambda_c5ad06f0_op_call(A* a, B* b)
{
    EquippedWeaponData_GenerateFireLocationData(b->f20, a->p0, b, b->f18);
    return 1;
}
}   // namespace f4m_140e86250

// @f4 0x140e86270
// <lambda_282d8ff615a626a71b30877342c2476f>::operator()   aiprocess_middlehigh.cpp:2224
namespace f4m_140e86280 {
struct Object_140e86280;
struct Object2_140e86280;
struct Object3_140e86280;

struct Object_140e86280
{
    uint8_t pad0[0x20];
    Object2_140e86280* m20; // +0x20
};

struct Object2_140e86280
{
    uint8_t pad0[0x40];
    Object3_140e86280* m40; // +0x40
    uint8_t pad48[0x8];
    int m50; // +0x50
};

struct Object3_140e86280
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void AnimationStanceFireLocationData_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);

int lambda_282d8ff6_op_call(void* apArg1, Object_140e86280* apArg2)
{
    void* value8 = apArg2->m20;
    void* value9 = apArg2->m20->m40;
    if (apArg2->m20->m40 != 0)
    {
        Object2_140e86280* value6 = apArg2->m20;
        void* value7 = apArg2->m20->m40;
        if (apArg2->m20->m50 != 0)
        {
            void* value = apArg2->m20;
            void* value2 = &apArg2->m20->m40->m8;
            int value3 = apArg2->m20->m50;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                AnimationStanceFireLocationData_dtor(cur);
                cur = (uint8_t*)cur + 0x30;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = (Object2_140e86280*)value;
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&value6->m40);
        value6->m50 = 0;
        value8 = value6;
        value9 = value7;
    }
    return 1;
}
}   // namespace f4m_140e86280

// @f4 0x140e862e0
// <lambda_282d8ff615a626a71b30877342c2476f>::<helper_func_cdecl>   aiprocess_middlehigh.cpp:2224
namespace f4m_140e862f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
    uint8_t pad48[0x8];
    int m50; // +0x50
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void AnimationStanceFireLocationData_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);

// src: PC_PDB_2019 names this the helper_func_cdecl of a lambda in AIProcess_MiddleHigh.cpp (parameter
// arEquippedWeapon), which has no name a source can spell, so the placeholder stays
int lambda_282d8ff6(Object* apArg1)
{
    void* value8 = apArg1->m20;
    void* value9 = apArg1->m20->m40;
    if (apArg1->m20->m40 != 0)
    {
        Object2* value6 = apArg1->m20;
        void* value7 = apArg1->m20->m40;
        if (apArg1->m20->m50 != 0)
        {
            void* value = apArg1->m20;
            void* value2 = &apArg1->m20->m40->m8;
            int value3 = apArg1->m20->m50;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                AnimationStanceFireLocationData_dtor(cur);
                cur = (uint8_t*)cur + 0x30;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = (Object2*)value;
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&value6->m40);
        value6->m50 = 0;
        value8 = value6;
        value9 = value7;
    }
    return 1;
}
}   // namespace f4m_140e862f0

// @f4 0x140e86500
// <lambda_3eca36aa206777bd5e9334d92dd40b53>::operator()   aiprocess_middlehigh.cpp:3637
namespace f4m_140e86510 {
uint64_t AIProcess_EnterCombat(uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t lambda_3eca36aa_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x300);
    if (value2 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value3);
    AIProcess_EnterCombat(value2, value1, value5, value6);
    return 1;
}
}   // namespace f4m_140e86510

// @f4 0x140e86540
// `anonymous namespace'::DoKnockAction   aiprocess_middlehigh.cpp:3835
namespace f4m_140e86550 {
extern void* TESObjectREFR_pPlayerRefr;
extern void* DAT_1458ceb28;
extern void* DAT_142c4a2a8[];
extern void* DAT_142c4a270[];

struct GameState_140e86550 {
    uint8_t unk00[0x358];
    void* field358;
};

union FloatBits_140e86550 {
    float f;
    uint32_t u;
};

struct ActionData_140e86550 {
    void* vtable;
    uint8_t unk08[0x20];
    void* string28;
    void* string30;
    uint32_t unk38;
    uint32_t unk3c;
    __m128i unk40;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
};

extern "C" void PlayerCamera_StartBleedoutMode(void* obj);
extern "C" GameState_140e86550* BSTSingletonImplicit_QInstance_2();
extern "C" void ActionInput_ctor(void* action, uint32_t type, void* arg, void* field, uint64_t zero, uint32_t floatBits);
extern "C" void BSFixedString_ctor_2(void* str);
extern "C" void TESActionData_DoIt(void* action);
extern "C" void ActionInput_dtor(void* action);
extern "C" void BSFixedString_dtor(void* str);

// src: PC_PDB_2019 0x140e86550
void DoKnockAction_f(void* arg)
{
    if (arg == TESObjectREFR_pPlayerRefr)
        PlayerCamera_StartBleedoutMode(DAT_1458ceb28);

    GameState_140e86550* state = BSTSingletonImplicit_QInstance_2();

    ActionData_140e86550 action;
    FloatBits_140e86550 zeroBits;
    zeroBits.f = 0.0f;

    ActionInput_ctor(&action, 2, arg, state->field358, 0, zeroBits.u);

    BSFixedString_ctor_2(&action.string28);
    BSFixedString_ctor_2(&action.string30);

    void* tesVtable = DAT_142c4a2a8;
    action.unk40 = _mm_castps_si128(_mm_setzero_ps());
    action.vtable = tesVtable;
    action.unk38 = 0;
    action.unk50 = 0;
    action.unk58 = 0;

    TESActionData_DoIt(&action);

    action.vtable = DAT_142c4a270;

    BSFixedString_dtor(&action.string30);
    BSFixedString_dtor(&action.string28);

    ActionInput_dtor(&action);
}
}   // namespace f4m_140e86550

// @f4 0x140e86730
// `anonymous namespace'::SetupKnockOutCharController   aiprocess_middlehigh.cpp:4050
namespace f4m_140e86740 {
extern "C" void* Actor_GetCharController();
extern "C" void bhkCharacterController_UpdateState(void* self);
extern "C" uint32_t hknpCharacterContext_getState(void* self);
extern "C" void* hknpCharacterStateManager_getState(void* self, uint32_t index);
extern "C" __m128 DAT_142d42640;
extern "C" float fHk2BSScaleSC;

struct Cls_140e86740 {
    uint8_t unk00[0x2a0];
    uint8_t unk2a0[0x18];
    void* unk2b8;
    uint8_t unk2c0[0x40];
    uint32_t unk300;
    uint32_t unk304;
    uint8_t unk308[0x20];
    float unk328;
    uint32_t unk32c;
};

extern "C" void SetupKnockOutCharController_f()
{
    void* obj = Actor_GetCharController();
    if (obj == nullptr) {
        return;
    }
    Cls_140e86740* self = static_cast<Cls_140e86740*>(obj);
    self->unk304 = 2;
    bhkCharacterController_UpdateState(self);
    void** vtbl = *reinterpret_cast<void***>(self);
    self->unk300 &= 0xfffffeffU;
    __m128 tmp;
    self->unk32c = 0;
    reinterpret_cast<void(*)(void*, __m128*, uint8_t)>(vtbl[0x33])(self, &tmp, 1);
    void* rbx = self->unk2b8;
    __m128 v = _mm_and_ps(DAT_142d42640, tmp);
    __m128 s1 = _mm_shuffle_ps(v, v, 0x4e);
    __m128 o1 = _mm_or_ps(s1, v);
    __m128 s2 = _mm_shuffle_ps(o1, o1, 0xb1);
    __m128 o2 = _mm_or_ps(s2, o1);
    float scale = _mm_cvtss_f32(o2) * fHk2BSScaleSC;
    self->unk328 = scale;
    uint32_t idx = hknpCharacterContext_getState(&self->unk2a0);
    void* res = hknpCharacterStateManager_getState(rbx, idx);
    void** vtbl2 = *reinterpret_cast<void***>(res);
    reinterpret_cast<void(*)(void*, void*)>(vtbl2[9])(res, self);
}
}   // namespace f4m_140e86740

// @f4 0x140e86f50
// <lambda_2811bfb7ec39dca4fc5f67a3f068e7b5>::operator()   aiprocess_middlehigh.cpp:4380
namespace f4m_140e86f60 {
struct Local10;
class Arg1;

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

class Arg1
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
	virtual void V48(unsigned int);
};

void bhkNPCollisionObject_GetCollisionFilterInfo(Arg1*, void*);
void bhkNPCollisionObject_SetMotionType(Arg1*, unsigned int);

unsigned int lambda_2811bfb7_op_call(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	bhkNPCollisionObject_GetCollisionFilterInfo(apArg1, &kLocal10);
	unsigned int v0 = (kLocal10.u0 & 0xffffff88) | 8;
	kLocal10.u0 = v0;
	apArg1->V48(v0);
	bhkNPCollisionObject_SetMotionType(apArg1, 2);
	return 0;
}
}   // namespace f4m_140e86f60

// @f4 0x140e86fa0
// <lambda_2811bfb7ec39dca4fc5f67a3f068e7b5>::<helper_func_cdecl>   aiprocess_middlehigh.cpp:4386
namespace f4m_140e86fb0 {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, uint32_t* out);
extern "C" void bhkNPCollisionObject_SetMotionType(void* self, uint32_t value);

extern "C" int32_t lambda_2811bfb7(void* self)
{
    uint32_t flags;
    bhkNPCollisionObject_GetCollisionFilterInfo(self, &flags);
    flags = (flags & 0xFFFFFF88U) | 8U;
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*VFunc)(void*, uint32_t);
    VFunc func = reinterpret_cast<VFunc>(reinterpret_cast<uint8_t*>(vtable[0x180 / 8]));
    func(self, flags);
    bhkNPCollisionObject_SetMotionType(self, 2);
    return 0;
}
}   // namespace f4m_140e86fb0

// @f4 0x140e87010
// <lambda_de09f20b3a8c66d354a03e02ae7fb9c6>::operator()   aiprocess_middlehigh.cpp:5414
namespace f4m_140e87020 {
// Tuning constants shared by the movement sampler.  src: reasoned name
extern "C" float DAT_143719758;
extern "C" float DAT_143719770;
extern "C" float DAT_143719788;
extern "C" float DAT_1437197a0;
extern "C" float DAT_1437197b8;
extern "C" const float DAT_142c81a7c;
extern "C" const char DAT_142c49190[];

float CombatAIFormulas_Interpolate(float a, float b, float c, float d, float e);

// Four state floats sampled from the moving target.  src: reasoned name
struct SampleSource {
    char pad000[0x12c];
    float f12c;
    float f130;
    float f134;
    float f138;
};

// Per-node sampling state; only active nodes are sampled.  src: reasoned name
struct SampleNode {
    uint8_t active;
    char pad001[3];
    float limit;
    char pad008[0x18];
    SampleSource* source;
};

// Link from the root to a sample node.  src: reasoned name
struct ChainLink {
    char pad000[0x28];
    SampleNode* node;
};

// Root of the sampling chain.  src: reasoned name
struct ChainRoot {
    char pad000[0x20];
    ChainLink* link;
};

// Adds one movement sample to the accumulated value.  src: reasoned name
int lambda_de09f20b_op_call(float** accum, ChainRoot* root)
{
    SampleNode* node = root->link->node;
    if (!node)
        return 1;

    SampleSource* src = node->source;
    if (!src)
        return 1;

    // Inactive nodes are skipped unless they are still closer than the limit.
    if (!node->active) {
        float limit = -DAT_143719758;
        if (limit >= node->limit)
            return 1;
    }

    float* dst = *accum;
    float a = src->f12c;
    float b = src->f130;
    float c = src->f134;
    *dst += CombatAIFormulas_Interpolate(src->f138, DAT_143719770, DAT_143719788, DAT_1437197a0, DAT_1437197b8)
            * ((b + a + c) * DAT_142c81a7c);
    return 1;
}
}   // namespace f4m_140e87020

// @f4 0x140e87410
// <lambda_d9fb567901e8fadb46218bb23b7692c6>::operator()   aiprocess_middlehigh.cpp:5837
namespace f4m_140e87420 {
struct Arg1;
struct Object;
struct Type2_0;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	unsigned int u0;
};

unsigned __int64 ActiveEffect_QEffectSetting(unsigned __int64);
unsigned int MagicSystem_CheckEffectFlares(unsigned __int64);

unsigned int lambda_d9fb5679_op_call(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 r0 = ActiveEffect_QEffectSetting(apArg1->u0);
	unsigned __int64 v0 = r0;
	unsigned int r1 = MagicSystem_CheckEffectFlares(v0);
	apThis->p0->u0 = apThis->p0->u0 | (unsigned int)r1;
	return 1;
}
}   // namespace f4m_140e87420

// @f4 0x140e87560
// `anonymous namespace'::EvaluateReferenceforSitSleep   aiprocess_middlehigh.cpp:8490
namespace f4m_140e87570 {
struct Ref {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74();
    virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125();
    virtual bool IsRestricted();                    // +0x3f0
};
struct Obj {
    char pad0[16];
    unsigned int flags;                             // +0x10
    char pad14[204];
    __int64 location;                               // +0xe0
};
struct Query {
    Ref* ref;                                       // +0x00
    char set[32];                                   // +0x08
    bool strict;                                    // +0x28
};

bool BSTArray_Add_4(void*, Obj**);
bool TESFurniture_CanSitOn(__int64);
bool TESFurniture_CanSleepOn(__int64);
__int64 TESObjectREFR_GetSpace(void*);
bool TESObjectREFR_HasFreeMarker(Obj*, int);
bool TESObjectREFR_IsFurniture(Obj*);
bool TESObjectREFR_IsAnOwner(Obj*, Ref*, bool, int);
bool Actor_CanChildUseObject(Ref*, Obj*);
bool IsInArray_f(void*, Obj**);

bool EvaluateReferenceforSitSleep_f(Obj* obj, Query* q)
{
    Obj* self = obj;     // obj's own slot is address-taken below
    if (q == 0)
        return false;
    if (self == 0)
        return false;
    unsigned int flags = self->flags;
    if ((unsigned char)(flags >> 5) & 1)
        return false;
    if ((unsigned char)(flags >> 14) & 1)
        return false;
    if ((unsigned char)(flags >> 11) & 1)
        return false;
    if (q->ref->IsRestricted() && !Actor_CanChildUseObject(q->ref, self))
        return false;
    if (IsInArray_f(q->set, &obj))
        return false;
    if (!TESObjectREFR_IsFurniture(self) || !TESObjectREFR_HasFreeMarker(self, 0) || !TESObjectREFR_IsAnOwner(self, q->ref, true, 0))
        return false;
    __int64 refCell = TESObjectREFR_GetSpace(q->ref);
    if (TESObjectREFR_GetSpace(self) != refCell)
        return false;
    __int64 loc = self->location;
    if (q->strict) {
        if (TESFurniture_CanSitOn(loc))
            goto add;
        if (q->strict)
            return false;
    }
    if (!TESFurniture_CanSleepOn(loc))
        return false;
add:
    BSTArray_Add_4(q->set, &obj);
    return false;
}
}   // namespace f4m_140e87570

// @f4 0x140e876a0
// `anonymous namespace'::FindDoorsToSendYellAlarm   aiprocess_middlehigh.cpp:8899
namespace f4m_140e876b0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned); // src: symbol map (MemoryManager::Allocate)

struct FormData_140e876b0 {
	uint8_t unk00[0x1a];
	uint8_t type; // 1a
};

struct Form_140e876b0 {
	uint8_t unk00[0x10];
	uint32_t flags; // 10
	uint8_t unk14[0xcc];
	FormData_140e876b0* data; // e0
};

struct Node_140e876b0 {
	Node_140e876b0(Form_140e876b0* item) : form(item), next(0) {}
	Form_140e876b0* form; // 00
	Node_140e876b0* next; // 08
};

extern Form_140e876b0* MiddleHighProcessData_DoorRefListCrime;
extern Node_140e876b0* DAT_145ac79a0;

void* TESObjectREFR_GetTeleport(Form_140e876b0* form);

bool FindDoorsToSendYellAlarm_f(Form_140e876b0* form)
{
	if (form && !((uint8_t)(form->flags >> 5) & 1) && !((uint8_t)(form->flags >> 14) & 1) &&
	    form->data->type == 0x20 && TESObjectREFR_GetTeleport(form)) {
		if (MiddleHighProcessData_DoorRefListCrime) {
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false);
			Node_140e876b0* node = memory ? new (memory) Node_140e876b0(MiddleHighProcessData_DoorRefListCrime) : 0;
			node->next = DAT_145ac79a0;
			DAT_145ac79a0 = node;
		}
		MiddleHighProcessData_DoorRefListCrime = form;
	}
	return false;
}
}   // namespace f4m_140e876b0

// @f4 0x140e87950
// <lambda_72b2000f6e0d7112f16d1136000f6c40>::operator()   aiprocess_middlehigh.cpp:9976
namespace f4m_140e87960 {
// src: reasoned layout from this function: the object whose +0x28 value is released
struct ReleasedValueHolder {
    uint8_t unk00[0x28];
    void* value;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct ReleasedValueEvent {
    uint8_t unk00[0x20];
    ReleasedValueHolder* holder;   // 20
};

void DeferredDeleter_Add_3(void* value);   // releases the value

// src: the function's name is not known. Releases the holder's +0x28 value (DeferredDeleter_Add_3), clears it and returns 1.
uint32_t lambda_72b2000f_op_call(void* owner, ReleasedValueEvent* event)
{
    ReleasedValueHolder* holder = event->holder;
    DeferredDeleter_Add_3(holder->value);
    holder->value = 0;
    return 1;
}
}   // namespace f4m_140e87960

// @f4 0x140e87980
// <lambda_72b2000f6e0d7112f16d1136000f6c40>::<helper_func_cdecl>   aiprocess_middlehigh.cpp:9988
namespace f4m_140e87990 {
uint64_t DeferredDeleter_Add_3(uint64_t);

uint32_t lambda_72b2000f(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x28);
    DeferredDeleter_Add_3(value2);
    *reinterpret_cast<uint64_t*>(value1 + 0x28) = 0;
    return 1;
}
}   // namespace f4m_140e87990

// @f4 0x140e879e0
// <lambda_c0f2f1ccf17e8df7eee975e85343c510>::operator()   aiprocess_middlehigh.cpp:10088
namespace f4m_140e879f0 {
uint64_t NiObjectNET_GetExtraData(uint64_t, uint64_t);
uint64_t BSTObjectArena_Reserve_2(uint64_t);

extern unsigned char BSClothExtraData_ExtraDataStr[];

uint32_t lambda_c0f2f1cc_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = NiObjectNET_GetExtraData(arg2, reinterpret_cast<uintptr_t>(BSClothExtraData_ExtraDataStr));
    if (callResult1 == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t callResult2 = BSTObjectArena_Reserve_2(value2);
    if (callResult2 == 0) {
        return 0;
    }
    *reinterpret_cast<uint64_t*>(callResult2) = callResult1;
    return 0;
}
}   // namespace f4m_140e879f0

// @f4 0x140e87a40
// <lambda_8fe55e6d25e303dcb51782a5501c1194>::operator()   aiprocess_middlehigh.cpp:10106
namespace f4m_140e87a50 {
// The third argument's record; only the pointer at +0x30 is used.
// src: reasoned name
struct TargetRecord {
    char pad00[0x30];  // +0x00
    void* target;      // +0x30
};

// The holder whose first field is the value to report.  src: reasoned name
struct ValueHolder {
    void* value;  // +0x00
};

// Reports a value to the target.  src: reasoned name
extern "C" void BSVisit_TraverseScenegraphAVObjects(void* target, void** value);

// Reports the holder's value through the record's target.  src: reasoned name
bool ReportValue(ValueHolder* self, void* unused, TargetRecord* record)
{
    void* value = self->value;
    BSVisit_TraverseScenegraphAVObjects(record->target, &value);
    return true;
}
}   // namespace f4m_140e87a50

// @f4 0x140e87a80
// <lambda_6edc271223f5d7331bb7f2dac675c051>::operator()   aiprocess_middlehigh.cpp:10109
namespace f4m_140e87a90 {
class NiExtraData;
class BSClothExtraData;

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
};

class NiAVObject : public NiObjectNET
{
};

enum BSVisitControl
{
    BSVISIT_CONTINUE = 0,
    BSVISIT_STOP = 1
};

class lambda_6edc271223f5d7331bb7f2dac675c051;

struct BSTObjectArenaScrapAlloc
{
    void* pAllocator;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(T* apCur, Page* apPage) : pCur(apCur), pPage(apPage) {}
        iterator(const iterator& aRhs) : pCur(aRhs.pCur), pPage(aRhs.pPage) {}
        T& operator*() const { return *pCur; }
        bool operator==(const iterator& aRhs) const { return pCur == aRhs.pCur; }
        bool operator!=(const iterator& aRhs) const { return pCur != aRhs.pCur; }
        iterator& operator++()
        {
            ++pCur;
            if (pCur >= pPage->kItems + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pCur = pPage->kItems;
            }
            return *this;
        }

        T* pCur;
        Page* pPage;
    };

    T* NormalizedEnd() const
    {
        T* pEnd = pWrite;
        if (pTail && pEnd >= pTail->kItems + N && pTail->pNext)
            pEnd = pTail->pNext->kItems;
        return pEnd;
    }

    iterator end() const { return iterator(NormalizedEnd(), 0); }
    iterator begin() const
    {
        return pRead == pWrite ? end() : iterator(pHead ? pRead : 0, pHead);
    }

    __forceinline unsigned int Find(const T aItem) const
    {
        unsigned int uiIndex = 0;
        iterator it = begin();
        iterator itEnd = end();
        for (; it != itEnd; ++uiIndex, ++it) {
            if (*it == aItem)
                return uiIndex;
        }
        return (unsigned int)-1;
    }

private:
    friend class lambda_6edc271223f5d7331bb7f2dac675c051;
    void* Reserve();
public:

    Page* pHead;     // +0x08
    void* pUnk10;    // +0x10
    Page* pTail;     // +0x18
    void* pUnk20;    // +0x20
    T* pWrite;       // +0x28
    T* pRead;        // +0x30
};

extern BSFixedString BSClothExtraData_ExtraDataStr;

class lambda_6edc271223f5d7331bb7f2dac675c051
{
public:
    BSVisitControl operator()(NiAVObject* apObj) const;

    BSTObjectArena<BSClothExtraData*, BSTObjectArenaScrapAlloc, 32>& kArena;
};

// src: PC_PDB_2019 0x140e87a90
BSVisitControl lambda_6edc271223f5d7331bb7f2dac675c051::operator()(NiAVObject* apObj) const
{
    BSClothExtraData* pExtra = (BSClothExtraData*)apObj->GetExtraData(BSClothExtraData_ExtraDataStr);
    if (pExtra && kArena.Find(pExtra) == (unsigned int)-1) {
        void* pSlot = kArena.Reserve();
        if (pSlot)
            *(BSClothExtraData**)pSlot = pExtra;
    }
    return BSVISIT_CONTINUE;
}
}   // namespace f4m_140e87a90

// @f4 0x140e87c20
// <lambda_a63e5e22a5b47a5ff15b6a38ac80703b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e87c30 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a63e5e22_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e87c30

// @f4 0x140e87ca0
// <lambda_0144167efafc915be564c11e15ff2372>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e87cb0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0144167e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e87cb0

// @f4 0x140e87e20
// <lambda_73d12bbcaacda2f90c9ec0b6f3cbfa1d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e87e30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_73d12bbc_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e87e30

// @f4 0x140e87e40
// <lambda_73d12bbcaacda2f90c9ec0b6f3cbfa1d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e87e50 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_73d12bbc(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e87e50

// @f4 0x140e87e70
// <lambda_bef645e392f4150625d3ee178765888b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e87e80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bef645e3_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e87e80

// @f4 0x140e88050
// <lambda_b0ccfa3fc6b75fb6191ae534292a3eac>::operator()   tesobjectrefr.h:1015
namespace f4m_140e88060 {
// src: PC_PDB_2019 0x140e88060
// <lambda_b0ccfa3fc6b75fb6191ae534292a3eac>::operator()  (Game/AI/AIProcess_MiddleHigh.cpp)

struct StreamState {
    uint8_t unk00[0x20];
    uint32_t windowBits;
};

struct StreamHeader {
    void* buffer;
    StreamState* state;
};

struct StreamSource {
    uint32_t windowBits;
    uint32_t pad04;
    void* buffer;
};

struct StreamMarker {
    void* buffer;
};

extern uint8_t InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage[];
extern uint8_t InventoryUserUIUtils_ItemChangeComparator_iAmmoValue[];
void InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(StreamHeader* header, void* unused, void* a, void* b);

struct StreamPair {
    int32_t lambda_b0ccfa3f_op_call(const StreamSource* source);

    StreamHeader* header;
    StreamMarker* marker;
};

int32_t StreamPair::lambda_b0ccfa3f_op_call(const StreamSource* source) {
    int32_t result = 1;
    if (source) {
        StreamHeader* current = header;
        void* buffer = source->buffer;
        uint32_t bits = source->windowBits;
        current->buffer = buffer;
        if (current->state) {
            current->state->windowBits = bits < 1 ? 1 : bits;
        }
        if (header->buffer == marker->buffer) {
            InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(header, 0, InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage, InventoryUserUIUtils_ItemChangeComparator_iAmmoValue);
            result = 0;
        }
        return result;
    }
    return result;
}
}   // namespace f4m_140e88060

// @f4 0x140e880d0
// <lambda_88b1d2a3729b097309bd32a5f4fb2b9f>::operator()   aiprocess.h:1453
namespace f4m_140e880e0 {
struct Object;
struct Type1_0;
struct Arg1;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
};

void EquippedWeaponData_GenerateFireLocationData(unsigned __int64, unsigned __int64, Arg1*, unsigned int);

unsigned int lambda_88b1d2a3_op_call(Object* apThis, Arg1* apArg1)
{
	EquippedWeaponData_GenerateFireLocationData(apArg1->u20, apThis->p0->u0, apArg1, apArg1->u18);
	return 1;
}
}   // namespace f4m_140e880e0

// @f4 0x140e88110
// <lambda_92ca08233004f8e04b08debfefcdd21e>::operator()   aiprocess.h:1453
namespace f4m_140e88120 {
struct Object_140e88120;
struct Object2_140e88120;
struct Object3_140e88120;

struct Object_140e88120
{
    uint8_t pad0[0x20];
    Object2_140e88120* m20; // +0x20
};

struct Object2_140e88120
{
    uint8_t pad0[0x40];
    Object3_140e88120* m40; // +0x40
    uint8_t pad48[0x8];
    int m50; // +0x50
};

struct Object3_140e88120
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void AnimationStanceFireLocationData_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);

int lambda_92ca0823_op_call(void* apArg1, Object_140e88120* apArg2)
{
    void* value8 = apArg2->m20;
    void* value9 = apArg2->m20->m40;
    if (apArg2->m20->m40 != 0)
    {
        Object2_140e88120* value6 = apArg2->m20;
        void* value7 = apArg2->m20->m40;
        if (apArg2->m20->m50 != 0)
        {
            void* value = apArg2->m20;
            void* value2 = &apArg2->m20->m40->m8;
            int value3 = apArg2->m20->m50;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                AnimationStanceFireLocationData_dtor(cur);
                cur = (uint8_t*)cur + 0x30;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = (Object2_140e88120*)value;
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&value6->m40);
        value6->m50 = 0;
        value8 = value6;
        value9 = value7;
    }
    return 1;
}
}   // namespace f4m_140e88120

// @f4 0x140e88260
// <lambda_8f8fe5622c2dd7dad6d75cd13915c737>::operator()   aiprocess.h:1453
namespace f4m_140e88270 {
// src: reasoned layout from this function: the object whose +0x28 value is released
struct ReleasedValueHolder {
    uint8_t unk00[0x28];
    void* value;   // 28
};

// src: reasoned layout from this function: the second argument (the holder at +0x20)
struct ReleasedValueEvent {
    uint8_t unk00[0x20];
    ReleasedValueHolder* holder;   // 20
};

void DeferredDeleter_Add_3(void* value);   // releases the value

// src: the function's name is not known. Releases the holder's +0x28 value (DeferredDeleter_Add_3), clears it and returns 1.
uint32_t lambda_8f8fe562_op_call(void* owner, ReleasedValueEvent* event)
{
    ReleasedValueHolder* holder = event->holder;
    DeferredDeleter_Add_3(holder->value);
    holder->value = 0;
    return 1;
}
}   // namespace f4m_140e88270

// @f4 0x140e88350
// <lambda_f28200fbd777c2adb0a6c5ca502364e3>::operator()   aiprocess.h:1441
namespace f4m_140e88360 {
uint64_t EquippedWeaponData_GenerateFireLocationData(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t lambda_f28200fb_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value2 + 0x1a);
    if (value4 != static_cast<uint8_t>(static_cast<uint32_t>(value3))) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8);
    EquippedWeaponData_GenerateFireLocationData(value7, value9, arg2, value6);
    return 1;
}
}   // namespace f4m_140e88360

// @f4 0x140e88500
// <lambda_9f6bf713165069722b240c37c6e667d4>::operator()   aiprocess.h:1441
namespace f4m_140e88510 {
extern "C" void DeferredDeleter_Add_3(void* self);

extern "C" int lambda_9f6bf713_op_call(void** self, void** other)
{
    uint8_t* a = reinterpret_cast<uint8_t*>(*self);
    uint8_t* b = reinterpret_cast<uint8_t*>(*other);
    if (b[0x1A] == *a) {
        uint8_t* obj = reinterpret_cast<uint8_t*>(other[4]);
        DeferredDeleter_Add_3(*reinterpret_cast<void**>(obj + 0x28));
        *reinterpret_cast<void**>(obj + 0x28) = nullptr;
    }
    return 1;
}
}   // namespace f4m_140e88510

// @f4 0x140e88a70
// BSTObjectArena<BSClothExtraData *,BSTObjectArenaScrapAlloc,32>::CopyTo<BSTArrayHeapAllocator>   bstobjectarena.h:259
namespace f4m_140e88a80 {
class BSClothExtraData;
class ScrapHeap;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140e88a80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown140e88a80Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<BSClothExtraData*, BSTArrayHeapAllocator>.
class Unknown140e88a80Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<BSClothExtraData*,BSTArrayHeapAllocator>::SetSize)
    bool BSTArray_SetSize_2(uint32_t auiSize);

    uint32_t GetSize() const { return size; }
    void Add(BSClothExtraData* const& item)
    {
        Unknown140e88a80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(BSClothExtraData*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            BSClothExtraData** pSlot = static_cast<BSClothExtraData**>(data) + index;
            if (pSlot) {
                *pSlot = item;
            }
        }
    }
    bool SetAllocSize(uint32_t auiSize)
    {
        if (capacity < auiSize) {
            Unknown140e88a80Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = this;
            return BSTArrayBase_SetAllocSize(this, functor, capacity, auiSize, sizeof(BSClothExtraData*));
        }
        return true;
    }
    BSClothExtraData*& operator[](uint32_t auiIndex) { return static_cast<BSClothExtraData**>(data)[auiIndex]; }
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<BSClothExtraData*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x140e88a80
class Unknown140e88a80Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        BSClothExtraData* cBuffer[32];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(BSClothExtraData** apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        BSClothExtraData* const& operator*() const { return *pPos; }
        const_iterator& operator++()
        {
            BSClothExtraData** pEnd = pPage->cBuffer + 32;
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        BSClothExtraData** pPos;
        Page* pPage;
    };

    const_iterator end() const
    {
        BSClothExtraData** pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + 32) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    // Copies every object of the arena into arDestArray; false when arDestArray cannot grow.
    bool BSTObjectArena_CopyTo(Unknown140e88a80Array& arDestArray) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    BSClothExtraData** pCurrAddPos;
    BSClothExtraData** pCurrHeadPos;
    uint32_t Size;
};

bool Unknown140e88a80Arena::BSTObjectArena_CopyTo(Unknown140e88a80Array& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.GetSize() >= Size) {
        uint32_t i = 0;
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            arDestArray[i++] = *it;
        }
        arDestArray.BSTArray_SetSize_2(Size);
        bResult = true;
    } else if (arDestArray.SetAllocSize(Size)) {
        uint32_t i = 0;
        uint32_t uiOldSize = arDestArray.GetSize();
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            if (i < uiOldSize) {
                arDestArray[i++] = *it;
            } else {
                arDestArray.Add(*it);
            }
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_140e88a80

// @f4 0x140e88eb0
// Find<CommandedActorData,ArrayEqualFunctor<CommandedActorData,CommandedActorData>,BSTArrayHeapAllocator,CommandedActorData>   bstarrayalg.h:197
namespace f4m_140e88ec0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride10FromIndex_140e88ec0(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 4 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140e88ec0

// @f4 0x140e88f00
// Find<CommandedActorData,BSTArrayHeapAllocator,CommandedActorData>   bstarrayalg.h:220
namespace f4m_140e88f10 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride10(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 4 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140e88f10

// @f4 0x140e89010
// BSTArray<EquippedItem,BSScrapArrayAllocator>::ForEach<<lambda_026f3c468e7b6d1da743ab4be7a6115d> >   bstarray.h:700
namespace f4m_140e89020 {
// A 40-byte array entry; its fields are not known yet.
struct Entry_140dd2080_140e89020 {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner_140dd2080_140e89020 {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int lambda_026f3c46_op_call(void* context, Entry_140dd2080_140e89020* entry);

int BSTArray_ForEach_3(Owner_140dd2080_140e89020* owner, void* context) {
    Entry_140dd2080_140e89020* last = 0;
    Entry_140dd2080_140e89020* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry_140dd2080_140e89020*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry_140dd2080_140e89020*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = lambda_026f3c46_op_call(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140e89020

// @f4 0x140e89090
// BSTArray<SubgraphIdentifier,BSTSmallArrayHeapAllocator<16> >::ForEach<<lambda_13756b5e0cef6223bd1f8b6d42647e90> >   bstarray.h:700
namespace f4m_140e890a0 {
// src: PC_PDB_2019 0x140e890a0

namespace BSContainer {
enum ForEachResult {
    kContinue = 0,
    kStop = 1
};
}

typedef struct {
    void* heap;
    void* Allocate(unsigned int size) const;
} BSTObjectArenaScrapAlloc;

typedef struct {
    void* value;
} SubgraphIdentifier;

template <class T, class Allocator, int PageSize>
class BSTObjectArena : public Allocator {
public:
    typedef struct Page {
        T items[PageSize];
        Page* pNext;
    } Page;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned int flags;
    unsigned int pad04;
    void* data;
    unsigned int capacity;
    unsigned int pad14;
};

typedef BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32> Arena;
typedef struct {
    Arena* arena;
} Lambda_140e890a0;

typedef struct {
    SubgraphIdentifier const* p;
} IterRef;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const* begin() const
    {
        if (size == 0)
            return 0;
        if (flags & 0x80000000)
            return (T const*)&data;
        return (T const*)data;
    }

    T const* end() const
    {
        if (size == 0)
            return 0;
        T const* base;
        if (flags & 0x80000000)
            base = (T const*)&data;
        else
            base = (T const*)data;
        return base + size;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor const& functor) const
    {
        IterRef itRef = { begin() };
        const SubgraphIdentifier* endPtr = end();
        for (; itRef.p != endPtr; ++itRef.p)
        {
            Arena* arena = functor.arena;
            if (!arena->pCurr || arena->pCurrAddPos == arena->pCurr->items + 32)
            {
                Arena::Page* page = arena->pAvail;
                if (page)
                {
                    arena->pAvail = page->pNext;
                }
                else
                {
                    page = (Arena::Page*)arena->Allocate(sizeof(Arena::Page));
                }
                if (page)
                {
                    page->pNext = 0;
                    *arena->ppTail = page;
                    arena->ppTail = &page->pNext;
                }
                else
                {
                    page = 0;
                }
                arena->pCurr = page;
                arena->pCurrAddPos = page->items;
                if (!arena->pCurrHeadPos)
                    arena->pCurrHeadPos = page->items;
            }
            SubgraphIdentifier* slot = arena->pCurrAddPos;
            ++arena->Size;
            arena->pCurrAddPos = slot + 1;
            if (slot)
                *slot = *itRef.p;
        }
        return BSContainer::kStop;
    }
};

template BSContainer::ForEachResult BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >::ForEach<Lambda_140e890a0>(Lambda_140e890a0 const& functor) const;
}   // namespace f4m_140e890a0

// @f4 0x140e891b0
// BSTArray<NiPointer<Actor>,BSScrapArrayAllocator>::ForEach<<lambda_3eca36aa206777bd5e9334d92dd40b53> >   bstarray.h:700
namespace f4m_140e891c0 {
struct Part {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* handler;      // 300
};

struct Args {
    void** first;
    void** second;
};

struct PartArray {
    void* unk00;
    Part** data;        // 08
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;      // 18
    Part** begin() { return size == 0 ? 0 : data; }
    Part** end() { return size == 0 ? 0 : data + size; }
};

void AIProcess_EnterCombat(void* handler, Part* part, void* a, void* b) throw();

int BSTArray_ForEach_4(PartArray* self, Args* args)
{
    Part** it = self->begin();
    Part** last = self->end();
    while (it != last) {
        if ((*it)->handler)
            AIProcess_EnterCombat((*it)->handler, *it, *args->first, *args->second);
        ++it;
    }
    return 1;
}
}   // namespace f4m_140e891c0

// @f4 0x140e89220
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_57b7808ea232f4e3668bc1d53d991951> >   bstarray.h:712
namespace f4m_140e89230 {
// BSTArray_ForEach_5: hands each item of an array whose object has the filter's type to lambda_de09f20b_op_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t lambda_de09f20b_op_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? lambda_de09f20b_op_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach_5(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach_5(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e89230

// @f4 0x140e892c0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_64846c0f9e1c1500651dd051abec68c7> >   bstarray.h:712
namespace f4m_140e89690 {
struct Info_140e89690 {
	char pad[0x1a];
	uint8_t kind;
};

struct Entry_140e89690 {
	Info_140e89690* info;
	char pad[0x20];
};

struct Handler_140e89690 {
	int x;
};

struct Context_140e89690 {
	uint8_t* kind;
	Handler_140e89690** handler;
};

int lambda_98c64b43_op_call(Handler_140e89690* handler, Entry_140e89690* entry);

struct Entries_140e89690 {
	Entry_140e89690* data;
	uint32_t pad8;
	uint32_t pad0c;
	uint32_t size;

	Entry_140e89690* begin() { return size == 0 ? 0 : data; }
	Entry_140e89690* end() { return size == 0 ? 0 : data + size; }

	int BSTArray_ForEach_6(Context_140e89690* ctx);
};

int Entries_140e89690::BSTArray_ForEach_6(Context_140e89690* ctx)
{
	Entry_140e89690* it = begin();
	Entry_140e89690* last = end();
	int result = 1;
	for (; it != last; ++it) {
		if (it->info->kind == *ctx->kind)
			result = lambda_98c64b43_op_call(*ctx->handler, it);
		else
			result = 1;
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_140e89690

// @f4 0x140e893e0
// BSTArray<SubgraphIdentifier,BSTSmallArrayHeapAllocator<16> >::ForEach<<lambda_78bb82ffefafb1a28a9ebec808b74b2a> >   bstarray.h:700
namespace f4m_140e89350 {
// src: PC_PDB_2019 0x140e89350

struct BSTObjectArenaScrapAlloc {
    void* heap;
    void* Allocate(unsigned int size) const;
};

struct SubgraphIdentifier {
    void* value;
};

template <class T, class Allocator, int PageSize>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        T items[PageSize];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned int flags;
    unsigned int pad04;
    void* data;
    unsigned int capacity;
    unsigned int pad14;
};

typedef BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32> Arena;
struct ForEachFunctor {
    Arena* arena;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const* begin() const
    {
        if (size == 0)
            return 0;
        if (flags & 0x80000000)
            return (T const*)&data;
        return (T const*)data;
    }

    T const* end() const
    {
        if (size == 0)
            return 0;
        T const* base;
        if (flags & 0x80000000)
            base = (T const*)&data;
        else
            base = (T const*)data;
        return base + size;
    }
};

struct IterRef {
    SubgraphIdentifier const* p;
};

unsigned int BSTArray_ForEach_8(
    BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> > const* self,
    ForEachFunctor const& functor)
{
    IterRef itRef = { self->begin() };
    const SubgraphIdentifier* end = self->end();
    for (; itRef.p != end; ++itRef.p)
    {
        Arena* arena = functor.arena;
        if (!arena->pCurr || arena->pCurrAddPos == arena->pCurr->items + 32)
        {
            Arena::Page* page = arena->pAvail;
            if (page)
            {
                arena->pAvail = page->pNext;
            }
            else
            {
                page = (Arena::Page*)arena->Allocate(sizeof(Arena::Page));
            }
            if (page)
            {
                page->pNext = 0;
                *arena->ppTail = page;
                arena->ppTail = &page->pNext;
            }
            else
            {
                page = 0;
            }
            arena->pCurr = page;
            arena->pCurrAddPos = page->items;
            if (!arena->pCurrHeadPos)
                arena->pCurrHeadPos = page->items;
        }
        SubgraphIdentifier* slot = arena->pCurrAddPos;
        ++arena->Size;
        arena->pCurrAddPos = slot + 1;
        if (slot)
            *slot = *itRef.p;
    }
    return true;
}
}   // namespace f4m_140e89350

// @f4 0x140e89500
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_9c73b281a42b8a557e536febecfc1c3d> >   bstarray.h:712
namespace f4m_140e89470 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class TESForm;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140e89470Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A keyword list.  src: f4decomp_symbols.json (BGSKeywordForm::GetFormAsKeywordForm)
class BGSKeywordForm {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

// src: f4decomp_symbols.json (QueryObjectOrFallback)
void* QueryObjectOrFallback(void* apObject, void* apFallback);

// The object the lookup returns; the part the lambda collects sits at 0x08.
class Unknown140e89470Base {
public:
    void* unk00;
};

class Unknown140e89470Part {
public:
    void* unk00;
};

class Unknown140e89470Object : public Unknown140e89470Base, public Unknown140e89470Part {
};

// A BSScrapArray of the collected parts.
class Unknown140e89470Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(Unknown140e89470Part* apPart)
    {
        Unknown140e89470Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown140e89470Part*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Unknown140e89470Part** slot = static_cast<Unknown140e89470Part**>(pBuffer) + index;
            if (slot) {
                *slot = apPart;
            }
        }
    }
};

// A BSTArray<BGSEquipSlot*>.
class Unknown140e89470SlotArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An equip slot.  src: PC_PDB_2019 BGSEquipSlot (uiFlags at 0x38)
class BGSEquipSlot {
public:
    bool GetFlag(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    Unknown140e89470SlotArray ParentSlotA;
    uint32_t uiFlags;
};

// An object and its instance data.  src: PC_PDB_2019 BGSObjectInstance
struct BGSObjectInstance {
    TESForm* pObject;
    void* spInstanceData;
};

// One equipped item.  src: PC_PDB_2019 EquippedItem
struct EquippedItem {
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    uint32_t EquipIndex;
    void* spData;
};

// The lambda: collects the keyword part of every equipped item whose slot has flag bit 2.
struct Unknown140e89470Lambda {
    void operator()(EquippedItem& arItem) const
    {
        if (arItem.pEquipSlot->GetFlag(2)) {
            Unknown140e89470Array& arParts = *pParts;
            BGSKeywordForm* pKeywords = BGSKeywordForm::GetFormAsKeywordForm(arItem.Item.pObject);
            if (pKeywords) {
                Unknown140e89470Part* pPart = static_cast<Unknown140e89470Object*>(QueryObjectOrFallback(pKeywords, arItem.Item.spInstanceData));
                if (pPart) {
                    arParts.Add(pPart);
                }
            }
        }
    }

    Unknown140e89470Array* pParts;
};

// A position in the array.
class Unknown140e89470Iterator {
public:
    explicit Unknown140e89470Iterator(EquippedItem* item) : item(item) {}
    EquippedItem& operator*() const { return *item; }
    Unknown140e89470Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140e89470Iterator& other) const { return item != other.item; }

    EquippedItem* item;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown140e89470Result {
    kStop = 0,
    kContinue = 1,
};

// A BSTArray<EquippedItem> on the heap allocator.
class Unknown140e89470Items : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140e89470Iterator begin()
    {
        EquippedItem* first = nullptr;
        if (size) {
            first = static_cast<EquippedItem*>(data);
        }
        return Unknown140e89470Iterator(first);
    }
    Unknown140e89470Iterator end()
    {
        EquippedItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<EquippedItem*>(data) + size;
        }
        return Unknown140e89470Iterator(last);
    }

    // Calls the lambda on every item.  src: PC_PDB_2019 0x140e89470 (BSTArray<EquippedItem>::ForEach)
    Unknown140e89470Result BSTArray_ForEach_2(Unknown140e89470Lambda& functor);
};

Unknown140e89470Result Unknown140e89470Items::BSTArray_ForEach_2(Unknown140e89470Lambda& functor)
{
    for (auto& item : *this) {
        functor(item);
    }
    return kContinue;
}
}   // namespace f4m_140e89470

// @f4 0x140e89610
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_9f6bf713165069722b240c37c6e667d4> >   bstarray.h:712
namespace f4m_140e89580 {
class MuzzleFlash;

namespace DeferredDeleter {
    void Add(const MuzzleFlash* mf);
}

struct FormObj {
    uint8_t pad00[0x1A];
    uint8_t formType;
};

struct WeaponInstance {
    uint8_t pad00[0x28];
    MuzzleFlash* muzzleFlash;
};

struct EquippedEntry {
    FormObj* form;
    uint8_t pad08[0x18];
    WeaponInstance* instance;
};

struct EquippedArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    EquippedEntry* begin() {
        if (size == 0) {
            return nullptr;
        }
        return reinterpret_cast<EquippedEntry*>(data);
    }
    EquippedEntry* end() {
        if (size == 0) {
            return nullptr;
        }
        return reinterpret_cast<EquippedEntry*>(data) + size;
    }
};

struct FilterCtx {
    uint8_t* targetFormType;
};

uint32_t BSTArray_ForEach_9(EquippedArray* arr, FilterCtx* ctx) {
    EquippedEntry* it = arr->begin();
    EquippedEntry* end = arr->end();
    for (; it != end; ++it) {
        if (it->form->formType == *ctx->targetFormType) {
            WeaponInstance* inst = it->instance;
            DeferredDeleter::Add(inst->muzzleFlash);
            inst->muzzleFlash = nullptr;
        }
    }
    return 1;
}
}   // namespace f4m_140e89580

// @f4 0x140e896a0
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_b2d0fd8a81ab6495cca2bfe78c87c697> >   bstarray.h:712
namespace f4m_140e89610 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach_10(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e89610

// @f4 0x140e89720
// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_d9fb567901e8fadb46218bb23b7692c6> >   bstarray.h:700
namespace f4m_140e89730 {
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

// A spell, potion, enchantment or other magic item.  src: RTTI
class MagicItem;

// One effect of a magic item.  src: modding community (CommonLibF4, name)
class EffectItem;

// A magic effect form.  src: RTTI
class EffectSetting;

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
struct BSTSmartPointerIntrusiveRefCount;

// A pointer that holds a reference on its object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// An effect that is running on a target.  src: RTTI; layout src: reasoned
class ActiveEffect {
public:
    // ActiveEffect::QEffectSetting  // src: modding community (Buffout 4 PDB)
    EffectSetting* ActiveEffect_QEffectSetting();
    // ActiveEffect::GetMagnitude  // src: modding community (Buffout 4 PDB)
    float ActiveEffect_GetMagnitude();
    // ActiveEffect::Dispel  // src: modding community (Buffout 4 PDB)
    void ActiveEffect_Dispel(bool force);

    uint8_t pad00[0x48];
    MagicItem* spell;    // src: reasoned (+0x48)
    EffectItem* effect;  // src: reasoned (+0x50)
};

namespace MagicSystem {
// MagicSystem::CheckEffectFlares  // src: modding community (Buffout 4 PDB)
uint32_t MagicSystem_CheckEffectFlares(EffectSetting* effect);
}

// The array of a target's active effects.  src: modding community (Buffout 4 PDB, name)
class ActiveEffectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTSmartPointer<ActiveEffect> Item;

    bool empty() const { return size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(data) + size; }

    // BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<_lambda_x_>  // src: modding community
    // (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BSTArray_ForEach_11(F& functor);
};

// The lambda of 0x140e89730: gathers the flare flags of the active effects (its type has no name in C++).
struct EffectFlares {
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect>& item)
    {
        uint32_t flares = MagicSystem::MagicSystem_CheckEffectFlares(item->ActiveEffect_QEffectSetting());
        flags |= flares;
        return BSContainer::kContinue;
    }

    uint32_t& flags;
};

// Calls the lambda on each active effect until it says to stop.
template <>
BSContainer::ForEachResult ActiveEffectArray::BSTArray_ForEach_11<EffectFlares>(EffectFlares& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Item& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140e89730

// @f4 0x140e89790
// ActiveEffectList::ForEach<<lambda_d9fb567901e8fadb46218bb23b7692c6> >   magictarget.h:69
namespace f4m_140e897a0 {
class EffectSetting;

class ActiveEffect
{
public:
    EffectSetting* ActiveEffect_QEffectSetting() const;
};

uint32_t MagicSystem_CheckEffectFlares(const EffectSetting*);
namespace MagicSystem
{
    enum FlareType { kNone = 0 };
    
}

struct ActiveEffectPtr
{
    ActiveEffect* p;
};

struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator { ActiveEffectPtr* p; iterator(ActiveEffectPtr* a) : p(a) {} bool operator!=(const iterator& o) const { return p != o.p; } void operator++() { ++p; } ActiveEffectPtr& operator*() const { return *p; } };
    iterator begin() { return !size ? 0 : (ActiveEffectPtr*)data; }
    iterator end() { return !size ? 0 : (ActiveEffectPtr*)data + size; }
};

class ActiveEffectList
{
public:
    EffectArray DataA;
    uint8_t ucIterating;
};

struct Functor
{
    uint32_t* pFlags;
    void operator()(ActiveEffect* e) const { uint32_t f = MagicSystem_CheckEffectFlares(e->ActiveEffect_QEffectSetting()); *pFlags |= f; }
};

void ActiveEffectList_ForEach(ActiveEffectList* list, const Functor& arFunctor)
{
    ++list->ucIterating;
    for (ActiveEffectPtr& e : list->DataA)
        arFunctor(e.p);
    --list->ucIterating;
}
}   // namespace f4m_140e897a0

// @f4 0x140e89810
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_e094dfab9a41fa92c881aea37ec873bb> >   bstarray.h:712
namespace f4m_140e89820 {
struct Target_140e89820
{
    char pad00[0x1a];
    uint8_t kind;               // 0x1a
};

struct Item_140e89820
{
    Target_140e89820* target;   // 0x00
    char pad08[0x20];
};

struct Context_140e89820;
int lambda_fe7b3b38_op_call(Context_140e89820* context, Item_140e89820* item);

struct KindVisitor_140e89820
{
    const uint8_t* kind;        // 0x00
    Context_140e89820** context; // 0x08

    int operator()(Item_140e89820* item)
    {
        int result = 1;
        if (item->target->kind == *kind)
            result = lambda_fe7b3b38_op_call(*context, item);
        return result;
    }
};

struct ItemArray_140e89820
{
    Item_140e89820* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    Item_140e89820* begin() { return size == 0 ? 0 : data; }
    Item_140e89820* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach_12(ItemArray_140e89820* list, KindVisitor_140e89820& visit)
{
    Item_140e89820* it = list->begin();
    Item_140e89820* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (it->target->kind == *visit.kind)
            result = lambda_fe7b3b38_op_call(*visit.context, it);
        else
            result = 1;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e89820

// @f4 0x140e898b0
// BSTArray<EquippedItem,BSScrapArrayAllocator>::ForEach<<lambda_e232aac21399607187c788e62a77e6da> >   bstarray.h:700
namespace f4m_140e898c0 {
// A 40-byte array entry; its fields are not known yet.
struct Entry_140dd2080_140e898c0 {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner_140dd2080_140e898c0 {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int lambda_e232aac2_op_call(void* context, Entry_140dd2080_140e898c0* entry);

int BSTArray_ForEach_13(Owner_140dd2080_140e898c0* owner, void* context) {
    Entry_140dd2080_140e898c0* last = 0;
    Entry_140dd2080_140e898c0* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry_140dd2080_140e898c0*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry_140dd2080_140e898c0*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = lambda_e232aac2_op_call(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140e898c0

// @f4 0x140e89930
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_e3b6c30c3c7068fb722a596a4c699b6a> >   bstarray.h:712
namespace f4m_140e89940 {
// src: PC_PDB_2019 0x140e89940

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class TESObjectWEAP {
public:
    char pad[0x1a];
    unsigned char type;
};

class AnimationStanceFireLocationData {
public:
    char pad[0x28];
};

struct BSTTuple {
    unsigned int first;
    char pad[4];
    AnimationStanceFireLocationData second;  // +0x08, sizeof tuple = 0x30
};

// The nested BSTArray at component+0x40: data at +0x00, size at +0x10.
struct AnimArray {
    BSTTuple* data;      // +0x00
    uint32_t capacity;   // +0x08
    char pad[4];         // +0x0c
    uint32_t size;       // +0x10
    char pad2[0x28];
};

// Component at +0x20 of EquippedItem.
struct EquippedItemComponentReal {
    char pad[0x40];
    AnimArray array;     // +0x40
};

struct EquippedItem {
    TESObjectWEAP* object;                 // +0x00
    char pad[0x18];                        // +0x08
    EquippedItemComponentReal* component;  // +0x20, sizeof = 0x28
};

struct LambdaFunctor {
    unsigned char const* type;
};

// Single-field wrapper to make the iterator win callee-saved rbx.
struct IterRef {
    EquippedItem* p;
};

extern "C" void AnimationStanceFireLocationData_dtor(void*);

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult BSTArray_ForEach_14(BSTArrayT<EquippedItem, BSTArrayHeapAllocator> const* self, LambdaFunctor const& functor)
{
    IterRef itRef = { self->begin() };
    EquippedItem* last = self->end();
    for (; itRef.p != last; ++itRef.p) {
        EquippedItem* it = itRef.p;
        if (it->object->type == *functor.type) {
            AnimArray* a = &it->component->array;
            BSTTuple* p = a->data;
            if (p) {
                unsigned int cnt = a->size;
                if (cnt) {
                    char* q = (char*)p + 8;
                    size_t n = cnt;
                    do {
                        AnimationStanceFireLocationData_dtor(q);
                        q += 0x30;
                    } while (--n);
                }
                ((BSTArrayHeapAllocator*)a)->Deallocate();
                a->size = 0;
            }
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace f4m_140e89940

// @f4 0x140e89a10
// BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_e7e5ec9945f93af76d1b110b544f55b6> >   bstarray.h:700
namespace f4m_140e89a20 {
// BSTArray_ForEach_15: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).

struct RefCounted
{
	void* vtable;
	uint32_t refCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t lambda_e7e5ec99_op_call(void* visitor, NiPointer<RefCounted> entry);

uint32_t BSTArray_ForEach_15(EntryArray* entries, void* visitor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, visitor]() { return lambda_e7e5ec99_op_call(visitor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_140e89a20

// @f4 0x140e89ab0
// ExtraInteraction::ForEach<<lambda_e7e5ec9945f93af76d1b110b544f55b6> >   extradataobjects.h:3379
namespace f4m_140e89ac0 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void BSTArray_ForEach_15(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction_ForEach(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_15(owner->part, argument);
}
}   // namespace f4m_140e89ac0

// @f4 0x140e89b20
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_f28200fbd777c2adb0a6c5ca502364e3> >   bstarray.h:712
namespace f4m_140e89b30 {
struct Actor;
struct Owner;

struct Subject
{
    uint8_t GetType() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1a); }
};

struct Entry
{
    Subject* subject;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    Owner* owner;
};

void EquippedWeaponData_GenerateFireLocationData(Owner* owner, Actor* actor, Entry& entry, uint32_t value);

struct EntryArray
{
    Entry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Entry* begin()
    {
        Entry* first = 0;
        if (size)
            first = data;
        return first;
    }

    Entry* end()
    {
        Entry* last = 0;
        if (size)
            last = data + size;
        return last;
    }
};

struct MatchCapture
{
    const uint8_t* type;
    Actor*** actor;
};

int BSTArray_ForEach_16(EntryArray& entries, const MatchCapture& capture)
{
    for (Entry& entry : entries)
    {
        if (entry.subject->GetType() == *capture.type)
            EquippedWeaponData_GenerateFireLocationData(entry.owner, **capture.actor, entry, entry.unk18);
    }
    return 1;
}
}   // namespace f4m_140e89b30

// @f4 0x140e89de0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<SetAmmoItemInfoFunctor>   bstarray.h:688
namespace f4m_140e89df0 {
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

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t formID;  // src: modding community (TESForm, +0x14)
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {

    TESForm* object;
    void* stacks;
};

namespace InventoryUserUIUtils {
// Compares items for the item card.  src: modding community (Buffout 4 PDB)
class ItemChangeComparator {
public:
    // InventoryUserUIUtils::ItemChangeComparator::SetItemInfoHelper  // src: modding community (Buffout 4 PDB)
    static void InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(BGSInventoryItem& item, uint32_t stackIndex, float& value, int32_t& count);
};
}

// The ammo value and count shown on the item card.  src: reasoned
extern float InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage;
extern int32_t InventoryUserUIUtils_ItemChangeComparator_iAmmoValue;

// Puts the ammo item's information on the item card.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct SetAmmoItemInfoFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (item.object == ammo) {
            InventoryUserUIUtils::ItemChangeComparator::InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(item, 0, InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage, InventoryUserUIUtils_ItemChangeComparator_iAmmoValue);
            result = BSContainer::kStop;
        }
        return result;
    }

    TESForm* ammo;
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<SetAmmoItemInfoFunctor>(SetAmmoItemInfoFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140e89df0

// @f4 0x140e8a130
// BGSEquipSlot::ForEachBaseSlot<<lambda_ef5c1925c7d23c99927830a2f1cbae9e>,<lambda_44942d8161c1230c9bb0a6d124d1aab1> >   bgsequipslot.h:126
namespace f4m_140e8a140 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140e8a140

// @f4 0x140e8a200
// BipedAnim::ForEachBipedObject<<lambda_8fe55e6d25e303dcb51782a5501c1194> >   bipedanim.h:189
namespace f4m_140e8a210 {
struct F4BlkSlot58 {
    void* target;
    unsigned char unk08[0x50];
};

struct F4BlkOwner {
    unsigned char unk00[0x40];
    F4BlkSlot58 slots[44];
};

void BSVisit_TraverseScenegraphAVObjects(void* target, const unsigned __int64* value);

void BipedAnim_ForEachBipedObject(F4BlkOwner* self, const unsigned __int64* value) {
    for (int i = 0; i < 44; ++i) {
        unsigned __int64 tmp = *value;
        BSVisit_TraverseScenegraphAVObjects(self->slots[i].target, &tmp);
    }
}
}   // namespace f4m_140e8a210

// @f4 0x140e8a2e0
// TESContainer::ForEachContainerObject<<lambda_b0ccfa3fc6b75fb6191ae534292a3eac> >   tescontainer.h:183
namespace f4m_140e8a2f0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

void InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(const BGSInventoryItem& arItem, unsigned int auiStackIndex, float& arfValue, int& ariCount);   // InventoryUserUIUtils::ItemChangeComparator::SetItemInfoHelper (protected)

extern float InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage;   // the compared item's value
extern int InventoryUserUIUtils_ItemChangeComparator_iAmmoValue;     // the compared item's count

// The lambda in AIProcess_MiddleHigh.cpp that records the item information of the object.
struct SetItemInfoFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arItem.pObject == pObject)
        {
            InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(arItem, 0, InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage, InventoryUserUIUtils_ItemChangeComparator_iAmmoValue);
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    TESBoundObject* pObject;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the functor.
class lambda_b0ccfa3fc6b75fb6191ae534292a3eac
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
            eResult = rFunctor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    const SetItemInfoFunctor& rFunctor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x140e8a2f0
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_b0ccfa3fc6b75fb6191ae534292a3eac>(const lambda_b0ccfa3fc6b75fb6191ae534292a3eac& arFunc);
}   // namespace f4m_140e8a2f0

// @f4 0x140e8a490
// AIProcess::ForEachEquippedItem<<lambda_18ba0da57a9fc322f42465810a6a0d1c> >   aiprocess.h:1438
namespace f4m_140e8a4a0 {
// Holds the spin lock for its scope (null lock allowed).
struct BSAutoLock_140e8a4a0
{
    explicit BSAutoLock_140e8a4a0(BSSpinLock* lock) throw() : lock(lock)
    {
        if (lock)
            lock->Lock();
    }
    ~BSAutoLock_140e8a4a0() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Form_140e8a4a0
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
};

struct Entry_140e8a4a0
{
    Form_140e8a4a0* form;       // 0x00
    char pad08[0x20];
};

struct EntryArray_140e8a4a0
{
    Entry_140e8a4a0* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_140e8a4a0* begin() { return size == 0 ? 0 : data; }
    Entry_140e8a4a0* end() { return size == 0 ? 0 : data + size; }
};

struct Inner_140e8a4a0
{
    char pad00[0x280];
    BSSpinLock lock;            // 0x280
    EntryArray_140e8a4a0 entries;   // 0x288
};

struct Visitor_140e8a4a0;
void BSTArray_Add_2(Visitor_140e8a4a0* visitor, Entry_140e8a4a0* entry);

struct Owner_140e8a4a0
{
    char pad00[8];
    Inner_140e8a4a0* inner;     // 0x08

    int AIProcess_ForEachEquippedItem_4(uint8_t type, Visitor_140e8a4a0** visitor);
};

int Owner_140e8a4a0::AIProcess_ForEachEquippedItem_4(uint8_t type, Visitor_140e8a4a0** visitor)
{
    BSSpinLock* lock;
    if (inner)
    {
        lock = &inner->lock;
        if (lock)
            lock->Lock();
    }
    else
    {
        lock = 0;
    }
    if (inner)
    {
        EntryArray_140e8a4a0* array = &inner->entries;
        if (array)
        {
            Entry_140e8a4a0* it = array->begin();
            Entry_140e8a4a0* last = array->end();
            for (; it != last; ++it)
            {
                if (it->form->type == type)
                    BSTArray_Add_2(*visitor, it);
            }
        }
    }
    if (lock)
        lock->Unlock();
    return 1;
}
}   // namespace f4m_140e8a4a0

// @f4 0x140e8aa20
// AIProcess::ForEachEquippedItem<<lambda_9c73b281a42b8a557e536febecfc1c3d> >   aiprocess.h:1423
namespace f4m_140e8a930 {
struct TableBase_140e8a930;
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();
int BSTArray_ForEach_2(TableBase_140e8a930* table, void* key) throw();

struct BSAutoLock_140e8a930
{
    explicit BSAutoLock_140e8a930(BSSpinLock* lock) throw() : lock(lock) { if (lock) BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_140e8a930() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Pad_140e8a930 { char pad[0x280]; };
struct LockBase_140e8a930 : BSSpinLock {};
struct TableBase_140e8a930 { char table[8]; };
struct Data_140e8a930 : Pad_140e8a930, LockBase_140e8a930, TableBase_140e8a930 {};

struct Holder_140e8a930
{
    void* pad;
    Data_140e8a930* data;       // 0x08

    int AIProcess_ForEachEquippedItem_5(void* key);
};

int Holder_140e8a930::AIProcess_ForEachEquippedItem_5(void* key)
{
    BSAutoLock_140e8a930 guard(data);
    if (data) {
        TableBase_140e8a930* t = data;
        if (t)
            return BSTArray_ForEach_2(t, key);
    }
    return 1;
}
}   // namespace f4m_140e8a930

// @f4 0x140e8aac0
// AIProcess::ForEachEquippedWeapon<<lambda_282d8ff615a626a71b30877342c2476f> >   aiprocess.h:1452
namespace f4m_140e8aad0 {
struct Callable_140e8aad0 {
    uint64_t unk00;                       
};

struct Target_140e8aad0 {
    uint8_t unk000[0x280];                
    BSSpinLock lock;                      
    Callable_140e8aad0 callable;          
};

struct Self_140e8aad0 {
    uint64_t unk00;                       
    Target_140e8aad0* target;             
};

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);
extern "C" int BSTArray_ForEach_14(Callable_140e8aad0* callable, void** args);

int AIProcess_ForEachEquippedWeapon(Self_140e8aad0* self, void* arg)
{
    void* value = arg;
    uint8_t code = 0x2b;

    BSSpinLock* lock = self->target ? &self->target->lock : 0;
    if (lock)
        BSSpinLock_Lock(lock, 0);

    int result;
    if (self->target) {
        Callable_140e8aad0* callable = &self->target->callable;
        if (callable) {
            void* args[2];
            args[0] = &code;
            args[1] = &value;
            result = BSTArray_ForEach_14(callable, args);
        } else {
            result = 1;
        }
    } else {
        result = 1;
    }

    if (lock)
        lock->Unlock();
    return result;
}
}   // namespace f4m_140e8aad0

// @f4 0x140e8aba0
// AIProcess::ForEachEquippedWeapon<<lambda_98c64b435ef062dc6877ba5f1b28b06c> >   aiprocess.h:1452
namespace f4m_140e8abb0 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_6(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_3(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_6(process, 0x2b, &slot);
}
}   // namespace f4m_140e8abb0

// @f4 0x140e8abc0
// AIProcess::ForEachEquippedWeapon<<lambda_c5ad06f00d0798807c6c638cc3de9be8> >   aiprocess.h:1452
namespace f4m_140e8abd0 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_2(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_4(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_2(process, 0x2b, &slot);
}
}   // namespace f4m_140e8abd0

// @f4 0x140e8abe0
// AIProcess::ForEachEquippedWeapon<<lambda_de09f20b3a8c66d354a03e02ae7fb9c6> >   aiprocess.h:1452
namespace f4m_140e8abf0 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_7(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_5(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_7(process, 0x2b, &slot);
}
}   // namespace f4m_140e8abf0

// @f4 0x140e8ac00
// AIProcess::ForEachEquippedWeapon<<lambda_fe7b3b3829f707ab73188aed2d03b59b> >   aiprocess.h:1452
namespace f4m_140e8ac10 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_3(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_6(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_3(process, 0x2b, &slot);
}
}   // namespace f4m_140e8ac10

// @f4 0x140e8ad40
// BGSBodyPartData::ForEachPart<`anonymous namespace'::DamageRootNodeSetter>   bgsbodypartdata.h:75
namespace f4m_140e8ad50 {
struct BGSBodyPart {
    BSFixedString NodeName;
    char pad08[0x10d];
    struct {
        uint8_t cType;
    } Data;
};

struct NiNode;

struct NiAVObject {
    virtual void Unk_00() = 0;
    virtual void Unk_08() = 0;
    virtual const void* Unk_10() = 0;
    virtual const NiNode* IsNode_Const() const = 0;
    virtual NiNode* IsNode() = 0;
};

struct MiddleHighProcessData {
    char pad00[0x120];
    NiNode* pDamageRootNode[26];
};

struct DamageRootNodeSetter {
    MiddleHighProcessData* rMiddleHighData;
    NiNode* pRootNode;
};

struct BGSBodyPartData {
    char pad00[0x58];
    BGSBodyPart* pPartArray[26];
};

extern "C" {
    bool BGSBodyPart_IsDamageable(const BGSBodyPart* part);
    const char* BSFixedString_QString(const BSFixedString* str);
    NiAVObject* BSUtilities_GetObjectByName(NiNode* rootNode, const BSFixedString* name, bool param3, bool param4);
}

// BGSBodyPartData::ForEachPart<DamageRootNodeSetter> // src: PDB 1.10.155
void BGSBodyPartData_ForEachPart(BGSBodyPartData* thisPtr, const DamageRootNodeSetter* arFunctor) {
    BGSBodyPart** pPartArray = thisPtr->pPartArray;
    for (size_t i = 26; i != 0; --i) {
        BGSBodyPart* part = *pPartArray;
        if (part != nullptr) {
            NiAVObject* objectByName;
            NiNode* node;
            if (BGSBodyPart_IsDamageable(part) &&
                BSFixedString_QString(&part->NodeName) != nullptr &&
                (objectByName = BSUtilities_GetObjectByName(arFunctor->pRootNode, &part->NodeName, true, true)) != nullptr) {
                node = objectByName->IsNode();
            } else {
                node = nullptr;
            }
            arFunctor->rMiddleHighData->pDamageRootNode[part->Data.cType] = node;
        }
        ++pPartArray;
    }
}
}   // namespace f4m_140e8ad50

// @f4 0x140e8b0a0
// BSVisit::TraverseScenegraphAVObjects<<lambda_6edc271223f5d7331bb7f2dac675c051> >   bsnodevisitation.h:431
namespace f4m_140e8b0b0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_6edc2712_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_6edc2712_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140e8b0b0

// @f4 0x140e8b170
// BSVisit::TraverseScenegraphAVObjects<<lambda_c0f2f1ccf17e8df7eee975e85343c510> >   bsnodevisitation.h:431
namespace f4m_140e8b180 {
class NiNode;
class NiExtraData;
class NiTimeController;
class NiCollisionObject;
class BSClothExtraData;
struct NiRTTI;

// src: RTTI and PC_PDB_2019 member names
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual NiNode* IsNode();
};

// src: PC_PDB_2019 GetExtraData declaration and reasoned layout
class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;

    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtraData;
};

// src: Gamebryo transform and bound layouts
struct NiTransform
{
    float m_kRotate[3][4];
    NiPoint3 m_kTranslate;
    float m_fScale;
};

struct NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PC_PDB_2019 NiAVObject layout
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

// src: Gamebryo NiTArray layout and NiNode child storage
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usEffectiveSize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiAVObject*> m_kChildren;
};

// src: PC_PDB_2019 Reserve declaration and BSTObjectArena Add symbols
struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
public:
    void Add(const T& item)
    {
        if (void* storage = Reserve()) {
            new (storage) T(item);
        }
    }

private:
    void* Reserve();
};

extern const BSFixedString BSClothExtraData_ExtraDataStr;

namespace BSVisit
{
    // src: PC_PDB_2019 traversal declaration and reasoned control names
    enum BSVisitControl
    {
        Continue,
        Stop
    };

    // src: reasoned name for the visitor that collects cloth extra data
    struct CollectClothExtraData
    {
        const void* context;
        BSTObjectArena<BSClothExtraData*, BSTObjectArenaScrapAlloc, 32>& clothData;

        BSVisitControl operator()(NiAVObject* object) const
        {
            BSClothExtraData* extraData = reinterpret_cast<BSClothExtraData*>(object->GetExtraData(BSClothExtraData_ExtraDataStr));
            if (extraData) {
                clothData.Add(extraData);
            }
            return Continue;
        }
    };

    // src: PC_PDB_2019 0x140e8b180
    template <class Visitor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apAVObject, const Visitor& visitor)
    {
        BSVisitControl result = Continue;
        if (apAVObject) {
            result = visitor(apAVObject);
            if (result == Continue) {
                if (NiNode* node = apAVObject->IsNode()) {
                    const unsigned int childCount = node->m_kChildren.m_usSize;
                    for (unsigned int child = 0; child < childCount; ++child) {
                        if (result == Stop) {
                            break;
                        }
                        NiAVObject* childObject = node->m_kChildren.m_pBase[child];
                        result = TraverseScenegraphAVObjects(childObject, visitor);
                    }
                }
            }
        }
        return result;
    }
    
    template BSVisitControl TraverseScenegraphAVObjects(NiAVObject*, const CollectClothExtraData&);
}
}   // namespace f4m_140e8b180

// @f4 0x140e8b230
// BSVisit::TraverseScenegraphNPCollision<<lambda_2811bfb7ec39dca4fc5f67a3f068e7b5> >   bsnodevisitation.h:241
namespace f4m_140e8b240 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_2811bfb7_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_2811bfb7_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140e8b240

// @f4 0x140e8b700
// AIPerkData::AIPerkData
namespace f4m_140e8b710 {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);

struct Cls_140e8b710 {
    uint8_t unk00[0x18];
};

extern "C" Cls_140e8b710* AIPerkData_ctor(Cls_140e8b710* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    int32_t i = 0x9D;
    do {
        BSTArrayHeapAllocator_ctor(p);
        BSTArrayBase_ctor(p + 0x10);
        p += 0x18;
        --i;
    } while (i >= 0);
    return self;
}
}   // namespace f4m_140e8b710

// @f4 0x140e8b770
// CommandedActorData::CommandedActorData   aiprocess_middlehigh.cpp:318
namespace f4m_140e8b780 {
// A handle to a reference.  src: modding community (BSPointerHandle)
class RefHandle {
public:
    RefHandle() : value(0) {}
    RefHandle(const RefHandle& other) : value(other.value) {}
    RefHandle& operator=(const RefHandle& other) {
        value = other.value;
        return *this;
    }

    uint32_t value;
};

extern RefHandle BSUntypedPointerHandle_hNull;

class TESObjectREFR {
public:
    RefHandle TESObjectREFR_GetHandle();
};

// A reference handle with attached data.
struct HandleBinding {
    HandleBinding(TESObjectREFR* ref, void* data);

    RefHandle handle;
    void* data;
};

HandleBinding::HandleBinding(TESObjectREFR* ref, void* data) : data(data) {
    handle = ref ? RefHandle(ref->TESObjectREFR_GetHandle()) : BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_140e8b780

// @f4 0x140e8b7f0
// `anonymous namespace'::EditorDeadClothCacheExtraData::EditorDeadClothCacheExtraData   aiprocess_middlehigh.cpp:10059
namespace f4m_140e8b800 {
namespace BSStringPool { struct Entry; }
class BSFixedString { const BSStringPool::Entry* entry; };

class NiObject : public NiRefObject {};

class NiExtraData : public NiObject {
public:
    explicit NiExtraData(const BSFixedString& name);
    ~NiExtraData() override;

private:
    BSFixedString name;
};

extern "C" const BSFixedString DAT_145ac79d0; // CPA
extern "C" BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* storage);

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&storage);
    }

    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase storage;
};

namespace {
class Parent;

struct VtblStore {
    VtblStore(void* self, void* vt) { *(void**)self = vt; }
};

class __declspec(novtable) EditorDeadClothCacheExtraData : public NiExtraData, public VtblStore {
public:
    EditorDeadClothCacheExtraData();
    ~EditorDeadClothCacheExtraData() override;

private:
    BSTArray<BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> parents;
};
}

static_assert(sizeof(NiExtraData) == 0x18, "Named extra data layout");
static_assert(sizeof(EditorDeadClothCacheExtraData) == 0x30, "Dead cloth cache extra data layout");

// src: PC_PDB_2019 0x140e8b800
extern "C" char DAT_142d42948[];

EditorDeadClothCacheExtraData::EditorDeadClothCacheExtraData() : NiExtraData(DAT_145ac79d0), VtblStore(this, DAT_142d42948)
{
}
}   // namespace f4m_140e8b800

// @f4 0x140e8b990
// `anonymous namespace'::SitSleepUtilData::SitSleepUtilData
namespace f4m_140e8b9a0 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	Member20_Object k20;
};

void BSTArrayBase_ctor(void*);

Object* SitSleepUtilData_ctor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	BSTArrayBase_ctor(&apThis->k20);
	return apThis;
}
}   // namespace f4m_140e8b9a0

// @f4 0x140e8bcf0
// BSTEventSource<ActorInventoryEvent>::~BSTEventSource<ActorInventoryEvent>
namespace f4m_140e8bd00 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140e8bd00

// @f4 0x140e8c020
// AIPerkData::~AIPerkData
namespace f4m_140e8c030 {
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

void AIPerkData_dtor(uint64_t arg1)
{
    uint64_t loopValue1 = arg1 + 0xed0;
    uint32_t loopValue2 = 0x9d;
    for (;;) {
        loopValue1 = (loopValue1 - 0x18);
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value361 == static_cast<uint64_t>(0))) {
            BSTArrayHeapAllocator_Deallocate(loopValue1);
            *reinterpret_cast<uint32_t*>(loopValue1 + 0x10) = 0;
        }
        BSTArrayBase_dtor(loopValue1 + 0x10);
        BSTArrayHeapAllocator_dtor(loopValue1);
        loopValue2 = (loopValue2 - 1);
        if (!(static_cast<int32_t>(loopValue2) >= 0)) {
            break;
        }
    }
}
}   // namespace f4m_140e8c030

// @f4 0x140e8c080
// DeferredHideLimb::~DeferredHideLimb
namespace f4m_140e8c090 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// Two reference-counted pointers at +8 and +0x10; DeferredHideLimb_dtor releases them last to first.
struct PointersAt08_140e8c090
{
	void*                  unk00;     // 00
	NiPointer<NiRefObject> m_first;   // 08
	NiPointer<NiRefObject> m_second;  // 10

	void DeferredHideLimb_dtor();
};

void PointersAt08_140e8c090::DeferredHideLimb_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_140e8c090

// @f4 0x140e8c0d0
// `anonymous namespace'::EditorDeadClothCacheExtraData::~EditorDeadClothCacheExtraData
namespace f4m_140e8c0e0 {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0x18.  src: reasoned name
struct ArrayOwner {
    char unknown000[0x18];
    HeapArray array;

    void EditorDeadClothCacheExtraData_dtor();
};

void NiExtraData_dtor(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::EditorDeadClothCacheExtraData_dtor()
{
    array.Destroy();
    NiExtraData_dtor(this);
}
}   // namespace f4m_140e8c0e0

// @f4 0x140e8c160
// `anonymous namespace'::SitSleepUtilData::~SitSleepUtilData
namespace f4m_140e8c170 {
extern "C" {
    void BSScrapArrayAllocator_Deallocate(void* param);
    void BSTArrayBase_dtor(void* param);
}

struct TargetObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t field_18;
};

void SitSleepUtilData_dtor(TargetObject* self) {
    TargetObject* sub_obj = reinterpret_cast<TargetObject*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->field_10 != 0) {
        BSScrapArrayAllocator_Deallocate(sub_obj);
        sub_obj->field_18 = 0;
    }

    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}
}   // namespace f4m_140e8c170

// @f4 0x140e8c800
// `anonymous namespace'::DamageRootNodeSetter::operator()   aiprocess_middlehigh.cpp:5891
namespace f4m_140e8c810 {
struct Result_140e8c810
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void* Get();    // 0x20
};

struct Obj_140e8c810
{
    char pad[0x115];
    uint8_t slot;           // 0x115
};

struct Table_140e8c810
{
    char pad[0x120];
    void* entries[1];       // 0x120
};

bool BGSBodyPart_IsDamageable(Obj_140e8c810* obj);
void* BSFixedString_QString(Obj_140e8c810* obj);
Result_140e8c810* BSUtilities_GetObjectByName(void* ctx, Obj_140e8c810* obj, bool a, bool b);

struct Owner_140e8c810
{
    Table_140e8c810* table;     // 0x00
    void* ctx;                  // 0x08

    bool DamageRootNodeSetter_op_call(Obj_140e8c810* obj);
};

bool Owner_140e8c810::DamageRootNodeSetter_op_call(Obj_140e8c810* obj)
{
    void* value;
    Result_140e8c810* r;
    if (BGSBodyPart_IsDamageable(obj) && BSFixedString_QString(obj) && (r = BSUtilities_GetObjectByName(ctx, obj, true, true)) != 0)
        value = r->Get();
    else
        value = 0;
    table->entries[obj->slot] = value;
    return true;
}
}   // namespace f4m_140e8c810

// @f4 0x140e8c8f0
// SetAmmoItemInfoFunctor::operator()   aiprocess_middlehigh.cpp:1549
namespace f4m_140e8c900 {
extern "C" void InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(void* self, uint32_t unused, void* r8, void* r9);
extern "C" void* InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage;
extern "C" void* InventoryUserUIUtils_ItemChangeComparator_iAmmoValue;

extern "C" int32_t SetAmmoItemInfoFunctor_op_call(void** self, void** other)
{
    if (*other == *self) {
        InventoryUserUIUtils_ItemChangeComparator_SetItemInfoHelper(other, 0, &InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage, &InventoryUserUIUtils_ItemChangeComparator_iAmmoValue);
        return 0;
    }
    return 1;
}
}   // namespace f4m_140e8c900

// @f4 0x140e8c990
// AIPerkData::`scalar deleting destructor'
namespace f4m_140e8c9a0 {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray_140e8c9a0 : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Object_140e8c9a0 {
    ItemArray_140e8c9a0 arrays[158];
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

void* AIPerkData_scalar_deleting_destructor(Object_140e8c9a0* object, uint32_t flags)
{
    ItemArray_140e8c9a0* array = object->arrays + 158;
    for (int i = 157; i >= 0; --i) {
        (--array)->Destroy();
    }

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140e8c9a0

// @f4 0x140e8ca40
// AimModel::`scalar deleting destructor'
namespace f4m_140e8ca50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void AimModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AimModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    AimModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140e8ca50

// @f4 0x140e8caa0
// DeferredHideLimb::`scalar deleting destructor'
namespace f4m_140e8cab0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DeferredHideLimb_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_140e8cab0

// @f4 0x140e8cb30
// `anonymous namespace'::EditorDeadClothCacheExtraData::`scalar deleting destructor'
namespace f4m_140e8cb40 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);
void* NiExtraData_dtor(Object*);

Object* EditorDeadClothCacheExtraData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m18, apArg2);
        apArg1->m28 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m28);
    BSTArrayHeapAllocator_dtor(&apArg1->m18);
    NiExtraData_dtor(apArg1);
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
}   // namespace f4m_140e8cb40

// @f4 0x140e8ce30
// BSTArray<CommandedActorData,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140e8ce40 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Elem2_0
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};



unsigned int BSTArray_Add_7(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = 0;
	v1->u0 = apArg1->u0;
	v1->u8 = apArg1->u8;
	}
	}
	return r0;
}
}   // namespace f4m_140e8ce40

// @f4 0x140e8d5b0
// BSTObjectArena<BSClothExtraData *,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140e8d5c0 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140e8d5c0

// @f4 0x140e8d640
// BSTObjectArena<SubgraphIdentifier,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140e8d650 {
// BSTObjectArena_ClearFront_2: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_2(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_2(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140e8d650

// @f4 0x142aa8890
// `dynamic initializer for '`anonymous namespace'::EditorDeadClothCacheExtraData::ExtraDataStr''   aiprocess_middlehigh.cpp:10069
namespace f4m_142aa88a0 {
class BSFixedString;

extern BSFixedString DAT_145ac79d0;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_ExtraDataStr();

// src: The initializer's string literal supplies the name.
void InitializeCcedFixedString()
{
    BSFixedString_ctor(&DAT_145ac79d0, "CCED");
    atexit_f(destroy_ExtraDataStr);
}
}   // namespace f4m_142aa88a0

// @f4 0x142aa89b0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142aa89c0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName();

void init_ProcedureTypeName()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName);
    atexit_f(destroy_ProcedureTypeName);
}
}   // namespace f4m_142aa89c0

// @f4 0x142aa89d0
// `dynamic initializer for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::ProcedureTypeName''   bgsprocedure.h:361
namespace f4m_142aa89e0 {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_ProcedureTypeName_2();

void init_ProcedureTypeName_2()
{
    BSFixedString_ctor_2(BGSProcedureTyped_ProcedureTypeName_2);
    atexit_f(destroy_ProcedureTypeName_2);
}
}   // namespace f4m_142aa89e0

// @f4 0x142aa89f0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8a00 {
extern unsigned char BGSTypedItem_TypeName[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName();

void init_TypeName()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName);
    atexit_f(destroy_TypeName);
}
}   // namespace f4m_142aa8a00

// @f4 0x142aa8a10
// `dynamic initializer for 'BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8a20 {
extern unsigned char BGSTypedItem_TypeName_2[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_2();

void init_TypeName_2()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142aa8a20

// @f4 0x142aa8a30
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8a40 {
extern unsigned char BGSTypedItem_TypeName_3[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_3();

void init_TypeName_3()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142aa8a40

// @f4 0x142aa8a50
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8a60 {
extern const char* BGSTypedItem_TypeName_4;
void BSFixedString_ctor_2(const char** string);
void destroy_TypeName_4();
int atexit_f(void (*callback)());

// src: REASONED initializes the static fixed string and registers its destructor.
int InitializeStaticEmptyFixedString() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_4);
    return atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142aa8a60

// @f4 0x142aa8a70
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8a80 {
extern unsigned char BGSTypedItem_TypeName_5[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_5();

void init_TypeName_4()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142aa8a80

// @f4 0x142aa8a90
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8aa0 {
extern unsigned char BGSTypedItem_TypeName_6[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_6();

void init_TypeName_5()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142aa8aa0

// @f4 0x142aa8ab0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8ac0 {
extern unsigned char BGSTypedItem_TypeName_7[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_7();

void init_TypeName_6()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142aa8ac0

// @f4 0x142aa8ad0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8ae0 {
extern unsigned char BGSTypedItem_TypeName_8[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_8();

void init_TypeName_7()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142aa8ae0

// @f4 0x142aa8af0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8b00 {
extern unsigned char BGSTypedItem_TypeName_9[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_9();

void init_TypeName_8()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142aa8b00

// @f4 0x142aa8b10
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8b20 {
extern unsigned char BGSTypedItem_TypeName_10[];
void BSFixedString_ctor_2(void*);
void atexit_f(void (*)());
void destroy_TypeName_10();

void init_TypeName_9()
{
    BSFixedString_ctor_2(BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142aa8b20

// @f4 0x142aa8b30
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142aa8b40 {
// init_TypeName_10: 32 bytes.
// One-time registration hook: registers the global state object, then hands
// the dispatcher its work item in tail position.
// src: reasoned name from call graph (init hook -> dispatch).

extern char BGSTypedItem_TypeName_11;
extern char destroy_TypeName_11;

extern void BSFixedString_ctor_2(void* state);
extern void atexit_f(void* item);

void init_TypeName_10()
{
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_11);
    return atexit_f(&destroy_TypeName_11);
}
}   // namespace f4m_142aa8b40

// @f4 0x142aa8b50
// `anonymous namespace'::`dynamic initializer for 'CommandedActorDataSpinLock''   aiprocess_middlehigh.cpp:302
namespace f4m_142aa8b60 {
extern int DAT_145ac79b4;

void init_CommandedActorDataSpinLock()
{
    DAT_145ac79b4 = 0;
}
}   // namespace f4m_142aa8b60

// @f4 0x142aa8bd0
// `anonymous namespace'::`dynamic initializer for 'MountNodeCreateLock''   aiprocess_middlehigh.cpp:5124
namespace f4m_142aa8be0 {
extern int DAT_145ac79cc;

void init_MountNodeCreateLock()
{
    DAT_145ac79cc = 0;
}
}   // namespace f4m_142aa8be0

// @f4 0x142aa8be0
// `dynamic initializer for 'WeaponCullBooleanMask''   aiprocess_middlehigh.cpp:213
namespace f4m_142aa8bf0 {
extern uint32_t WeaponCullBooleanNumBits_f;
extern uint32_t WeaponCullBooleanMask_f;

// Stores a mask of the low N bits (N at 0x145ac7994) into 0x145ac79a8.
void init_WeaponCullBooleanMask()
{
    WeaponCullBooleanMask_f = (1 << WeaponCullBooleanNumBits_f) - 1;
}
}   // namespace f4m_142aa8bf0

// @f4 0x142aa8c00
// `dynamic initializer for 'WeaponCullBooleanNumBits''   aiprocess_middlehigh.cpp:209
namespace f4m_142aa8c10 {
extern int WeaponCullCounterNumBits;
extern int WeaponCullBooleanNumBits_f;

// Static initialiser: the remaining slot count out of eight.
void init_WeaponCullBooleanNumBits()
{
    WeaponCullBooleanNumBits_f = 8 - WeaponCullCounterNumBits;
}
}   // namespace f4m_142aa8c10

// @f4 0x142aa9040
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aa9050 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aa9050

// @f4 0x142aa9180
// `anonymous namespace'::`dynamic initializer for 'spPoseBoundUnitBoxShape''   aiprocess_middlehigh.cpp:1009
namespace f4m_142aa9190 {
void destroy_spPoseBoundUnitBoxShape();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spPoseBoundUnitBoxShape()
{
    atexit_f(destroy_spPoseBoundUnitBoxShape);
}
}   // namespace f4m_142aa9190

// @f4 0x142bdf950
// `dynamic atexit destructor for 'MiddleHighProcessData::DoorRefListCrime''
namespace f4m_142bdf960 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct ListNode;
void BSSimpleList_dtor_2(ListNode* node);

// A node of a singly linked list, freed through the engine's heap.
struct ListNode {
    ~ListNode() { BSSimpleList_dtor_2(this); }
    void operator delete(void* block) { MemoryManager_Deallocate(GetMemoryManager(), block, false); }

    void* item;
    ListNode* next;
};

extern ListNode* DAT_145ac79a0;
extern ListNode* MiddleHighProcessData_DoorRefListCrime;

// Exit-time teardown of a global list: unlinks and deletes the nodes one by one from the head, then clears the
// second pointer.
void destroy_DoorRefListCrime()
{
    while (DAT_145ac79a0) {
        ListNode* next = DAT_145ac79a0->next;
        DAT_145ac79a0->next = 0;
        delete DAT_145ac79a0;
        DAT_145ac79a0 = next;
    }
    MiddleHighProcessData_DoorRefListCrime = 0;
}
}   // namespace f4m_142bdf960

// @f4 0x142bdf9e0
// `dynamic atexit destructor for '`anonymous namespace'::EditorDeadClothCacheExtraData::ExtraDataStr''
namespace f4m_142bdf9f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ac79d0;
void BSFixedString_dtor(void *object);

void destroy_ExtraDataStr() { BSFixedString_dtor(&DAT_145ac79d0); }
}   // namespace f4m_142bdf9f0

// @f4 0x142bdfab0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName''
namespace f4m_142bdfac0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace f4m_142bdfac0

// @f4 0x142bdfac0
// `dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSandboxParamTypes>::ProcedureTypeName''
namespace f4m_142bdfad0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_2;
void BSFixedString_dtor(void *object);

void destroy_ProcedureTypeName_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_2); }
}   // namespace f4m_142bdfad0

// @f4 0x142bdfad0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bdfae0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void destroy_TypeName() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace f4m_142bdfae0

// @f4 0x142bdfae0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bdfaf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bdfaf0

// @f4 0x142bdfaf0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bdfb00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_3() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bdfb00

// @f4 0x142bdfb00
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bdfb10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bdfb10

// @f4 0x142bdfb10
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bdfb20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bdfb20

// @f4 0x142bdfb20
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bdfb30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bdfb30

// @f4 0x142bdfb30
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bdfb40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bdfb40

// @f4 0x142bdfb40
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bdfb50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bdfb50

// @f4 0x142bdfb50
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bdfb60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_9() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bdfb60

// @f4 0x142bdfb60
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bdfb70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_10() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bdfb70

// @f4 0x142bdfb70
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bdfb80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_11;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_11); }
}   // namespace f4m_142bdfb80

// @f4 0x142bdfe40
// `anonymous namespace'::`dynamic atexit destructor for 'spPoseBoundUnitBoxShape''
namespace f4m_142bdfe50 {
class RefObject_142bdfe50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142bdfe50* DAT_145ac79b8;

// Releases the reference held at 0x145ac79b8 and clears it.
void destroy_spPoseBoundUnitBoxShape()
{
    if (DAT_145ac79b8) {
        DAT_145ac79b8->RemoveReference();
    }
    DAT_145ac79b8 = 0;
}
}   // namespace f4m_142bdfe50
