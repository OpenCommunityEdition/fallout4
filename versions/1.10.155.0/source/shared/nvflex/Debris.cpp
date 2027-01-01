#include "f4_common.h"
#include <stdint.h>
#include <xutility>
#include "MemoryManager.h"
#include <vector>
#include "BSSpinLock.h"
#include <stdexcept>
#include <string.h>
#include "BSTArray.h"
#include <stdio.h>
#include <ctype.h>
#include <float.h>
#include <new>
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <string>
#include <locale>
#include <iosfwd>
#include <streambuf>
#include <system_error>
#include <xstring>
#include <cstdio>
#include <intrin.h>

// @f4 0x14025dfb0
// NVFlex::StringToDebrisType   debris.cpp:29
namespace f4m_14025dfc0 {
int NVFlex_StringToDebrisType(const char* name)
{
    if (strcmp(name, "DT_STONE") == 0)
        return 11;
    if (strcmp(name, "DT_STONE_BRICK") == 0)
        return 12;
    if (strcmp(name, "DT_STONE_CONCRETE") == 0)
        return 13;
    if (strcmp(name, "DT_DIRT") == 0)
        return 3;
    if (strcmp(name, "DT_EGG") == 0)
        return 4;
    if (strcmp(name, "DT_GLASS") == 0)
        return 5;
    if (strcmp(name, "DT_GLASS_CERAMIC") == 0)
        return 6;
    if (strcmp(name, "DT_PLASTIC") == 0)
        return 10;
    if (strcmp(name, "DT_WOOD") == 0)
        return 15;
    if (strcmp(name, "DT_METAL") == 0)
        return 8;
    if (strcmp(name, "DT_BONE") == 0)
        return 0;
    if (strcmp(name, "DT_TIRE") == 0)
        return 14;
    if (strcmp(name, "DT_PAPER") == 0)
        return 9;
    if (strcmp(name, "DT_CLOTH") == 0)
        return 1;
    if (strcmp(name, "DT_DEATHCLAW") == 0)
        return 17;
    if (strcmp(name, "DT_GOO") == 0)
        return 7;
    if (strcmp(name, "DT_CREATURE") == 0)
        return 2;
    if (strcmp(name, "DT_EXTRA_A") == 0)
        return 18;
    if (strcmp(name, "DT_EXTRA_B") == 0)
        return 19;
    if (strcmp(name, "DT_EXTRA_C") == 0)
        return 20;
    if (strcmp(name, "DT_EXTRA_D") == 0)
        return 21;
    if (strcmp(name, "DT_EXTRA_E") == 0)
        return 22;
    if (strcmp(name, "DT_EXTRA_F") == 0)
        return 23;
    if (strcmp(name, "DT_EXPLOSION") == 0)
        return 16;
    return 25;
}
}   // namespace f4m_14025dfc0

// @f4 0x14025e440
// NVFlex::ShutdownDebris   debris.cpp:511
namespace f4m_14025e450 {
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
void BSTArrayBase_dtor(BSTArrayBase *);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
struct FlexExtAsset;
extern "C" void flexExtDestroyAsset(FlexExtAsset *);

namespace NVFlex {
inline void Free(void *block) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  DAT_1438cc980.Deallocate(block, false);
}

template <class T> struct DebrisArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](size_t index) const { return static_cast<T *>(data)[index]; }
  void clear() {
    if (data) {
      T *item = static_cast<T *>(data);
      const unsigned count = size;
      for (unsigned i = 0; i < count; ++i, ++item)
        item->~T();
      Deallocate();
      size = 0;
    }
  }
  ~DebrisArray() {
    clear();
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
struct DebrisTemplate {
  void *geometry;
  FlexExtAsset *asset;
  ~DebrisTemplate() {
    if (asset)
      flexExtDestroyAsset(asset);
    if (geometry)
      Free(geometry);
  }
  static void operator delete(void *block) { Free(block); }
};
struct DebrisMesh {
  void *shape, *data;
  void *buffer;
};
struct DebrisGeometry {
  void *shape, *buffer;
};
extern DebrisArray<DebrisArray<DebrisTemplate *>> NVFlex_debrisTemplates;
extern DebrisArray<DebrisMesh *> NVFlex_explosionTemplates;
extern DebrisArray<DebrisGeometry *> NVFlex_creatureTemplates;

// src: PC_PDB_2019 0x14025e450
void ShutdownDebris() {
  const unsigned groupCount = NVFlex_debrisTemplates.size;
  for (unsigned group = 0; group < groupCount; ++group) {
    const unsigned templateCount = NVFlex_debrisTemplates[group].size;
    for (unsigned i = 0; i < templateCount; ++i)
      delete NVFlex_debrisTemplates[group][i];
  }
  for (unsigned i = 0; i < NVFlex_explosionTemplates.size; ++i)
    Free(NVFlex_explosionTemplates[i]->buffer);
  for (unsigned i = 0; i < NVFlex_creatureTemplates.size; ++i)
    Free(NVFlex_creatureTemplates[i]->buffer);
  NVFlex_debrisTemplates.clear();
  NVFlex_explosionTemplates.clear();
  NVFlex_creatureTemplates.clear();
}
} // namespace NVFlex
}   // namespace f4m_14025e450

// @f4 0x14025e6b0
// NVFlex::CalculateBaseDebrisType   debris.cpp:83
namespace f4m_14025e6c0 {
extern const char* BSstristr(const char* text, const char* fragment);
extern const char* BSFixedString_QString(const void* material);

int NVFlex_CalculateBaseDebrisType(const char* path, const void* material, const char* model)
{
    int type = 25;
    if (_strnicmp("Explosion", path, 9) == 0)
        return 16;

    if (_strnicmp("Effects\\ImpactBallistic", path, 23) == 0) {
        path += 23;
        if (_strnicmp("Dirt", path, 4) == 0) {
            type = 3;
        } else if (_strnicmp("Glass", path, 5) == 0) {
            type = 5;
            if (BSstristr(model, "Egg"))
                type = 4;
            else if (BSstristr(BSFixedString_QString(material), "Ceramic"))
                type = 6;
        } else if (_strnicmp("Metal", path, 5) == 0) {
            type = 8;
        } else if (_strnicmp("Generic", path, 7) == 0) {
            if (BSstristr(BSFixedString_QString(material), "Plastic"))
                type = 10;
            else if (BSstristr(BSFixedString_QString(material), "Bone"))
                type = 0;
            else if (BSstristr(BSFixedString_QString(material), "cloth"))
                type = 1;
            else if (BSstristr(BSFixedString_QString(material), "Tire"))
                type = 14;
            else if (BSstristr(BSFixedString_QString(material), "Paper"))
                type = 9;
            else if (BSstristr(BSFixedString_QString(material), "wood"))
                type = 15;
            else if (BSstristr(BSFixedString_QString(material), "stone"))
                type = 11;
            else if (BSstristr(BSFixedString_QString(material), "concrete"))
                type = 13;
            else if (BSstristr(BSFixedString_QString(material), "brick"))
                type = 12;
            else if (BSstristr(BSFixedString_QString(material), "Ceramic"))
                type = 6;
            else if (BSstristr(BSFixedString_QString(material), "metal"))
                type = 8;
        } else if (_strnicmp("Stone", path, 5) == 0) {
            type = 11;
            if (BSstristr(BSFixedString_QString(material), "Brick"))
                type = 12;
            else if (BSstristr(BSFixedString_QString(material), "Concrete"))
                type = 13;
        } else if (_strnicmp("Wood", path, 4) == 0) {
            type = 15;
        }
    } else {
        printf("UNKNOWN NIF %s : %s\n", path, BSFixedString_QString(material));
    }
    return type;
}
}   // namespace f4m_14025e6c0

// @f4 0x14025ec90
// NVFlex::GetExplosion   debris.cpp:609
namespace f4m_14025eca0 {
// src: PC_PDB_2019 0x14025eca0
// Shared/NVFlex/Debris.cpp

namespace NVFlex
{

struct ExplosionTemplate
{
    float strengthMinScale;  // 0x00
    float strengthMaxScale;  // 0x04
    float biasScale;         // 0x08
    float radiusScale;       // 0x0c
    const char* weapon;      // 0x10
    int countMin;            // 0x18
    int countMax;            // 0x1c
    float lifetime;          // 0x20
};

extern "C"
{
    extern unsigned int DAT_1458e1110;
    extern ExplosionTemplate** NVFlex_explosionTemplates;
}

ExplosionTemplate* GetExplosion(const char* weaponName)
{
    unsigned int count = DAT_1458e1110;
    if (count == 0)
        return 0;

    if (!weaponName)
        return NVFlex_explosionTemplates[0];

    char strippedName[0x400];
    char* pDest = strippedName;
    while ((*pDest++ = *weaponName++) != 0)
        ;

    pDest = strippedName;
    const char* pSrc = strippedName;
    if (*pSrc != 0)
    {
        do
        {
            if (*pSrc == ',' || *pSrc == '=')
            {
                *pDest = ' ';
            }
            else if (!isspace((unsigned char)*pSrc))
            {
                *pDest = *pSrc;
            }
            else
            {
                ++pSrc;
                continue;
            }

            ++pSrc;
            ++pDest;
        } while (*pSrc != 0);
    }
    *pDest = 0;

    for (unsigned int i = 0; i < count; ++i)
    {
        if (_stricmp(NVFlex_explosionTemplates[i]->weapon, strippedName) == 0)
            return NVFlex_explosionTemplates[i];
    }

    return NVFlex_explosionTemplates[0];
}

} // namespace NVFlex
}   // namespace f4m_14025eca0

// @f4 0x14025eda0
// NVFlex::GetCreatureTemplate   debris.cpp:635
namespace f4m_14025edb0 {
// src: PC_PDB_2019 0x14025edb0
// NVFlex::GetCreatureTemplate

namespace NVFlex {

enum DebrisType
{
    DT_None = 0
};

struct CreatureTemplate
{
    float strengthMinScale;     // 0x00
    float strengthMaxScale;     // 0x04
    char* creature;             // 0x08
    int countMin;               // 0x10
    int countMax;               // 0x14
    DebrisType debrisType;      // 0x18
    unsigned int formId;        // 0x1C
};

CreatureTemplate* GetCreatureTemplate(const char* creatureName);

} // namespace NVFlex

extern "C" __declspec(dllimport) int __cdecl isspace(int c);

// The creature templates the debris system knows about.
extern "C" int DAT_1458e1128;
extern "C" NVFlex::CreatureTemplate** NVFlex_creatureTemplates;

NVFlex::CreatureTemplate* NVFlex::GetCreatureTemplate(const char* creatureName)
{
    const unsigned int numTemplates = DAT_1458e1128;
    if (numTemplates == 0)
        return 0;
    if (!creatureName)
        return 0;

    char strippedName[0x400];
    strcpy(strippedName, creatureName);

    char* q = strippedName;
    char* p = strippedName;
    while (*p)
    {
        if (*p == ',' || *p == '=')
            *q = ' ';
        else if (!isspace(static_cast<unsigned char>(*p)))
            *q = *p;
        else
        {
            ++p;
            continue;
        }
        ++p;
        ++q;
    }
    *q = 0;

    for (unsigned int i = 0; i < numTemplates; ++i)
    {
        if (_stricmp(NVFlex_creatureTemplates[i]->creature, strippedName) == 0)
            return NVFlex_creatureTemplates[i];
    }
    return 0;
}
}   // namespace f4m_14025edb0

// @f4 0x14025f920
// NVFlex::UnloadDebris   debris.cpp:334
namespace f4m_14025f930 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void flexExtDestroyAsset_f(void*);

