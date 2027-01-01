#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include "TESObjectREFR.h"
#include <float.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <cmath>
#include <math.h>

// @f4 0x1405b44f0
// TESNPC::SetMorphSliderValue   tesnpc.cpp:5991
namespace f4m_1405b4500 {
extern unsigned char DAT_143715828[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
unsigned char BSTScatterTableKernel_SetAt(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash(__int64);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSCRC32_GenerateCRC(void*, int, int);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, unsigned __int64 destsz, const void* src, unsigned __int64 count);

void TESNPC_SetMorphSliderValue(__int64 a0, int a1, float a2)
{
    struct { __int64 q[2]; } lframe;
    float v1004;
    unsigned int v1005;
    __int64 v1006;
    unsigned int v1022;
    __int64 v1023;
    unsigned int v1024;
    unsigned int v1025;
    __int64 v1030;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned int v1043;
    unsigned int v1044;
    __int64 v1045;
    unsigned int v1059;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1065;
    unsigned char v1070;
    __int64 v1079;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    unsigned int v1097;
    __int64 v1098;
    unsigned char v1103;
    __int64 v1115;
    __int64 v1116;
    unsigned int v1117;
    __int64 v1131;
    unsigned int v1132;
    union { __int64 v1133; unsigned char pad_1[16]; };
    __int64 v1134;
    __int64 v1135;
    __int64 v1136;
    __int64 v1137;
    __int64 v1138;
    __int64 v1139;
    __int64 v1143;
    __int64 v1144;
    unsigned int v1148;
    __int64 v1149;
    unsigned int v1150;
    __int64 v_lh3;
    if ((unsigned int)(a1) < (unsigned int)(-1)) {
        a2 = (float)((float)(a2));
        v1004 = (float)((float)0);
        v1005 = ((unsigned int)(a1));
        v1006 = (__int64)((__int64)(a0));
        if (!((float)(a2) == v1004)) {
            if ((__int64)*(__int64*)((char*)((__int64)(a0)) + 760) == (__int64)0) {
                if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                    MemoryManager_UpdateInitState((void*)DAT_1438cc980, (void*)DAT_1438cce00);
                }
                v1022 = (unsigned int)((unsigned int)0);
                v1023 = (__int64)((__int64)DAT_1438cc980);
                v1024 = (unsigned int)((unsigned int)0);
                v1025 = (unsigned int)(v1022 + (unsigned int)48);
                v1030 = (__int64)MemoryManager_Allocate((void *)((__int64)(v1023)), (int)((int)(v1025)), (int)((int)(v1024)), (int)((int)(v1022)));
                v1039 = (unsigned int)((unsigned int)0);
                if (v1030 != (__int64)0) {
                    v1040 = (__int64)((__int64)DAT_143715828);
                    *(__int64*)((unsigned char*)(v1030) + 12) = (__int64)(v1039);
                    *(int*)((char*)(v1030) + 20) = (int)((unsigned int)(v1039));
                    *(__int64*)((char*)(v1030) + 24) = (__int64)(v1040);
                    *(__int64*)((char*)(v1030) + 40) = (__int64)(v1039);
                } else {
                    v1030 = (__int64)(v1039);
                }
                *(__int64*)((char*)(v1006) + 760) = (__int64)(v1030);
            }
            v1041 = (__int64)(*(__int64*)((char*)(v1006) + 760));
            v1042 = (__int64)((__int64)&lframe);
            v1043 = (unsigned int)((unsigned int)0);
            v1044 = (unsigned int)(v1005);
            v1045 = (__int64)(v1041 + (__int64)8);
            BSCRC32_GenerateCRC((void *)((__int64)(v1042)), (int)((int)(v1044)), (int)((int)(v1043)));
            v1059 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
            v1060 = (__int64)(*(__int64*)((char*)(v1045) + 32));
            v1061 = (__int64)((__int64)&v_lh3);
            v1062 = (__int64)((__int64)&a1);
            v1063 = (unsigned int)(v1059);
            v1064 = (__int64)((__int64)&a2);
            v1065 = (__int64)(v1045);
            v1070 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1065), (__int64)(v1060), (int)((int)(v1063)), (__int64)(v1062), (__int64)(v1064), (__int64)(v1061));
            while (!v1070) {
                v1079 = (__int64)(v1045);
                BSTScatterTableBase_Rehash((__int64)(v1079));
                v1093 = (__int64)(*(__int64*)((char*)(v1045) + 32));
                v1094 = (__int64)((__int64)&v_lh3);
                v1095 = (__int64)((__int64)&a2);
                v1096 = (__int64)((__int64)&a1);
                v1097 = (unsigned int)(v1059);
                v1098 = (__int64)(v1045);
                v1070 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1098), (__int64)(v1093), (int)((int)(v1097)), (__int64)(v1096), (__int64)(v1095), (__int64)(v1094));
            }
        } else {
        v1115 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 760));
        if (v1115 != (__int64)0) {
            v1116 = (__int64)((__int64)&a1);
            v1117 = (unsigned int)((unsigned int)0);
            BSCRC32_GenerateCRC((void *)((__int64)(v1116)), (int)((int)(a1)), (int)((int)(v1117)));
            v1131 = (__int64)(*(__int64*)((char*)(v1115) + 40));
            if (v1131 != (__int64)0) {
                v1132 = (unsigned int)(*(int*)((char*)(v1115) + 12));
                v1133 = (unsigned int)((int)(a1));
                v1134 = (unsigned int)(v1132 - (unsigned int)1);
                v1135 = (__int64)(v1134 & v1133);
                v1136 = (__int64)(v1135 << (unsigned char)4);
                v1137 = (__int64)(v1136 + v1131);
                if ((__int64)*(__int64*)((char*)(v1137) + 8) != (__int64)0) {
                    v1138 = (unsigned int)((unsigned int)0);
                    v1139 = (unsigned int)((unsigned int)(v1138));
                    L1405b4670:;
                    if ((int)*(int*)((char*)(v1137)) != (int)(v1005)) {
                        v1139 = (__int64)(v1137);
                        v1137 = (__int64)(*(__int64*)((char*)(v1137) + 8));
                        if (v1137 != (__int64)*(__int64*)((char*)(v1115) + 24)) goto L1405b4670;
                        return;
                    } else {
                      v1143 = (__int64)(*(__int64*)((char*)(v1137) + 8));
                      v1144 = (__int64)(*(__int64*)((char*)(v1115) + 24));
                      if (v1143 == v1144) {
                          if (v1139 != (__int64)0) {
                              *(__int64*)((char*)(v1139) + 8) = (__int64)(v1144);
                          }
                          *(__int64*)((char*)(v1137) + 8) = (__int64)(v1138);
                          *(int*)((char*)(v1115) + 16) += (int)1;
                          return;
                      }
                      v1148 = (unsigned int)((int)16);
                      v1149 = (__int64)(v1143);
                      *(__int64*)((char*)(v1137) + 8) = (__int64)(v1138);
                      v1150 = (unsigned int)(v1148);
                      memcpy_s((void*)(v1137), (unsigned __int64)(v1150), (const void*)(v1149), (unsigned __int64)(v1148));
                      *(__int64*)((char*)(v1143) + 8) = (__int64)(v1138);
                      *(int*)((char*)(v1115) + 16) += (int)1;
                    }
                }
            }
        }
        }
    }
    return;
}
}   // namespace f4m_1405b4500

