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