void NVFlex_UnloadDebris(Object* apArg1)
{
    if (apArg1 != 0)
    {
        if (apArg1->m8 != 0)
        {
            flexExtDestroyAsset_f(apArg1->m8);
        }
        void* value3 = apArg1->m0;
        if (apArg1->m0 != 0)
        {
            void* value2 = apArg1->m0;
            if (DAT_1438cce00 != 2)
            {
                void* value = apArg1->m0;
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                value2 = value;
            }
            MemoryManager_Deallocate(DAT_1438cc980, value2, 0);
            value3 = value2;
        }
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
}
}   // namespace f4m_14025f930

// @f4 0x14025f9c0
// NVFlex::StripWhiteSpace   debris.cpp:352
namespace f4m_14025f9d0 {
namespace NVFlex {

// src: PDB 1.10.155 - NVFlex::StripWhiteSpace (Debris.obj)
void StripWhiteSpace(char *s)
{
	char *dst = s;
	char *src = s;
	while (*src != 0)
	{
		unsigned char c = *src;
		if (c == ',' || c == '=')
		{
			*dst = ' ';
			++src;
			++dst;
		}
		else if (isspace(c) == 0)
		{
			*dst = *src;
			++src;
			++dst;
		}
		else
		{
			++src;
			continue;
		}
	}
	*dst = 0;
}

}
}   // namespace f4m_14025f9d0

// @f4 0x14025fa30
// NVFlex::LoadDebrisPrefs   debris.cpp:383
namespace f4m_14025fa40 {
extern const char DAT_142c4bf28[], DAT_142c67508[];
extern const void *DAT_142c4a948[], *DAT_142c496c8[];
struct HeapFunctor { const void *const *vtable; BSTArrayHeapAllocator *allocator; };

extern void *AllocateDefaultAlignedBytes(size_t);
namespace NVFlex {
enum DebrisType { UnknownDebris = 25 };
struct DebrisTemplate {
  void *geometry, *asset;
  float scale, frequency, normalVelocity, randomVelocity, lifetime;
};
struct CreatureDebris {
  float strengthMin, strengthMax;
  char *creatureName;
  int countMin, countMax;
  DebrisType matType;
  int formId;
  CreatureDebris() : creatureName(0) {}
  void *operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
};
struct WeaponDebris {
  float strengthMin, strengthMax, radius, bias;
  char *weapon;
  int countMin, countMax;
  void *form;
  WeaponDebris() : weapon(0) {}
  void *operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
};
template<class T> struct DebrisArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  void Append(const T &item) {
    unsigned index;
    {
      HeapFunctor functor = { DAT_142c4a948, this };
      index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
      functor.vtable = DAT_142c496c8;
    }
    if (index != ~0u) new(static_cast<T *>(data) + index) T(item);
  }
};
extern DebrisArray<DebrisArray<DebrisTemplate *> > NVFlex_debrisTemplates;
extern DebrisArray<CreatureDebris *> NVFlex_creatureTemplates;
extern DebrisArray<WeaponDebris *> NVFlex_explosionTemplates;
DebrisTemplate *LoadDebris(const char *path, float scale, float particleSpacingScale);
DebrisType StringToDebrisType(const char *material);

// src: PC_PDB_2019 0x14025fa40
void LoadDebrisPrefs() {
  FILE *file = fopen("nvdebris.txt", DAT_142c4bf28);
  if (!file) return;
  while (!feof(file)) {
    char buf[2048], material[256], nif[256];
    fgets(buf, sizeof(buf), file);
    char *out = buf;
    char *ch = buf;
    while (*ch) {
      if (*ch == ',' || *ch == '=') {
        *out = ' ';
        ++ch;
        ++out;
      } else if (!isspace(static_cast<unsigned char>(*ch))) {
        *out = *ch;
        ++ch;
        ++out;
      } else {
        ++ch;
      }
    }
    *out = 0;
    if (!buf[0] || buf[0] == '#') continue;
    float scale, frequency, normalVelocity = 50.0f, randomVelocity = 1.0f, particleSpacingScale = 1.0f, lifetime = FLT_MAX;
    if (sscanf(buf, DAT_142c67508, material, nif, &scale, &frequency, &normalVelocity, &randomVelocity, &particleSpacingScale, &lifetime) <= 0) continue;
    DebrisType type = StringToDebrisType(material);
    if (type != UnknownDebris) {
      DebrisTemplate *debris = LoadDebris(nif, scale, particleSpacingScale);
      if (debris) {
        debris->frequency = frequency;
        debris->normalVelocity = normalVelocity;
        debris->randomVelocity = randomVelocity;
        debris->lifetime = lifetime;
        NVFlex_debrisTemplates[type].Append(debris);
      }
    } else if (!_strnicmp("CREATURE", material, 8)) {
      char creatureName[256], matType[256];
      int formId = 0, countMin = 0, countMax = 0;
      float strengthMin = 1.0f, strengthMax = 1.0f;
      if (sscanf(buf, "%s %s %d %s %f %f %d %d", material, creatureName, &formId, matType, &strengthMin, &strengthMax, &countMin, &countMax) > 1) {
        type = StringToDebrisType(matType);
        if (type == UnknownDebris) continue;
        CreatureDebris *debris = new CreatureDebris;
        debris->creatureName = new char[strlen(creatureName)+1];
        strcpy(debris->creatureName, creatureName);
        debris->formId = formId;
        debris->matType = type;
        debris->strengthMin = strengthMin;
        debris->strengthMax = strengthMax;
        debris->countMin = countMin;
        debris->countMax = countMax;
        NVFlex_creatureTemplates.Append(debris);
      }
    } else {
      char weapon[256];
      int countMin = 0, countMax = 0;
      float strengthMin = 1.0f, strengthMax = 1.0f, radius = 1.0f, bias = 1.0f;
      if (sscanf(buf, "%s %f %f %f %f %d %d", weapon, &strengthMin, &strengthMax, &radius, &bias, &countMin, &countMax) > 1) {
        WeaponDebris *debris = new WeaponDebris;
        debris->weapon = new char[strlen(weapon)+1];
        strcpy(debris->weapon, weapon);
        debris->strengthMin = strengthMin;
        debris->strengthMax = strengthMax;
        debris->radius = radius;
        debris->bias = bias;
        debris->countMin = countMin;
        debris->countMax = countMax;
        NVFlex_explosionTemplates.Append(debris);
      }
    }
  }
  fclose(file);
}
}
}   // namespace f4m_14025fa40

// @f4 0x14025ffc0
// <lambda_6c6a24e90b07b65065975373df5534a9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14025ffd0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_6c6a24e9_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14025ffd0

// @f4 0x140260040
// <lambda_dac6b0aabbe5e7002d3e0b5c9119d7f4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140260050 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_dac6b0aa_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140260050

// @f4 0x1402600d0
// <lambda_21c9cc1a2cc0770b6ca17a65d9d20563>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402600e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_21c9cc1a_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402600e0

// @f4 0x140260120
// <lambda_21c9cc1a2cc0770b6ca17a65d9d20563>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140260130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_21c9cc1a(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140260130

// @f4 0x1402601a0
// <lambda_dd4abb8e1347bcce05e49c1725a39a0c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402601b0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_dd4abb8e_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402601b0

// @f4 0x1402601c0
// <lambda_dd4abb8e1347bcce05e49c1725a39a0c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402601d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_dd4abb8e(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402601d0

// @f4 0x140260510
// BSVisit::TraverseScenegraphAVObjects<NVFlex::CollectMeshes>   bsnodevisitation.h:394
namespace f4m_140260520 {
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

int NVFlex_CollectMeshes_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = NVFlex_CollectMeshes_op_call(visitor, node);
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
}   // namespace f4m_140260520

// @f4 0x1402605e0
// std::_Allocate<char>   xmemory0:22
namespace f4m_1402605f0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

template <class Element>
Element* AllocateElements(size_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<Element*>(MemoryManager_Allocate(&DAT_1438cc980, count * sizeof(Element), 0, false));
}

template <class Element>
Element* AllocateArray(size_t count)
{
    Element* memory = 0;
    if (count)
    {
        if (count > SIZE_MAX / sizeof(Element) || !(memory = AllocateElements<Element>(count)))
            std::_Xbad_alloc();
    }
    return memory;
}

char* std_Allocate(size_t count)
{
    return AllocateArray<char>(count);
}
}   // namespace f4m_1402605f0

// @f4 0x140260640
// std::_Fgetc<char>   fstream:37
namespace f4m_140260650 {
bool std_Fgetc(uint8_t* out, FILE* stream)
{
    int c = fgetc(stream);
    if (c == -1)
        return false;
    *out = (uint8_t)c;
    return true;
}
}   // namespace f4m_140260650

// @f4 0x140260670
// std::_Fputc<char>   fstream:82
namespace f4m_140260680 {
bool std_Fputc(char character, FILE* stream)
{
    return fputc(character, stream) != -1;
}
}   // namespace f4m_140260680

// @f4 0x140260690
// std::_Ungetc<char>   fstream:106
namespace f4m_1402606a0 {
bool std_Ungetc(const uint8_t& character, FILE* stream)
{
    return ungetc(character, stream) != -1;
}
}   // namespace f4m_1402606a0

// @f4 0x1402607f0
// BSTArray<NVFlex::CreatureTemplate *,BSTArrayHeapAllocator>::BSTArray<NVFlex::CreatureTemplate *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140260800 {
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
}   // namespace f4m_140260800

// @f4 0x140260810
// BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>::BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>   bstarray.inl:102
namespace f4m_140260820 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140260820Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140260820Functor& functor, uint32_t count, uint32_t itemSize);

namespace NVFlex {
struct DebrisTemplate;
}

// A BSTArray<NVFlex::DebrisTemplate*> on the heap allocator.  src: PC_PDB_2019 0x140260820
class Unknown140260820 {
public:
    // The copy constructor.  src: PC_PDB_2019 0x140260820
    Unknown140260820* BSTArray_ctor_2(const Unknown140260820& aCopy);

    NVFlex::DebrisTemplate* const* begin() const
    {
        NVFlex::DebrisTemplate* const* first = nullptr;
        if (base.size) {
            first = static_cast<NVFlex::DebrisTemplate* const*>(allocator.data);
        }
        return first;
    }
    NVFlex::DebrisTemplate* const* end() const
    {
        NVFlex::DebrisTemplate* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<NVFlex::DebrisTemplate* const*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140260820Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(NVFlex::DebrisTemplate*));
    }

    void Add(NVFlex::DebrisTemplate* const& item)
    {
        Unknown140260820Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(NVFlex::DebrisTemplate*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<NVFlex::DebrisTemplate**>(allocator.data) + index) NVFlex::DebrisTemplate*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown140260820* Unknown140260820::BSTArray_ctor_2(const Unknown140260820& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    NVFlex::DebrisTemplate* const* item = aCopy.begin();
    NVFlex::DebrisTemplate* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_140260820

// @f4 0x140260900
// BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>::BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140260910 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140260910

// @f4 0x140260920
// BSTArray<NVFlex::ExplosionTemplate *,BSTArrayHeapAllocator>::BSTArray<NVFlex::ExplosionTemplate *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140260930 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140260930

// @f4 0x140260940
// BSTArray<BSTriShape *,BSTArrayHeapAllocator>::BSTArray<BSTriShape *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140260950 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140260950

// @f4 0x140260960
// BSTArray<BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::BSTArray<BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140260970 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140260970

// @f4 0x1402609d0
// std::basic_filebuf<char,std::char_traits<char> >::basic_filebuf<char,std::char_traits<char> >   fstream:146
namespace f4m_1402609e0 {
// src: PC_PDB_2019 0x1402609e0 (declaration types; members are read and written at byte offsets)

extern uint32_t DAT_1458e1150;
extern uint8_t DAT_142c67398[];
extern uint8_t* DAT_142c175e0;
extern uint8_t* DAT_142c17648;

uint64_t std_basic_filebuf_ctor(uint64_t a0, uint64_t a1)
{
    uint64_t v0;
    uint32_t t0;
    ((void (*)())DAT_142c175e0)();
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x88) = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0) = (uint64_t)DAT_142c67398;
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x81) = (uint8_t)0x0;
    ((void (*)(uint64_t))DAT_142c17648)(a0);
    if ((a1 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x38) = a1;
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x40) = a1;
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18) = (a1 + (uint64_t)0x10);
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20) = (a1 + (uint64_t)0x10);
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x50) = (a1 + (uint64_t)8);
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x58) = (a1 + (uint64_t)8);
        v0 = a1;
    } else {
        v0 = (uint64_t)0;
    }
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x90) = v0;
    t0 = DAT_1458e1150;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x78) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x84) = t0;
    return a0;
}
}   // namespace f4m_1402609e0