// @f4 0x1405b46e0
// TESNPC::GetMorphNameForSlider   tesnpc.cpp:5875
namespace f4m_1405b46f0 {
// TESNPC::GetMorphNameForSlider
// src: PDB 1.10.155

struct Owner_140604490;

void* ScatterTableFindValue_140604490(Owner_140604490* owner, unsigned int id);

struct MorphSlider
{
    BSFixedString negativeName;
    BSFixedString positiveName;
};

struct TESNPC
{
    unsigned char m_unknown[0x1B8];
    Owner_140604490* m_morphSliderTable;

    const char* GetMorphNameForSlider(unsigned int sliderID, float value);
};

const char* TESNPC::GetMorphNameForSlider(unsigned int sliderID, float value)
{
    if (m_morphSliderTable)
    {
        MorphSlider* slider = static_cast<MorphSlider*>(ScatterTableFindValue_140604490(m_morphSliderTable, sliderID));
        if (slider)
        {
            const char*name = !(value < 0.0f) ? slider->positiveName.QString() : slider->negativeName.QString();
            if (name && name[0])
                return name;

            if (value < 0.0f)
                return slider->positiveName.QString();
            else
                return slider->negativeName.QString();
        }
        else
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }
}
}   // namespace f4m_1405b46f0

// @f4 0x1405b4c20
// TESNPC::SetFacialBoneMorphIntensity   tesnpc.cpp:6797
namespace f4m_1405b4c30 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESNPC;

typedef BSTScatterTableTraits<const TESNPC*, float, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESNPC*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESNPC*, float,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> DAT_143715370;        // TESNPC -> facial bone morph intensity