// @f4 0x140260b80
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::basic_string<char,std::char_traits<char>,std::allocator<char> >   xstring:791
namespace f4m_140260b90 {
struct StrRep_140260b90 {
    union { char buf[16]; char* ptr; };
    uint64_t size;
    uint64_t cap;
};

void std_basic_string_assign(void* self, const char* s, uint64_t n);

StrRep_140260b90* std_basic_string_ctor(StrRep_140260b90* self, const char* s)
{
    self->cap = 15;
    self->size = 0;
    self->buf[0] = 0;
    uint64_t n;
    if (!*s) n = 0; else n = strlen(s);
    std_basic_string_assign(self, s, n);
    return self;
}
}   // namespace f4m_140260b90

// @f4 0x140260be0
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::basic_string<char,std::char_traits<char>,std::allocator<char> >   xstring:805
namespace f4m_140260bf0 {
struct Object
{
	volatile unsigned char u0;
	char pad01[0xf];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
};
void std_basic_string_assign_2(Object* apThis);

Object* std_basic_string_ctor_2(Object* apThis)
{
	apThis->u18 = 0xf;
	apThis->u10 = 0;
	apThis->u0 = 0;
	std_basic_string_assign_2(apThis);
	return apThis;
}
}   // namespace f4m_140260bf0

// @f4 0x140260c40
// NVFlex::CollectMeshes::CollectMeshes
namespace f4m_140260c50 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* NVFlex_CollectMeshes_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140260c50

// @f4 0x140260cb0
// std::basic_ostream<char,std::char_traits<char> >::_Sentry_base::_Sentry_base   ostream:103
namespace f4m_140260cc0 {
// src: PC_PDB_2019 0x140260cc0 (declaration types; members are read and written at byte offsets)

extern uint8_t* DAT_142c17668;

uint64_t basic_ostream_Sentry_base_ctor(uint8_t* a0, uint8_t* a1)
{
    uint64_t t0;
    int32_t t1;
    uint64_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t t5;
    uint64_t r6;
    *(uint64_t*)(a0) = (uint64_t)a1;
    t0 = *(uint64_t*)(a1);
    t1 = *(int32_t*)((uint8_t*)(uint8_t*)t0 + 0x4);
    r2 = ((uint64_t (*)(uint64_t))DAT_142c17668)(((uint64_t)(int64_t)t1 + (uint64_t)a1));
    if ((r2 != (uint64_t)0)) {
        t3 = *(uint64_t*)(a0);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        t5 = *(int32_t*)((uint8_t*)(uint8_t*)t4 + 0x4);
        r6 = ((uint64_t (*)(uint64_t, uint64_t))DAT_142c17668)(((uint64_t)(int64_t)t5 + t3), t3);
        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)r6) + 0x8))(r6);
    }
    return (uint64_t)a0;
}
}   // namespace f4m_140260cc0

// @f4 0x140260d20
// std::basic_ostream<char,std::char_traits<char> >::sentry::sentry   ostream:126
namespace f4m_140260d30 {
struct StreamBuf_140260d30 {
    virtual void unk00();
    virtual void unk08();
};

struct VTable_140260d30 {
    uint32_t unk00;              
    int32_t unk04;               
};

struct Stream_140260d30 {
    VTable_140260d30* vtable;    
};

struct Result_140260d30 {
    Stream_140260d30* stream;    
    uint8_t good;                
};

extern StreamBuf_140260d30* (*DAT_142c17668)(void* stream);
extern bool (*DAT_142c178c0)(void* stream);
extern void* (*DAT_142c17660)(void* stream);
extern void* (*DAT_142c176b0)(void* stream);

static inline void* getIos_140260d30(Stream_140260d30* stream)
{
    return reinterpret_cast<char*>(stream) + stream->vtable->unk04;
}

Result_140260d30* basic_ostream_sentry_ctor(Result_140260d30* out, Stream_140260d30* stream)
{
    out->stream = stream;

    if (DAT_142c17668(getIos_140260d30(stream)))
        DAT_142c17668(getIos_140260d30(out->stream))->unk08();

    if (DAT_142c178c0(getIos_140260d30(stream))) {
        if (DAT_142c17660(getIos_140260d30(stream)))
            DAT_142c176b0(DAT_142c17660(getIos_140260d30(stream)));
    }

    out->good = DAT_142c178c0(getIos_140260d30(stream));
    return out;
}
}   // namespace f4m_140260d30

// @f4 0x140260dd0
// BSTArray<NVFlex::CreatureTemplate *,BSTArrayHeapAllocator>::~BSTArray<NVFlex::CreatureTemplate *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140260de0 {
struct NVFlex_CreatureTemplate;  // NVFlex::CreatureTemplate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::CreatureTemplate*, BSTArrayHeapAllocator>
struct NVFlex_CreatureTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_CreatureTemplatePtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140260de0

// @f4 0x140260e10
// BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>::~BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140260e20 {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_DebrisTemplatePtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140260e20

// @f4 0x140260e50
// BSTArray<NVFlex::ExplosionTemplate *,BSTArrayHeapAllocator>::~BSTArray<NVFlex::ExplosionTemplate *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140260e60 {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_ExplosionTemplatePtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140260e60

// @f4 0x140260e90
// BSTArray<BSTriShape *,BSTArrayHeapAllocator>::~BSTArray<BSTriShape *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140260ea0 {
struct BSTriShape;  // BSTriShape
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTriShapePtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140260ea0

// @f4 0x140260ed0
// BSTArray<BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::~BSTArray<BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140260ee0 {
// One BSTArray as laid out in memory: the heap block, then the element count.
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys an array whose elements are themselves arrays.
void BSTArray_dtor_5(ArrayStorage* array)
{
    ArrayStorage* items = static_cast<ArrayStorage*>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            ArrayStorage* item = &items[i];
            if (item->allocator.data) {
                item->allocator.Deallocate();
                item->base.size = 0;
            }
            BSTArrayBase_dtor(&item->base);
            BSTArrayHeapAllocator_dtor(&item->allocator);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace f4m_140260ee0

// @f4 0x140260f70
// std::basic_filebuf<char,std::char_traits<char> >::~basic_filebuf<char,std::char_traits<char> >   fstream:151
namespace f4m_140260f80 {
extern "C" {
    extern uint8_t DAT_142c67398;
    extern char* (*DAT_142c17608)(void* obj);
    extern void (*DAT_142c17628)(void* obj, char* first, char* second, char* third);
    extern void (*DAT_142c175e8)(void* obj);
}

struct FileBuf_140260f80
{
    void* vptr;                 
    void* unk08;                
    void* unk10;                
    void* unk18;                
    void* unk20;                
    void* unk28;                
    void* unk30;                
    void* unk38;                
    void* unk40;                
    void* unk48;                
    void* unk50;                
    void* unk58;                
    void* unk60;                
    char* getStart;             
    char* getEnd;               
    void* unk78;                
    char unk80;                 
    char unk81;                 
    char unk82;                 
    char unk83;                 
    char unk84;                 
    char unk85;                 
    char unk86;                 
    char unk87;                 
    bool flag88;                
    uint8_t unk89;              
    uint8_t unk8a;              
    uint8_t unk8b;              
    uint8_t unk8c;              
    uint8_t unk8d;              
    uint8_t unk8e;              
    uint8_t unk8f;              
    void* field90;              
};

void std_basic_filebuf_close(void* obj);

void std_basic_filebuf_dtor(FileBuf_140260f80* obj)
{
    bool hasField = obj->field90 != 0;
    obj->vptr = &DAT_142c67398;
    if (hasField)
    {
        char* current = DAT_142c17608(obj);
        if (current == &obj->unk80)
        {
            DAT_142c17628(obj, obj->getStart, obj->getEnd, obj->getEnd);
        }
    }
    if (obj->flag88)
    {
        std_basic_filebuf_close(obj);
    }
    DAT_142c175e8(obj);
}
}   // namespace f4m_140260f80

// @f4 0x140260fe0
// std::basic_ofstream<char,std::char_traits<char> >::~basic_ofstream<char,std::char_traits<char> >   fstream:1080
namespace f4m_140260ff0 {
typedef __int64 (*Callback)(__int64, __int64, int);
typedef void (*Callback2)(__int64, __int64, __int64, __int64);
typedef void (*Callback3)(__int64);
extern __int64 DAT_142c175e8;
extern __int64 DAT_142c17608;
extern __int64 DAT_142c17628;
extern __int64 DAT_142c17680;
extern unsigned char DAT_142c67398[];
extern unsigned char DAT_142c67418[];
void std_basic_filebuf_close(__int64);

void std_basic_ofstream_dtor(__int64 obj)
{
    __int64 value2;
    __int64 ptr = *(__int64*)((char*)obj - 0xa8);
    __int64 ptr2 = obj + -160;
    *(__int64*)((char*)(__int64)*(int*)((char*)ptr + 4) + obj - 168) = (__int64)DAT_142c67418;
    __int64 ptr3 = *(int*)((char*)*(__int64*)((char*)obj - 0xa8) + 4);
    unsigned int value = (unsigned int)ptr3 + -168;
    *(int*)((char*)ptr3 + obj - 172) = value;
    *(__int64*)ptr2 = (__int64)DAT_142c67398;
    if (*(__int64*)((char*)ptr2 + 0x90) != 0) {
        if (((Callback)DAT_142c17608)(ptr2, ptr3, (int)value) == ptr2 + 128) {
            value2 = *(__int64*)((char*)ptr2 + 0x70);
            ((Callback2)DAT_142c17628)(ptr2, *(__int64*)((char*)ptr2 + 0x68), value2, value2);
        }
    }
    if (*(unsigned char*)((char*)ptr2 + 0x88) != 0) {
        std_basic_filebuf_close(ptr2);
    }
    ((Callback3)DAT_142c175e8)(ptr2);
    ((Callback3)DAT_142c17680)(obj + -152);
}
}   // namespace f4m_140260ff0

// @f4 0x1402610a0
// NVFlex::CollectMeshes::~CollectMeshes
namespace f4m_1402610b0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void NVFlex_CollectMeshes_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1402610b0

// @f4 0x140261100
// std::basic_ostream<char,std::char_traits<char> >::_Sentry_base::~_Sentry_base   ostream:109
namespace f4m_140261110 {
namespace std
{
    template<class Char>
    struct char_traits;

    template<class Char, class Traits>
    class basic_streambuf
    {
    public:
        virtual ~basic_streambuf();
        virtual void _Lock();
        virtual void _Unlock();
    };

    template<class Char, class Traits>
    class basic_ios
    {
    public:
        __declspec(dllimport) basic_streambuf<Char, Traits>* rdbuf() const;
    };

    template<class Char, class Traits>
    class basic_ostream : virtual public basic_ios<Char, Traits> {};
}

typedef std::basic_ostream<char, std::char_traits<char> > OutputStream;

struct StreamBufferLock
{
    OutputStream* stream;

    void basic_ostream_Sentry_base_dtor();
};

void StreamBufferLock::basic_ostream_Sentry_base_dtor()
{
    if (stream->rdbuf())
        stream->rdbuf()->_Unlock();
}
}   // namespace f4m_140261110

// @f4 0x140261160
// std::locale::~locale   xlocale:421
namespace f4m_140261170 {
struct ObjectB;

struct ObjectA
{
    virtual void unknown000();
    virtual void unknown008();
    virtual ObjectB* unknown010();
};

struct ObjectB
{
    virtual void unknown000(int value);
};

void std_locale_dtor(ObjectA** objectPtr)
{
    ObjectA* object = *objectPtr;
    if (object != NULL)
    {
        ObjectB* result = object->unknown010();
        if (result != NULL)
            result->unknown000(1);
    }
}
}   // namespace f4m_140261170

// @f4 0x140261190
// std::basic_ostream<char,std::char_traits<char> >::sentry::~sentry   ostream:133
namespace f4m_1402611a0 {
struct BasicOstreamVtable
{
    uint8_t pad00[4];
    int32_t offset04;
};

struct BasicOstream
{
    BasicOstreamVtable* vtable;
};

struct BasicStreambuf;
struct BasicStreambufVtable
{
    uint8_t pad00[0x10];
    void (*Unknown10)(BasicStreambuf*);
};

struct BasicStreambuf
{
    BasicStreambufVtable* vtable;
};

extern "C" __declspec(dllimport) void FUN_142c17690(void* stream);
extern "C" __declspec(dllimport) BasicStreambuf* FUN_142c17668(const void* ios);

// src: PC_PDB_2019 0x1402611a0
void basic_ostream_sentry_dtor(void* self)
{
    FUN_142c17690(*(void**)self);
    BasicOstreamVtable* vtable = (*(BasicOstream**)self)->vtable;
    BasicOstream* ios = (BasicOstream*)((uint8_t*)(*(BasicOstream**)self) + vtable->offset04);
    BasicStreambuf* streambuf = FUN_142c17668(ios);
    if (streambuf)
    {
        vtable = (*(BasicOstream**)self)->vtable;
        ios = (BasicOstream*)((uint8_t*)(*(BasicOstream**)self) + vtable->offset04);
        streambuf = FUN_142c17668(ios);
        BasicStreambufVtable* streambufVtable = streambuf->vtable;
        streambufVtable->Unknown10(streambuf);
    }
}
}   // namespace f4m_1402611a0

// @f4 0x1402612f0
// NVFlex::CollectMeshes::operator()   debris.cpp:145
namespace f4m_140261300 {
class Source_140261300
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void* Clone();      // 0x50
};

class PointerArray_140261300 : public BSTArrayHeapAllocator
{
public:
    uint32_t NVFlex_CollectMeshes_op_call(Source_140261300* source);

    BSTArrayBase base;      // 0x10
    void** items() { return (void**)data; }
};

uint32_t PointerArray_140261300::NVFlex_CollectMeshes_op_call(Source_140261300* source)
{
    void* clone = source->Clone();
    if (clone)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t capacity = this->capacity;
        uint32_t index = base.AddUninitialized(functor, capacity, 8);
        if (index != 0xffffffff)
        {
            void** item = items() + index;
            if (item)
                *item = clone;
        }
    }
    return 0;
}
}   // namespace f4m_140261300

// @f4 0x140261370
// std::basic_ofstream<char,std::char_traits<char> >::`vbase destructor'
namespace f4m_140261380 {
// The stream base this object embeds at +0xa8.  src: CRT (iostream)
namespace std {

template<class _Elem>
struct char_traits;

class ios_base {
};

template<class _Elem, class _Traits>
class basic_ios : public ios_base {
public:
    __declspec(dllimport) virtual ~basic_ios();
};

}

// The object being torn down; its stream base lives at +0xa8.
struct Self
{
    unsigned char padA8[0xa8];
    std::basic_ios<char, std::char_traits<char> > ios;   // 0xa8
};

extern "C" void std_basic_ofstream_dtor(void* sub);

// Tears down the embedded stream base.
extern "C" void std_basic_ofstream_vbase_destructor(Self* self)
{
    std_basic_ofstream_dtor(&self->ios);
    self->ios.std::basic_ios<char, std::char_traits<char> >::~basic_ios();
}
}   // namespace f4m_140261380

// @f4 0x140261394
// ??_E?$basic_ofstream@DU?$char_traits@D@std@@@std@@$4PPPPPPPM@A@EAAPEAXI@Z
namespace f4m_1402613a4 {
void std_basic_ofstream_scalar_deleting_destructor(void* p);

void FUN_140261394(void* p)
{
    int offset = *(int*)((uint8_t*)p - 4);
    std_basic_ofstream_scalar_deleting_destructor((uint8_t*)p - offset);
}
}   // namespace f4m_1402613a4

// @f4 0x1402613a0
// BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1402613b0 {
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
}   // namespace f4m_1402613b0

// @f4 0x140261420
// std::basic_filebuf<char,std::char_traits<char> >::`scalar deleting destructor'
namespace f4m_140261430 {
// src: PC_PDB_2019 0x140261430
// std::basic_filebuf<char,std::char_traits<char> >::`scalar deleting destructor'

extern "C" {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void* const PTR_142c17608;  // __imp_?eback@?$basic_streambuf@...@std@@IEBAPEADXZ
extern void* const PTR_142c17628;  // __imp_?setg@?$basic_streambuf@...@std@@IEAAXPEAD00@Z
extern void* const PTR_142c175e8;  // __imp_??1?$basic_streambuf@...@std@@UEAA@XZ
}

void std_basic_filebuf_close(void* self);                      // std::basic_filebuf<...>::close
void MemoryManager_UpdateInitState(char* mgr, unsigned int* state);  // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(char* mgr, void* p, bool align);  // MemoryManager::Deallocate

extern "C" char DAT_142c67398[];  // ??_7?$basic_filebuf@DU?$char_traits@D@std@@@std@@6B@

struct BasicFilebuf
{
    void* vftable;     // 0x00
    char pad1[0x60];   // 0x08..0x67
    char* _Set_eback;  // 0x68
    char* _Set_egptr;  // 0x70
    char pad2[0x10];   // 0x78..0x87
    bool _Closef;      // 0x88
    char pad3[7];      // 0x89..0x8f
    void* _Myfile;     // 0x90
    ~BasicFilebuf() {}
    void operator delete(void* p)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, p, false);
    }
};

void* std_basic_filebuf_scalar_deleting_destructor(void* p, unsigned int flags)
{
    BasicFilebuf* self = (BasicFilebuf*)p;
    self->vftable = DAT_142c67398;
    if (self->_Myfile != 0)
    {
        char* eback = ((char* (__stdcall*)(void*))PTR_142c17608)(self);
        if (eback == (char*)self + 0x80)
            ((void (__stdcall*)(void*, char*, char*, char*))PTR_142c17628)(self, self->_Set_eback, self->_Set_egptr, self->_Set_egptr);
    }
    if (self->_Closef)
        std_basic_filebuf_close(self);
    ((void (__stdcall*)(void*))PTR_142c175e8)(self);
    if (flags & 1)
        delete self;
    return p;
}
}   // namespace f4m_140261430

// @f4 0x1402614d0
// std::basic_ofstream<char,std::char_traits<char> >::`scalar deleting destructor'
namespace f4m_1402614e0 {
// src: PC_PDB_2019 0x1402614e0
// std::basic_ofstream<char,std::char_traits<char> >::`scalar deleting destructor'

extern "C" {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void std_basic_ofstream_dtor(void*);
// __imp_??1?$basic_ios@DU?$char_traits@D@std@@@std@@UEAA@XZ at 0x142c17650
extern void* const PTR_142c17650;
}
void MemoryManager_UpdateInitState(char*, int*);

typedef struct {
    void Deallocate(void*, bool);
} MemoryManager;

void* __stdcall std_basic_ofstream_scalar_deleting_destructor(void* self, unsigned int flags)
{
    char* base = (char*)self - 0xa8;
    std_basic_ofstream_dtor(base + 0xa8);
    ((void (__stdcall*)(void*))PTR_142c17650)(base + 0xa8);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(base, false);
    }
    return base;
}
}   // namespace f4m_1402614e0

// @f4 0x140261550
// std::_Generic_error_category::`scalar deleting destructor'
namespace f4m_140261560 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c67040;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Generic_error_category_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c67040;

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
}   // namespace f4m_140261560

// @f4 0x1402615a0
// std::_Iostream_error_category::`scalar deleting destructor'
namespace f4m_1402615b0 {
struct MemoryManager;

struct ErrorCategory
{
    const void* const* vtable;
};

extern const void* const DAT_142c67040[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ErrorCategory* std_Iostream_error_category_scalar_deleting_destructor(ErrorCategory* category, uint32_t deletionFlags)
{
    category->vtable = DAT_142c67040;
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, category, false);
    }
    return category;
}
}   // namespace f4m_1402615b0

// @f4 0x1402615f0
// std::error_category::`scalar deleting destructor'
namespace f4m_140261600 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c67040;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_error_category_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c67040;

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
}   // namespace f4m_140261600

// @f4 0x140261640
// BSTArray<NVFlex::CreatureTemplate *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140261650 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140261650

// @f4 0x1402616a0
// BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402616b0 {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(NVFlex_DebrisTemplate* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NVFlex_DebrisTemplatePtrArray::BSTArray_Add_2(NVFlex_DebrisTemplate* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NVFlex_DebrisTemplate*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NVFlex_DebrisTemplate**>(data)[index]) NVFlex_DebrisTemplate*(item);
    }
    return index;
}
}   // namespace f4m_1402616b0

// @f4 0x140261700
// BSTArray<NVFlex::ExplosionTemplate *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140261710 {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_3(NVFlex_ExplosionTemplate* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NVFlex_ExplosionTemplatePtrArray::BSTArray_Add_3(NVFlex_ExplosionTemplate* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NVFlex_ExplosionTemplate*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NVFlex_ExplosionTemplate**>(data)[index]) NVFlex_ExplosionTemplate*(item);
    }
    return index;
}
}   // namespace f4m_140261710

// @f4 0x140261760
// BSTArray<BSTriShape *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140261770 {
struct BSTriShape;  // BSTriShape

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_4(BSTriShape* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTriShapePtrArray::BSTArray_Add_4(BSTriShape* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTriShape*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTriShape**>(data)[index]) BSTriShape*(item);
    }
    return index;
}
}   // namespace f4m_140261770

// @f4 0x1402617c0
// BSTArray<BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_1402617d0 {
struct ArrayItem_1402617d0
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ItemContainer_1402617d0
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

struct Functor_1402617d0
{
    void** unk00;
    BSTArrayHeapAllocator* unk08;
};

extern void* DAT_142c4a948[4];
extern void* DAT_142c496c8[4];

void BSTArray_ctor_2(ArrayItem_1402617d0* item, void* source, uint64_t wordIndex);

uint32_t BSTArray_Add_5(ItemContainer_1402617d0* array, void* source)
{
    const uint32_t capacity = array->storage.capacity;
    Functor_1402617d0 functor;
    functor.unk00 = DAT_142c4a948;
    functor.unk08 = &array->storage;
    const uint32_t index = array->base.AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), capacity, 0x18);
    functor.unk00 = DAT_142c496c8;
    const uint64_t wordIndex = static_cast<uint64_t>(index) * 3;
    ArrayItem_1402617d0* item = reinterpret_cast<ArrayItem_1402617d0*>(static_cast<uint64_t*>(array->storage.data) + wordIndex);
    if (item)
        BSTArray_ctor_2(item, source, wordIndex);
    return index;
}
}   // namespace f4m_1402617d0