// src: PC_PDB_2019
class TESNPC
{
public:
    void SetFacialBoneMorphIntensity(float aIntensity);
};

// src: PC_PDB_2019 0x1405b4c30
void TESNPC::SetFacialBoneMorphIntensity(float aIntensity)
{
    if (aIntensity == 1.0f)
        DAT_143715370.Remove(this);
    else
        DAT_143715370.SetAt(this, aIntensity);
}
}   // namespace f4m_1405b4c30

// @f4 0x1405ba6e0
// TESNPC::GetHeight   tesnpc.cpp:2616
namespace f4m_1405ba6f0 {
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
};

class TESForm
{
public:
    char m_pad[0x14];
    uint32_t formID;  // +0x14
};

class TESObjectREFR : public TESForm
{
};

class TESRace : public TESForm
{
public:
    char m_pad2[0x180 - 0x18];
    float height[2];  // +0x180, by sex
};

float BSRandom_Float0To1Seed(uint32_t seed);
extern const float DAT_142c48d60;

class TESNPC : public TESForm
{
public:
    SEX GetSex();
    float GetHeight(const TESObjectREFR* ref, TESRace* useRace);

    char m_pad2[0x1b8 - 0x18];
    TESRace* race;      // +0x1b8
    char m_pad3[0x284 - 0x1c0];
    float minHeight;    // +0x284
    float maxHeight;    // +0x288
};

// src: reasoned name. The NPC's height for a reference: a per-reference pick between the NPC's min and max height,
// scaled by the race's height for the NPC's sex (the player's base NPC, form 7, keeps the default scale).
float TESNPC::GetHeight(const TESObjectREFR* ref, TESRace* useRace)
{
    float height = minHeight;
    float range = maxHeight - minHeight;
    if (range != 0.0f)
        height += BSRandom_Float0To1Seed(ref->formID) * range;

    float scale = DAT_142c48d60;
    if (formID != 7)
    {
        if (!useRace)
            useRace = race;
        if (useRace)
        {
            SEX sex = GetSex();
            if ((uint32_t)sex <= SEX_FEMALE)
                scale = useRace->height[sex];
            else
                scale = 0.0f;
        }
    }
    return scale * height;
}
}   // namespace f4m_1405ba6f0

// @f4 0x1405ba790
// TESNPC::GetWeight   tesnpc.cpp:6864
namespace f4m_1405ba7a0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders. Here nine statics share one guard word, and none needs
// a registration (none has a destructor).

// src: PC_PDB_2019 0x1405ba7a0 (function name, parameter names, the function-local statics' and pt's names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint2's operators as the game's own kept
//      copies of them have them)
// Private stand-ins until include/ has these types.

// src: PDB 1.10.155 (members, the constructor from coordinates, operator= and their parameters)
class NiPoint3
{
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, the constructor, operator+=, operator*, Dot and their parameters)
class NiPoint2
{
public:
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}

    NiPoint2& operator+=(const NiPoint2& pt)
    {
        x += pt.x;
        y += pt.y;
        return *this;
    }
    NiPoint2 operator*(float fScalar) const
    {
        NiPoint2 kResult = *this;
        kResult.x *= fScalar;
        kResult.y *= fScalar;
        return kResult;
    }
    float Dot(const NiPoint2& pt) const { return x * pt.x + y * pt.y; }

    float x;
    float y;
};

// The function-local statics of GetWeight (src: PC_PDB_2019 0x1405ba7a0, their names), written out as globals: the
// corners of the weight triangle, its edges from p2, their dot products and the inverse denominator, built on first
// use under one word of guard bits
extern unsigned int DAT_1459daf68;
extern NiPoint2 p0_f;  // p0
extern NiPoint2 p1_f;  // p1
extern NiPoint2 p2_f;  // p2
extern NiPoint2 v0_f;  // v0
extern NiPoint2 v1_f;  // v1
extern float dot00_f;     // dot00
extern float dot01_f;     // dot01
extern float dot11_f;     // dot11
extern float invDenom_f;     // invDenom

// src: f4decomp symbol map (?Float0To1Seed@BSRandom@@YAMI@Z); parameter name from PDB 1.10.155
namespace BSRandom
{
    float Float0To1Seed(unsigned int aSeed);
}

// src: PDB 1.10.155 (member; the ranges this function does not touch are gaps)
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0xC];
    unsigned int iFormID;
};

// src: PDB 1.10.155 (member, GetWeight and its parameters; the range this function does not touch is a gap)
class TESNPC
{
public:
    virtual ~TESNPC();