// @f4 0x140261840
// BSTArray<NiPoint3,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140261850 {
// NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(NiPoint3&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t NiPoint3Array::Add(NiPoint3&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPoint3));
    new (&static_cast<NiPoint3*>(data)[index]) NiPoint3(static_cast<NiPoint3&&>(item));
    return index;
}
}   // namespace f4m_140261850

// @f4 0x1402618b0
// BSTArray<NVFlex::CreatureTemplate *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402618c0 {
struct NVFlex_CreatureTemplate;  // NVFlex::CreatureTemplate

// BSTArray<NVFlex::CreatureTemplate*, BSTArrayHeapAllocator>
struct NVFlex_CreatureTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_CreatureTemplatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_CreatureTemplate*));
}
}   // namespace f4m_1402618c0

// @f4 0x1402618f0
// BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140261900 {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_DebrisTemplatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_DebrisTemplate*));
}
}   // namespace f4m_140261900

// @f4 0x140261930
// BSTArray<NVFlex::ExplosionTemplate *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140261940 {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_ExplosionTemplatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_ExplosionTemplate*));
}
}   // namespace f4m_140261940

// @f4 0x140261970
// BSTArray<BSTriShape *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140261980 {
struct BSTriShape;  // BSTriShape

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTriShapePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTriShape*));
}
}   // namespace f4m_140261980

// @f4 0x1402619b0
// BSTArray<BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402619c0 {
struct BSTArrayNVFlex_DebrisTemplateBSTArrayHeapAllocator;  // BSTArray<NVFlex::DebrisTemplate*,BSTArrayHeapAllocator>

// BSTArray<BSTArray<NVFlex::DebrisTemplate*,BSTArrayHeapAllocator>, BSTArrayHeapAllocator>
struct BSTArrayNVFlex_DebrisTemplateBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArrayNVFlex_DebrisTemplateBSTArrayHeapAllocatorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSTArray<NVFlex::DebrisTemplate*,BSTArrayHeapAllocator>) */);
}
}   // namespace f4m_1402619c0

// @f4 0x1402619f0
// BSTArray<NiPoint3,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140261a00 {
struct NiPoint3;  // NiPoint3

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(NiPoint3) */);
}
}   // namespace f4m_140261a00

// @f4 0x140261a30
// BSGeometry::CalculateVertexAttributeStreamExt   bsgeometry.h:184
namespace f4m_140261a40 {
// src: tests corresponding flags in two groups whose starting bits are 44 and 54.
int ArePairedFlagsEqual(uint64_t flags, unsigned int index)
{
    uint64_t mask = (uint64_t(1) << (44 + index)) |
                    (uint64_t(1) << (54 + index));
    uint64_t selected = flags & mask;
    return selected == mask || selected == 0;
}
}   // namespace f4m_140261a40

// @f4 0x140261a70
// BSTArray<NVFlex::CreatureTemplate *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140261a80 {
struct NVFlex_CreatureTemplate;  // NVFlex::CreatureTemplate

// BSTArray<NVFlex::CreatureTemplate*, BSTArrayHeapAllocator>
struct NVFlex_CreatureTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_CreatureTemplatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140261a80

// @f4 0x140261aa0
// BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140261ab0 {
struct NVFlex_DebrisTemplate;  // NVFlex::DebrisTemplate

// BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator>
struct NVFlex_DebrisTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_DebrisTemplatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140261ab0

// @f4 0x140261ad0
// BSTArray<NVFlex::ExplosionTemplate *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140261ae0 {
struct NVFlex_ExplosionTemplate;  // NVFlex::ExplosionTemplate

// BSTArray<NVFlex::ExplosionTemplate*, BSTArrayHeapAllocator>
struct NVFlex_ExplosionTemplatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_ExplosionTemplatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140261ae0

// @f4 0x140261b00
// BSTArray<BSTriShape *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140261b10 {
struct BSTriShape;  // BSTriShape

// BSTArray<BSTriShape*, BSTArrayHeapAllocator>
struct BSTriShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTriShapePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140261b10

// @f4 0x140261b30
// BSTArray<BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140261b40 {
// BSTArray element/allocator helpers arrive as placeholders until the template lands.
void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

// A dynamic array node: its allocator lives at offset 0 and the element count at 0x10.
struct ArrayNode {
    BSTArrayHeapAllocator alloc;
    uint32_t size;
};

// Clears the owned nodes, optionally releasing the outer node's own block.
void BSTArray_Clear(ArrayNode* self, bool freeSelf)
{
    ArrayNode* p = (ArrayNode*)self->alloc.data;
    if (p) {
        uint32_t n = self->size;
        if (n) {
            size_t i = n;
            do {
                if (p->alloc.data) {
                    p->alloc.Deallocate();
                    p->size = 0;
                }
                BSTArrayBase_dtor(&p->size);
                BSTArrayHeapAllocator_dtor(p);
                p = (ArrayNode*)((char*)p + sizeof(ArrayNode));
                --i;
            } while (i);
        }
        if (freeSelf)
            self->alloc.Deallocate();
        self->size = 0;
    }
}
}   // namespace f4m_140261b40

// @f4 0x140261bc0
// BSTArray<NVFlex::CreatureTemplate *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140261bd0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140261bd0

// @f4 0x140261bd0
// BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140261be0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_140261be0

// @f4 0x140261be0
// BSTArray<NVFlex::ExplosionTemplate *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140261bf0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140261bf0

// @f4 0x140261bf0
// BSTArray<BSTriShape *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140261c00 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_140261c00

// @f4 0x140261c00
// BSTArray<BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140261c10 {
namespace NVFlex { struct DebrisTemplate; }

extern void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

private:
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTArray<NVFlex::DebrisTemplate*, BSTArrayHeapAllocator> DebrisTemplates;

template <>
// src: PC_PDB_2019 0x140261c10
void BSTArray<DebrisTemplates, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    DebrisTemplates* next = static_cast<DebrisTemplates*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~DebrisTemplates();
}
}   // namespace f4m_140261c10

// @f4 0x140261c70
// BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140261c80 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_140261c80 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_140261c80::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 8);
}
}   // namespace f4m_140261c80

// @f4 0x140261cb0
// DirectX::PackedVector::XMConvertHalfToFloat   directxpackedvector.inl:29
namespace f4m_140261cc0 {
namespace DirectX { namespace PackedVector {
typedef uint16_t HALF;
float XMConvertHalfToFloat(HALF Value);
}}

// src: PC_PDB_2019 0x140261cc0
float DirectX::PackedVector::XMConvertHalfToFloat(HALF Value) {
    uint32_t Mantissa = (uint32_t)(Value & 0x03FF);
    uint32_t Exponent;
    if ((Value & 0x7C00) != 0) {
        Exponent = (uint32_t)((Value >> 10) & 0x1F);
    } else if (Mantissa != 0) {
        Exponent = 1;
        do {
            Exponent--;
            Mantissa <<= 1;
        } while ((Mantissa & 0x0400) == 0);
        Mantissa &= 0x03FF;
    } else {
        Exponent = (uint32_t)-112;
    }
    uint32_t Result = ((Value & 0x8000) << 16) | ((Exponent + 112) << 23) | (Mantissa << 13);
    return reinterpret_cast<float*>(&Result)[0];
}
}   // namespace f4m_140261cc0

// @f4 0x140261d20
// DirectX::XMLoadFloat4   directxmathconvert.inl:705
namespace f4m_140261d30 {
__m128 DirectX_XMLoadFloat4(const float* values)
{
    return _mm_loadu_ps(values);
}
}   // namespace f4m_140261d30

// @f4 0x140261d30
// DirectX::PackedVector::XMLoadHalf4   directxpackedvector.inl:703
namespace f4m_140261d40 {
float DirectX_PackedVector_XMConvertHalfToFloat(uint32_t);

__m128 DirectX_PackedVector_XMLoadHalf4(uint64_t arg1)
{
    __m128 vectorValue1;
    const uint16_t value91 = *reinterpret_cast<const uint16_t*>(arg1);
    const float callResult121 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value91));
    const uint16_t value171 = *reinterpret_cast<const uint16_t*>(arg1 + 0x2);
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1)) = callResult121;
    const float callResult271 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value171));
    const uint16_t value321 = *reinterpret_cast<const uint16_t*>(arg1 + 0x4);
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 4) = callResult271;
    const float callResult421 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value321));
    const uint16_t value471 = *reinterpret_cast<const uint16_t*>(arg1 + 0x6);
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 8) = callResult421;
    const float callResult571 = DirectX_PackedVector_XMConvertHalfToFloat(static_cast<uint32_t>(value471));
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 12) = callResult571;
    const __m128 value681 = _mm_load_ps(reinterpret_cast<const float*>(reinterpret_cast<uintptr_t>(&vectorValue1)));
    return value681;
}
}   // namespace f4m_140261d40

// @f4 0x140261da0
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::_Chassign   xstring:2174
namespace f4m_140261db0 {
namespace std
{
    struct char_traits_char;
    template<class _Ty>
    struct allocator;
}

namespace std
{
    template<class _Elem, class _Traits, class _Alloc>
    class basic_string
    {
    public:
        void _Chassign(unsigned __int64 _Off, unsigned __int64 _Count, char _Ch);
    };
}

extern "C" void* memset(void*, int, size_t);

// src: PC_PDB_2019 0x140261db0
void std::basic_string<char, std::char_traits_char, std::allocator<char> >::_Chassign(unsigned __int64 _Off, unsigned __int64 _Count, char _Ch)
{
    unsigned __int64 off = _Off;
    if (_Count == 1)
    {
        char* data = reinterpret_cast<char*>(this);
        if (*reinterpret_cast<unsigned __int64*>(reinterpret_cast<uint8_t*>(this) + 0x18) >= 0x10)
            data = *reinterpret_cast<char**>(this);
        data[off] = _Ch;
        return;
    }

    char* data = reinterpret_cast<char*>(this);
    if (*reinterpret_cast<unsigned __int64*>(reinterpret_cast<uint8_t*>(this) + 0x18) >= 0x10)
        data = *reinterpret_cast<char**>(this);
    memset(data + off, static_cast<int>(static_cast<signed char>(_Ch)), static_cast<size_t>(_Count));
}
}   // namespace f4m_140261db0

// @f4 0x140261dd0
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::_Copy   xstring:2182
namespace f4m_140261de0 {
#define _HAS_EXCEPTIONS 0

inline void* __cdecl operator new(size_t size) _THROW1(std::bad_alloc)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void __cdecl operator delete(void* memory) _THROW0()
{
    MemoryManager::Instance().Deallocate(memory, false);
}

// src: PC_PDB_2019 0x140261de0
template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
}   // namespace f4m_140261de0

// @f4 0x140262160
// std::locale::_Getfacet   xlocale:449
namespace f4m_140262170 {
// std::locale::_Getfacet, emitted out of line by taking its address; the body
// is the <locale> header's.  src: PC_PDB_2019 0x140262170
inline const std::locale::facet* Get(const std::locale& loc, size_t id)
{
    return loc._Getfacet(id);
}

const std::locale::facet* (*g_pGet)(const std::locale&, size_t) = &Get;
}   // namespace f4m_140262170