    const NiPoint3& GetWeight(const TESObjectREFR& arRef, NiPoint3& arkWeight) const;

    uint8_t unknown008[0x270];
    NiPoint3 MorphWeight;
};

// The NPC's three morph weights, which sum to 1. A weight the NPC leaves unset (FLT_MAX) is chosen with the reference's
// form ID as the random seed: with none set, a random point of the weight triangle gives all three as its barycentric
// coordinates (a point outside the triangle is folded back in); otherwise the unset ones share what the set ones leave.
const NiPoint3& TESNPC::GetWeight(const TESObjectREFR& arRef, NiPoint3& arkWeight) const
{
    if (MorphWeight.x != FLT_MAX && MorphWeight.y != FLT_MAX && MorphWeight.z != FLT_MAX)
    {
        arkWeight = MorphWeight;
    }
    else
    {
        unsigned int uiSeed = arRef.iFormID;
        float fTotal = 0.0f;
        if (MorphWeight.x == MorphWeight.y && MorphWeight.x == MorphWeight.z)
        {
            if ((DAT_1459daf68 & 1) == 0)
            {
                DAT_1459daf68 |= 1;
                p0_f.x = 0.0f;
                p0_f.y = 0.0f;
            }
            if ((DAT_1459daf68 & 2) == 0)
            {
                DAT_1459daf68 |= 2;
                p1_f.x = -0.5f;
                p1_f.y = 0.8660254f;
            }
            if ((DAT_1459daf68 & 4) == 0)
            {
                DAT_1459daf68 |= 4;
                p2_f.x = 0.5f;
                p2_f.y = 0.8660254f;
            }
            NiPoint2 pt = p1_f * BSRandom::Float0To1Seed(uiSeed);
            pt += p2_f * BSRandom::Float0To1Seed(uiSeed + 1);

            if ((DAT_1459daf68 & 8) == 0)
            {
                DAT_1459daf68 |= 8;
                v0_f.x = p1_f.x - p2_f.x;
                v0_f.y = p1_f.y - p2_f.y;
            }
            if ((DAT_1459daf68 & 0x10) == 0)
            {
                DAT_1459daf68 |= 0x10;
                v1_f.x = p0_f.x - p2_f.x;
                v1_f.y = p0_f.y - p2_f.y;
            }
            NiPoint2 v2(pt.x - p2_f.x, pt.y - p2_f.y);
            if ((DAT_1459daf68 & 0x20) == 0)
            {
                DAT_1459daf68 |= 0x20;
                dot00_f = v0_f.Dot(v0_f);
            }
            if ((DAT_1459daf68 & 0x40) == 0)
            {
                DAT_1459daf68 |= 0x40;
                dot01_f = v0_f.Dot(v1_f);
            }
            float dot02 = v0_f.Dot(v2);
            if ((DAT_1459daf68 & 0x80) == 0)
            {
                DAT_1459daf68 |= 0x80;
                dot11_f = v1_f.Dot(v1_f);
            }
            float dot12 = v1_f.Dot(v2);
            if ((DAT_1459daf68 & 0x100) == 0)
            {
                DAT_1459daf68 |= 0x100;
                invDenom_f = 1.0f / (dot00_f * dot11_f - dot01_f * dot01_f);
            }
            float u = (dot11_f * dot02 - dot01_f * dot12) * invDenom_f;
            float v = (dot00_f * dot12 - dot01_f * dot02) * invDenom_f;

            arkWeight = NiPoint3(u, v, 1.0f - u - v);
            // a point outside the triangle is folded back into it
            if (u <= -0.001 || v <= -0.001)
            {
                arkWeight = NiPoint3(1.0f - arkWeight.x, -arkWeight.y, 1.0f - arkWeight.z);
            }
        }
        else
        {
            if (MorphWeight.x < FLT_MAX)
            {
                arkWeight.x = MorphWeight.x;
                fTotal += MorphWeight.x;
            }
            if (MorphWeight.y < FLT_MAX)
            {
                arkWeight.y = MorphWeight.y;
                fTotal += MorphWeight.y;
            }
            if (MorphWeight.z < FLT_MAX)
            {
                arkWeight.z = MorphWeight.z;
                fTotal += MorphWeight.z;
            }

            if (MorphWeight.x == FLT_MAX)
            {
                if (MorphWeight.y != FLT_MAX && MorphWeight.z != FLT_MAX)
                    arkWeight.x = 1.0f - fTotal;
                else
                    arkWeight.x = BSRandom::Float0To1Seed(uiSeed++) * (1.0f - fTotal);
                fTotal += arkWeight.x;
            }
            if (MorphWeight.y == FLT_MAX)
            {
                if (MorphWeight.z == FLT_MAX)
                    arkWeight.y = BSRandom::Float0To1Seed(uiSeed) * (1.0f - fTotal);
                else
                    arkWeight.y = 1.0f - fTotal;
                fTotal += arkWeight.y;
            }
            if (MorphWeight.z == FLT_MAX)
                arkWeight.z = 1.0f - fTotal;
        }
    }
    return arkWeight;
}
}   // namespace f4m_1405ba7a0