// @f4 0x1402621c0
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::_Grow   xstring:2223
namespace f4m_1402621d0 {
// src: PC_PDB_2019 0x1402621d0
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::_Grow(unsigned __int64, bool)

typedef unsigned __int64 size_type;

typedef struct {
    union {
        char _Buf[0x10];
        char* _Ptr;
    } _Bx;                  // +0x00
    size_type _Mysize;      // +0x10
    size_type _Myres;       // +0x18
} MyString;

namespace std { void __declspec(dllimport) _Xlength_error(char const*); }

extern "C" {
    void std_basic_string_Tidy(MyString*, bool, size_type);       // _Tidy
    void std_basic_string_Copy(MyString*, size_type, size_type);  // _Copy
}

// src: PC_PDB_2019 0x1402621d0
bool _Grow(MyString* this_, size_type _Newsize, bool _Trim)
{
    if (_Newsize > (size_type)-2) {
        std::_Xlength_error("string too long");
        __assume(0);
    }
    size_type _Oldres = this_->_Myres;
    size_type zero = 0;
    if (_Oldres < _Newsize) {
        std_basic_string_Copy(this_, _Newsize, this_->_Mysize);
    } else if (_Trim && _Newsize < 0x10) {
        size_type n = _Newsize < this_->_Mysize ? _Newsize : this_->_Mysize;
        std_basic_string_Tidy(this_, true, n);
    } else if (_Newsize == 0) {
        this_->_Mysize = zero;
        char* p = _Oldres >= 0x10 ? this_->_Bx._Ptr : this_->_Bx._Buf;
        *p = (char)zero;
    }
    return 0 < _Newsize;
}
}   // namespace f4m_1402621d0

// @f4 0x140262260
// std::basic_filebuf<char,std::char_traits<char> >::_Init   fstream:602
namespace f4m_140262270 {
// src: PC_PDB_2019 0x140262270 (declaration types; members are read and written at byte offsets)

extern uint32_t DAT_1458e1150;
extern uint8_t* DAT_142c17648;

void std_basic_filebuf_Init(uint8_t* self, uint8_t* a1, int32_t a2)
{
    uint8_t* v0;
    uint32_t t0;
    *(uint8_t*)(self + 0x81) = (uint8_t)0x0;
    *(uint8_t*)(self + 0x88) = (uint8_t)((uint32_t)a2 == 1);
    ((void (*)())DAT_142c17648)();
    if (((uint64_t)a1 != (uint64_t)0)) {
        *(uint64_t*)(self + 0x38) = (uint64_t)a1;
        *(uint64_t*)(self + 0x40) = (uint64_t)a1;
        *(uint64_t*)(self + 0x18) = (uint64_t)(a1 + 0x10);
        *(uint64_t*)(self + 0x20) = (uint64_t)(a1 + 0x10);
        *(uint64_t*)(self + 0x50) = (uint64_t)(a1 + 0x8);
        *(uint64_t*)(self + 0x58) = (uint64_t)(a1 + 0x8);
        v0 = a1;
    } else {
        v0 = 0;
    }
    *(uint64_t*)(self + 0x90) = (uint64_t)v0;
    t0 = DAT_1458e1150;
    *(uint64_t*)(self + 0x78) = (uint64_t)0;
    *(uint32_t*)(self + 0x84) = t0;
}
}   // namespace f4m_140262270

// @f4 0x1402622e0
// std::basic_filebuf<char,std::char_traits<char> >::_Initcvt   fstream:675
namespace f4m_1402622f0 {
namespace std {
template <class C> struct char_traits;
template <class C, class T> struct basic_streambuf {
protected:
    __declspec(dllimport) void _Init();
};
struct codecvt_base {
    __declspec(dllimport) bool always_noconv() const;
};
}

typedef std::basic_streambuf<char, std::char_traits<char> > mysb_t;
typedef std::codecvt_base cvt_t;

struct FBX : mysb_t {
    void DoInit() { _Init(); }
};

// std::basic_filebuf<char>::_Initcvt  // src: PDB 1.10.155
void std_basic_filebuf_Initcvt(FBX* pthis, const cvt_t* pcvt)
{
    if (pcvt->always_noconv())
        *(const cvt_t**)((char*)pthis + 0x78) = 0;
    else {
        *(const cvt_t**)((char*)pthis + 0x78) = pcvt;
        pthis->DoInit();
    }
}
}   // namespace f4m_1402622f0

// @f4 0x140262370
// std::basic_filebuf<char,std::char_traits<char> >::_Lock   fstream:355
namespace f4m_140262380 {
struct FileHolder_140262380
{
    uint8_t unk00[0x90];
    FILE* file;
};

void std_basic_filebuf_Lock(FileHolder_140262380* holder)
{
    FILE* file = holder->file;
    if (file != 0)
        _lock_file(file);
}
}   // namespace f4m_140262380

// @f4 0x140262390
// std::_String_val<std::_Simple_types<char> >::_Myptr   xstring:521
namespace f4m_1402623a0 {
uint64_t std_String_val_Myptr(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value1 < 16)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        return value2;
    }
    return arg1;
}
}   // namespace f4m_1402623a0

// @f4 0x1402623a0
// std::basic_filebuf<char,std::char_traits<char> >::_Reset_back   fstream:687
namespace f4m_1402623b0 {
// The CRT stream base.  src: CRT (iostream)
namespace std {

template<class _Elem>
struct char_traits;

template<class _Elem, class _Traits>
class basic_streambuf {
protected:
    __declspec(dllimport) _Elem* eback() const;
    __declspec(dllimport) void setg(_Elem*, _Elem*, _Elem*);
};

}

// The buffer that owns the read area.  src: reasoned name
struct StreamBuffer : std::basic_streambuf<char, std::char_traits<char> > {
    uint8_t m_pad000[0x68];
    char* m_pField68;         // +0x68
    char* m_pField70;         // +0x70
    uint8_t m_pad078[0x08];
    char m_buffer[0x100];     // +0x80

    void std_basic_filebuf_Reset_back();
};

// Resets the read area when it has been fully consumed.  src: reasoned name
void StreamBuffer::std_basic_filebuf_Reset_back()
{
    if (eback() == m_buffer)
        setg(m_pField68, m_pField70, m_pField70);
}
}   // namespace f4m_1402623b0

// @f4 0x1402623e0
// std::basic_filebuf<char,std::char_traits<char> >::_Set_back   fstream:693
namespace f4m_1402623f0 {
namespace std
{
    template<class Char> struct char_traits;
    class locale;

    template<class Char, class Traits>
    class basic_streambuf
    {
        const void* dispatch;
        Char* readBegin;
        Char* writeBegin;
        Char** readBeginSlot;
        Char** writeBeginSlot;
        Char* readCursor;
        Char* writeCursor;
        Char** readCursorSlot;
        Char** writeCursorSlot;
        int readCount;
        int writeCount;
        int* readCountSlot;
        int* writeCountSlot;
        locale* imbuedLocale;

    protected:
        __declspec(dllimport) Char* eback() const;
        __declspec(dllimport) Char* egptr() const;
        __declspec(dllimport) void setg(Char* begin, Char* cursor, Char* end);
    };
}

class FilePutbackBuffer : public std::basic_streambuf<char, std::char_traits<char> >
{
    char* savedBegin;
    char* savedEnd;
    const void* conversion;
    char putback;

public:
    void std_basic_filebuf_Set_back();
};

void FilePutbackBuffer::std_basic_filebuf_Set_back()
{
    if (eback() != &putback)
    {
        savedBegin = eback();
        savedEnd = egptr();
    }
    setg(&putback, &putback, &putback + 1);
}
}   // namespace f4m_1402623f0

// @f4 0x140262440
// std::basic_filebuf<char,std::char_traits<char> >::_Unlock   fstream:361
namespace f4m_140262450 {
struct Object
{
    uint8_t unknown000[0x90];
    FILE* file;
};

void std_basic_filebuf_Unlock(Object* object)
{
    FILE* file = object->file;
    if (file != nullptr)
        _unlock_file(file);
}
}   // namespace f4m_140262450

// @f4 0x140262460
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::_Xlen   xstring:2270
namespace f4m_140262470 {
// src: the executable passes "string too long" to the Visual C++ runtime.
void ReportStringLengthError()
{
    std::_Xlength_error("string too long");
}
}   // namespace f4m_140262470

// @f4 0x140262480
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::_Xran   xstring:2275
namespace f4m_140262490 {
// src: the executable passes "invalid string position" to the Visual C++ runtime.
void ReportInvalidStringPosition()
{
    std::_Xout_of_range("invalid string position");
}
}   // namespace f4m_140262490

// @f4 0x1402624a0
// std::_Wrap_alloc<std::allocator<char> >::allocate   xmemory0:875
namespace f4m_1402624b0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();

    template <class T>
    struct allocator
    {
    };

    template <class Allocator>
    struct _Wrap_alloc;

    template <>
    struct _Wrap_alloc<allocator<char> > : allocator<char>
    {
        char* allocate(size_t _Count);
    };
}

// src: PC_PDB_2019 0x1402624b0
char* std::_Wrap_alloc<std::allocator<char> >::allocate(size_t _Count)
{
    char* result = 0;
    if (_Count != 0)
    {
        if (_Count <= (size_t)-1)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            result = (char*)MemoryManager_Allocate(&DAT_1438cc980, _Count, 0, false);
        }
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace f4m_1402624b0

// @f4 0x140262500
// std::allocator<char>::allocate   xmemory0:590
namespace f4m_140262510 {
extern "C" void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned int flags, bool clear);
extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

namespace std {
    __declspec(noreturn) void __declspec(dllimport) _Xbad_alloc(void);

    template <class T>
    class allocator {
    public:
        T* allocate(unsigned __int64 count);
    };
}

// src: PC_PDB_2019 0x140262510
char* std::allocator<char>::allocate(unsigned __int64 _Count)
{
    char* block = 0;
    if (_Count != 0) {
        if (_Count <= (unsigned __int64)-1) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            block = static_cast<char*>(MemoryManager_Allocate(DAT_1438cc980, _Count, 0, false));
        }
        if (block == 0)
            std::_Xbad_alloc();
    }
    return block;
}
}   // namespace f4m_140262510

// @f4 0x140262560
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::append   xstring:1066
namespace f4m_140262570 {
// A narrow string with a 16-byte inline buffer: the heap pointer and the buffer share the first 16 bytes.
struct String140262570 {
    enum { BUFFER_SIZE = 16 };

    union {
        char buffer[BUFFER_SIZE];
        char* pointer;
    } storage;
    size_t length;
    size_t reserved;

    char* Data() { return BUFFER_SIZE <= reserved ? storage.pointer : storage.buffer; }

    // Terminates the string at the given length.
    void SetEnd(size_t newLength)
    {
        length = newLength;
        Data()[newLength] = 0;
    }

    void std_basic_string_Copy(size_t newLength, size_t oldLength);
    String140262570& Append(size_t count, char ch);
};

// Appends count copies of ch.  src: reasoned name (the same steps as std::string::append(count, ch))
String140262570& String140262570::Append(size_t count, char ch)
{
    if ((size_t)-1 - length <= count)
        std::_Xlength_error("string too long");
    if (0 < count) {
        size_t newLength = length + count;
        if ((size_t)-2 < newLength)
            std::_Xlength_error("string too long");
        if (reserved < newLength)
            std_basic_string_Copy(newLength, length);
        else if (newLength == 0)
            SetEnd(0);
        if (0 < newLength) {
            size_t end = length;
            if (count == 1)
                Data()[end] = ch;
            else
                memset(Data() + end, ch, count);
            SetEnd(newLength);
        }
    }
    return *this;
}
}   // namespace f4m_140262570

// @f4 0x1402628f0
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::assign   xstring:1148
namespace f4m_140262900 {
struct SmallString
{
    union
    {
        char buffer[16];
        char* allocation;
    };
    size_t length;
    size_t capacity;

    char* Data()
    {
        return sizeof(buffer) <= capacity ? std::addressof(*allocation) : buffer;
    }