// @f4 0x1405bc9e0
// TESNPC::Revert   tesnpc.cpp:4766
namespace f4m_1405bc9f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// The pending model data (+0x1B8): its node at +0xA0.
struct C9F0Model {
    char unk00[0xA0];   // 00
    void* node;         // A0
};

// The object being updated.
struct C9F0Object {
    char unk000[0x68];          // 000
    char part68[0x08];          // 068
    uint8_t unk70;              // 070
    char unk071[0x107];         // 071
    char part178[0x40];         // 178
    C9F0Model* model;           // 1B8
    char unk1C0[0x88];          // 1C0
    void* cache;                // 248
    char unk250[0x18];          // 250
    C9F0Model* pendingModel;    // 268
    char unk270[0x14];          // 270
    float scaleA;               // 284
    float scaleB;               // 288
};

// The change record: the old flags at +0x40 and the new flags at +0x44.
struct C9F0Changes {
    char unk00[0x40];       // 00
    uint32_t oldFlags;      // 40
    uint32_t newFlags;      // 44
};

struct C9F0DataHandler;

extern C9F0DataHandler* DAT_1458cf080;  // the data handler

void TESActorBase_Revert(C9F0Object* object, C9F0Changes* changes);      // applies the base changes
void TESNPC_SetAlternateHeadPartList(C9F0Object* object, void* unk1, void* unk2);     // rebuilds the model
void BGSAttackDataForm_SetAttackDataMap(void* part, void* node);                         // attaches a node
void TESNPC_ResetMorphSliderValues(C9F0Object* object);                             // rebuilds the first part
void TESNPC_ClearHeadParts(C9F0Object* object);                             // rebuilds the second part
void TESActorBaseData_SetFlagBit(void* part, uint32_t unk1, bool enable, bool unk2);  // updates the +0x68 part
void TESActorBase_Reset3DForLoadedActors(C9F0Object* object, uint32_t changed);           // reports what changed
void TESDataHandler_ForEachFormOfType(C9F0DataHandler* handler, uint32_t event, C9F0Object** object);  // sends an event

// Whether a bit is set.
inline bool C9F0Bit(uint32_t value, int bit)
{
    return (value >> bit) & 1;
}

// Whether a flag bit has just been set.
inline bool C9F0Became(const C9F0Changes* changes, int bit)
{
    return C9F0Bit(changes->newFlags, bit) && !C9F0Bit(changes->oldFlags, bit);
}

// src: reasoned name (applies flag changes to an object; the real name is not known yet).
// Applies the base changes, then for each newly set flag: bit 25 swaps in the pending model, bit 11 drops the cache
// and rebuilds two parts, bit 24 updates the +0x68 part. Zero scales become one. What changed is reported, and flags
// 11, 14 or 24 in the old set send event 0x2D.
void TESNPC_Revert(C9F0Object* object, C9F0Changes* changes)
{
    TESActorBase_Revert(object, changes);
    uint8_t changed = 0;
    if (C9F0Became(changes, 25) && object->pendingModel) {
        object->model = object->pendingModel;
        object->pendingModel = NULL;
        TESNPC_SetAlternateHeadPartList(object, NULL, NULL);
        changed = 0x3B;
        BGSAttackDataForm_SetAttackDataMap(object->part178, object->model->node);
    }
    if (0.0f == object->scaleA) {
        object->scaleA = 1.0f;
    }
    if (0.0f == object->scaleB) {
        object->scaleB = 1.0f;
    }
    if (C9F0Became(changes, 11)) {
        void* cache = object->cache;
        if (cache) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(cache, false);
            object->cache = NULL;
        }
        changed |= 8;
        TESNPC_ResetMorphSliderValues(object);
        TESNPC_ClearHeadParts(object);
    }
    if (C9F0Became(changes, 24)) {
        TESActorBaseData_SetFlagBit(object->part68, 1, (~object->unk70) & 1, true);
        changed |= 0x3B;
    }
    if (changed) {
        TESActorBase_Reset3DForLoadedActors(object, changed);
    }
    if (changes->oldFlags & 0x1004800) {
        C9F0Object* sent = object;
        TESDataHandler_ForEachFormOfType(DAT_1458cf080, 0x2D, &sent);
    }
}
}   // namespace f4m_1405bc9f0