    void EndAt(size_t count)
    {
        length = count;
        char* destination;
        if (capacity >= sizeof(buffer))
        {
            destination = allocation;
        }
        else
        {
            destination = buffer;
        }
        destination[count] = char();
    }

    void Fill(size_t offset, size_t count, char value)
    {
        if (count == 1)
        {
            std::char_traits<char>::assign(*(Data() + offset), value);
        }
        else
        {
            char* destination;
            if (capacity >= sizeof(buffer))
            {
                destination = allocation;
            }
            else
            {
                destination = buffer;
            }
            std::char_traits<char>::assign(destination + offset, count, value);
        }
    }

    bool Grow(size_t count);
};

void std_basic_string_Copy(SmallString* string, size_t requestedCapacity, size_t oldLength);

__forceinline bool SmallString::Grow(size_t count)
{
    if (count > SIZE_MAX - 1)
    {
        std::_Xlength_error("string too long");
    }
    if (capacity < count)
    {
        std_basic_string_Copy(this, count, length);
    }
    else if (count == 0)
    {
        std::char_traits<char>::assign(Data()[length = count], char());
    }
    return 0 < count;
}

SmallString* std_basic_string_assign_2(SmallString* string, size_t count, char value)
{
    if (count == SIZE_MAX)
    {
        std::_Xlength_error("string too long");
    }
    if (string->Grow(count))
    {
        string->Fill(0, count, value);
        string->EndAt(count);
    }
    return string;
}
}   // namespace f4m_140262900

// @f4 0x1402629f0
// std::char_traits<char>::assign   iosfwd:558
namespace f4m_140262a00 {
// src: fills count characters with one value and returns the destination.
char* AssignRepeatedCharacter(char* destination, size_t count, char value)
{
    return std::char_traits<char>::assign(destination, count, value);
}
}   // namespace f4m_140262a00

// @f4 0x140262a80
// std::basic_filebuf<char,std::char_traits<char> >::close   fstream:339
namespace f4m_140262a90 {
extern int DAT_1458e1150;

// Stand-in for the standard file stream buffer (closes the C stream).
class FileBuffer : public std::basic_streambuf<char> {
public:
    bool std_basic_filebuf_Endwrite();
    FileBuffer* std_basic_filebuf_close();

    void* unk68;
    void* unk70;
    void* converter;
    char putBackChar;
    bool wroteSome;
    int state;
    bool closeFile;
    FILE* file;
};

FileBuffer* FileBuffer::std_basic_filebuf_close()
{
    FileBuffer* result = this;
    if (file == 0)
        result = 0;
    else {
        if (!std_basic_filebuf_Endwrite())
            result = 0;
        if (fclose(file) != 0)
            result = 0;
    }
    closeFile = false;
    wroteSome = false;
    _Init();
    file = 0;
    state = DAT_1458e1150;
    converter = 0;
    return result;
}
}   // namespace f4m_140262a90

// @f4 0x140262b10
// std::error_category::default_error_condition   system_error:401
namespace f4m_140262b20 {
struct ErrorCategory : std::error_category
{
    std::error_condition std_error_category_default_error_condition(int value) const;
};

std::error_condition ErrorCategory::std_error_category_default_error_condition(int value) const
{
    return std::error_condition(value, *this);
}
}   // namespace f4m_140262b20

// @f4 0x140262b20
// BSTArray<NVFlex::DebrisTemplate *,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_140262b30 {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* BSTArray_end(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace f4m_140262b30

// @f4 0x140262b50
// std::char_traits<char>::eof   iosfwd:604
namespace f4m_140262b60 {
int std_char_traits_eof()
{
    return -1;
}
}   // namespace f4m_140262b60

// @f4 0x140262b60
// std::char_traits<char>::eq_int_type   iosfwd:593
namespace f4m_140262b70 {
// Compares the 32-bit values the two pointers refer to.
bool std_char_traits_eq_int_type(const int *first, const int *second)
{
    return *first == *second;
}
}   // namespace f4m_140262b70

// @f4 0x140262b70
// std::error_category::equivalent   system_error:415
namespace f4m_140262b80 {
// A lookup key: an owning object and an id.
struct QueryKey {
    uint32_t id;
    const void* owner;
};

// Tells whether the key belongs to `owner` and carries `id`.
bool std_error_category_equivalent(const void* owner, const QueryKey* key, uint32_t id)
{
    return owner == key->owner && key->id == id;
}
}   // namespace f4m_140262b80

// @f4 0x140262b90
// std::error_category::equivalent   system_error:408
namespace f4m_140262ba0 {
// src: RTTI and the VC2012 error_category::equivalent overload for error_condition.
bool std_error_category_equivalent_2(const std::error_category& category, int value, const std::error_condition& condition)
{
    return category.std::error_category::equivalent(value, condition);
}
}   // namespace f4m_140262ba0

// @f4 0x140262ca0
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::erase   xstring:1309
namespace f4m_140262cb0 {
// src: the bounds check, trailing null and returned string identify the suffix erase overload.
std::string& EraseStringSuffix(std::string& text, std::string::size_type position)
{
    return text.erase(position);
}
}   // namespace f4m_140262cb0

// @f4 0x140262ce0
// std::basic_filebuf<char,std::char_traits<char> >::imbue   fstream:597
namespace f4m_140262cf0 {
std::codecvt_base* std_use_facet(const std::locale& locale);

struct StreamBufferLayout {
    uint8_t unknown000[0x78];
    std::codecvt_base* facet;
};

struct InitAccess : std::basic_streambuf<char> {
    using std::basic_streambuf<char>::_Init;
};

void std_basic_filebuf_imbue(StreamBufferLayout* object, const std::locale& locale)
{
    std::codecvt_base* facet = std_use_facet(locale);
    if (facet->always_noconv())
        object->facet = 0;
    else {
        object->facet = facet;
        ((InitAccess*)object)->_Init();
    }
}
}   // namespace f4m_140262cf0

// @f4 0x140262d90
// std::_Generic_error_category::message   system_error:590
namespace f4m_140262da0 {
namespace std { __declspec(dllimport) const char* __cdecl _Syserror_map(int); }

struct StrRep_140262da0 {
    union { char buf[16]; char* ptr; };
    uint64_t size;
    uint64_t cap;
};

void std_basic_string_assign(void* self, const char* s, uint64_t n);

struct _Generic_error_category_140262da0 {
    virtual void v0();
    virtual void v1();
    StrRep_140262da0* message(StrRep_140262da0* out, int err);
};

StrRep_140262da0* _Generic_error_category_140262da0::message(StrRep_140262da0* out, int err)
{
    const char* s = std::_Syserror_map(err);
    if (!s) s = "unknown error";
    out->cap = 15;
    out->size = 0;
    out->buf[0] = 0;
    uint64_t n;
    if (!*s) n = 0; else n = strlen(s);
    std_basic_string_assign(out, s, n);
    return out;
}
}   // namespace f4m_140262da0

// @f4 0x140262e90
// std::_Generic_error_category::name   system_error:585
namespace f4m_140262ea0 {
namespace std { class error_category; }

// src: MSVC generic error category RTTI, name virtual slot and returned literal.
const char* GetGenericErrorCategoryName(const std::error_category*)
{
    return "generic";
}
}   // namespace f4m_140262ea0

// @f4 0x140262ea0
// std::_Iostream_error_category::name   system_error:606
namespace f4m_140262eb0 {
namespace std { class error_category; }

// src: MSVC iostream error category RTTI, name virtual slot and returned literal.
const char* GetIostreamErrorCategoryName(const std::error_category*)
{
    return "iostream";
}
}   // namespace f4m_140262eb0

// @f4 0x140262eb0
// std::char_traits<char>::not_eof   iosfwd:599
namespace f4m_140262ec0 {
int std_char_traits_not_eof(const int* value)
{
    int result = 0;
    if (*value != -1)
    {
        result = *value;
    }
    return result;
}
}   // namespace f4m_140262ec0

// @f4 0x140263400
// std::basic_filebuf<char,std::char_traits<char> >::seekoff   fstream:537
namespace f4m_140263410 {
// Stand-in for the stream buffer base: only the layout and the imported read
// pointer accessor are needed here.  src: RTTI
namespace std {
    template<class _Elem> struct char_traits;

    template<class _Elem, class _Traits>
    class basic_streambuf
    {
    protected:
        __declspec(dllimport) _Elem* gptr() const;

    public:
        void* _vfptr;
        void* _fields[12];
    };

    template<> struct char_traits<char> { };

    extern __declspec(dllimport) const long long _BADOFF;
}

// File position with its conversion state.  src: RTTI
struct StreamPosition
{
    StreamPosition(long long position) : offset(position), fileOffset(0), state(0) {}
    StreamPosition(int conversionState, fpos_t position)
        : offset(0), fileOffset(position), state(conversionState) {}

    long long offset;
    fpos_t fileOffset;
    int state;
    int padding;
};

enum SeekDir { SeekBeg = 0, SeekCur = 1, SeekEnd = 2 };

// Flush step and putback reset of the file buffer, out of line in the executable.
extern "C" bool std_basic_filebuf_Endwrite(void* self);
extern "C" void std_basic_filebuf_Reset_back(void* self);

// The file buffer members this step touches.  src: RTTI
class FileBuffer : public std::basic_streambuf<char, std::char_traits<char> >
{
public:
    StreamPosition seekoff(long long off, int way);

private:
    char* _Set_eback;
    char* _Set_egptr;
    const void* _Pcvt;
    char _Mychar;
    bool _Wrotesome;
    int _State;
    bool _Closef;
    FILE* _Myfile;
};

// Changes the file position by off in the given direction.  src: RTTI
StreamPosition FileBuffer::seekoff(long long off, int way)
{
    fpos_t fileposition;

    if (gptr() == &_Mychar
        && way == SeekCur
        && _Pcvt == 0)
        off -= (long long)sizeof(char);

    if (_Myfile == 0 || !std_basic_filebuf_Endwrite(this)
        || ((off != 0 || way != SeekCur)
            && _fseeki64(_Myfile, off, way) != 0)
        || fgetpos(_Myfile, &fileposition) != 0)
        return StreamPosition(std::_BADOFF);

    std_basic_filebuf_Reset_back(this);
    return StreamPosition(_State, fileposition);
}
}   // namespace f4m_140263410

// @f4 0x1402634e0
// std::basic_filebuf<char,std::char_traits<char> >::seekpos   fstream:559
namespace f4m_1402634f0 {
namespace std {
__declspec(dllimport) extern const long long _BADOFF;
}

struct StreamPos {
    long long offset;
    fpos_t position;
    int state;

    StreamPos(long long off, fpos_t pos, int st) : offset(off), position(pos), state(st) {}
};

struct FileBuf {
    char pad[0x84];
    int state;
    char pad2[0x90 - 0x88];
    FILE* file;

    StreamPos SeekPos(StreamPos pos);
};

bool std_basic_filebuf_Endwrite(FileBuf* buf);
void std_basic_filebuf_Reset_back(FileBuf* buf);

// src: reasoned name (standard library file buffer, seek to a stored position)
StreamPos FileBuf::SeekPos(StreamPos pos)
{
    fpos_t filePosition = pos.position;
    long long offset = pos.offset;
    if (this->file == 0 || !std_basic_filebuf_Endwrite(this)
        || fsetpos(this->file, &filePosition) != 0
        || (offset != 0 && _fseeki64(this->file, offset, SEEK_CUR) != 0)
        || fgetpos(this->file, &filePosition) != 0) {
        return StreamPos(std::_BADOFF, 0, 0);
    }
    this->state = pos.state;
    std_basic_filebuf_Reset_back(this);
    return StreamPos(0, filePosition, this->state);
}
}   // namespace f4m_1402634f0