// @f4 0x1405bfeb0
// TESNPC::SetBodyMorphRegionValue   tesnpc.cpp:7090
namespace f4m_1405bfec0 {
// src: PC_PDB_2019 0x1405bfec0

extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(char* apManager, uint32_t* apState);

inline MemoryManager& GetMemoryManager()
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

struct BSTArrayHeapAllocatorParts : BSTArrayHeapAllocator
{
	void BSTArrayHeapAllocator_dtor();
};

struct BSTArrayBaseParts : BSTArrayBase
{
	void BSTArrayBase_dtor();
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	__declspec(nothrow) explicit BSTArray(uint32_t auiCount);
	~BSTArray()
	{
		if (this->data)
		{
			Allocator::Deallocate();
			size = 0;
		}
		static_cast<BSTArrayBaseParts*>(static_cast<BSTArrayBase*>(this))->BSTArrayBase_dtor();
		static_cast<BSTArrayHeapAllocatorParts*>(static_cast<Allocator*>(this))->BSTArrayHeapAllocator_dtor();
	}

	void* operator new(size_t aSize) { return GetMemoryManager().Allocate(aSize, 0, false); }
	void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

	void AddDefault(uint32_t auiCount)
	{
		if (SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, size + auiCount, sizeof(T)))
		{
			T* pItems = (T*)this->data + size;
			for (uint32_t i = 0; i < auiCount; ++i)
				new (&pItems[i]) T();
			size += auiCount;
		}
	}

	T& operator[](uint32_t auiIndex) { return ((T*)this->data)[auiIndex]; }
};

class BGSCharacterMorph
{
public:
	enum BODY_MORPH_REGION { BMR_HEAD, BMR_UPPER_TORSO, BMR_ARMS, BMR_LOWER_TORSO, BMR_LEGS, BMR_COUNT };
};

class TESNPC
{
public:
	void SetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION aeRegion, float afValue);

	uint8_t unk00[0x2d8];
	BSTArray<float, BSTArrayHeapAllocator>* pBodyMorphRegionsA;
};

void TESNPC::SetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION aeRegion, float afValue)
{
	if (afValue < -1.0f)
		afValue = -1.0f;
	else if (afValue > 1.0f)
		afValue = 1.0f;

	if (afValue == 0.0f)
	{
		bool bAllZero = true;
		if (pBodyMorphRegionsA)
		{
			for (uint32_t i = 0; bAllZero && i < BGSCharacterMorph::BMR_COUNT; ++i)
			{
				if (i != aeRegion && (*pBodyMorphRegionsA)[i] != 0.0f)
					bAllZero = false;
			}
		}
		if (bAllZero)
		{
			BSTArray<float, BSTArrayHeapAllocator>* pArray = pBodyMorphRegionsA;
			if (pArray)
			{
				pArray->~BSTArray();
				GetMemoryManager().Deallocate(pArray, false);
			}
			pBodyMorphRegionsA = 0;
		}
		else
		{
			(*pBodyMorphRegionsA)[aeRegion] = 0.0f;
		}
	}
	else
	{
		if (!pBodyMorphRegionsA)
		{
			pBodyMorphRegionsA = new BSTArray<float, BSTArrayHeapAllocator>(BGSCharacterMorph::BMR_COUNT);
			pBodyMorphRegionsA->AddDefault(BGSCharacterMorph::BMR_COUNT);
		}
		(*pBodyMorphRegionsA)[aeRegion] = afValue;
	}
}
}   // namespace f4m_1405bfec0

// @f4 0x1405c1870
// NPCAutoCalc::DistributePoints   tesnpc.cpp:2347
namespace f4m_1405c1880 {
// src: PC_PDB_2019 0x1405c1880 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class ActorValueInfo;

// src: PDB 1.10.155 (the class template, from its instance BSTSingletonImplicit<ActorValue>: the size, 0x1, and QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x478; untouched ranges are gaps)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    unsigned char unknown000[0x8];
    ActorValueInfo* pACTION_POINTS;
    unsigned char unknown010[0xc8];
    ActorValueInfo* pHEALTH;
    unsigned char unknown0e0[0x398];
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x8)
struct NPC_DATA
{
    short sAutoCalcHealth;
    short sAutoCalcActionPoints;
    unsigned short usFarDistance;
    unsigned char cGearedUpWeapons;
    unsigned char unknown007;
};

// src: PDB 1.10.155 (class, the member at its offset, the size, 0x308; untouched ranges are gaps)
class TESNPC
{
public:
    unsigned char unknown000[0x238];
    NPC_DATA data;
    unsigned char unknown240[0xc8];
};

// src: PDB 1.10.155 (class NPCAutoCalc and its nested list and pair: members at their offsets, the sizes, 0x8 and 0x20)
class NPCAutoCalc
{
public:
    struct AVWeightPair
    {
        const ActorValueInfo* pInfo;
        int iWeight;
        AVWeightPair* pPrev;
        AVWeightPair* pNext;
    };

    class AVWeightPairList
    {
    public:
        AVWeightPair* pHead;
    };

    static void DistributePoints(TESNPC* apActor, int aiLevel, AVWeightPairList& arList, unsigned int aiListSize, int aiWeightSum,
                                 int aiLevelMult);
};

// src: PC_PDB_2019 0x1405c1880
void NPCAutoCalc::DistributePoints(TESNPC* apActor, int aiLevel, AVWeightPairList& arList, unsigned int aiListSize, int aiWeightSum,
                                   int aiLevelMult)
{
    aiLevel *= aiLevelMult;
    if (aiLevel <= 0) return;
    if (aiWeightSum <= 0) return;

    int iPointsPerWeight = (int)std::floor((float)aiLevel / (float)aiWeightSum);
    aiLevel -= iPointsPerWeight * aiWeightSum;

    if (arList.pHead)
    {
    for (AVWeightPair* pPair = arList.pHead; pPair; pPair = pPair->pNext)
    {
        const ActorValueInfo* pInfo = pPair->pInfo;
        int iPoints = pPair->iWeight * iPointsPerWeight;
        if (pInfo && iPoints > 0)
        {
            if (pInfo == ActorValue::QInstance().pHEALTH)
                apActor->data.sAutoCalcHealth += (short)iPoints;
            else if (pInfo == ActorValue::QInstance().pACTION_POINTS)
                apActor->data.sAutoCalcActionPoints += (short)iPoints;
        }
    }
        // Q14: a loop that never runs; it compiles away, but its 16-byte aligned head stays as the padding at the join after the first loop
        for (int i = 0; i < 0; ++i)
        {
        }
    }

    bool bDone = false;
    while (aiLevel > 0 && !bDone)
    {
        bDone = true;
        for (AVWeightPair* pPair = arList.pHead; pPair; pPair = pPair->pNext)
        {
            if (aiLevel == 0) break;
            const ActorValueInfo* pInfo = pPair->pInfo;
            if (pInfo && pPair->iWeight > 0)
            {
                if (pInfo == ActorValue::QInstance().pHEALTH)
                    apActor->data.sAutoCalcHealth++;
                else if (pInfo == ActorValue::QInstance().pACTION_POINTS)
                    apActor->data.sAutoCalcActionPoints++; 
                pPair->iWeight--;
                aiLevel--;
                bDone = false;
            }
        }
    }
}
}   // namespace f4m_1405c1880