// @f4 0x1402635d0
// std::basic_filebuf<char,std::char_traits<char> >::setbuf   fstream:577
namespace f4m_1402635e0 {
struct _iobuf {
    char* _ptr;
    int   _cnt;
    char* _base;
    int   _flag;
    int   _file;
    int   _charbuf;
    int   _bufsiz;
    char* _tmpfname;
};
typedef struct _iobuf FILE;

namespace std {
template <class C> struct char_traits;
template <class C, class T> struct basic_streambuf {
    void* __vftable;
    char* _Gfirst;
    char* _Pfirst;
    char** _IGfirst;
    char** _IPfirst;
    char* _Gnext;
    char* _Pnext;
    char** _IGnext;
    char** _IPnext;
    int _Gcount;
    int _Pcount;
    int* _IGcount;
    int* _IPcount;
    void* _Plocale;

protected:
    __declspec(dllimport) void _Init();
};

template <class C, class T> struct basic_filebuf : basic_streambuf<C, T> {
    char* _Set_eback;
    char* _Set_egptr;
    const void* _Pcvt;
    char _Mychar;
    bool _Wrotesome;
    unsigned int _State;
    bool _Closef;
    FILE* _Myfile;

    basic_streambuf<C, T>* setbuf(char* _Buffer, __int64 _Count);
};
}

// Initial state of filebuf conversion. // src: PDB 1.10.155
extern unsigned int DAT_1458e1150;

extern "C" __declspec(dllimport) int setvbuf(FILE* stream, char* buffer, int mode, size_t size);

// std::basic_filebuf<char,std::char_traits<char> >::setbuf // src: PDB 1.10.155
std::basic_streambuf<char, std::char_traits<char> >*
std::basic_filebuf<char, std::char_traits<char> >::setbuf(char* _Buffer, __int64 _Count)
{
    if (this->_Myfile == nullptr || setvbuf(this->_Myfile, _Buffer,
        _Buffer == nullptr && _Count == 0 ? 4 : 0,
        (size_t)_Count) != 0)
        return nullptr;
    else
    {
        FILE* myfile = this->_Myfile;
        this->_Closef = true;
        this->_Wrotesome = false;
        this->_Init();
        if (myfile != nullptr)
        {
            this->_IGnext = &myfile->_ptr;
            this->_IPnext = &myfile->_ptr;
            this->_IGfirst = &myfile->_base;
            this->_IPfirst = &myfile->_base;
            this->_IGcount = &myfile->_cnt;
            this->_IPcount = &myfile->_cnt;
        }
        this->_Myfile = myfile;
        this->_State = DAT_1458e1150;
        this->_Pcvt = nullptr;
        return this;
    }
}
}   // namespace f4m_1402635e0

// @f4 0x1402636b0
// std::basic_filebuf<char,std::char_traits<char> >::sync   fstream:590
namespace f4m_1402636c0 {
// The file stream buffer of the C++ runtime, as far as this function uses it.
struct FileBuffer_1402636c0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual int  overflow(int character); // slot 3

    int std_basic_filebuf_sync();

    uint8_t unk08[0x88];
    FILE*   file; // 0x90
};

// sync: flushes the put area and the C stream; -1 only when the C stream fails to flush.
int FileBuffer_1402636c0::std_basic_filebuf_sync()
{
    return (file == NULL || overflow(EOF) == EOF || 0 <= fflush(file)) ? 0 : -1;
}
}   // namespace f4m_1402636c0

// @f4 0x140263a40
// std::basic_filebuf<char,std::char_traits<char> >::underflow   fstream:455
namespace f4m_140263a50 {
extern char* (*DAT_142c17610)(void* streamBuf);
extern char* (*DAT_142c17620)(void* streamBuf);

struct StreamBuffer_140263a50 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(int value);
    virtual void unk28();
    virtual void unk30();
    virtual int unk38();
};

int std_basic_filebuf_underflow(StreamBuffer_140263a50* streamBuf)
{
    if (DAT_142c17610(streamBuf) != 0) {
        char* end = DAT_142c17620(streamBuf);
        if (DAT_142c17610(streamBuf) < end)
            return (unsigned char)*DAT_142c17610(streamBuf);
    }
    int result = streamBuf->unk38();
    if (result == -1)
        return result;
    streamBuf->unk20(result);
    return result;
}
}   // namespace f4m_140263a50

// @f4 0x1429bd370
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429bd380 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429bd380

// @f4 0x1429bd380
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429bd390 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429bd390

// @f4 0x1429bd390
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   bsresourceentrydb.h:534
namespace f4m_1429bd3a0 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_1429bd3a0()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_1429bd3a0

// @f4 0x1429bd3a0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bd3b0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bd3b0

// @f4 0x1429bd3b0
// NVFlex::`dynamic initializer for 'creatureTemplates''   debris.cpp:349
namespace f4m_1429bd3c0 {
extern unsigned char NVFlex_creatureTemplates[];
extern unsigned char DAT_1458e1128[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void NVFlex_destroy_creatureTemplates();

void NVFlex_init_creatureTemplates()
{
    BSTArrayHeapAllocator_ctor(NVFlex_creatureTemplates);
    BSTArrayBase_ctor(DAT_1458e1128);
    atexit_f(NVFlex_destroy_creatureTemplates);
}
}   // namespace f4m_1429bd3c0

// @f4 0x1429bd3e0
// NVFlex::`dynamic initializer for 'debrisTemplates''   debris.cpp:343
namespace f4m_1429bd3f0 {
extern unsigned char NVFlex_debrisTemplates[];
extern unsigned char DAT_1458e10f8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void NVFlex_destroy_debrisTemplates();

void NVFlex_init_debrisTemplates()
{
    BSTArrayHeapAllocator_ctor(NVFlex_debrisTemplates);
    BSTArrayBase_ctor(DAT_1458e10f8);
    atexit_f(NVFlex_destroy_debrisTemplates);
}
}   // namespace f4m_1429bd3f0

// @f4 0x1429bd410
// NVFlex::`dynamic initializer for 'default_collisionDistance''   defaults.h:22
namespace f4m_1429bd420 {
extern float default_radius_f;
extern float DAT_142c4b1a0;
extern float default_collisionDistance_f;

void NVFlex_init_default_collisionDistance()
{
	default_collisionDistance_f = DAT_142c4b1a0 * default_radius_f;
}
}   // namespace f4m_1429bd420

// @f4 0x1429bd430
// NVFlex::`dynamic initializer for 'default_gravity''   defaults.h:37
namespace f4m_1429bd440 {
extern float fHk2BSScaleSC;
extern float DAT_142c66c20;
extern float default_gravity_f;

void NVFlex_init_default_gravity()
{
	default_gravity_f = DAT_142c66c20 * fHk2BSScaleSC;
}
}   // namespace f4m_1429bd440

// @f4 0x1429bd450
// NVFlex::`dynamic initializer for 'default_maxSpeed''   defaults.h:28
namespace f4m_1429bd460 {
extern float fHk2BSScaleSC;
extern float DAT_142c66c1c;
extern float default_maxSpeed_f;

void NVFlex_init_default_maxSpeed()
{
	default_maxSpeed_f = DAT_142c66c1c * fHk2BSScaleSC;
}
}   // namespace f4m_1429bd460

// @f4 0x1429bd470
// NVFlex::`dynamic initializer for 'default_radius''   defaults.h:20
namespace f4m_1429bd480 {
extern float fHk2BSScaleSC;
extern float DAT_142c54428;
extern float default_radius_f;

void NVFlex_init_default_radius()
{
	default_radius_f = DAT_142c54428 * fHk2BSScaleSC;
}
}   // namespace f4m_1429bd480

// @f4 0x1429bd490
// NVFlex::`dynamic initializer for 'default_sleepThreshold''   defaults.h:32
namespace f4m_1429bd4a0 {
extern float default_radius_f;
extern float DAT_142c56178;
extern float default_sleepThreshold_f;

void NVFlex_init_default_sleepThreshold()
{
	default_sleepThreshold_f = DAT_142c56178 * default_radius_f;
}
}   // namespace f4m_1429bd4a0

// @f4 0x1429bd4b0
// NVFlex::`dynamic initializer for 'default_solidRestDistance''   defaults.h:33
namespace f4m_1429bd4c0 {
extern float default_radius_f;
extern float default_solidRestDistance_f;

void NVFlex_init_default_solidRestDistance()
{
    default_solidRestDistance_f = default_radius_f;
}
}   // namespace f4m_1429bd4c0

// @f4 0x1429bd4d0
// NVFlex::`dynamic initializer for 'explosionTemplates''   debris.cpp:346
namespace f4m_1429bd4e0 {
extern unsigned char NVFlex_explosionTemplates[];
extern unsigned char DAT_1458e1110[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void NVFlex_destroy_explosionTemplates();

void NVFlex_init_explosionTemplates()
{
    BSTArrayHeapAllocator_ctor(NVFlex_explosionTemplates);
    BSTArrayBase_ctor(DAT_1458e1110);
    atexit_f(NVFlex_destroy_explosionTemplates);
}
}   // namespace f4m_1429bd4e0

// @f4 0x1429bd500
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429bd510 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429bd510

// @f4 0x1429bd520
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429bd530 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e1144;
extern "C" float DAT_1458e1148;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e1144 = v;
    DAT_1458e1148 = v;
}
}   // namespace f4m_1429bd530

// @f4 0x1429bd550
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429bd560 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e1134;
extern "C" float DAT_1458e1138;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e1134 = v;
    DAT_1458e1138 = v;
}
}   // namespace f4m_1429bd560

// @f4 0x142b60bc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b60bd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b60bd0

// @f4 0x142b60bd0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b60be0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b60be0

// @f4 0x142b60be0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142b60bf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142b60bf0

// @f4 0x142b60bf0
// NVFlex::`dynamic atexit destructor for 'creatureTemplates''
namespace f4m_142b60c00 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray NVFlex_creatureTemplates;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void NVFlex_destroy_creatureTemplates()
{
    if (NVFlex_creatureTemplates.heap.data) {
        BSTArray_DestructItems(&NVFlex_creatureTemplates, 0, NVFlex_creatureTemplates.base.size);
        NVFlex_creatureTemplates.heap.Deallocate();
        NVFlex_creatureTemplates.base.size = 0;
    }
    BSTArrayBase_dtor(&NVFlex_creatureTemplates.base);
    BSTArrayHeapAllocator_dtor(&NVFlex_creatureTemplates.heap);
}
}   // namespace f4m_142b60c00

// @f4 0x142b60c50
// NVFlex::`dynamic atexit destructor for 'debrisTemplates''
namespace f4m_142b60c60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NVFlex_debrisTemplates;
void BSTArray_dtor_5(void *object);

void NVFlex_destroy_debrisTemplates() { BSTArray_dtor_5(&NVFlex_debrisTemplates); }
}   // namespace f4m_142b60c60

// @f4 0x142b60c60
// NVFlex::`dynamic atexit destructor for 'explosionTemplates''
namespace f4m_142b60c70 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray NVFlex_explosionTemplates;
void BSTArray_DestructItems_3(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void NVFlex_destroy_explosionTemplates()
{
    if (NVFlex_explosionTemplates.heap.data) {
        BSTArray_DestructItems_3(&NVFlex_explosionTemplates, 0, NVFlex_explosionTemplates.base.size);
        NVFlex_explosionTemplates.heap.Deallocate();
        NVFlex_explosionTemplates.base.size = 0;
    }
    BSTArrayBase_dtor(&NVFlex_explosionTemplates.base);
    BSTArrayHeapAllocator_dtor(&NVFlex_explosionTemplates.heap);
}
}   // namespace f4m_142b60c70