// @f4 0x1405c1f90
// <lambda_7372973e9a441d4153c85177c9482501>::operator()   tesnpc.cpp:5030
namespace f4m_1405c1fa0 {
class TESNPC;
class TESRace;
namespace BGSCharacterMorph {
struct Preset;
}
uint64_t lambda_7372973e_op_call(uint64_t *a1,uint32_t a2,float a3);
class TESNPC {
public:
    float GetMorphSliderValue(unsigned int) const;
    char const * GetMorphNameForSlider(unsigned int, float) const;
};
class TESRace {
public:
    BGSCharacterMorph::Preset * GetMorphPreset(unsigned int) const;
};

extern uint8_t * DAT_1458d0880;

void BSFaceGenManager_ApplyCharGenMorphToHead(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, float);
uint64_t BSFixedString_ctor(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

uint64_t lambda_7372973e_op_call(uint64_t *a1,uint32_t a2,float a3)
{
    uint32_t v1;
    uint8_t *v2;
    char *v3;
    float v4;
    uint64_t home_8;

    v2 = ((uint8_t *)(((TESRace *)(*(uint8_t **)*a1))->GetMorphPreset(a2)));
    if (v2 != (uint8_t *)0x0) {
        v4 = ((TESNPC *)((uint8_t *)a1[1]))->GetMorphSliderValue(*(uint32_t *)(v2 + 0x1c));
        BSFaceGenManager_ApplyCharGenMorphToHead (DAT_1458d0880,(uint8_t *)a1[2], *(uint8_t **)a1[3],(uint8_t *)a1[1],(uint8_t *)(v2 + 8), v4);
    }
    else {
        v3 = ((char *)(((TESNPC *)((uint8_t *)a1[1]))->GetMorphNameForSlider(a2, a3)));
        BSFixedString_ctor((uint8_t *)(&home_8),v3);
        v1 = ((BSFixedString *)((uint8_t *)(&home_8)))->QLength();
        if (v1 != 0) {
            BSFaceGenManager_ApplyCharGenMorphToHead (DAT_1458d0880,(uint8_t *)a1[2], *(uint8_t **)a1[3],(uint8_t *)a1[1],(uint8_t *)(&home_8),fabs(a3));
        }
        BSFixedString_dtor((uint8_t *)(&home_8));
    }
    return 1;
}
}   // namespace f4m_1405c1fa0

// @f4 0x1405c24e0
// <lambda_ded00be002353bc5e5db1865fe2697f7>::operator()   tesnpc.cpp:6341
namespace f4m_1405c24f0 {
struct Point3 {
    float x, y, z;

    Point3(float a, float b, float c) : x(a), y(b), z(c) {}
    Point3(const Point3& b) : x(b.x), y(b.y), z(b.z) {}
    Point3& operator=(const Point3& b) { x = b.x; y = b.y; z = b.z; return *this; }
    Point3 operator+(const Point3& b) const {
        return Point3(x + b.x, y + b.y, z + b.z);
    }
    Point3 operator-(const Point3& b) const {
        return Point3(x - b.x, y - b.y, z - b.z);
    }
    Point3 operator*(float s) const {
        return Point3(x * s, y * s, z * s);
    }
};

extern const Point3 NiPoint3_UNIT_ALL;
struct PointAdjustment { float negativeY, negativeZ, positiveY, positiveZ; };
struct ShapeContext;
struct Shape;
struct ShapeIndex;
struct VertexBlend {
    const Point3** weights;
    const float* scale;
    Point3* output;
    ShapeIndex** index;
    ShapeContext* context;
};
unsigned TESActorBase_GetSex(ShapeContext*);
const PointAdjustment* TESRace_GetBodyMorphBoneModifiers(ShapeIndex*, unsigned, Shape*);
float TESNPC_GetBodyMorphRegionValue(ShapeContext*, Shape*);

void lambda_ded00be0_op_call(VertexBlend& blend, Shape* shape, const Point3* vertices) {
    Point3 center = (vertices[0] + vertices[1] + vertices[2]) * (1.0f / 3.0f);
    center = center - NiPoint3_UNIT_ALL;
    const Point3& weights = **blend.weights;
    Point3 point = vertices[0] * weights.x + vertices[1] * weights.y + vertices[2] * weights.z;
    ShapeContext* context = blend.context;
    *blend.output = point - center * *blend.scale;
    const PointAdjustment* adj = TESRace_GetBodyMorphBoneModifiers(*blend.index, TESActorBase_GetSex(context), shape);
    if (adj) {
        float value = TESNPC_GetBodyMorphRegionValue(blend.context, shape);
        float dy = value < 0.0f ? fabsf(value) * adj->negativeY : fabsf(value) * adj->positiveY;
        float dz = value < 0.0f ? fabsf(value) * adj->negativeZ : fabsf(value) * adj->positiveZ;
        blend.output->y += dy;
        blend.output->z += dz;
    }
}
}   // namespace f4m_1405c24f0

// @f4 0x1405cfe80
// BGSCharacterMorph::Transform::GetIsIdentity   bgscharactermorph.h:135
namespace f4m_1405cfe90 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    bool operator==(const NiPoint3& other) const
    {
        return x == other.x && y == other.y && z == other.z;
    }
};

extern "C" const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

namespace BGSCharacterMorph {
struct Transform {
    bool GetIsIdentity() const;

    NiPoint3 translation;
    NiPoint3 rotation;
    NiPoint3 scale;
};

// src: PC_PDB_2019 0x1405cfe90
bool Transform::GetIsIdentity() const
{
    return NiPoint3_ZERO == translation && NiPoint3_ZERO == rotation && NiPoint3_ZERO == scale;
}
}
}   // namespace f4m_1405cfe90
