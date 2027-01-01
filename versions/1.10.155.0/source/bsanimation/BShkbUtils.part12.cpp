#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141702d90
// BShkbUtils::LoadBehaviorProject   bshkbutils.cpp:258
namespace f4m_141702da0 {
class hkbCharacterStringData {
public:
  char namesAndPaths[0xb8];
  hkStringPtr m_behaviorFilename;
};
class hkbCharacterData {
public:
  char characterData[0xb0];
  hkbCharacterStringData *m_stringData;
};
class hkbCharacterSetup {
public:
  char setup[0x40];
  hkbCharacterData *m_data;
};
class hkbProjectStringData;
class hkbProjectData : public hkReferencedObject {
public:
  char projectSettings[0x10];
  hkbProjectStringData *m_stringData;
};
class hkbCharacter {
public:
  char characterState[0x78];
  hkbCharacterSetup *m_setup;
  void *m_behavior;
  hkRefPtr<hkbProjectData> m_projectData;
};
class hkbBehaviorGraph;
struct LoadedBehavior;
struct BSTObjectArenaScrapAlloc;
template <class T, class Allocator, int N> class BSTObjectArena;
class BSAnimationDBData;
namespace BShkbHkxDB {
struct DBTraits;
}
namespace BSResource {
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
  struct CArgs;
};
template <class T, class Args> class Entry;
template <class E, class DB> class RHandleType {
public:
  E *entry;
};
} // namespace BSResource
typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> AnimationDB;
typedef BSResource::Entry<
    BSAnimationDBData *,
    BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, AnimationDB>::CArgs>
    AnimationEntry;
typedef BSResource::RHandleType<AnimationEntry, AnimationDB> AnimationHandle;
typedef BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>
    BehaviorArena;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *) throw();
extern void BSResource_EntryQueue_Push(void *, void *) throw();
extern void BSResource_Replicate(AnimationHandle &, const AnimationHandle &) throw();
struct PendingReleaseQueue {
  void *slots[3];
};
struct AnimationDatabase {
  char cacheData[0x22700];
  struct BucketQueue {
    PendingReleaseQueue queues[32];
    volatile unsigned step;
    void Push(void *entry, unsigned delay) {
      delay += step;
      delay &= 31;
      BSResource_EntryQueue_Push(&queues[delay], entry);
    }
  } releaseQueue;
};
extern AnimationDatabase *DAT_1438ccfd0;

class BSResourceAssetLoader;
extern void BSResourceAssetLoader_ctor(BSResourceAssetLoader *, bool) throw();
extern void BSResourceAssetLoader_dtor(BSResourceAssetLoader *) throw();
class BSResourceAssetLoader {
public:
  struct Vtable {
    void *baseMethods[4];
    hkbProjectData *(*loadAsset)(BSResourceAssetLoader *, const char *,
                                 const char *, const hkClass &);
  } *methods;
  char loadedAssets[0x50];
  struct LoadedAsset {
    void *object;
    AnimationHandle handle;
  } *project;
  char storage[0x18];

  explicit BSResourceAssetLoader(bool populate) throw() {
    BSResourceAssetLoader_ctor(this, populate);
  }
  void GetProjectHandle(AnimationHandle &dest) {
    if (project)
      BSResource_Replicate(dest, project->handle);
    else if (dest.entry) {
      AnimationEntry *released = dest.entry;
      dest.entry = 0;
      AnimationDatabase *db = DAT_1438ccfd0;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
        db->releaseQueue.Push(released, 31);
    }
  }
};
extern const hkClass hkbProjectDataClass;
template <unsigned N> class BSStaticStringT {
  char buffer[N];
  const char *pString;
  unsigned short length, maxLength;

public:
  BSStaticStringT() : pString(0), length(0), maxLength(0) {}
  const char *c_str() const { return pString ? pString : ""; }
};
extern void LoadCharacterData(const char *, hkbProjectData &, hkbCharacter &,
                          BSResourceAssetLoader &) throw();
extern hkbBehaviorGraph *LoadBehaviorHelper(const char *, const char *,
                                       BSResourceAssetLoader &,
                                       BehaviorArena &) throw();
extern bool LoadRig_f(const char *, hkbProjectData &, hkbCharacter &,
                          BSResourceAssetLoader &) throw();
namespace FilePathUtilities {
bool SplitExt(const char *, BSStaticStringT<260> &,
              BSStaticStringT<260> &) throw();
}
extern BSFixedString *BSFixedString_ctor(BSFixedString *, char const *) throw();
extern BSFixedString &BSFixedString_op_assign(BSFixedString *, BSFixedString &&) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
namespace BShkbUtils {
// src: PC_PDB_2019 0x141702da0
bool LoadBehaviorProject(const char *apProjectPath,
                         const char *apProjectFilename,
                         hkbCharacter &arhkbCharacter,
                         AnimationHandle &arProjectHandle,
                         BSFixedString &arProjectName,
                         BehaviorArena &arUniqueGraphA) {
  BSResourceAssetLoader bsraloader(true);
  hkbProjectData *project = bsraloader.methods->loadAsset(
      &bsraloader, apProjectPath, apProjectFilename, hkbProjectDataClass);
  bsraloader.GetProjectHandle(arProjectHandle);
  bool success = false;
  if (project && project->m_stringData) {
    arhkbCharacter.m_projectData = project;
    project->removeReference();
    LoadCharacterData(apProjectPath, *project, arhkbCharacter, bsraloader);
    hkbCharacterSetup *setup = arhkbCharacter.m_setup;
    if (setup && setup->m_data && setup->m_data->m_stringData &&
        LoadBehaviorHelper(apProjectPath,
                      setup->m_data->m_stringData->m_behaviorFilename.cString(),
                      bsraloader, arUniqueGraphA)) {
      BSStaticStringT<260> strprojectName, strprojectExtension;
      FilePathUtilities::SplitExt(apProjectFilename, strprojectName,
                                  strprojectExtension);
      BSFixedString name;
      BSFixedString_op_assign(&arProjectName,
                    static_cast<BSFixedString &&>(
                        *BSFixedString_ctor(&name, strprojectName.c_str())));
      BSFixedString_dtor(&name);
      if (LoadRig_f(apProjectPath, *project, arhkbCharacter, bsraloader))
        success = true;
    }
  }
  BSResourceAssetLoader_dtor(&bsraloader);
  return success;
}
} // namespace BShkbUtils
}   // namespace f4m_141702da0

// @f4 0x141703580
// BShkbUtils::LinkClipsAndSetupAnimationBindings   bshkbutils.cpp:388
namespace f4m_141703590 {
// src: PC_PDB_2019 0x141703590
//
// BShkbUtils::LinkClipsAndSetupAnimationBindings: builds a resource loader over the caller's handle
// array, joins the project root with the project's animation path, hands everything to the clip
// loader, then reports the animation binding set's capability word.

extern char DAT_142c4bb83[];

class hkbCharacter;
class hkbCharacterSetup;
class hkbBehaviorGraph;
class hkbProjectData;
class hkbAnimationBindingSet;

// A fixed-length string: the characters live in the object, the pointer and the length follow them.
template <int N>
class BSStaticStringT
{
public:
    char          m_buffer[N];
    char          m_padToPointer[4];
    char*         m_pString;
    unsigned int  m_len;

    BSStaticStringT() : m_pString(0), m_len(0) {}

    char const* c_str() const { return m_pString ? m_pString : DAT_142c4bb83; }
};

namespace FilePathUtilities
{
    bool Join(char const* apLeft, char const* apRight, BSStaticStringT<260>& arOut);
}

// The animation binding set: a reference-counted object whose capability word sits at 0x18.
class hkbAnimationBindingSet
{
public:
    char          m_pad00[0x18];
    unsigned int  m_field18;   // 0x18
};

// A project string entry. Its character pointer carries a low tag bit that the accessor strips.
class hkbProjectString
{
public:
    char   m_pad00[0x50];
    char*  m_pTaggedString;   // 0x50

    char const* GetText() const { return (char const*)((uintptr_t)m_pTaggedString & ~(uintptr_t)1); }
};

// The project data: the string entry table and the animation database entry the loader reads.
class hkbProjectData
{
public:
    char               m_pad00[0x20];
    hkbProjectString*  m_pStrings;   // 0x20
    char               m_pad28[0xb0 - 0x28];
    void*              m_pDBEntry;   // 0xb0
};

// The setup's animation database holder.
class hkbSetupDB
{
public:
    char   m_pad00[0xb0];
    void*  m_pDBEntry;   // 0xb0
};

// The character setup: the generator output/behavior graph pointers and the database holder.
class hkbCharacterSetup
{
public:
    char          m_pad00[0x20];
    void*         m_field20;   // 0x20
    char          m_pad28[0x38 - 0x28];
    void*         m_field38;   // 0x38
    hkbSetupDB*   m_pDB;       // 0x40
};

class hkbCharacter
{
public:
    char                    m_pad00[0x78];
    hkbCharacterSetup*      m_setup;              // 0x78
    hkbBehaviorGraph*       m_behaviorGraph;      // 0x80
    hkbProjectData*         m_projectData;        // 0x88
    hkbAnimationBindingSet* m_animationBindingSet; // 0x90

    hkbAnimationBindingSet* accessAnimationBindingSet();
};

// The caller's handle array and the annotation-to-event-id map: only their addresses are used here.
class BSTArrayHandles
{
public:
    char m_pad00[0x10];
};

class BSTHashMapEvents
{
public:
    char m_pad00[0x30];
};

// The resource loader: constructed in place, torn down before the result is returned.
extern "C" void* BSResourceAssetLoader_ctor_2(void* pThis, void* pHandles);
extern "C" void  BSResourceAssetLoader_dtor(void* pThis);

// Loads the clips for the project into the character's binding set.
extern "C" void LoadClipsHelper_f(void* apDBEntry, hkbAnimationBindingSet* apBindingSet, void* apLoader,
                              hkbBehaviorGraph* apBehaviorGraph, char const* apPath,
                              BSTHashMapEvents const* apEvents, void* apField20,
                              bool* apbHasUserControlledGenerators);

unsigned int BShkbUtils_LinkClipsAndSetupAnimationBindings(char const* apProjectRootPath, hkbCharacter& arCharacter,
                           BSTHashMapEvents const& arAnnotationToEventIdMap, BSTArrayHandles& arHandleA,
                           bool& arbHasUserControlledGenerators)
{
    char loader[0x80];
    BSResourceAssetLoader_ctor_2(loader, &arHandleA);

    void*             pField20 = arCharacter.m_setup->m_field20;
    hkbBehaviorGraph* behaviorGraph = arCharacter.m_behaviorGraph;
    hkbSetupDB*       pDB = arCharacter.m_setup->m_pDB;
    hkbProjectData*   projectData = arCharacter.m_projectData;

    hkbAnimationBindingSet* bindingSet = arCharacter.accessAnimationBindingSet();

    BSStaticStringT<260> path;
    hkbProjectData* __restrict pd = projectData;
    FilePathUtilities::Join(apProjectRootPath, pd->m_pStrings->GetText(), path);

    if (pDB->m_pDBEntry)
    {
        LoadClipsHelper_f(pDB->m_pDBEntry, bindingSet, loader, behaviorGraph, path.c_str(),
                      &arAnnotationToEventIdMap, pField20, &arbHasUserControlledGenerators);
    }

    hkbAnimationBindingSet* result = arCharacter.m_animationBindingSet;
    if (!result)
    {
        result = arCharacter.m_setup ? (hkbAnimationBindingSet*)arCharacter.m_setup->m_field38 : 0;
    }
    unsigned int capabilities = result->m_field18;

    BSResourceAssetLoader_dtor(loader);
    return capabilities;
}
}   // namespace f4m_141703590

// @f4 0x1417036b0
// BShkbUtils::SetupGlobalTransitionData   bshkbutils.cpp:399
namespace f4m_1417036c0 {
void IDAllStateMachines_f(void*);
void SetupIDToStateMachineTemplateMap_f(void*);
void hkbBehaviorGraph_initializeGlobalTransitionData(void*);

void BShkbUtils_SetupGlobalTransitionData(void* apArg1)
{
    IDAllStateMachines_f(apArg1);
    hkbBehaviorGraph_initializeGlobalTransitionData(apArg1);
    SetupIDToStateMachineTemplateMap_f(apArg1);
}
}   // namespace f4m_1417036c0

// @f4 0x1417039e0
// BShkbUtils::LinkSubBehavior   bshkbutils.cpp:501
namespace f4m_1417039f0 {
struct State_1417039f0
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
    uint64_t unka0;   
    uint64_t unka8;   
    uint64_t unkb0;   
    uint64_t unkb8;   
    uint64_t unkc0;   
    uint64_t unkc8;   
    uint64_t unkd0;   
    uint64_t unkd8;   
    uint64_t unke0;   
    uint64_t unke8;   
    uint64_t unkf0;   
    uint64_t unkf8;   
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
    uint64_t unk1a0;  
    uint8_t unk1a8;   
    uint8_t unk1a9;   
    uint8_t unk1aa;   
    bool unk1ab;      
};

struct Expression_1417039f0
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
    uint64_t unk48;   
    uint64_t unk50;   
    uint64_t unk58;   
    uint64_t unk60;   
    uint64_t unk68;   
    uint64_t unk70;   
    uint64_t unk78;   
    void* unk80;      
    uint64_t unk88;   
    uint64_t unk90;   
    uint64_t unk98;   
    uint64_t unka0;   
    uint64_t unka8;   
    uint64_t unkb0;   
    uint64_t unkb8;   
    uint64_t unkc0;   
    uint64_t unkc8;   
    uint64_t unkd0;   
    uint64_t unkd8;   
};

struct Params_1417039f0
{
    float unk00;      
    uint8_t unk04;    
    uint8_t unk05;    
    uint8_t unk06;    
    uint8_t unk07;    
    bool unk08;       
    uint8_t unk09;    
    uint8_t unk0a;    
    uint8_t unk0b;    
    uint8_t unk0c;    
};

struct Functor_1417039f0
{
    const void* unk00; 
};

extern const void* const DAT_142dc1d70[];

void BShkbUtils_LinkSubBehaviorSymbols(State_1417039f0* state);
void LinkBehaviorReferencesInternal_f(State_1417039f0* state, void* source, uint8_t flag, uint8_t value, uint8_t flag2);
void hkbCharacter_ctor(Expression_1417039f0* expression);
void hkbCharacter_setBehavior(Expression_1417039f0* expression, State_1417039f0* state);
void BSiStateTaggingUtils_TagStateMachinesForiState(Expression_1417039f0* expression);
void BShkbUtils_GraphInspection(Params_1417039f0* params, Expression_1417039f0* expression, Functor_1417039f0* functor);
void hkbCharacter_dtor(Expression_1417039f0* expression);

void BShkbUtils_LinkSubBehavior(State_1417039f0* state, void* source, bool value)
{
    Params_1417039f0 params;
    Expression_1417039f0 first;
    Expression_1417039f0 second;

    state->unk1ab = true;
    BShkbUtils_LinkSubBehaviorSymbols(state);
    LinkBehaviorReferencesInternal_f(state, source, 1, value, 1);

    hkbCharacter_ctor(&second);
    hkbCharacter_setBehavior(&second, state);
    BSiStateTaggingUtils_TagStateMachinesForiState(&second);

    hkbCharacter_ctor(&first);
    hkbCharacter_setBehavior(&first, state);

    if (first.unk80 != 0)
    {
        Functor_1417039f0 functor;
        params.unk04 = 0;
        params.unk05 = 1;
        params.unk06 = 1;
        params.unk07 = 1;
        params.unk00 = 0.0f;
        functor.unk00 = DAT_142dc1d70;
        params.unk09 = 1;
        params.unk0a = 1;
        params.unk0b = 0;
        params.unk0c = 0;
        params.unk08 = true;
        BShkbUtils_GraphInspection(&params, &first, &functor);
    }

    hkbCharacter_dtor(&first);
    hkbCharacter_dtor(&second);
}
}   // namespace f4m_1417039f0

// @f4 0x141703af0
// BShkbUtils::ClearLoadedBehaviorInfo   bshkbutils.cpp:524
namespace f4m_141703b00 {
struct hkbNode;
struct hkbSymbolIdMap;
struct hkbStateMachine;
struct hkbBehaviorReferenceGenerator;

// Layout from the class definition of the target's build. // src: PDB 1.10.155
struct hkbBehaviorGraph
{
    uint8_t pad00[0x40];
    uint16_t volatile m_id;             // 0x40
    uint8_t pad42[0x166];
    uint16_t volatile m_nextUniqueId;   // 0x1a8
    uint8_t pad1aa[1];
    uint8_t volatile m_isLinked; // 0x1ab
    uint8_t pad1ac[4];
};

// A visited node as far as this routine is concerned. // src: PDB 1.10.155
struct hkbNode
{
    uint8_t pad00[0x40];
    uint16_t m_id;             // 0x40
    uint8_t pad42[1];
    uint8_t m_typeStorage;     // 0x43
    uint8_t pad44[0x3c];
};

struct BSTObjectArenaStub
{
    uint8_t data[0x40];
};

struct BSTBTreePolicyStub
{
    uint8_t data[0x30];
};

struct GraphTraverser
{
    BSTObjectArenaStub visitQueue;    // 0x00
    BSTBTreePolicyStub seenNodes;     // 0x40
};

struct BShkbUtils
{
    static void ClearLoadedBehaviorInfo(hkbBehaviorGraph& arBehavior);
};

struct ZeroHolder
{
    int value;
};

void hkbBehaviorGraph_setAttributeIdMap(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void hkbBehaviorGraph_setVariableIdMap(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void hkbBehaviorGraph_setEventIdMap(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void hkbBehaviorGraph_setCharacterPropertyIdMap(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void BShkbUtils_GraphTraverser_ctor(GraphTraverser* traverser, int count, hkbNode* node);
hkbNode* BShkbUtils_GraphTraverser_Next(GraphTraverser* traverser);
hkbStateMachine& BSBehaviorGraphSwapUtils_GetTemplateStateMachine();
void hkbBehaviorReferenceGenerator_setBehavior(hkbBehaviorReferenceGenerator* node, hkbBehaviorGraph* behavior);
void BSTBTreePolicy_dtor(BSTBTreePolicyStub* policy);
void BSTObjectArena_dtor(BSTObjectArenaStub* arena);

// src: PC_PDB_2019 0x141703b00
void BShkbUtils::ClearLoadedBehaviorInfo(hkbBehaviorGraph& arBehavior)
{
    arBehavior.m_isLinked = 0;

    GraphTraverser traverser;
    ZeroHolder zero;
    zero.value = 0;

    arBehavior.m_id = (uint16_t)zero.value;
    arBehavior.m_nextUniqueId = (uint16_t)zero.value;

    hkbBehaviorGraph_setAttributeIdMap(&arBehavior, nullptr);
    hkbBehaviorGraph_setVariableIdMap(&arBehavior, nullptr);
    hkbBehaviorGraph_setEventIdMap(&arBehavior, nullptr);
    hkbBehaviorGraph_setCharacterPropertyIdMap(&arBehavior, nullptr);

    BShkbUtils_GraphTraverser_ctor(&traverser, zero.value + 12, (hkbNode*)&arBehavior);

    hkbNode* node = BShkbUtils_GraphTraverser_Next(&traverser);
    while (node != nullptr)
    {
        hkbStateMachine* templateMachine = &BSBehaviorGraphSwapUtils_GetTemplateStateMachine();
        int id = node != (hkbNode*)templateMachine ? 0 : node->m_id;
        bool clearBehavior = node->m_typeStorage == 2;
        node->m_id = (uint16_t)id;
        if (clearBehavior)
            hkbBehaviorReferenceGenerator_setBehavior((hkbBehaviorReferenceGenerator*)node, nullptr);
        node = BShkbUtils_GraphTraverser_Next(&traverser);
    }

    BSTBTreePolicy_dtor(&traverser.seenNodes);
    BSTObjectArena_dtor(&traverser.visitQueue);
}
}   // namespace f4m_141703b00

// @f4 0x141703bd0
// BShkbUtils::LinkBehaviorReferences   bshkbutils.cpp:550
namespace f4m_141703be0 {
void* LinkBehaviorReferencesInternal_f(void* a, void* b, void* c, void* d, bool e);

// src: reasoned; LinkBehaviorReferencesInternal_f with null third and fourth arguments and false fifth. Name unknown.
void* BShkbUtils_LinkBehaviorReferences(void* a, void* b)
{
    return LinkBehaviorReferencesInternal_f(a, b, 0, 0, false);
}
}   // namespace f4m_141703be0

// @f4 0x141703bf0
// BShkbUtils::CloneRootGraph   bshkbutils.cpp:558
namespace f4m_141703c00 {
struct Result0;
struct Type1_b8;

struct Result0
{
	char pad00[0x88];
	unsigned char u88;
	char pad89[0x2f];
	Type1_b8* pb8;
};

struct Type1_b8
{
	unsigned int u0;
	unsigned int u4;
};

extern unsigned char DAT_14382e070;
Result0* hkbBehaviorGraph_cloneShallow(unsigned __int64, unsigned int);
unsigned int BSRandom_Int();
void hkbCharacter_setBehavior(unsigned __int64, Result0*);

Result0* BShkbUtils_CloneRootGraph(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Result0* r0 = hkbBehaviorGraph_cloneShallow(auiArg1, 0);
	if (r0)
	{
	Type1_b8* v0 = r0->pb8;
	if (v0)
	{
	if (DAT_14382e070)
	{
	unsigned int r1 = BSRandom_Int();
	v0->u0 = (unsigned int)r1;
	v0->u4 = (unsigned int)r1;
	}
	}
	r0->u88 = 1;
	}
	hkbCharacter_setBehavior(auiArg0, r0);
	return r0;
}
}   // namespace f4m_141703c00

// @f4 0x1417040c0
// BShkbUtils::SetResourceIDs   bshkbutils.cpp:615
namespace f4m_1417040d0 {
template <class T>
class hkRefPtr
{
public:
    operator T*() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    T* val() const { return m_pntr; }

    T* m_pntr;
};

class hkStringPtr
{
public:
    const char* cString() const { return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag) & ~static_cast<uintptr_t>(1)); }

    const char* m_stringAndFlag;
};

template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int index) const { return m_data[index]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbAssetBundleStringData
{
    hkStringPtr m_bundleName;
    hkArray<hkStringPtr> m_assetNames;
};

class hkbCharacterStringData
{
public:
    uint8_t pad00[0x30];
    hkArray<hkbAssetBundleStringData> m_animationNames;
    hkArray<hkbAssetBundleStringData> m_animationBundleFilenameData;
};

class hkbCharacterData
{
public:
    uint8_t pad00[0xB0];
    hkRefPtr<hkbCharacterStringData> m_stringData;
};

class hkbCharacterSetup
{
public:
    uint8_t pad00[0x40];
    hkRefPtr<const hkbCharacterData> m_data;
};

class hkbProjectStringData
{
public:
    uint8_t pad00[0x50];
    hkStringPtr m_animationPath;
};

class hkbProjectData
{
public:
    uint8_t pad00[0x20];
    hkRefPtr<hkbProjectStringData> m_stringData;
};

class hkbCharacter
{
public:
    uint8_t pad00[0x78];
    hkRefPtr<hkbCharacterSetup> m_setup;
    uint8_t pad80[0x8];
    hkRefPtr<hkbProjectData> m_projectData;
};

template <uint32_t N>
class BSStaticStringT
{
public:
    BSStaticStringT() : pString(nullptr), usLength(0), usMaxLength(0) {}

    const char* c_str() const { return pString ? pString : ""; }
    uint32_t GetLength() const { return (usLength == 0xFFFF) ? static_cast<uint32_t>(strlen(pString)) : usLength; }
    void SetAt(size_t index, char character)
    {
        if (pString && index < GetLength())
        {
            pString[index] = character;
        }
    }

    char cBuffer[N];
    char* pString;
    uint16_t usLength;
    uint16_t usMaxLength;
};

namespace FilePathUtilities
{
bool Join(const char* apFirst, const char* apSecond, BSStaticStringT<260>& arResult);
bool NormPath(const char* apPath, BSStaticStringT<260>& arResult, bool abLowerCase);
}

namespace BSResource
{
struct ID
{
    ID(const char* apName);
    ID& operator=(const ID& arID)
    {
        uiDir = arID.uiDir;
        const uint64_t uiKey = (static_cast<uint64_t>(arID.uiExt) << 32) | arID.uiFile;
        uiFile = static_cast<uint32_t>(uiKey);
        uiExt = static_cast<uint32_t>(uiKey >> 32);
        return *this;
    }

    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};
}

namespace BShkbHkxDB
{
struct NameContext
{
    NameContext(const char* apName);

    char cBuffer[0x108];
    const char* pName;
};

struct AnimFileInfo
{
    BSResource::ID id;
    uint8_t pad0C[0x14];
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index)
    {
        T* items = static_cast<T*>(this->data);
        return items[index];
    }
};

namespace BShkbUtils
{
void SetResourceIDs(const char* apPath, const hkbCharacter& arCharacter, BSTArray<BShkbHkxDB::AnimFileInfo>& arFiles);
}

// src: PC_PDB_2019 0x1417040d0
void BShkbUtils::SetResourceIDs(const char* apPath, const hkbCharacter& arCharacter, BSTArray<BShkbHkxDB::AnimFileInfo>& arFiles)
{
    const hkbCharacterStringData* pStringData = (arCharacter.m_setup && arCharacter.m_setup->m_data) ? arCharacter.m_setup->m_data->m_stringData.val() : nullptr;
    const hkbProjectStringData* pProjectData = arCharacter.m_projectData ? arCharacter.m_projectData->m_stringData.val() : nullptr;
    if (pStringData && pProjectData)
    {
        BSStaticStringT<260> basePath;
        FilePathUtilities::Join(apPath, pProjectData->m_animationPath.cString(), basePath);
        const int animationCount = pStringData->m_animationNames.getSize();
        if (animationCount >= 0 && (pStringData->m_animationBundleFilenameData.getSize() == 0 || arFiles.size == static_cast<uint32_t>(pStringData->m_animationBundleFilenameData.getSize())) && arFiles.size == static_cast<uint32_t>(animationCount))
        {
            for (uint32_t i = 0; i < arFiles.size; ++i)
            {
                for (int j = 0; j < pStringData->m_animationNames[i].m_assetNames.getSize(); ++j)
                {
                    BSStaticStringT<260> fileName;
                    if (pStringData->m_animationNames[i].m_assetNames[j].cString())
                    {
                        FilePathUtilities::Join(basePath.c_str(), pStringData->m_animationNames[i].m_assetNames[j].cString(), fileName);
                    }
                    else if (static_cast<int>(i) < pStringData->m_animationBundleFilenameData.getSize() && j < pStringData->m_animationBundleFilenameData[i].m_assetNames.getSize())
                    {
                        FilePathUtilities::Join(basePath.c_str(), pStringData->m_animationBundleFilenameData[i].m_assetNames[j].cString(), fileName);
                    }
                    FilePathUtilities::NormPath(fileName.c_str(), fileName, true);
                    if (fileName.GetLength() != 0)
                    {
                        fileName.SetAt(static_cast<size_t>(fileName.GetLength()) - 1, 'x');
                    }
                    BShkbHkxDB::NameContext context(fileName.c_str());
                    arFiles[i].id = BSResource::ID(context.pName);
                }
            }
        }
    }
}
}   // namespace f4m_1417040d0

// @f4 0x141704390
// BShkbUtils::GetCurrentVariableSetFromGraph   bshkbutils.cpp:656
namespace f4m_1417043a0 {
class hkbBehaviorGraphData;
class hkbGeneratorSyncInfo;
class hkbSymbolIdMap;
class hkbVariableBindingSet;
class hkbVariableValueSet;
struct hkbNodeInfo;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

// Member names and extents follow the executable's class reflection.
class hkbBehaviorGraph : public hkbGenerator
{
public:
    void initVariablesBeforeActivate();

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    void* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    void* m_globalTransitionData;
    const hkbSymbolIdMap* m_eventIdMap;
    const hkbSymbolIdMap* m_attributeIdMap;
    const hkbSymbolIdMap* m_variableIdMap;
    const hkbSymbolIdMap* m_characterPropertyIdMap;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
    void* m_nodeTemplateToCloneMap;
    void* m_stateListenerTemplateToCloneMap;
    hkArray<hkbNode*> m_recentlyCreatedClones;
    void* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    hkArray<int> m_intermediateOutputSizes;
    hkArray<void*> m_jobs;
    hkArray<void*> m_allPartitionMemory;
    hkArray<int> m_internalToRootVariableIdMap;
    hkArray<int> m_internalToCharacterCharacterPropertyIdMap;
    hkArray<int> m_internalToRootAttributeIdMap;
    hkUint16 m_nextUniqueId;
    hkBool m_isActive;
    hkBool m_isLinked;
    hkBool m_updateActiveNodes;
    hkBool m_updateActiveNodesForEnable;
    hkBool m_checkNodeValidity;
    hkBool m_stateOrTransitionChanged;
};

static_assert(sizeof(hkbBehaviorGraph) == 0x1b0, "Behavior graph size");
static_assert(offsetof(hkbBehaviorGraph, m_variableValueSet) == 0x110, "Behavior variable values");
static_assert(offsetof(hkbBehaviorGraph, m_isActive) == 0x1aa, "Behavior graph active flag");

namespace BShkbUtils
{
// src: PC_PDB_2019 0x1417043a0
hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* graph)
{
    hkbVariableValueSet* values = graph ? graph->m_variableValueSet.val() : 0;
    if (!values && graph && !graph->m_isActive)
    {
        graph->initVariablesBeforeActivate();
        values = graph->m_variableValueSet.val();
    }
    return values;
}
}
}   // namespace f4m_1417043a0

// @f4 0x141704c10
// BShkbUtils::GetActiveClips   bshkbutils.cpp:896
namespace f4m_141704c20 {
struct Object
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* unk80;
};

struct ClipAddingFunctor
{
    void* vftable;
    void* data;
};

struct ClipParams
{
    float value;
    int first;
    int second;
    bool flag;
};

extern void* DAT_142dc1d38[];
extern bool BShkbUtils_GraphInspection(ClipParams* params, Object* object, ClipAddingFunctor* functor);

bool BShkbUtils_GetActiveClips(Object* object, float value, void* data)
{
    if (object->unk80)
    {
        ClipAddingFunctor functor = { DAT_142dc1d38, data };
        ClipParams params;
        params.value = value;
        *reinterpret_cast<uint64_t*>(&params.first) = 0x10001;
        params.flag = false;
        return BShkbUtils_GraphInspection(&params, object, &functor);
    }
    return false;
}
}   // namespace f4m_141704c20

// @f4 0x141705370
// BShkbUtils::GetRootIndex   bshkbutils.cpp:1768
namespace f4m_141705380 {
struct IndexList_141705380 {
    char unk00[0x18];
    int16_t* indices;   
    int32_t count;      
};

bool BShkbUtils_GetRootIndex(IndexList_141705380* list, int16_t* result)
{
    bool foundDuplicate = false;
    *result = -1;
    for (int i = 0; i < list->count; ++i) {
        if (foundDuplicate)
            break;
        if (list->indices[i] == -1) {
            if (*result == -1)
                *result = (int16_t)i;
            else
                foundDuplicate = true;
        }
    }
    if (!foundDuplicate && *result != -1)
        return true;
    return false;
}
}   // namespace f4m_141705380

// @f4 0x1417053d0
// BShkbUtils::RemoveControllersFunctor::operator()   bshkbutils.cpp:1170
namespace f4m_1417053e0 {
extern "C" void* NiObjectNET_GetController(void* self, const void* key);
extern "C" void NiObjectNET_RemoveController(void* self, void* entry);
extern "C" void* NiTransformController_ms_RTTI;

extern "C" void* BShkbUtils_RemoveControllersFunctor_op_call(void* self, void* obj)
{
    void* entry = NiObjectNET_GetController(obj, &NiTransformController_ms_RTTI);
    while (entry != nullptr) {
        NiObjectNET_RemoveController(obj, entry);
        entry = NiObjectNET_GetController(obj, &NiTransformController_ms_RTTI);
    }
    return nullptr;
}
}   // namespace f4m_1417053e0

// @f4 0x141705bb0
// BShkbUtils::RetrieveBindingFromContainer   bshkbutils.cpp:1689
namespace f4m_141705bc0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
};

struct Object2
{
    char pad0[48];
    Object3* volatile m30;
    int32_t m38;
};

struct Object3
{
    void* m0;
};

extern unsigned char hkaAnimationContainerClass[];
void* hkClass_getName(void*, Object*);
Object2* hkRootLevelContainer_findObjectByType(void*, void*, int);

uint32_t BShkbUtils_RetrieveBindingFromContainer(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    uint32_t ret_p2;
    {
      Object2* result2 = (Object2*)(hkRootLevelContainer_findObjectByType(apArg1, (hkClass_getName(hkaAnimationContainerClass, apArg2)), 0));
    if (result2 != 0)
    {
        if (result2->m38 > 0)
        {
            apArg2->m0 = result2->m30->m0;
        }
        ret_p2 = (((result2->m38))); goto exit_p2;
    }
    
}
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_141705bc0

// @f4 0x141705c20
// BShkbUtils::GraphTraverser::GraphTraverser   bshkbutils.cpp:1715
namespace f4m_141705c30 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* self);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* self, uint32_t size);
extern "C" void* BSTObjectArena_Reserve(void* self);
extern "C" void BSTBTreePolicy_SetAtImpl(void* self, void* a, void* b);

struct Cls_141705c30 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint8_t unk3c[4];
    uint8_t unk40[8];
    uint32_t unk48;
    uint32_t unk4c;
    void* unk50;
    void* unk58;
    uint32_t unk60;
};

extern "C" Cls_141705c30* BShkbUtils_GraphTraverser_ctor(Cls_141705c30* self, uint32_t arg2, void* arg3)
{
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->unk08 = nullptr;
    self->unk10 = &self->unk08;
    self->unk18 = nullptr;
    self->unk20 = nullptr;
    self->unk28 = nullptr;
    self->unk30 = nullptr;
    self->unk38 = 0;
    BSTObjectArenaScrapAllocBase_ctor(&self->unk40);
    self->unk48 = 0;
    self->unk4c = 6;
    self->unk50 = nullptr;
    self->unk58 = nullptr;
    void* rax = BSTObjectArenaScrapAlloc_Allocate(&self->unk40, 0x80);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 0x68) = 0;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x30) = nullptr;
    self->unk50 = rax;
    self->unk60 = arg2;
    if (arg3 != nullptr) {
        void* p = BSTObjectArena_Reserve(self);
        if (p != nullptr) {
            *reinterpret_cast<void**>(p) = arg3;
        }
        BSTBTreePolicy_SetAtImpl(&self->unk40, &arg3, &arg3);
    }
    return self;
}
}   // namespace f4m_141705c30

// @f4 0x141705cf0
// BShkbUtils::GraphTraverser::PushNode   bshkbutils.cpp:1725
namespace f4m_141705d00 {
extern bool BSTBTreePolicy_SetAtIfNotPresentImpl(void *collection, void **first, void **last);
extern void **BSTObjectArena_Reserve(void *owner);

// src: reasoned transfer of an accepted pointer into the next available slot.
uint32_t TransferAcceptedPointer(void *owner, void *value) {
  bool accepted = BSTBTreePolicy_SetAtIfNotPresentImpl(static_cast<uint8_t *>(owner) + 0x40,
                               &value, &value);
  if (accepted) {
    void **slot = BSTObjectArena_Reserve(owner);
    if (slot)
      *slot = value;
  }
  return accepted;
}
}   // namespace f4m_141705d00

// @f4 0x141705f90
// BShkbUtils::CreateBehaviorPrependedName   bshkbutils.cpp:1243
namespace f4m_141705fa0 {
// String pointer whose lowest bit is an ownership flag.
struct TaggedString {
    uintptr_t stringAndFlag;

    const char* c_str() const { return reinterpret_cast<const char*>(stringAndFlag & ~static_cast<uintptr_t>(1)); }
};

// Behavior graph node: reference-counted header, bindings, user data and name.
struct GraphNode {
    const void* const* vtable;    // 0x00
    uint32_t refCount;            // 0x08
    void* bindingSet;             // 0x10
    void* bindablesData;          // 0x18
    int32_t bindablesSize;        // 0x20
    int32_t bindablesCapacity;    // 0x24
    bool bindablesCached;         // 0x28
    bool enableChanged;           // 0x29
    uint64_t userData;            // 0x30
    TaggedString name;            // 0x38
};

// Fixed-capacity path text buffer.
struct PathText {
    void BSStringT_Set(const char* text, size_t length);   // Set
    void BSStringT_op_add(const char* text);                  // Append
};

// Builds "<parent name>/<name>", or just the name when there is no parent.
void BShkbUtils_CreateBehaviorPrependedName(const GraphNode* parent, const TaggedString& name, PathText& path)
{
    path.BSStringT_Set("", 0);
    if (parent) {
        path.BSStringT_op_add(parent->name.c_str());
        path.BSStringT_op_add("/");
    }
    path.BSStringT_op_add(name.c_str());
}
}   // namespace f4m_141705fa0

// @f4 0x141706010
// BShkbUtils::SetStateOfStateMachine   bshkbutils.cpp:1256
namespace f4m_141706020 {
struct ScriptRuntime;
struct ScriptFrame;
struct ScriptStack;

struct ScriptOwner
{
    uint8_t runtimeState[0x80];
    ScriptRuntime* runtime;
};

struct ScriptInvocation
{
    ScriptOwner* owner;
    ScriptRuntime* runtime;
    ScriptStack* stack;
    uint8_t executionState[0x28];
    bool suspended;
};

ScriptFrame* hkbBehaviorGraph_getNodeTemplate(ScriptRuntime* runtime, ScriptFrame* frame);
void hkbBehaviorGraph_setStateOfStateMachine(ScriptRuntime* runtime, ScriptStack* stack, ScriptFrame* frame,
                   uint32_t instruction, ScriptInvocation* invocation,
                   bool allowCallbacks, bool allowTasks, bool resume);

void BShkbUtils_SetStateOfStateMachine(ScriptInvocation* invocation, ScriptFrame* frame, uint32_t instruction)
{
    ScriptRuntime* runtime = invocation->runtime;
    ScriptStack* stack = invocation->stack;
    if (!runtime)
        runtime = invocation->owner->runtime;

    invocation->stack = 0;
    ScriptFrame* effectiveFrame = hkbBehaviorGraph_getNodeTemplate(runtime, frame);
    hkbBehaviorGraph_setStateOfStateMachine(runtime, stack, effectiveFrame, instruction, invocation, true, true, true);
    invocation->stack = stack;
    invocation->suspended = false;
}
}   // namespace f4m_141706020

// @f4 0x1417068a0
// `anonymous namespace'::BSResourceAssetLoader::unloadAsset   bshkbutils.cpp:1927
namespace f4m_1417068b0 {
// Does nothing (an empty override or callback).
void BSResourceAssetLoader_unloadAsset()
{
}
}   // namespace f4m_1417068b0

// @f4 0x1417068b0
// `anonymous namespace'::BSResourceAssetLoader::loadAssetFromStream   bshkbutils.cpp:1933
namespace f4m_1417068c0 {
// src: reasoned; a stub that reports no value.
int BSResourceAssetLoader_loadAssetFromStream()
{
    return 0;
}
}   // namespace f4m_1417068c0

// @f4 0x1417068c0
// `anonymous namespace'::BSResourceAssetLoader::AddHandle   bshkbutils.cpp:1828
namespace f4m_1417068d0 {
namespace
{
struct AnimDBHandle;
struct AssetEntry;
struct AssetArena;
}

void BSCRC32_GenerateCRC(uint32_t& arCRC, uint64_t auiValue, uint32_t auiSeed);
void* BSTObjectArena_Reserve_2(AssetArena* apArena);
AnimDBHandle& BSResource_RHandleType_op_assign(AnimDBHandle* apDest, const AnimDBHandle& arSrc);

namespace
{
struct AnimDBHandle
{
    void* pEntry;

    AnimDBHandle() : pEntry(0) {}
    AnimDBHandle& operator=(const AnimDBHandle& arOther)
    {
        return BSResource_RHandleType_op_assign(this, arOther);
    }
};

struct AssetEntry
{
    AssetEntry* pNext;
    AnimDBHandle Handle;
};

struct AssetArena
{
    void* pFirstPage;
    void* pCurrentPage;
    void* pFreeList;
    uint32_t uiAllocatedCount;
    uint32_t uiPageCapacity;
    void* pAllocatorData;
    uint64_t uiReservedA;
    uint64_t uiReservedB;
    uint64_t uiReservedC;

    void* Reserve()
    {
        return BSTObjectArena_Reserve_2(this);
    }
};

struct BSResourceAssetLoader
{
    void* pVftable;
    void* pContext;
    AssetArena Entries;
    AssetEntry** ppBuckets;
    AssetEntry* pLastEntry;
    uint64_t uiBucketCount;
    uint64_t uiEntryCount;
    bool bInitialized;
    bool bSkipLookup;

    bool AddHandle(AnimDBHandle& arHandle);
};

// src: PC_PDB_2019 0x1417068d0
bool BSResourceAssetLoader::AddHandle(AnimDBHandle& arHandle)
{
    uint32_t uiHash;
    BSCRC32_GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arHandle.pEntry), 0);
    AssetEntry** ppBucket = &ppBuckets[uiHash & 0x1ff];
    bool bAdded = true;
    if (!bSkipLookup)
    {
        for (AssetEntry* pEntry = *ppBucket; pEntry; pEntry = pEntry->pNext)
        {
            if (pEntry->Handle.pEntry == arHandle.pEntry)
            {
                pLastEntry = pEntry;
                bAdded = false;
                break;
            }
        }
    }
    if (bAdded)
    {
        AssetEntry* pNew = new (Entries.Reserve()) AssetEntry;
        pNew->pNext = *ppBucket;
        pNew->Handle = arHandle;
        *ppBucket = pNew;
        pLastEntry = pNew;
    }
    return bAdded;
}
}
}   // namespace f4m_1417068d0

// @f4 0x141706990
// `anonymous namespace'::LoadProjectData   bshkbutils.cpp:1943
namespace f4m_1417069a0 {
extern char hkbProjectDataClass[];

// The object queried; slot 4 creates a result for (first, second, context).
struct Builder1417069a0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* Create(void* first, void* second, void* context);
    char pad08[0x6a];
    bool succeeded;  // 72
};
void BSResourceAssetLoader_ReplicateLastLoadedHandle(Builder1417069a0* builder, void* argument);

// Create a result from (first, second) into `*result`, pass `argument` on, and report whether it succeeded.
bool LoadProjectData_f(void* first, void* second, Builder1417069a0* builder, void** result, void* argument)
{
    *result = builder->Create(first, second, hkbProjectDataClass);
    BSResourceAssetLoader_ReplicateLastLoadedHandle(builder, argument);
    return builder->succeeded;
}
}   // namespace f4m_1417069a0

// @f4 0x141706c50
// `anonymous namespace'::IDAllStateMachines   bshkbutils.cpp:2000
namespace f4m_141706c60 {
struct Iter_141706c60
{
    char pad[0x70];
};

struct Node_141706c60
{
    char pad[0x40];
    uint16_t index;   // 0x40
    uint8_t pad42;
    uint8_t kind;     // 0x43
};

struct Owner_141706c60
{
    char pad[0x98];
    uint32_t count;   // 0x98
    char pad2[0x1a8 - 0x9c];
    uint16_t total;   // 0x1a8
};

void BShkbUtils_GraphTraverser_ctor(Iter_141706c60* it, int mode, Owner_141706c60* owner) throw();
Node_141706c60* BShkbUtils_GraphTraverser_Next(Iter_141706c60* it) throw();
Node_141706c60* BSBehaviorGraphSwapUtils_GetTemplateStateMachine() throw();
void BSTBTreePolicy_dtor(void* p) throw();
void BSTObjectArena_dtor(Iter_141706c60* it) throw();

void IDAllStateMachines_f(Owner_141706c60* owner)
{
    Iter_141706c60 it;
    BShkbUtils_GraphTraverser_ctor(&it, 4, owner);
    uint16_t n = 0;
    for (Node_141706c60* node = BShkbUtils_GraphTraverser_Next(&it); node; node = BShkbUtils_GraphTraverser_Next(&it))
    {
        if (node->kind == 8 && node != BSBehaviorGraphSwapUtils_GetTemplateStateMachine())
        {
            node->index = n;
            ++n;
        }
    }
    owner->total = n;
    owner->count = 0;
    BSTBTreePolicy_dtor((char*)&it + 0x40);
    BSTObjectArena_dtor(&it);
}
}   // namespace f4m_141706c60

// @f4 0x141706d00
// `anonymous namespace'::LoadSingleBehavior   bshkbutils.cpp:2024
namespace f4m_141706d10 {
struct State_141706d10 {
    char unk00[0x58];
    unsigned int count;  // 58
};

struct Object_141706d10 {
    char unk00[0xc8];
    State_141706d10* state;  // c8
};

Object_141706d10* LoadBehaviorHelper(void* a, void* b);

// src: reasoned; clears the +0x58 counter of the state of what LoadBehaviorHelper finds. Name unknown.
Object_141706d10* LoadSingleBehavior_f(void* a, void* b)
{
    Object_141706d10* object = LoadBehaviorHelper(a, b);
    if (object) {
        State_141706d10* state = object->state;
        if (state) {
            state->count = 0;
        }
    }
    return object;
}
}   // namespace f4m_141706d10

// @f4 0x141707040
// `anonymous namespace'::SetupIDToStateMachineTemplateMap   bshkbutils.cpp:2427
namespace f4m_141707050 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class K>
struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    unsigned int insert(hkMemoryAllocator& alloc, K key, V value) throw();
};

class hkbNode
{
public:
    char pad00[0x40];
    uint16_t m_id;          // 0x40
    char pad42;
    uint8_t m_type;         // 0x43
};

class hkbGenerator : public hkbNode {};

struct GlobalTransitionData_stub
{
    char pad00[0x50];
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_map;    // 0x50
};

struct BSTObjectArenaScrapAlloc {};

template <class T>
struct BSTScrapSet
{
    struct Entry {};
};

template <class T, class A, int N>
class BSTObjectArena
{
public:
    ~BSTObjectArena() throw();
    char pad[0x40];
};

template <class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy
{
public:
    ~BSTBTreePolicy() throw();
    char pad[0x30];
};

namespace BShkbUtils {

class GraphTraverser
{
public:
    GraphTraverser(int flags, hkbNode* root) throw();
    hkbNode* Next() throw();

    BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> Arena;
    BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> Policy;
};

}

class hkbBehaviorGraph : public hkbGenerator
{
public:
    char pad44[0xc0 - 0x44];
    hkbGenerator* m_rootGenerator;                  // 0xc0
    char padc8[0xe8 - 0xc8];
    GlobalTransitionData_stub* m_globalTransitionData;  // 0xe8
};

namespace {

// src: PC_PDB_2019 0x141707050
void SetupIDToStateMachineTemplateMap(hkbBehaviorGraph& arRootGraph)
{
    BShkbUtils::GraphTraverser traverser(0, arRootGraph.m_rootGenerator);
    GlobalTransitionData_stub* pData = arRootGraph.m_globalTransitionData;
    if (pData)
    {
        bool done = false;
        while (!done)
        {
            hkbNode* pNode = traverser.Next();
            if (!pNode)
                done = true;
            else if (pNode->m_type == 8)
                pData->m_map.insert(hkContainerHeapAllocator::get(), pNode->m_id, (unsigned __int64)pNode);
        }
    }
}

}
}   // namespace f4m_141707050

// @f4 0x1417070d0
// `anonymous namespace'::CompileBehaviorExpressions   bshkbutils.cpp:2492
namespace f4m_1417070e0 {
struct Object;
struct Localm18;
struct Local8;

struct Object
{
	char pad00[0x80];
	unsigned __int64 u80;
};

#pragma pack(push, 1)
struct Localm18
{
	float f0;
	unsigned int u4;
	unsigned char u8;
	unsigned int u9;
};
#pragma pack(pop)

struct Local8
{
	void** pVtable;
};

extern void* DAT_142dc1d70[];
void BShkbUtils_GraphInspection(void*, Object*, void*);

void CompileBehaviorExpressions_f(Object* apThis)
{
	Localm18 kLocalm18;
	Local8 kLocal8;
	if (apThis->u80)
	{
	kLocalm18.u4 = 0x1010100;
	kLocalm18.f0 = 0.0f;
	kLocal8.pVtable = DAT_142dc1d70;
	kLocalm18.u9 = 0x101;
	kLocalm18.u8 = 1;
	BShkbUtils_GraphInspection(&kLocalm18, apThis, &kLocal8);
	}
}
}   // namespace f4m_1417070e0

// @f4 0x1417073c0
// `anonymous namespace'::LoadRigHelper   bshkbutils.cpp:2190
namespace f4m_1417073d0 {
class hkaSkeleton;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbGeneratorOutput;
class hkRootLevelContainer;

class hkClass
{
public:
    const char* getName() const;
};

class hkRootLevelContainer
{
public:
    void* findObjectByType(const char* typeName, const void* objectToStartAfter) const;
};

class hkaAnimationContainer : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<hkaSkeleton> > m_skeletons;
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual const hkaSkeleton* getSkeleton() const;
};

class hkbAssetLoader : public hkReferencedObject
{
public:
    virtual hkRootLevelContainer* loadAsset(const char* rootPath, const char* filename, const hkClass* expectedClass);
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
};

extern "C" {
    extern const hkClass hkRootLevelContainerClass;
    extern const hkClass hkaAnimationContainerClass;
    void LoadRagdoll(hkbCharacter& arhkbCharacter, hkRootLevelContainer* apContainer);
}

namespace {
// src: PC_PDB_2019 0x1417073d0
hkaSkeleton const* LoadRigHelper(char const* apRootPath, char const* apRigFilename, hkbAssetLoader& arhkbAssetLoader, hkbCharacter& arhkbCharacter)
{
    hkaSkeleton const* pSkeleton = 0;
    hkRootLevelContainer* pContainer = arhkbAssetLoader.loadAsset(apRootPath, apRigFilename, &hkRootLevelContainerClass);
    if (pContainer)
    {
        hkaAnimationContainer* pAnimContainer = static_cast<hkaAnimationContainer*>(
            pContainer->findObjectByType(hkaAnimationContainerClass.getName(), 0));
        LoadRagdoll(arhkbCharacter, pContainer);
        if (pAnimContainer && pAnimContainer->m_skeletons.getSize() > 0)
        {
            const hkaSkeleton* pRagdollSkeleton = arhkbCharacter.m_ragdollInterface
                ? arhkbCharacter.m_ragdollInterface->getSkeleton()
                : 0;
            for (int i = 0; i < pAnimContainer->m_skeletons.getSize() && !pSkeleton; ++i)
            {
                if (pRagdollSkeleton != pAnimContainer->m_skeletons[i])
                {
                    pSkeleton = pAnimContainer->m_skeletons[i];
                }
            }
        }
    }
    return pSkeleton;
}
}
}   // namespace f4m_1417073d0

// @f4 0x1417074a0
// `anonymous namespace'::LoadRig   bshkbutils.cpp:2231
namespace f4m_1417074b0 {
class hkaBone;
class hkaSkeleton;
class hkbAnimationBindingSet;
class hkbAssetLoader;
class hkbBehaviorGraph;
class hkbCharacterControllerDriver;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbCharacterStringData;
class hkbDockingDriver;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGeneratorOutput;
class hkbHandIkDriver;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbProjectStringData;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbSpatialQueryInterface;
class hkbWorld;
struct hkaBoneAttachment;

class hkbCharacterStringData : public hkReferencedObject
{
public:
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
	hkStringPtr m_name;
	hkStringPtr m_rigName;
};

class hkbProjectStringData : public hkReferencedObject
{
public:
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	hkStringPtr m_animationPath;
	hkStringPtr m_behaviorPath;
	hkStringPtr m_characterPath;
};

class hkbCharacterData : public hkReferencedObject
{
public:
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
	hkRefPtr<hkbCharacterStringData> m_stringData;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
	uint64_t unk10;
	uint64_t unk18;
	hkRefPtr<const hkaSkeleton> m_animationSkeleton;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	hkRefPtr<hkbCharacterData> m_data;
};

class hkbCharacter : public hkReferencedObject
{
public:
	hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
	unsigned __int64 m_userData;
	short m_currentLod;
	short m_numTracksInLod;
	hkbGeneratorOutput* m_generatorOutput;
	hkStringPtr m_name;
	hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
	hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
	hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
	hkRefPtr<hkbFootIkDriver> m_footIkDriver;
	hkRefPtr<hkbHandIkDriver> m_handIkDriver;
	hkRefPtr<hkbDockingDriver> m_dockingDriver;
	hkRefPtr<hkReferencedObject> m_aiControlDriver;
	hkRefPtr<hkbCharacterSetup> m_setup;
	hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
	hkRefPtr<hkbProjectData> m_projectData;
	hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
	hkbSpatialQueryInterface* m_spatialQueryInterface;
	hkbWorld* m_world;
	hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;
	hkbEventQueue* m_eventQueue;
	void* m_characterLuaState;
	hkbProjectAssetManager* m_assetManager;
	int m_capabilities;
	int m_effectiveCapabilities;

	inline hkbCharacterData* getData() const
	{
		if (m_setup)
			return m_setup->m_data;
		return nullptr;
	}
};

class hkbProjectData : public hkReferencedObject
{
public:
	hkVector4f m_worldUpWS;
	hkRefPtr<hkbProjectStringData> m_stringData;
	signed char m_defaultEventMode;
};

class hkbAssetLoader : public hkReferencedObject
{
};

class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;
	hkArray<short, hkContainerHeapAllocator> m_parentIndices;
	hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
	hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
	hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
	hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
};

template<class T0, int I0>
class FixedLengthMemoryManagementPol
{
public:
	FixedLengthMemoryManagementPol() {}

	T0 pMemberString[I0];
};

template<class T0, int I0, template<class, int> class T1>
class BSStringT : private T1<T0, I0>
{
public:
	BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

	~BSStringT() {}

	const char* QString() const { return pString ? pString : ""; }

	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
};

template<int I0>
class BSStaticStringT : public BSStringT<char, I0, FixedLengthMemoryManagementPol>
{
public:
	BSStaticStringT() {}
};

namespace FilePathUtilities
{
	bool Join(const char* apPath1, const char* apPath2, BSStaticStringT<260>& arOut);
}

namespace
{
const hkaSkeleton* LoadRigHelper(const char* apCharacterPath, const char* apRigName, hkbAssetLoader& arAssetLoader, hkbCharacter& arCharacter);

// src: PC_PDB_2019 0x1417074b0
bool LoadRig(const char* apRootPath, hkbProjectData& arhkbProjectData, hkbCharacter& arhkbCharacter, hkbAssetLoader& arhkbAssetLoader)
{
	bool bSuccess = false;
	hkbProjectStringData* pProjectStringData = arhkbProjectData.m_stringData.val();
	hkbCharacterData* pCharacterData = arhkbCharacter.getData();
	if (pCharacterData)
	{
		hkbCharacterStringData* pStringData = pCharacterData->m_stringData.val();
		if (pStringData)
		{
			const char* pCharacterPath = pProjectStringData->m_characterPath.cString();
			BSStaticStringT<260> scharacterPath;
			FilePathUtilities::Join(apRootPath, pCharacterPath, scharacterPath);
			arhkbCharacter.m_setup->m_animationSkeleton = LoadRigHelper(scharacterPath.QString(), pStringData->m_rigName.cString(), arhkbAssetLoader, arhkbCharacter);
			const hkaSkeleton* pSkeleton = arhkbCharacter.m_setup->m_animationSkeleton;
			bSuccess = pSkeleton && pSkeleton->m_floatSlots.getSize() == pSkeleton->m_referenceFloats.getSize();
		}
	}
	return bSuccess;
}
}
}   // namespace f4m_1417074b0

// @f4 0x141707920
// `anonymous namespace'::LoadAnimationClips   bshkbutils.cpp:2259
namespace f4m_141707930 {
// Forward declarations (not in shared headers, Q5 flagged)
struct hkReferencedObject { };
struct hkStringPtr { const char *m_stringAndFlag; };

struct hkbProjectStringData : hkReferencedObject
{
    char pad_10[0x50]; // up to m_animationPath at offset 0x50
    hkStringPtr m_animationPath;
};

struct hkbCharacterStringData : hkReferencedObject { };
struct hkbBehaviorGraph : hkReferencedObject { };
struct hkbAssetLoader : hkReferencedObject { };
struct hkbAnimationBindingSet : hkReferencedObject { };
struct hkaSkeleton : hkReferencedObject { };

struct hkbProjectData : hkReferencedObject
{
    char pad_10[0x20]; // up to m_stringData at offset 0x20
    hkbProjectStringData *m_stringData;
};

struct hkbCharacterData : hkReferencedObject
{
    char pad_10[0xB0]; // up to m_stringData at offset 0xB0
    hkbCharacterStringData *m_stringData;
};

struct __declspec(align(8)) BSStaticStringT_260
{
    char pMemberString[260];
    char *pString;
    unsigned __int16 sLen;
    unsigned __int16 sMaxLen;
};

// Callees
void FilePathUtilities_Join(const char *apRootPath, const char *apPath, BSStaticStringT_260 *apResult); // FilePathUtilities::Join
void LoadClipsHelper_f( // LoadClipsHelper
    hkbCharacterStringData *m_pntr,
    hkbAnimationBindingSet *arBindingSet,
    hkbAssetLoader *arhkbAssetLoader,
    hkbBehaviorGraph *arhkbBehavior,
    const char *apAnimationPath,
    void *arAnnotationToEventIdMap,
    const hkaSkeleton *apSkeleton,
    bool *arbHasUserControlledGenerators);

// DAT from DECLS.txt
extern const unsigned char DAT_142c4bb83[];

void LoadAnimationClips_f(
    const char *apRootPath,
    const hkbProjectData *arhkbProjectData,
    const hkbCharacterData *arhkbCharacterData,
    hkbBehaviorGraph *arhkbBehavior,
    hkbAssetLoader *arhkbAssetLoader,
    void *arAnnotationToEventIdMap,
    hkbAnimationBindingSet *arBindingSet,
    const hkaSkeleton *apSkeleton,
    bool *arbHasUserControlledGenerators)
{
    BSStaticStringT_260 sanimationPath;
    sanimationPath.pString = nullptr;
    sanimationPath.sLen = 0;
    sanimationPath.sMaxLen = 0;

    const char *apAnimationPath = (const char *)((unsigned __int64)
        arhkbProjectData->m_stringData->m_animationPath.m_stringAndFlag
        & 0xFFFFFFFFFFFFFFFEULL);

    FilePathUtilities_Join(apRootPath, apAnimationPath, &sanimationPath);

    hkbCharacterStringData *m_pntr = arhkbCharacterData->m_stringData;
    if (m_pntr != nullptr)
    {
        if (sanimationPath.pString != nullptr)
            apAnimationPath = sanimationPath.pString;

        const char *pPath = (sanimationPath.pString != nullptr) ? sanimationPath.pString : (const char *)DAT_142c4bb83;

        LoadClipsHelper_f(
            m_pntr,
            arBindingSet,
            arhkbAssetLoader,
            arhkbBehavior,
            pPath,
            arAnnotationToEventIdMap,
            apSkeleton,
            arbHasUserControlledGenerators);
    }
}
}   // namespace f4m_141707930

// @f4 0x141708890
// `anonymous namespace'::GetInformationFromTransitionInfoHelper   bshkbutils.cpp:2630
namespace f4m_1417088a0 {
struct NodeEntry_1417088a0;

struct StateMachine_1417088a0
{
    uint8_t unk00[0x42];                 
    uint8_t kind;                        
    uint8_t unk43[0x8d];                 
    NodeEntry_1417088a0** nodes;         
};

struct NodeEntry_1417088a0
{
    uint8_t unk00[0x58];                 
    void* value;                         
};

struct Info_1417088a0
{
    uint8_t unk00[0x20];                 
    void* context;                       
    uint8_t unk28[0xc];                  
    int32_t stateId;                     
    uint8_t unk38[4];                    
    int32_t stateId2;                    
    uint8_t unk40[2];                    
    uint16_t unk42_0 : 13;               
    uint16_t useTransition : 1;          
    uint16_t unk42_2 : 2;                
};

struct Context_1417088a0
{
    uint8_t unk00[0x43];                 
    uint8_t kind;                        
    uint8_t unk44[0x64];                 
    void* value;                         
};

struct Output_1417088a0
{
    StateMachine_1417088a0* node;        
    void* extra;                         
    void* additional;                    
    int32_t stateId;                     
};

struct Transition_1417088a0
{
    void* node;                          
    void* extra;                         
    uint8_t unk10[0x10];                 
    int32_t** stateTable;                
    uint8_t unk28[8];                    
};

struct Map_1417088a0
{
    uint8_t unk00[1];                    
};

struct GlobalTransitionData_1417088a0
{
    uint8_t unk00[0x10];                 
    Transition_1417088a0* transitions;   
    int32_t count;                       
    uint8_t unk1c[0x14];                 
    Map_1417088a0 map;                   
};

struct BehaviorGraph_1417088a0;

int hkbStateMachine_getStateIndex(StateMachine_1417088a0* machine, int stateId);
const GlobalTransitionData_1417088a0* hkbBehaviorGraph_getGlobalTransitionData(const BehaviorGraph_1417088a0* graph);
const void* hkbBehaviorGraph_getNodeTemplate(const BehaviorGraph_1417088a0* graph, const StateMachine_1417088a0* node);
uint64_t hkMapBase_getWithDefault(const Map_1417088a0* map, const void* key, uint64_t fallback);

bool GetInformationFromTransitionInfoHelper_f(StateMachine_1417088a0* machine, BehaviorGraph_1417088a0* graph,
                   void* extra, const Info_1417088a0* info, Output_1417088a0* output)
{
    int stateId = info->stateId;
    int stateId2 = -1;
    StateMachine_1417088a0* node = machine;
    void* extraValue = extra;

    if (info->useTransition)
    {
        int stateIndex = hkbStateMachine_getStateIndex(machine, stateId);
        if (hkbBehaviorGraph_getGlobalTransitionData(graph))
        {
            const GlobalTransitionData_1417088a0* data = hkbBehaviorGraph_getGlobalTransitionData(graph);
            const void* key;
            if (machine->kind == 2)
                key = hkbBehaviorGraph_getNodeTemplate(graph, machine);
            else
                key = machine;

            int index = (int)hkMapBase_getWithDefault(&data->map, key, (uint64_t)-1);
            if (index >= 0 && index < data->count)
            {
                const Transition_1417088a0* transition = data->transitions + index;
                if (transition && transition->stateTable)
                {
                    int next = (*transition->stateTable)[stateIndex];
                    if (next != -1)
                    {
                        const Transition_1417088a0* nextTransition = data->transitions + next;
                        void* found = nextTransition->node;
                        extraValue = nextTransition->extra;
                        if (found)
                        {
                            node = (StateMachine_1417088a0*)found;
                            stateId2 = info->stateId2;
                        }
                    }
                }
            }
        }
    }

    if (node)
    {
        if (hkbStateMachine_getStateIndex(machine, stateId) < 0)
            return false;
        if (stateId2 != -1 && hkbStateMachine_getStateIndex(node, stateId2) < 0)
            return false;

        output->node = node;
        output->extra = extraValue;
        output->stateId = stateId;

        const Context_1417088a0* context = (const Context_1417088a0*)info->context;
        if (context && context->kind == 0x31)
        {
            output->additional = context->value;
            return true;
        }

        if (stateId2 >= 0)
            stateId = stateId2;
        int tableIndex = hkbStateMachine_getStateIndex(node, stateId);
        NodeEntry_1417088a0* entry = node->nodes[tableIndex];
        if (entry)
            output->additional = entry->value;
        return true;
    }
    return false;
}
}   // namespace f4m_1417088a0

// @f4 0x141708c50
// `anonymous namespace'::GetMachineAndIDFromTransitionInfo   bshkbutils.cpp:2589
namespace f4m_141708c60 {
// src: PC_PDB_2019 0x141708c60

// ---------------------------------------------------------------------------
// Havok behavior graph types. Only the parts these three utilities touch are
// declared: the node tree the transition lookup walks and the transition
// record itself.
// ---------------------------------------------------------------------------

template <typename T>
struct hkMapOperations;

template <typename KEY, typename VALUE, typename OPS>
class hkMapBase
{
public:
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 defaultValue) const;

    void* m_elements;      // 0x00
    int m_numElements;     // 0x08
    int m_hashMod;         // 0x0c
};

template <typename T>
class hkArray
{
public:
    T& operator[](int index) { return m_data[index]; }
    const T& operator[](int index) const { return m_data[index]; }
    int getSize() const { return m_size; }

    T* m_data;             // 0x00
    int m_size;            // 0x08
    int m_capacity;        // 0x0c
};

template <typename ENUM, typename STORAGE>
class hkFlags
{
public:
    ENUM get() const { return (ENUM)m_storage; }

    STORAGE m_storage;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_referenceCount;      // 0x08
    unsigned int m_memSizeAndFlags;     // 0x0c
};

class hkbBindable : public hkReferencedObject
{
public:
    void* m_variableBindingSet;         // 0x10
    void* m_bindingData;                // 0x18
    int m_numBindings;                  // 0x20
    int m_bindingCapacityAndFlags;      // 0x24
    bool m_areBindingsFinalized;        // 0x28
};

class hkStringPtr
{
public:
    void* m_data;
};

// How a node relates to the template graph it was cloned from.
enum hkbCloneState
{
    CLONE_STATE_ACTIVE = 0,
    CLONE_STATE_TEMPLATE = 1,
    CLONE_STATE_CLONE = 2
};

class hkbNode : public hkbBindable
{
public:
    unsigned __int64 m_userData;        // 0x30
    hkStringPtr m_name;                 // 0x38
    unsigned short m_id;                // 0x40
    signed char m_cloneState;           // 0x42
    unsigned char m_type;               // 0x43
    void* m_nodeInfo;                   // 0x48
};

class hkbGenerator : public hkbNode
{
};

class hkbBehaviorGraph;

class hkbStateMachine : public hkbGenerator
{
public:
    class TimeInterval
    {
    public:
        float m_enterTime;              // 0x00
        float m_exitTime;               // 0x04
        float m_minimumTransitionTime;  // 0x08
        float m_maximumTransitionTime;  // 0x0c
    };

    class TransitionInfo
    {
    public:
        enum TransitionFlags
        {
            FLAG_USE_TRIGGER_INTERVAL = 1,
            FLAG_USE_INITIATE_INTERVAL = 2,
            FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE = 4,
            FLAG_DISABLE_CONDITION = 8,
            FLAG_ENABLE_EVENT_TRIGGER = 0x10,
            FLAG_IS_GLOBAL = 0x2000
        };

        TimeInterval m_triggerInterval;             // 0x00
        TimeInterval m_initiateInterval;            // 0x10
        void* m_transition;                         // 0x20
        void* m_condition;                          // 0x28
        int m_eventId;                              // 0x30
        int m_toStateId;                            // 0x34
        int m_fromNestedStateId;                    // 0x38
        int m_toNestedStateId;                      // 0x3c
        short m_priority;                           // 0x40
        hkFlags<TransitionFlags, unsigned short> m_flags;    // 0x42
    };

    int getStateIndex(int stateId) const;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    // The root graph's table of the transitions that live above every state
    // machine in the behavior.
    class GlobalTransitionData
    {
    public:
        // One state machine of the behavior: the machine, the graph it belongs
        // to, and the table that turns one of its state indices into the entry
        // of the machine that actually owns that state.
        struct StateMachineData
        {
            hkbStateMachine* m_stateMachine;    // 0x00
            hkbBehaviorGraph* m_behaviorGraph;  // 0x08
            void* m_transitionInfoArray;        // 0x10
            void* m_stateIdToIndexMap;          // 0x18
            hkArray<int>* m_stateToMachineIndex;    // 0x20
            void* m_wildcardTransitionInfoArray;    // 0x28
        };

        virtual ~GlobalTransitionData();

        unsigned int m_referenceCount;      // 0x08
        unsigned int m_memSizeAndFlags;     // 0x0c
        hkArray<StateMachineData> m_stateMachineData;   // 0x10
        hkArray<int> m_unused;              // 0x20
        hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_nodeToMachineIndex;    // 0x30
    };

    const GlobalTransitionData* getGlobalTransitionData() const;
    hkbNode* getNodeTemplate(const hkbNode* node) const;
};

namespace
{
    // Resolves a transition record to the state machine that owns its target
    // state. For a global transition the record's target lives in the root
    // graph's global transition table, so the machine and graph are taken from
    // there; otherwise the passed-in machine and graph are returned untouched.
    bool GetMachineAndIDFromTransitionInfo(
        hkbStateMachine& arStateMachine,
        const hkbBehaviorGraph& arRootGraph,
        hkbBehaviorGraph* apLocalBehavior,
        const hkbStateMachine::TransitionInfo& arTransitionInfo,
        BSTTuple<hkbStateMachine*, hkbBehaviorGraph*>& arMachine,
        int& ariToStateID,
        int& ariToNestedID)
    {
        arMachine.first = &arStateMachine;
        arMachine.second = apLocalBehavior;

        const int toStateId = arTransitionInfo.m_toStateId;
        ariToStateID = toStateId;

        if (arTransitionInfo.m_flags.get() & hkbStateMachine::TransitionInfo::FLAG_IS_GLOBAL)
        {
            const int stateIndex = arStateMachine.getStateIndex(toStateId);

            if (arRootGraph.getGlobalTransitionData())
            {
                const hkbBehaviorGraph::GlobalTransitionData* pData = arRootGraph.getGlobalTransitionData();

                // A clone is looked up through the template it came from; a
                // template is its own key.
                const hkbNode* pNodeTemplate = arMachine.first;
                if (pNodeTemplate->m_cloneState == CLONE_STATE_CLONE)
                    pNodeTemplate = arRootGraph.getNodeTemplate(pNodeTemplate);

                const int machineIndex =
                    (int)pData->m_nodeToMachineIndex.getWithDefault((unsigned __int64)pNodeTemplate, (unsigned __int64)-1);

                if (machineIndex >= 0 && machineIndex < pData->m_stateMachineData.getSize())
                {
                    const hkbBehaviorGraph::GlobalTransitionData::StateMachineData* pEntry =
                        &pData->m_stateMachineData[machineIndex];

                    if (pEntry && pEntry->m_stateToMachineIndex)
                    {
                        const int nestedIndex = (*pEntry->m_stateToMachineIndex)[stateIndex];

                        if (nestedIndex != -1)
                        {
                            hkbStateMachine* pNestedMachine = pData->m_stateMachineData[nestedIndex].m_stateMachine;

                            arMachine.second = pData->m_stateMachineData[nestedIndex].m_behaviorGraph;

                            if (pNestedMachine)
                            {
                                arMachine.first = pNestedMachine;
                                ariToNestedID = arTransitionInfo.m_toNestedStateId;
                            }
                        }
                    }
                }
            }
        }

        return arMachine.first != 0;
    }
}
}   // namespace f4m_141708c60

// @f4 0x141708d70
// <lambda_dedab0636b564800e92c25821f2bb8cd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141708d80 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_dedab063_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141708d80

// @f4 0x141708e00
// <lambda_7df6889eac5ddc7733f31bb28685375f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141708e10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7df6889e_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141708e10

// @f4 0x141708e50
// <lambda_7df6889eac5ddc7733f31bb28685375f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141708e60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7df6889e(ManagedObject* const& object)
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
}   // namespace f4m_141708e60

// @f4 0x141709170
// AllocateSufficient<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryDB<   bstarrayalg.h:162
namespace f4m_141709180 {
// A BSTArray of pointers: the heap block, its capacity and the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                  uint32_t capacity, uint32_t requested, uint32_t elementSize);

// Grows the array so that additionalCount more pointers fit, if they do not already.
void AllocateSufficient_f(PointerArray* array, uint32_t additionalCount)
{
    uint32_t requested = array->size + additionalCount;
    if (requested > array->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
        BSTArrayBase_SetAllocSize(&array->size, &allocator, array->capacity, requested, sizeof(void*));
    }
}
}   // namespace f4m_141709180

// @f4 0x1417091b0
// ArrayPartitionRecursive<BSBoneLODSetting,ArrayQuickSortFunctor<BSBoneLODSetting>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_1417091c0 {
// src: PC_PDB_2019 0x1417091c0

struct BSBoneLODSetting {
	float fDistanceSquared;
	unsigned short usBoneCount;
	bool bFootIKEnabled;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor;

template <>
struct ArrayQuickSortFunctor<BSBoneLODSetting> {
	int operator()(const BSBoneLODSetting& arLeft, const BSBoneLODSetting& arRight) const
	{
		if (arLeft.fDistanceSquared <= arRight.fDistanceSquared)
			return 0;
		return 1;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			unsigned __int64* pLeft = reinterpret_cast<unsigned __int64*>(&arArray[uiLow]);
			unsigned __int64* pRight = reinterpret_cast<unsigned __int64*>(&arArray[uiHigh]);
			unsigned __int64 kTemp = *pLeft;
			*pLeft = *pRight;
			*pRight = kTemp;
		}
	}
	unsigned __int64* pFirst = reinterpret_cast<unsigned __int64*>(&arArray[aiLowIndex]);
	unsigned __int64* pLast = reinterpret_cast<unsigned __int64*>(&arArray[uiHigh]);
	unsigned __int64 kTemp = *pFirst;
	*pFirst = *pLast;
	*pLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSBoneLODSetting, ArrayQuickSortFunctor<BSBoneLODSetting>, BSTArrayHeapAllocator>(BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>&, const ArrayQuickSortFunctor<BSBoneLODSetting>&, unsigned int, unsigned int);
}   // namespace f4m_1417091c0

// @f4 0x141709360
// BSCRC32::CRC<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> *>   bscrc32.h:107
namespace f4m_141709370 {
// Computes a table-driven check value from a 64-bit key and a 32-bit seed.
// BSCRC32_GenerateCRC writes the result through its out pointer.

int BSCRC32_GenerateCRC(int* out, uint64_t key, int seed);

int BSCRC32_CRC(const uint64_t* owner, int seed)
{
    int result;
    BSCRC32_GenerateCRC(&result, *owner, seed);
    return result;
}
}   // namespace f4m_141709370

// @f4 0x141709380
// BSCRC32::CRC<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> *>   bscrc32.h:96
namespace f4m_141709390 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_141709390

// @f4 0x141709490
// Find<LoadedBehavior,ArrayEqualFunctor<LoadedBehavior,LoadedBehavior>,BSTObjectArenaScrapAlloc,LoadedBehavior,32>   bstarrayalg.h:226
namespace f4m_1417094a0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock1417094a0 {
    void* items[32];
    PointerBlock1417094a0* next;
};

struct SegmentIterator1417094a0 {
    void** current;
    PointerBlock1417094a0* block;

    SegmentIterator1417094a0(void** position, PointerBlock1417094a0* owner) : current(position), block(owner) {}
    SegmentIterator1417094a0(const SegmentIterator1417094a0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray1417094a0 {
    void* unk00;
    PointerBlock1417094a0* readBlock;
    void* unk10;
    PointerBlock1417094a0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock1417094a0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator1417094a0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator1417094a0(Normalize(writeCursor), 0)
                                         : SegmentIterator1417094a0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_1417094a0(SegmentedPointerArray1417094a0* array, void* const* value)
{
    int index = 0;
    SegmentIterator1417094a0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock1417094a0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_1417094a0

// @f4 0x1417095d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStr   bstscattertable.h:1520
namespace f4m_1417095e0 {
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
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: state names to ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class StateTable {
public:
    struct Entry {
        BSFixedString key;
        int32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BShkbUtils::CreateStateArrayFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BShkbUtils {
// Puts each state in an array.  src: modding community (Buffout 4 PDB, name)
struct CreateStateArrayFunctor {
    // CreateStateArrayFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BShkbUtils_CreateStateArrayFunctor_op_call(BSFixedString& key, int32_t value);

    BSContainer::ForEachResult operator()(BSFixedString& key, int32_t& value) { return BShkbUtils_CreateStateArrayFunctor_op_call(key, value); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void StateTable::BSTScatterTableBase_ForEachImpl<BShkbUtils::CreateStateArrayFunctor>(BShkbUtils::CreateStateArrayFunctor& functor)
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
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1417095e0

// @f4 0x141709750
// BSTBTreePolicy<hkbNode *,hkbNode *,BSTScrapSet<hkbNode *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<hkbNode *,hkbNode *,BSTScrapSet<hkbNode *>::Entry,BSTObjectArenaScrapAlloc,   bstbtree.h:531
namespace f4m_141709760 {
class hkbNode;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    hkbNodeScrapTree;

template <>
class BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef hkbNode *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *BSTBTreePolicy_NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the hkbNode * scrap set.
template <>
bool hkbNodeScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = BSTBTreePolicy_NewNode();
  if (hi < Half) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_141709760

// @f4 0x141709c50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:962
namespace f4m_141709c60 {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct MapEntry_141709c60
{
    BSFixedString key;              // 0x00
    BSFixedString value;            // 0x08
    MapEntry_141709c60* next;       // 0x10
};

// src: reasoned name
struct HashMap_141709c60
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_141709c60* buckets;    // 0x20
};

typedef void (*EntryCallback_141709c60)(MapEntry_141709c60* entry, BSFixedString* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable(HashMap_141709c60* map, EntryCallback_141709c60 callback, bool freeBuckets)
{
    MapEntry_141709c60* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_141709c60

// @f4 0x141709f30
// `anonymous namespace'::LinkBehaviorReferencesInternal<BSTSmallArrayHeapAllocator<8> >   bshkbutils.cpp:464
namespace f4m_141709f40 {
struct State_1417039f0;

struct LoadedBehaviors_141709f40 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint32_t count;      
};

struct ScrapAllocator_141709f40 {
    uint64_t unk00;      
    void* data;          
    uint32_t capacity;   
};

struct LinkedBehaviorA_141709f40 {
    ScrapAllocator_141709f40 allocator;     
    BSTArrayBase base;                      
};

struct AllocatorFunctor_141709f40 {
    void** vtable;                          
    ScrapAllocator_141709f40* allocator;    
};

struct RefObject_141709f40 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    union {
        uint32_t countWord;     
        struct {
            uint16_t refCount;  
            uint16_t unk0a;     
        };
    };
};

extern void* DAT_142c49db8[4];

void BSTArrayBase_ctor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, AllocatorFunctor_141709f40* functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator_141709f40* allocator);
void LinkBehaviorReferencesInternalHelper_f(State_1417039f0* root, LoadedBehaviors_141709f40* loaded, uint8_t setIDs, uint8_t prefix, ScrapAllocator_141709f40* allocator, uint16_t* local, uint8_t assignClips);

static inline bool DecRefCount_141709f40(RefObject_141709f40* object)
{
    uint32_t oldCount;
    uint32_t delta;
    uint32_t newCount;
    do {
        oldCount = object->countWord;
        delta = (oldCount - 1) ^ oldCount;
        newCount = oldCount ^ (delta & 0xffffu);
    } while (_InterlockedCompareExchange((long*)&object->countWord, (long)newCount, (long)oldCount) != (long)oldCount);
    return (uint16_t)newCount == 0;
}

// src: PC_PDB_2019 0x141709f40
void LinkBehaviorReferencesInternal_f(State_1417039f0* arRoot, void* arLoadedSubBehaviorA, uint8_t abSetIDs, uint8_t ucNodeIDPrefix, uint8_t abAssignClipGeneratorsAsQuerySingletonC)
{
    uint32_t uscount = ((LoadedBehaviors_141709f40*)arLoadedSubBehaviorA)->count;

    LinkedBehaviorA_141709f40 linked;
    linked.allocator.unk00 = 0;
    linked.allocator.data = 0;
    linked.allocator.capacity = 0;

    BSTArrayBase_ctor(&linked.base);

    AllocatorFunctor_141709f40 functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = &linked.allocator;
    BSTArrayBase_InitialReserve(&linked.base, &functor, uscount, 8);

    uint16_t nodeId = 0;
    LinkBehaviorReferencesInternalHelper_f(arRoot, (LoadedBehaviors_141709f40*)arLoadedSubBehaviorA,abSetIDs, ucNodeIDPrefix, &linked.allocator, &nodeId, abAssignClipGeneratorsAsQuerySingletonC);

    RefObject_141709f40** elements = (RefObject_141709f40**)linked.allocator.data;
    if (elements != 0)
    {
        uint32_t count = linked.base.size;
        for (uint32_t i = 0; i < count; ++i)
        {
            RefObject_141709f40* object = elements[i];
            if (object != 0)
            {
                if (object->unk0a != 0 && DecRefCount_141709f40(object))
                    object->unk18();
            }
            elements[i] = 0;
        }
        BSScrapArrayAllocator_Deallocate(&linked.allocator);
        linked.base.size = 0;
    }
    BSTArrayBase_dtor(&linked.base);
}
}   // namespace f4m_141709f40

// @f4 0x14170a080
// `anonymous namespace'::LinkBehaviorReferencesInternalHelper<BSTSmallArrayHeapAllocator<8> >   bshkbutils.cpp:416
namespace f4m_14170a090 {
// src: PC_PDB_2019 0x14170a090 (graph layout and parameter types)
class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
};

// src: RTTI and the node type checks
class hkbNode : public hkbBindable
{
public:
    enum NodeType
    {
        NODE_TYPE_BEHAVIOR_REFERENCE = 2,
        NODE_TYPE_CLIP = 4,
        NODE_TYPE_STATE_MACHINE = 8
    };

    uint64_t m_userData;
    hkStringPtr m_name;
    uint16_t m_id;
    uint8_t m_cloneState;
    uint8_t m_type;
    uint32_t unknown44;
};

class hkbGenerator : public hkbNode
{
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
};

class hkbBehaviorGraph : public hkbGenerator
{
};

// src: RTTI and PC_PDB_2019 0x1418a9dc0
class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    void setBehavior(hkbBehaviorGraph* behavior);

    hkStringPtr m_behaviorName;
    hkRefPtr<hkbBehaviorGraph> m_behavior;
};

// src: PC_PDB_2019 0x14170a090 (loaded behavior array element)
struct LoadedBehavior
{
    hkRefPtr<hkbBehaviorGraph> behavior;
};

// src: PC_PDB_2019 0x14170a090 (small array specialization)
template <unsigned int Size>
class BSTSmallArrayHeapAllocator
{
protected:
    uint32_t capacityAndFlags;
    union
    {
        void* heapData;
        unsigned char inlineData[Size];
    };

    const void* GetData() const
    {
        return capacityAndFlags >> 31 ? inlineData : heapData;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }

    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->GetData())[index];
    }
};

template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t Add(U value);

    template <class U>
    uint32_t Find(const U& value) const
    {
        uint32_t result = UINT32_MAX;
        for (uint32_t index = 0; index < size && result == UINT32_MAX; ++index)
        {
            if (value == static_cast<const T*>(data)[index])
                result = index;
        }
        return result;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 0x141635740 and 0x1416351a0 (traverser member types)
struct BSTObjectArenaScrapAlloc;

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
};

template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
    void* scrapHeap;
    void* firstBlock;
    void* lastBlock;
    void* freeList;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, unsigned int Flags>
class BSTBTreePolicy
{
    void* root;
    void* scrapHeap;
    void* firstBlock;
    void* lastBlock;
    uint64_t unknown20;
    uint64_t unknown28;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 0x141705c30
class GraphTraverser
{
public:
    GraphTraverser(int flags, hkbNode* root);
    hkbNode* Next();

    BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> pendingNodes;
    BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> visitedNodes;
};
}

// src: PC_PDB_2019 0x141b457e0 (static path string) and the length and character accesses
template <unsigned int Size>
class BSStaticStringT
{
public:
    BSStaticStringT() : text(nullptr), length(0), capacity(0) {}

    unsigned int GetLength() const
    {
        return length == UINT16_MAX ? static_cast<unsigned int>(strlen(text)) : length;
    }

    void SetAt(size_t index, char value)
    {
        if (text && index < GetLength())
            text[index] = value;
    }

    const char* GetCString() const { return text ? text : ""; }

private:
    char buffer[Size];
    char* text;
    uint16_t length;
    uint16_t capacity;
};

typedef BSStaticStringT<260> StaticPath;
void BSTBTreePolicy_dtor(void* policy);
void BSTObjectArena_dtor(void* arena);
namespace FilePathUtilities
{
bool SplitPath(const char* input, StaticPath& path, StaticPath& filename);
}

// src: reasoned name for the length covering both names
static inline int MaxNameLength(int left, int right)
{
    return left > right ? left : right;
}

// src: PC_PDB_2019 0x14170a090
void LinkBehaviorReferencesInternalHelper_f(
    hkbBehaviorGraph& arRoot, const BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>& arLoadedSubBehaviorA, bool abSetIDs,
    unsigned char ucNodeIDPrefix, BSScrapArray<hkRefPtr<hkbBehaviorGraph>>& arLinkedBehaviorA, unsigned short& usrCount,
    bool abAssignClipGeneratorsAsQuerySingletonC)
{
    BShkbUtils::GraphTraverser traverser(0xc, &arRoot);

    hkbNode* node;
    while ((node = traverser.Next()) != nullptr)
    {
        if (abSetIDs && node->m_type == hkbNode::NODE_TYPE_STATE_MACHINE)
        {
            node->m_id = static_cast<unsigned short>(ucNodeIDPrefix * 0x200 + usrCount);
            ++usrCount;
        }

        if (abAssignClipGeneratorsAsQuerySingletonC && node->m_type == hkbNode::NODE_TYPE_CLIP)
            node->m_userData = 4;

        if (node->m_type == hkbNode::NODE_TYPE_BEHAVIOR_REFERENCE)
        {
            hkbBehaviorReferenceGenerator& reference = static_cast<hkbBehaviorReferenceGenerator&>(*node);
            for (uint32_t index = 0; index < arLoadedSubBehaviorA.GetSize(); ++index)
            {
                if (reference.m_behavior)
                    break;

                StaticPath path;
                StaticPath filename;
                if (FilePathUtilities::SplitPath(reference.m_behaviorName, path, filename) && filename.GetLength())
                {
                    filename.SetAt(static_cast<size_t>(filename.GetLength()) - 1, 'b');
                    if (!arLoadedSubBehaviorA[index].behavior)
                        continue;

                    if (_strnicmp(filename.GetCString(), arLoadedSubBehaviorA[index].behavior->m_name,
                                  MaxNameLength(static_cast<int>(filename.GetLength()),
                                                arLoadedSubBehaviorA[index].behavior->m_name.getLength())) == 0)
                    {
                        reference.m_userData = 1;
                        reference.setBehavior(arLoadedSubBehaviorA[index].behavior);
                        if (arLinkedBehaviorA.Find(arLoadedSubBehaviorA[index].behavior) == UINT32_MAX)
                        {
                            arLinkedBehaviorA.Add(arLoadedSubBehaviorA[index].behavior.val());
                            LinkBehaviorReferencesInternalHelper_f(*arLoadedSubBehaviorA[index].behavior.val(), arLoadedSubBehaviorA, abSetIDs,
                                          ucNodeIDPrefix, arLinkedBehaviorA, usrCount,
                                          abAssignClipGeneratorsAsQuerySingletonC);
                        }
                    }
                }
            }
        }
    }
    BSTBTreePolicy_dtor(&traverser.visitedNodes);
    BSTObjectArena_dtor(&traverser.pendingNodes);
}
}   // namespace f4m_14170a090

// @f4 0x14170a630
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned short,hkbStateMachine *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:438
namespace f4m_14170a640 {
struct ScatterEntry_14170a640 {
    uint16_t key;
    uint64_t value;
    ScatterEntry_14170a640* next;

    void Set(const uint16_t& newKey, const uint64_t& newValue, ScatterEntry_14170a640* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_14170a640;
extern ScatterEntry_14170a640* BSTScatterTableKernel_GetNewEntry(ScatterTable_14170a640* table, ScatterEntry_14170a640* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_14170a640 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14170a640* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_14170a640* entries, uint32_t hash, const uint16_t* key, const uint64_t* value);
};

bool ScatterTable_14170a640::InsertEntry(ScatterEntry_14170a640* entries, uint32_t hash, const uint16_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14170a640* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14170a640* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_14170a640* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry_14170a640* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14170a640), entry, sizeof(ScatterEntry_14170a640));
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
}   // namespace f4m_14170a640

// @f4 0x14170a7a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedS   bstscattertable.h:438
namespace f4m_14170a7b0 {
struct FixedStr_14170a7b0 {
    void* pData;
};

extern "C" {
void BSFixedString_ctor_2(FixedStr_14170a7b0* dst, const FixedStr_14170a7b0* src);
}

struct ScatterEntry_14170a7b0;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_14170a7b0* dst, ScatterEntry_14170a7b0* next, const FixedStr_14170a7b0* key, const uint32_t* value);

struct ScatterEntry_14170a7b0 {
    FixedStr_14170a7b0 key;
    uint32_t value;
    ScatterEntry_14170a7b0* next;

    ScatterEntry_14170a7b0(ScatterEntry_14170a7b0* nextEntry, const FixedStr_14170a7b0& newKey, const uint32_t& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_14170a7b0;
extern ScatterEntry_14170a7b0* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_14170a7b0* table, ScatterEntry_14170a7b0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14170a7b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14170a7b0* sentinel;
    bool SetAt(ScatterEntry_14170a7b0* entries, uint32_t hash, const FixedStr_14170a7b0* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x14170a7b0
bool ScatterTable_14170a7b0::SetAt(ScatterEntry_14170a7b0* entries, uint32_t hash, const FixedStr_14170a7b0* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14170a7b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14170a7b0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14170a7b0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14170a7b0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_14170a7b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14170a7b0), entry, sizeof(ScatterEntry_14170a7b0));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14170a7b0

// @f4 0x14170a910
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEnt   bstscattertable.h:438
namespace f4m_14170a920 {
struct FixedStr_14170a920 { void* pData; };

extern "C" {
void BSFixedString_ctor_2(FixedStr_14170a920* dst, const FixedStr_14170a920* src);
void BSFixedString_op_assign_2(FixedStr_14170a920* dst, const FixedStr_14170a920* src);
}

struct ScatterEntry_14170a920;
extern "C" void BSTScatterTableKernel_ConstructEntry_2(ScatterEntry_14170a920* dst, ScatterEntry_14170a920* next, const FixedStr_14170a920* key, const FixedStr_14170a920* value);

struct ScatterEntry_14170a920 {
    FixedStr_14170a920 key;
    FixedStr_14170a920 value;
    ScatterEntry_14170a920* next;
    __forceinline ScatterEntry_14170a920(ScatterEntry_14170a920* nextEntry, const FixedStr_14170a920& newKey, const FixedStr_14170a920& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        BSFixedString_ctor_2(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_14170a920;
extern ScatterEntry_14170a920* BSTScatterTableKernel_GetNewEntry_3(ScatterTable_14170a920* table, ScatterEntry_14170a920* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14170a920 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14170a920* sentinel;
    bool SetAt(ScatterEntry_14170a920* entries, uint32_t hash, const FixedStr_14170a920* key, const FixedStr_14170a920* value);
};

// src: PC_PDB_2019 0x14170a920
bool ScatterTable_14170a920::SetAt(ScatterEntry_14170a920* entries, uint32_t hash, const FixedStr_14170a920* key, const FixedStr_14170a920* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14170a920* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14170a920(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14170a920* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSFixedString_op_assign_2(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14170a920* freeEntry = BSTScatterTableKernel_GetNewEntry_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_14170a920* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_2(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14170a920), entry, sizeof(ScatterEntry_14170a920));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_2(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14170a920

// @f4 0x14170aac0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned short,hkbStateMachine *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned short>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1058
namespace f4m_14170aad0 {
extern "C" void BSCRC32_GenerateCRC_2(void* out, uint32_t value, uint32_t zero);
extern "C" bool BSTScatterTableKernel_SetAt(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash(void* self);

extern "C" void BSTScatterTableBase_SetAtImpl(void* self, void* a, void* b, void* c)
{
    uint32_t local;
    BSCRC32_GenerateCRC_2(&local, *reinterpret_cast<uint16_t*>(a), 0);
    uint32_t r14d = local;
    while (!BSTScatterTableKernel_SetAt(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), r14d, a, b, c)) {
        BSTScatterTableBase_Rehash(self);
    }
}
}   // namespace f4m_14170aad0

// @f4 0x14170ab50
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStr   bstscattertable.h:1058
namespace f4m_14170ab60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_2(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_2(table);
    }
}
}   // namespace f4m_14170ab60

// @f4 0x14170abe0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry   bstscattertable.h:1058
namespace f4m_14170abf0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_14170abf0

// @f4 0x14170aca0
// hkArrayUtil::constructWithCopy<hkbAnimationBindingWithTriggers::Trigger>   hkarrayutil.inl:33
namespace f4m_14170acb0 {
class hkbEventPayload : public hkReferencedObject {};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
  __forceinline void setPayload(hkbEventPayload *p) {
    if (p)
      p->addReference();
    if (m_payload)
      m_payload->removeReference();
    m_payload = p;
  }
  __forceinline hkbEventProperty(const hkbEventProperty &o) throw() : m_id(o.m_id), m_payload(0) { setPayload(o.m_payload); }
};
struct hkbAnimationBindingWithTriggers {
  struct Trigger {
    float m_localTime;
    hkbEventProperty m_event;
    __forceinline Trigger(const Trigger &o) throw() : m_localTime(o.m_localTime), m_event(o.m_event) {}
  };
};

// src: PC_PDB_2019 0x14170acb0
void hkArrayUtil_constructWithCopy(hkbAnimationBindingWithTriggers::Trigger *t, int n, const hkbAnimationBindingWithTriggers::Trigger &tcopy) {
  hkArrayUtil::constructWithCopy(t, n, tcopy, hkTrait::TypeIsClass());
}
}   // namespace f4m_14170acb0

// @f4 0x14170b150
// BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_14170b160 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_3(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_14170b160

// @f4 0x14170b6b0
// `anonymous namespace'::BSResourceAssetLoader::BSResourceAssetLoader   bshkbutils.cpp:126
namespace f4m_14170b6c0 {
extern const void* const DAT_142dc1ce8[];

struct Base_14170b6c0 {
    uint64_t unk00;                     
};

struct Bucket_14170b6c0 {
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
};

void BSTObjectArenaScrapAllocBase_ctor(Base_14170b6c0* base, void* arg);
void MemoryManager_AutoScrapBuffer_ctor(void* out, uint32_t size, uint32_t elementSize);

struct Loader_14170b6c0 {
    const void* dispatch;               
    uint32_t flags;                     
    uint32_t unk0c;                     
    Base_14170b6c0 base;                
    void* unk18;                        
    void* unk20;                        
    void* unk28;                        
    void* unk30;                        
    void* unk38;                        
    void* unk40;                        
    uint32_t count;                     
    uint32_t unk4c;                     
    Bucket_14170b6c0* buckets;          
    void* unk58;                        
    void* unk60;                        
    void* unk68;                        
    uint8_t mode;
    uint8_t mode_hi;                      
    uint8_t initialized;                
};

Loader_14170b6c0* BSResourceAssetLoader_ctor_2(Loader_14170b6c0* self, void* arg)
{
    self->flags = 0xffff0001;
    self->dispatch = DAT_142dc1ce8;
    BSTObjectArenaScrapAllocBase_ctor(&self->base, arg);

    self->unk18 = 0;
    self->unk20 = &self->unk18;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    self->count = 0;
    MemoryManager_AutoScrapBuffer_ctor(&self->buckets, 0x1000, 8);

    self->unk58 = 0;
    (&self->unk60)[0] = 0;
    Bucket_14170b6c0* buckets = self->buckets;
    uint32_t remaining = 0x40;
    self->unk68 = arg;
    self->mode = 0x1; self->mode_hi = 0x0;
    self->initialized = 0;

    for (uint32_t i = 0; i < remaining; ++i) {
        buckets->unk00 = 0;
        buckets->unk08 = 0;
        buckets->unk10 = 0;
        ++buckets;
        buckets[-1].unk18 = 0;
        buckets[-1].unk20 = 0;
        buckets[-1].unk28 = 0;
        buckets[-1].unk30 = 0;
        buckets[-1].unk38 = 0;
    }

    return self;
}
}   // namespace f4m_14170b6c0

// @f4 0x14170b780
// `anonymous namespace'::BSResourceAssetLoader::BSResourceAssetLoader   bshkbutils.cpp:120
namespace f4m_14170b790 {
extern const void* const DAT_142dc1ce8[];

struct Base_14170b6c0;
void BSTObjectArenaScrapAllocBase_ctor(Base_14170b6c0*, void*);
void MemoryManager_AutoScrapBuffer_ctor(void* state, uint32_t size, uint32_t alignment);

struct Loader_14170b790
{
    const void* vtable;            
    uint32_t unk08;                
    uint32_t unk0c;                
    uint64_t unk10;                
    uint64_t unk18;                
    uint64_t* unk20;               
    uint64_t unk28;                
    uint64_t unk30;                
    uint64_t unk38;                
    uint64_t unk40;                
    uint32_t unk48;                
    uint32_t unk4c;                
    uint64_t* entries;             
    uint64_t unk58;                
    uint64_t unk60;                
    uint64_t unk68;                
    uint8_t flag;                  
    uint8_t unk71;                 
    uint8_t unk72;                 
};

static inline void StoreHalfword_14170b790(uint8_t* location, uint16_t value)
{
    *reinterpret_cast<uint16_t*>(location) = value;
}

Loader_14170b790* BSResourceAssetLoader_ctor(Loader_14170b790* self, bool flag)
{
    self->unk08 = 0xffff0001;
    self->vtable = DAT_142dc1ce8;
    reinterpret_cast<void (*)(void*)>(&BSTObjectArenaScrapAllocBase_ctor)(&self->unk10);

    self->unk18 = 0;
    self->unk20 = &self->unk18;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    self->unk48 = 0;
    MemoryManager_AutoScrapBuffer_ctor(&self->entries, 0x1000, 8);

    self->unk58 = 0;
    (&self->unk60)[0] = 0;
    uint64_t* values = self->entries;
    uint64_t count = 64;
    self->unk68 = 0;
    self->flag = flag;
    StoreHalfword_14170b790(&self->unk71, 0);

    for (; count != 0; --count)
    {
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values += 8;
        values[-5] = 0;
        values[-4] = 0;
        values[-3] = 0;
        values[-2] = 0;
        values[-1] = 0;
    }

    return self;
}
}   // namespace f4m_14170b790

// @f4 0x14170b880
// BShkbUtils::CreateStateArrayFunctor::CreateStateArrayFunctor   bshkbutils.cpp:673
namespace f4m_14170b890 {
struct Node;
struct Source;

// src: reasoned name
struct Object {
    char unknown000[8];
    Node* head;
    Node** tail;
    void* slots[4];
    uint32_t count;
    char unknown03c[4];
    Source* source;
    int32_t index;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);

// Sets up the base, an empty list and the source, with no index.
Object* BShkbUtils_CreateStateArrayFunctor_ctor(Object* object, Source* source)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->head = 0;
    object->tail = &object->head;
    object->slots[0] = 0;
    object->slots[1] = 0;
    object->slots[2] = 0;
    object->slots[3] = 0;
    ((uint32_t*)object)[0x38/4] = 0;
    object->source = source;
    object->index = -1;
    return object;
}
}   // namespace f4m_14170b890

// @f4 0x14170ba90
// hkbAnimationBindingWithTriggers::Trigger::Trigger
namespace f4m_14170baa0 {
// Base of Havok's reference-counted objects: the low half of the counter word is the reference count, the high half
// the memory size, and objects whose size is zero are not counted.  src: Havok SDK naming
class hkReferencedObject {
public:
    virtual ~hkReferencedObject() throw();
    virtual void unknown1() throw();
    virtual void unknown2() throw();
    virtual void deleteThisReferencedObject() throw();

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void addReference() throw()
    {
        if (getMemorySizeAndFlags() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                                        newValue, oldValue)) != oldValue);
        }
    }

    void removeReference() throw()
    {
        if (getMemorySizeAndFlags() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                                        newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// Counted pointer to a Havok object.  src: Havok SDK naming
template <class T>
class hkRefPtr {
public:
    hkRefPtr() throw() : m_pntr(0) {}

    __forceinline hkRefPtr& operator=(const hkRefPtr& other)
    {
        T* pntr = other.m_pntr;
        if (pntr) {
            pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = pntr;
        return *this;
    }

    T* m_pntr;
};

// A number and the object it belongs to.
struct NumberedObject {
    NumberedObject(uint32_t value) { number = value; }

    uint32_t number;
    hkRefPtr<hkReferencedObject> object;
};

// A key with a numbered object.
struct KeyedReference {
    KeyedReference(const KeyedReference& other);

    uint32_t key;
    NumberedObject value;
};

// Copies the key and the number and takes a reference on the other's object.
KeyedReference::KeyedReference(const KeyedReference& other) : key(other.key), value(other.value.number)
{
    value.object = other.value.object;
}
}   // namespace f4m_14170baa0

// @f4 0x14170bb50
// AnimationGraphData::WeightedClipData::WeightedClipData   bsanimationgraphdata.h:67
namespace f4m_14170bb60 {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t AnimationGraphData_WeightedClipData_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    BSFixedString_ctor_2((arg1 + 8), (arg2 + 8));
    BSFixedString_ctor_2(arg1 + 0x10, arg2 + 0x10);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value11;
    const uint8_t value13 = *reinterpret_cast<const uint8_t*>(arg2 + 0x28);
    *reinterpret_cast<uint8_t*>(arg1 + 0x28) = static_cast<uint8_t>(static_cast<uint32_t>(value13));
    const uint8_t value15 = *reinterpret_cast<const uint8_t*>(arg2 + 0x29);
    *reinterpret_cast<uint8_t*>(arg1 + 0x29) = static_cast<uint8_t>(static_cast<uint32_t>(value15));
    const uint8_t value17 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2a);
    *reinterpret_cast<uint8_t*>(arg1 + 0x2a) = static_cast<uint8_t>(static_cast<uint32_t>(value17));
    return arg1;
}
}   // namespace f4m_14170bb60

// @f4 0x14170bbc0
// AnimationGraphData::WeightedClipData::WeightedClipData   bsanimationgraphdata.h:52
namespace f4m_14170bbd0 {
struct Object;
struct Object2;

struct Object
{
    void* __restrict m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    float m18; // +0x18
    float m1c; // +0x1c
    float m20; // +0x20
    float m24; // +0x24
    uint8_t m28; // +0x28
    unsigned char m29; // +0x29
    unsigned char m2a; // +0x2a
};

void BSFixedString_ctor(void*, void*);

void* AnimationGraphData_WeightedClipData_ctor_2(Object2* apArg1, Object* apArg2, void* apArg3, void* apArg4, float apArg5, float apArg6, float apArg7, float apArg8, unsigned char apArg9, unsigned char apArg10, unsigned char apArg11)
{
    apArg1->m0 = apArg2->m0;
    BSFixedString_ctor(&apArg1->m8, apArg3);
    BSFixedString_ctor(&apArg1->m10, apArg4);
    apArg1->m18 = apArg5;
    apArg1->m1c = apArg6;
    apArg1->m28 = apArg9;
    apArg1->m29 = apArg10;
    apArg1->m20 = apArg7;
    apArg1->m24 = apArg8;
    apArg1->m2a = apArg11;
    return apArg1;
}
}   // namespace f4m_14170bbd0

// @f4 0x14170bc70
// hkbEventProperty::hkbEventProperty   hkbevent.inl:158
namespace f4m_14170bc80 {
// A reference-counted object (count in the low 16 bits of +0x08).  src: reasoned name
struct RefObject
{
    void (**m_pVtable)(void* self);  // 0x00
    uint16_t m_uRefCount;                        // 0x08
    uint16_t m_uFlags;                           // 0x0a
};

// src: reasoned name — increments the reference count.
static inline void AddRef(RefObject* object)
{
    uint32_t old;
    uint32_t next;
    do
    {
        old = *(uint32_t*)&object->m_uRefCount;
        next = ((old + 1) ^ old) & 0xffffu;
        next ^= old;
    } while ((uint32_t)_InterlockedCompareExchange((long*)&object->m_uRefCount, next, old) != old);
}

// src: reasoned name — decrements the reference count and releases at zero.
static inline void Release(RefObject* object)
{
    uint32_t old;
    uint32_t next;
    do
    {
        old = *(uint32_t*)&object->m_uRefCount;
        next = ((old - 1) ^ old) & 0xffffu;
        next ^= old;
    } while ((uint32_t)_InterlockedCompareExchange((long*)&object->m_uRefCount, next, old) != old);

    if ((uint16_t)next == 0)
        object->m_pVtable[3](object);
}

// src: reasoned name
struct Self
{
    uint32_t m_uField0;   // 0x00
    uint8_t m_auGap04[4];
    RefObject* m_pRef;    // 0x08
};

// src: reasoned name — copies the value and its reference.
Self* hkbEventProperty_ctor(Self* self, const Self* rhs)
{
    self->m_uField0 = rhs->m_uField0;
    self->m_pRef = NULL;

    RefObject* object = rhs->m_pRef;
    if (object && object->m_uFlags)
        AddRef(object);

    RefObject* old = self->m_pRef;
    if (old && old->m_uFlags)
        Release(old);

    self->m_pRef = object;
    return self;
}
}   // namespace f4m_14170bc80

// @f4 0x14170bd20
// hkbEventProperty::hkbEventProperty   hkbevent.inl:145
namespace f4m_14170bd30 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbEventProperty_ctor_2(Object* apArg1, int apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = 0;
    if (apArg3 != 0)
    {
        HkAddReference(apArg3);
    }
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace f4m_14170bd30

// @f4 0x14170bde0
// BSScrapArray<hkRefPtr<hkbBehaviorGraph> >::~BSScrapArray<hkRefPtr<hkbBehaviorGraph> >
namespace f4m_14170bdf0 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_14170bdf0

// @f4 0x14170bf80
// BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_14170bf90 {
struct DeferredSlot_14170bf90 {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

void BSResource_EntryQueue_Push(DeferredSlot_14170bf90* slot, void* obj);

struct DeferredMgr_14170bf90 {
    uint8_t pad00[0x22700];
    DeferredSlot_14170bf90 slots[32];
    volatile uint32_t currentIndex;

    void Push(void* apObj) {
        uint32_t s = currentIndex + (32U - 1U);
        BSResource_EntryQueue_Push(&slots[static_cast<size_t>(s) & (32U - 1U)], apObj);
    }
};

extern "C" {
extern DeferredMgr_14170bf90* DAT_1438ccfd0;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* obj);

void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
void BSTObjectArenaScrapAllocBase_dtor(void* q);
}

struct Item_14170bf90 {
    uint64_t unk00;
    void* obj;
    __forceinline ~Item_14170bf90() {
        void* p = obj;
        if (p) {
            DeferredMgr_14170bf90* mgr = DAT_1438ccfd0;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(p)) {
                mgr->Push(p);
            }
        }
    }
};

struct Page_14170bf90 {
    Item_14170bf90 items[32];
    Page_14170bf90* next;
};

struct ChunkQueue_14170bf90 {
    uint64_t unk00;
    Page_14170bf90* head;
    Page_14170bf90** tailNext;
    Page_14170bf90* tail;
    Page_14170bf90* freeList;
    Item_14170bf90* headPtr;
    Item_14170bf90* curItem;
    uint32_t count;

    void PopFrontPage(Page_14170bf90* cur, Page_14170bf90* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_14170bf90();
};

// src: PC_PDB_2019 0x14170bf90
ChunkQueue_14170bf90::~ChunkQueue_14170bf90() {
    while (count != 0) {
        curItem->~Item_14170bf90();
        Page_14170bf90* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_14170bf90* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_14170bf90

// @f4 0x14170c410
// `anonymous namespace'::BSResourceAssetLoader::Entry::~Entry
namespace f4m_14170c420 {
struct EntryNode_14170c420 {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode_14170c420* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_14170c420* apEntry);

struct QueueSlot_14170c420 {
    EntryNode_14170c420* pHead;
    EntryNode_14170c420** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_14170c420* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_14170c420 {
    QueueSlot_14170c420 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_14170c420* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr_14170c420 {
    uint64_t aHeader[17632];
    BucketQueue_14170c420 ReleaseQueue;
};

extern "C" EntryDBMgr_14170c420* DAT_1438ccfd0;

struct RHandle_14170c420 {
    uint64_t prefix;
    EntryNode_14170c420* pEntry;
    ~RHandle_14170c420();
};

// src: PC_PDB_2019 0x14170c420
RHandle_14170c420::~RHandle_14170c420() {
    EntryNode_14170c420* entry = pEntry;
    if (entry) {
        EntryDBMgr_14170c420* db = DAT_1438ccfd0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace f4m_14170c420

// @f4 0x14170c480
// hkbAnimationBindingWithTriggers::Trigger::~Trigger
namespace f4m_14170c490 {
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

// An object holding an hkRefPtr<T> at +0x10.  src: reasoned
struct HavokReferenceOwner_14170c490 {
    void ClearReference();

    uint8_t unk000[0x10];
    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
void HavokReferenceOwner_14170c490::ClearReference()
{
    if (object)
        object->removeReference();
    object = 0;
}
}   // namespace f4m_14170c490

// @f4 0x14170c5b0
// hkRefPtr<hkaSkeletonMapper const >::operator=   hkrefptr.inl:109
namespace f4m_14170c5c0 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_14170c5c0

// @f4 0x14170c640
// hkRefPtr<hkbCharacterSetup>::operator=   hkrefptr.inl:109
namespace f4m_14170c650 {
struct HavokClass;
struct StatisticsCollector;

union ReferenceState
{
    long word;
    struct
    {
        uint32_t count : 16;
        uint32_t allocationSize : 16;
    } fields;
};

struct HavokObject
{
    virtual ~HavokObject();
    virtual const HavokClass* GetClassType() const;
    virtual void CalculateContentStatistics(StatisticsCollector* collector) const;
    virtual void DeleteThisReferencedObject() const;

    union
    {
        volatile long word;
        struct
        {
            uint16_t count;
            uint16_t allocationSize;
        } halves;
    } state;

    void AddReference()
    {
        if (!state.halves.allocationSize)
            return;

        ReferenceState previous;
        ReferenceState incremented;
        do
        {
            previous.word = state.word;
            incremented = previous;
            ++incremented.fields.count;
        }
        while (_InterlockedCompareExchange(&state.word, incremented.word, previous.word) != previous.word);
    }

    void RemoveReference()
    {
        if (!state.halves.allocationSize)
            return;

        long previous;
        long decremented;
        do
        {
            previous = state.word;
            decremented = (previous & ~0xffff) | ((previous - 1) & 0xffff);
        }
        while (_InterlockedCompareExchange(&state.word, decremented, previous) != previous);

        if (!static_cast<uint16_t>(decremented))
            DeleteThisReferencedObject();
    }
};

struct HavokReference
{
    HavokObject* object;
    void hkRefPtr_op_assign_2(HavokObject* replacement);
};

void HavokReference::hkRefPtr_op_assign_2(HavokObject* replacement)
{
    if (replacement)
        replacement->AddReference();
    HavokObject* previous = object;
    if (previous)
        previous->RemoveReference();
    object = replacement;
}
}   // namespace f4m_14170c650

// @f4 0x14170c790
// hkbEventProperty::operator=   hkbevent.inl:174
namespace f4m_14170c7a0 {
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

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_14170c7a0 {
    // Starts empty.
    hkRefPtr_14170c7a0() : object(0) {}
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_14170c7a0& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// A value with a reference-counted Havok object.  src: reasoned
struct HavokValueReference_14170c7a0 {
    void Assign(const HavokValueReference_14170c7a0& other);

    int32_t value;
    hkRefPtr_14170c7a0 object;
};

// src: reasoned (assignment: copies the value and the reference)
void HavokValueReference_14170c7a0::Assign(const HavokValueReference_14170c7a0& other)
{
    value = other.value;
    object = other.object.object;
}
}   // namespace f4m_14170c7a0

// @f4 0x14170c8c0
// hkStringPtr::operator!=   hkstringptr.inl:35
namespace f4m_14170c8d0 {
namespace hkString
{
    int strCmp(const char* a, const char* b);
}

// src: PC_PDB_2019 0x14170c8d0
class hkStringPtr
{
public:
    unsigned int operator!=(const char* cptr) const;

private:
    const char* m_stringAndFlag;

    const char* cString() const
    {
        return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1);
    }

    int compareTo(const char* rhs) const
    {
        const char* lhs = cString();
        if (lhs && rhs)
            return hkString::strCmp(lhs, rhs);
        if (lhs)
            return 1;
        if (rhs)
            return -1;
        return 0;
    }
};

unsigned int hkStringPtr::operator!=(const char* cptr) const
{
    return compareTo(cptr) != 0;
}
}   // namespace f4m_14170c8d0

// @f4 0x14170cbf0
// `anonymous namespace'::CompileExpressionFunctor::operator()   bshkbutils.cpp:2480
namespace f4m_14170cc00 {
// src: reasoned; a form whose type byte (+0x43) is checked against 0x49 before calling vtable slot 14
class Form_14170cc00 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    char unk08[0x3b];
    unsigned char type;  // 43
};

// src: reasoned; calls slot 14 on forms of type 0x49, always returns true (a visitor). Name unknown.
bool CompileExpressionFunctor_op_call(void* unused0, void* unused1, Form_14170cc00* form)
{
    if (form->type == 0x49) {
        form->Slot14();
    }
    return true;
}
}   // namespace f4m_14170cc00

// @f4 0x14170cc10
// `anonymous namespace'::CompileExpressionFunctor::operator()   bshkbutils.cpp:2450
namespace f4m_14170cc20 {
extern "C" uint8_t DAT_142c49db8;
extern "C" uint8_t DAT_142c496c8;

struct Trailer_14170cc20
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

struct Context_14170cc20
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct CapView_14170cc20
{
    volatile uint32_t cap;
};

struct SourceItem_14170cc20
{
    uint8_t unk00[0x50];
    Trailer_14170cc20* unk50;
    void* unk58;
    uint8_t unk60[8];
    volatile uint32_t unk68;
};

struct Source_14170cc20
{
    uint8_t unk00[0xd0];
    SourceItem_14170cc20** items;
    int32_t count;
    Trailer_14170cc20* trailer;
};

struct Meta_14170cc20
{
    uint8_t unk00[8];
    uint16_t unk08;
};

struct Owner_14170cc20
{
    uint8_t unk00[8];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Entry_14170cc20
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t unk14;
};

struct Functor_14170cc20
{
    void* vtable;
    Owner_14170cc20* allocator;
};

extern "C" void hkbBehaviorLinkingUtils_compileExpressionConditions(Context_14170cc20* context, void* data);
extern "C" void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor,
                              uint32_t capacity, uint32_t count, uint32_t itemSize);
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor,
                                  uint32_t capacity, uint32_t itemSize);

// src: PC_PDB_2019 0x14170cc20
bool CompileExpressionFunctor_op_call_2(void* unused, Context_14170cc20* context, Source_14170cc20* source,
                   Meta_14170cc20* meta, Owner_14170cc20* owner)
{
    int32_t count = source->count;
    void* contextValue = context->unk10;
    uint32_t capacity = owner->allocator.capacity;

    Functor_14170cc20 functor;
    functor.vtable = &DAT_142c49db8;
    functor.allocator = owner;
    BSTArrayBase_SetAllocSize(&owner->base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                  capacity, static_cast<uint32_t>(count), 0x18);

    int64_t index = 0;
    for (; index < static_cast<int64_t>(count); ++index)
    {
        SourceItem_14170cc20* item = source->items[index];
        Trailer_14170cc20* first = item->unk50;
        void* second = item->unk58;
        if (first)
            hkbBehaviorLinkingUtils_compileExpressionConditions(context, &first->unk10);
        if (second)
        {
            CapView_14170cc20* capView = (CapView_14170cc20*)&owner->allocator.capacity;
            uint32_t itemCapacity = capView->cap;
            uint16_t code = meta->unk08;
            uint32_t field = item->unk68;
            functor.allocator = owner;
            functor.vtable = &DAT_142c49db8;
            uint32_t slot = BSTArrayBase_AddUninitialized(&owner->base,
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), itemCapacity, 0x18);
            functor.vtable = &DAT_142c496c8;
            if (slot != 0xffffffff)
            {
                Entry_14170cc20* entry = static_cast<Entry_14170cc20*>(owner->allocator.data) + slot;
                if (entry)
                {
                    entry->unk00 = second;
                    entry->unk10 = field;
                    entry->unk08 = contextValue;
                    entry->unk14 = code;
                }
            }
        }
    }

    Trailer_14170cc20* tail = source->trailer;
    void* pending = 0;
    if (tail)
        pending = &tail->unk10;
    if (pending)
        hkbBehaviorLinkingUtils_compileExpressionConditions(context, pending);
    return true;
}
}   // namespace f4m_14170cc20

// @f4 0x14170cfa0
// `anonymous namespace'::BSResourceAssetLoader::`scalar deleting destructor'
namespace f4m_14170cfb0 {
void BSResourceAssetLoader_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSResourceAssetLoader; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSResourceAssetLoader(void* object, uint32_t flags) {
    BSResourceAssetLoader_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 120 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_14170cfb0

// @f4 0x14170d000
// `anonymous namespace'::ClipAddingFunctor::`scalar deleting destructor'
namespace f4m_14170d010 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVClipAddingFunctor@?A0xd280367f@@; in an anonymous namespace in the original)
class ClipAddingFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~ClipAddingFunctor() {}
};

// src: RTTI (slot 0 of ClipAddingFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ClipAddingFunctor* object, unsigned int flags)
{
    object->ClipAddingFunctor::~ClipAddingFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14170d010

// @f4 0x14170d050
// `anonymous namespace'::CompileExpressionFunctor::`scalar deleting destructor'
namespace f4m_14170d060 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVCompileExpressionFunctor@?A0xd280367f@@; in an anonymous namespace in the original)
class CompileExpressionFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~CompileExpressionFunctor() {}
};

// src: RTTI (slot 0 of CompileExpressionFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CompileExpressionFunctor* object, unsigned int flags)
{
    object->CompileExpressionFunctor::~CompileExpressionFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14170d060

// @f4 0x14170d0a0
// `anonymous namespace'::BSResourceAssetLoader::Entry::`scalar deleting destructor'
namespace f4m_14170d0b0 {
class BSAnimationDBData;

namespace BShkbHkxDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
    };

    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs> class Entry : public EntryBase
    {
    };

    template <class EntryT> struct EntryQueue
    {
        void Push(EntryT* apEntry);

        unsigned int Lock;
        EntryT* pHead;
        EntryT** ppTail;
    };

    template <class EntryT, unsigned int BUCKETS> struct EntryBucketQueue
    {
        EntryQueue<EntryT> Buckets[BUCKETS];
        volatile unsigned int uiStep;

        void Push(EntryT* apEntry)
        {
            unsigned int s = uiStep + (BUCKETS - 1U);
            Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
        }
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* pEntry);
    };

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimationEntry;

    template <class Traits> class EntryDB
    {
    public:
        unsigned long long unk0000[0x44e0];

        EntryBucketQueue<AnimationEntry, 32> ReleaseQueue;
    };
}

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void Deallocate(void* apObject, bool abFlag);

    static void Free(void* apObject, bool abFlag)
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(apObject, abFlag);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitFence);
};

extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* DAT_1438ccfd0;

namespace
{
    class BSResourceAssetLoader
    {
    public:
        class Entry
        {
        public:
            void* pUnk00;
            BSResource::AnimationEntry* pEntry;

            void* BSResourceAssetLoader_Entry_scalar_deleting_destructor(unsigned int uiFlags);
        };
    };
}

// src: PC_PDB_2019 0x14170d0b0
void* BSResourceAssetLoader::Entry::BSResourceAssetLoader_Entry_scalar_deleting_destructor(unsigned int uiFlags)
{
    BSResource::AnimationEntry* pResource = pEntry;
    if (pResource)
    {
        BSResource::EntryDB<BShkbHkxDB::DBTraits>* pDatabase = DAT_1438ccfd0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pResource))
        {
            pDatabase->ReleaseQueue.Push(pResource);
        }
    }

    if (uiFlags & 1)
    {
        MemoryManager::Free(this, false);
    }

    return this;
}
}   // namespace f4m_14170d0b0

// @f4 0x14170d430
// BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::Allocate   bstobjectarena.h:160
namespace f4m_14170d440 {
uint64_t BSTObjectArena_Reserve_2();

uint64_t BSTObjectArena_Allocate()
{
    const uint64_t callResult1 = BSTObjectArena_Reserve_2();
    if (!(callResult1 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = 0;
        return callResult1;
    }
    return callResult1;
}
}   // namespace f4m_14170d440

// @f4 0x14170d580
// BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_14170d590 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_2();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_2() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace f4m_14170d590

// @f4 0x14170d5f0
// BShkbUtils::CreateStateArrayFunctor::Begin   bshkbutils.cpp:701
namespace f4m_14170d600 {
struct Pair_14170d600
{
    uint64_t first;
    uint64_t second;
    Pair_14170d600(uint64_t a, uint64_t b) : first(a), second(b) {}
    Pair_14170d600(const Pair_14170d600& o) : first(o.first), second(o.second) {}
};

struct Owner_14170d600
{
    char pad[0x200];
    uint64_t limit;
};

struct Range_14170d600
{
    char pad0[8];
    uint64_t link;
    char pad1[0x18 - 0x10];
    Owner_14170d600* owner;
    char pad2[0x28 - 0x20];
    uint64_t begin;
    uint64_t cur;

    uint64_t Resolve() const
    {
        uint64_t r = begin;
        if (owner)
        {
            const uint64_t* lim = &owner->limit;
            if (r >= (uint64_t)lim)
            {
                uint64_t v = *lim;
                if (v)
                    r = v;
            }
        }
        return r;
    }

    Pair_14170d600 BShkbUtils_CreateStateArrayFunctor_Begin();
};

Pair_14170d600 Range_14170d600::BShkbUtils_CreateStateArrayFunctor_Begin()
{
    return cur == begin ? Pair_14170d600(Resolve(), 0) : Pair_14170d600(link ? cur : 0, link);
}
}   // namespace f4m_14170d600

// @f4 0x14170d890
// BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_14170d8a0 {
// The real name is BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::Clear,
// but the element type lives in an anonymous namespace, so this stand-in is spelled with a placeholder name.
struct EntryBase;
struct EntryQueue { char Storage[24]; };

struct EntryBase;
void BSResource_EntryQueue_Push(EntryQueue* apQueue, EntryBase* apEntry);
struct EntryQueueSet {
    char Pad[0x22700];
    EntryQueue aQueues[32];
    volatile unsigned int uiIndex;
    void Push(EntryBase* apEntry) {
        unsigned int s = uiIndex + (32U - 1U);
        BSResource_EntryQueue_Push(&aQueues[static_cast<size_t>(s) & (32U - 1U)], apEntry);
    }
};

class BSTObjectArenaScrapAlloc {
public:
    void Deallocate(void* p) const;
    void* pAllocatorState;
};

struct AssetLoaderEntry {
    void* pOwner;
    EntryBase* pEntry;
};

struct ArenaPage {
    char Data[0x200];
    ArenaPage* pNext;
};

extern EntryQueueSet* DAT_1438ccfd0;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase* apEntry);


class AssetEntryArena : public BSTObjectArenaScrapAlloc {
public:
    ArenaPage* pHead;
    ArenaPage** ppTail;
    ArenaPage* pCurr;
    ArenaPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    void ReleasePage(ArenaPage* apPage, bool abFreeMemory)
    {
        if (abFreeMemory) {
            Deallocate(apPage);
        } else {
            apPage->pNext = pAvail;
            pAvail = pHead;
        }
    }

    // BSTObjectArena_Clear
    void Clear(bool abFreeMemory);
};

void AssetEntryArena::Clear(bool abFreeMemory)
{
    while (Size) {
        AssetLoaderEntry* pItem = (AssetLoaderEntry*)pCurrHeadPos;
        EntryBase* pEntry = pItem->pEntry;
        if (pEntry) {
            EntryQueueSet* pSet = DAT_1438ccfd0;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
                pSet->Push(pEntry);
            }
        }
        pCurrHeadPos += sizeof(AssetLoaderEntry);
        ArenaPage* pPage = pHead;
        if (pCurrHeadPos >= (char*)pPage + 0x200) {
            ArenaPage* pNext = pPage->pNext;
            if (pPage == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else {
                pCurrHeadPos = (char*)pNext;
            }
            ReleasePage(pPage, abFreeMemory);
            pHead = pNext;
        }
        --Size;
    }
    while (pHead) {
        ArenaPage* pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)pNext;
        }
        ReleasePage(pHead, abFreeMemory);
        pHead = pNext;
    }
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail) {
            ArenaPage* pNext = pAvail->pNext;
            Deallocate(pAvail);
            pAvail = pNext;
        }
    }
}
}   // namespace f4m_14170d8a0

// @f4 0x14170da70
// BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_14170da80 {
class BSAnimationDBData;
namespace BShkbHkxDB {struct DBTraits;}
namespace BSResource {
struct EntryBase {};
class EntryDBBaseUtil {public:static bool ReleaseEntryAction(EntryBase*);};
template<class Traits>class EntryDB;
template<class Traits,class DB>struct EntryDBTraits {struct CArgs;};
template<class T,class Args>class Entry:public EntryBase {};
template<class T>class EntryQueue {public:unsigned char queueState[24];void Push(T*);};
template<class T,unsigned int Count>struct EntryBucketQueue {
    EntryQueue<T> Buckets[Count];
    volatile unsigned int uiStep;
    void Push(T* entry) {
        unsigned int index=uiStep+Count-1;
        index&=Count-1;
        Buckets[index].Push(entry);
    }
};
}
typedef BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimationEntry;
struct AnimationDBABI {
    unsigned char databaseState[0x22700];
    BSResource::EntryBucketQueue<AnimationEntry,32> ReleaseQueue;
};
extern AnimationDBABI* DAT_1438ccfd0;
namespace BSResource {
template<class T,class DB>class RHandleType {
public:
    T* pEntry;
    ~RHandleType() {
        T* entry=pEntry;
        if(entry) {
            AnimationDBABI* database=DAT_1438ccfd0;
            if(EntryDBBaseUtil::ReleaseEntryAction(entry)) {
                database->ReleaseQueue.Push(entry);
            }
        }
    }
};
}
namespace {
class BSResourceAssetLoader {
public:
    struct Entry {
        Entry* pNext;
        BSResource::RHandleType<AnimationEntry,BSResource::EntryDB<BShkbHkxDB::DBTraits> > Handle;
    };
};
}
class ScrapHeap;
class BSTObjectArenaScrapAlloc {public:ScrapHeap* heap;};
void BSTObjectArena_RemoveHeadPage_2(void*,bool);
template<class T,class Allocator,unsigned int Count>class BSTObjectArena:public Allocator {
public:
    struct Page {unsigned char Buffer[sizeof(T)*Count];Page* pNext;};
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
    void ClearFront(bool abFreeMemory);
};
// src: PC_PDB_2019 0x14170da80
 template<>void BSTObjectArena<BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::ClearFront(bool abFreeMemory) {
    reinterpret_cast<BSResourceAssetLoader::Entry*>(pCurrHeadPos)->~Entry();
    pCurrHeadPos+=sizeof(BSResourceAssetLoader::Entry);
    if(pCurrHeadPos>=reinterpret_cast<char*>(pHead)+32*sizeof(BSResourceAssetLoader::Entry)) {
        BSTObjectArena_RemoveHeadPage_2(this,abFreeMemory);
    }
    --Size;
}
}   // namespace f4m_14170da80

// @f4 0x14170e390
// BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_14170e3a0 {
void* BSTObjectArena_PageEnd_3(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_14170e3a0

// @f4 0x14170e3c0
// BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_14170e3d0 {
void* BSTObjectArena_PageEndT_2(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_14170e3d0

// @f4 0x14170e3d0
// BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryDB<BShkbHkxDB   bstarray.inl:367
namespace f4m_14170e3e0 {
struct Object_14170e3e0
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t BSTArray_QAllocSize(const Object_14170e3e0* object)
{
    return object->value;
}
}   // namespace f4m_14170e3e0

// @f4 0x14170e3e0
// BSBoneLODExtraData::QBoneLOD   bsbonelodextradata.h:98
namespace f4m_14170e3f0 {
struct Item_14170e3f0
{
    uint8_t unk00[0x10];
};

struct Object_14170e3f0
{
    Item_14170e3f0* BSBoneLODExtraData_QBoneLOD(uint32_t index) const;

    uint8_t unk00[0x18];
    Item_14170e3f0* items; // 0x18
};

// The address of the item at the index.
Item_14170e3f0* Object_14170e3f0::BSBoneLODExtraData_QBoneLOD(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_14170e3f0

// @f4 0x14170e3f0
// BSBoneLODTuple::QBoneName   bsbonelodextradata.h:66
namespace f4m_14170e400 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSBoneLODTuple_QBoneName(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14170e400

// @f4 0x14170e400
// BSBoneLODTuple::QDistance   bsbonelodextradata.h:65
namespace f4m_14170e410 {
// src: reasoned; the object whose first word this reports.
struct ValueHolder
{
    int value;              // 0x00
};

int BSBoneLODTuple_QDistance(ValueHolder* object)
{
    return object->value;
}
}   // namespace f4m_14170e410

// @f4 0x14170e420
// BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_14170e430 {
// src: reasoned - negated dword field test at 0x38
bool BSTObjectArena_QEmpty_2(void* self)
{
    return !(*(int*)((char*)self + 0x38));
}
}   // namespace f4m_14170e430

// @f4 0x14170e430
// `anonymous namespace'::BSResourceAssetLoader::QFoundLastFile   bshkbutils.cpp:136
namespace f4m_14170e440 {
struct UnkObject {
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
    uint16_t unk70;
    uint8_t unk72;
};

unsigned int BSResourceAssetLoader_QFoundLastFile(UnkObject* self) {
    return self->unk72;
}
}   // namespace f4m_14170e440

// @f4 0x14170e450
// BShkbUtils::CreateStateArrayFunctor::QMaxID   bshkbutils.cpp:699
namespace f4m_14170e460 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
};
int BShkbUtils_CreateStateArrayFunctor_QMaxID(const UnknownRecord* record)
{
    return record->unk48;
}
}   // namespace f4m_14170e460

// @f4 0x14170e4a0
// BSBoneLODExtraData::QNumBoneLOD   bsbonelodextradata.h:97
namespace f4m_14170e4b0 {
struct Object_14170e4b0
{
    uint8_t unk00[0x28];
    uint32_t value; // 0x28
};

// Returns the 32-bit field at offset 0x28.
uint32_t BSBoneLODExtraData_QNumBoneLOD(const Object_14170e4b0* object)
{
    return object->value;
}
}   // namespace f4m_14170e4b0

// @f4 0x14170e4f0
// BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_14170e500 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int BSTObjectArena_QSize_3(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace f4m_14170e500

// @f4 0x14170e520
// BShkbUtils::CreateStateArrayFunctor::QSize   bshkbutils.cpp:700
namespace f4m_14170e530 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int BShkbUtils_CreateStateArrayFunctor_QSize(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace f4m_14170e530

// @f4 0x14170e540
// BSBoneLODExtraData::QTag   bsbonelodextradata.h:95
namespace f4m_14170e550 {
extern char BSBoneLODExtraData_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSBoneLODExtraData_QTag() const;
};

const void* BGSProcedureRangeExecState::BSBoneLODExtraData_QTag() const
{
    return &BSBoneLODExtraData_TagS;
}
}   // namespace f4m_14170e550

// @f4 0x14170e560
// BShkbHkxDB::ProjectDBData::QhkbProjectData   bshkbhkxdb.h:223
namespace f4m_14170e570 {
struct Obj {
    char m_pad_0x0[0x150];
    void* m_value;
};

void* BShkbHkxDB_ProjectDBData_QhkbProjectData(Obj* self) { return self->m_value; }
}   // namespace f4m_14170e570

// @f4 0x14170e8e0
// BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_14170e8f0 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_2(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_14170e8f0

// @f4 0x14170e960
// `anonymous namespace'::BSResourceAssetLoader::ReplicateLastLoadedHandle   bshkbutils.cpp:148
namespace f4m_14170e970 {
// src: PC_PDB_2019 0x14170e970
// `anonymous namespace'::BSResourceAssetLoader::ReplicateLastLoadedHandle (BSAnimation/BShkbUtils.cpp): hands out
// another reference to the animation database entry loaded last, or releases the caller's handle if there is none.

namespace BSResource
{
    struct EntryBase;

    // src: PC_PDB_2019 (BSResource::EntryDBBaseUtil::ReleaseEntryAction)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// The animation database entry (BSResource::Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, ...>::CArgs>).
struct AnimationDBEntry;

// RHandleType<Entry, EntryDB<BShkbHkxDB::DBTraits>>: a counted reference to a database entry.
struct AnimationDBHandle
{
    AnimationDBEntry* pEntry;
};

// EntryQueue<Entry>, one per frame slot of the database.
struct AnimationDBEntryQueue
{
    char data[0x18];
};

// EntryDB<BShkbHkxDB::DBTraits>: the release queues and the current queue index.
struct AnimationDB
{
    char unk0[0x22700];
    AnimationDBEntryQueue kReleaseQueues[32];   // 22700
    uint32_t uiCurrentQueue;                    // 22a00
};

extern AnimationDB* DAT_1438ccfd0;   // the animation database

// BSResource::Replicate<Entry, EntryDB>(RHandleType& arDest, const RHandleType& arSource)
void BSResource_Replicate(AnimationDBHandle& arDest, const AnimationDBHandle& arSource);
// BSResource::EntryQueue<Entry>::Push
void BSResource_EntryQueue_Push(AnimationDBEntryQueue* apQueue, AnimationDBEntry* apEntry);

// The entry loaded last: an asset record holding its handle at +8.
struct LoadedAnimationAsset
{
    void* pKey;
    AnimationDBHandle kHandle;   // 08
};

namespace
{
    class BSResourceAssetLoader
    {
    public:
        bool ReplicateLastLoadedHandle(AnimationDBHandle& arHandle) const;

        char unk0[0x58];
        LoadedAnimationAsset* pLastLoaded;   // 58
    };

    bool BSResourceAssetLoader::ReplicateLastLoadedHandle(AnimationDBHandle& arHandle) const
    {
        bool bResult = pLastLoaded != 0;
        if (bResult)
        {
            BSResource_Replicate(arHandle, pLastLoaded->kHandle);
        }
        else
        {
            AnimationDBEntry* pEntry = arHandle.pEntry;
            if (pEntry)
            {
                arHandle.pEntry = 0;
                AnimationDB* pDB = DAT_1438ccfd0;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(pEntry)))
                {
                    const uint32_t& ruiQueue = pDB->uiCurrentQueue + 31;
                    BSResource_EntryQueue_Push(&pDB->kReleaseQueues[ruiQueue & 31], pEntry);
                }
            }
        }
        return bResult;
    }
}
}   // namespace f4m_14170e970

// @f4 0x14170ebb0
// BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_14170ebc0 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_2(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace f4m_14170ebc0

// @f4 0x14170eeb0
// BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,BSResource::EntryDB<BShkbHkxDB   bstarray.inl:451
namespace f4m_14170eec0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_3(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_3(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14170eec0

// @f4 0x14170f3a0
// BSTBTreePolicy<hkbNode *,hkbNode *,BSTScrapSet<hkbNode *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl   bstbtree.h:291
namespace f4m_14170f3b0 {
struct TreeNode_14170f3b0 {
    uint64_t keys[6];
    TreeNode_14170f3b0* children[7];
    uint32_t keyCount;
};

struct TreeSplit_14170f3b0 {
    uint64_t key;
    TreeNode_14170f3b0* right;
    TreeSplit_14170f3b0() : right(0) {}
};

struct TreePosition_14170f3b0 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_14170f3b0(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_14170f3b0;
void* BSTObjectArenaScrapAlloc_Allocate(Tree_14170f3b0* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry(Tree_14170f3b0* tree, TreeNode_14170f3b0* node, uint32_t& splitNeeded,
                   TreeSplit_14170f3b0& split, const uint64_t& key, const uint64_t& value,
                   TreePosition_14170f3b0& position, bool replace);

struct Tree_14170f3b0 {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode_14170f3b0* root;
    TreeNode_14170f3b0* freeList;

    TreeNode_14170f3b0* AllocNode() {
        TreeNode_14170f3b0* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_14170f3b0*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl(Tree_14170f3b0* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_14170f3b0* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_14170f3b0* oldRoot = tree->root;
    TreeSplit_14170f3b0 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_14170f3b0 position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode_14170f3b0* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_14170f3b0

// @f4 0x14170f4c0
// BSTBTreePolicy<hkbNode *,hkbNode *,BSTScrapSet<hkbNode *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_14170f4d0 {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool BSTBTreePolicy_SetAtImpl(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace f4m_14170f4d0

// @f4 0x14170f7c0
// BSTArray<BSFlattenedBoneRef,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_14170f7d0 {
// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class NiNode : public NiRefObject {
};

// src: PC_PDB_2019 (class name).  Reasoned fields: the bone node and its index (unset = -1).
class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : iBoneIndex(-1) {}

    NiPointer<NiNode> spBone;
    int iBoneIndex;
};

// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i) {
            new (pItem) T();
            ++pItem;
        }
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x14170f7d0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            const unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (bResult) {
            ConstructItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructItems(size, aiNewSize - size);
    }
    if (bResult) {
        size = aiNewSize;
    }
    return bResult;
}

template bool BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace f4m_14170f7d0

// @f4 0x14170fac0
// hkArrayBase<hkbAnimationBindingWithTriggers::Trigger>::_pushBack   hkarray.inl:274
namespace f4m_14170fad0 {
struct hkMemoryAllocator;

// A 0x18-byte element whose copy constructor lives out of line.
struct hkArrayElement170 {
    hkArrayElement170(const hkArrayElement170& other) throw();
    char data[0x18];
};

struct hkArrayElement170Array {
    hkArrayElement170* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(hkMemoryAllocator& alloc, const hkArrayElement170& item);
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
void hkbAnimationBindingWithTriggers_Trigger_ctor(hkArrayElement170* dest, const hkArrayElement170& source) throw();

inline hkArrayElement170::hkArrayElement170(const hkArrayElement170& other) throw()
{
    hkbAnimationBindingWithTriggers_Trigger_ctor(this, other);
}

// src: reasoned name (hkArray::pushBack: grow when full, copy-construct the new last element)
void hkArrayElement170Array::pushBack(hkMemoryAllocator& alloc, const hkArrayElement170& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, this, sizeof(hkArrayElement170));
    }
    new (m_data + m_size) hkArrayElement170(item);
    m_size++;
}
}   // namespace f4m_14170fad0

// @f4 0x14170fea0
// hkbStateMachine::getStateInfoById   hkbstatemachine.inl:250
namespace f4m_14170feb0 {
int hkbStateMachine_getStateIndex(void* object);

struct Object_14170feb0 {
    char unk00[0xd0];
    void** items;  // d0
};

// src: reasoned; the item at the index hkbStateMachine_getStateIndex gives. Name unknown.
void* hkbStateMachine_getStateInfoById(Object_14170feb0* object)
{
    return object->items[hkbStateMachine_getStateIndex(object)];
}
}   // namespace f4m_14170feb0

// @f4 0x14170ff40
// hkbStateMachine::getTransitionInfo   hkbstatemachine.inl:518
namespace f4m_14170ff50 {
extern unsigned long long hkMapBase_getWithDefault(void *self, unsigned long long key,
                                        unsigned long long def);

class hkbBehaviorGraph {
public:
  struct Data {
    char m_pad[0x50];
    char m_idToStateMachineTemplateMap[1];
  };
  char m_pad[0xe8];
  Data *m_data;
};

class hkbStateMachine {
public:
  struct TransitionInfo {
    char m_data[72];
  };
  struct TransitionInfoReference {
    short m_fromStateIndex;
    short m_transitionIndex;
    short m_stateMachineId;
  };
  struct TransitionInfoArray {
    void *m_vtable;
    int m_memSizeAndFlags;
    int m_refCount;
    TransitionInfo *m_transitions;
    int m_size;
    int m_capacityAndFlags;
  };
  class StateInfo {
  public:
    char m_pad[0x50];
    TransitionInfoArray *m_transitions;
    TransitionInfo &getTransitionInfo(int index) const {
      return m_transitions->m_transitions[index];
    }
  };

  char m_pad[208];
  StateInfo **m_states;
  int m_numStates;
  int m_statesCap;
  TransitionInfoArray *m_wildcardTransitions;

  TransitionInfo *getTransitionInfo(
      const hkbBehaviorGraph &rootBehavior,
      const TransitionInfoReference &transitionInfoReference) const;
};

// src: PC_PDB_2019 0x14170ff50
hkbStateMachine::TransitionInfo *hkbStateMachine::getTransitionInfo(
    const hkbBehaviorGraph &rootBehavior,
    const TransitionInfoReference &transitionInfoReference) const {
  if (transitionInfoReference.m_fromStateIndex == -1) {
    const hkbStateMachine *sm = this;
    if (transitionInfoReference.m_stateMachineId != -1) {
      void *map = rootBehavior.m_data->m_idToStateMachineTemplateMap;
      sm = reinterpret_cast<const hkbStateMachine *>(hkMapBase_getWithDefault(
          map, static_cast<unsigned short>(transitionInfoReference.m_stateMachineId),
          0));
    }
    return &sm->m_wildcardTransitions
                ->m_transitions[transitionInfoReference.m_transitionIndex];
  }
  return &m_states[transitionInfoReference.m_fromStateIndex]
              ->getTransitionInfo(transitionInfoReference.m_transitionIndex);
}
}   // namespace f4m_14170ff50

// @f4 0x141710130
// hkArray<hkbAnimationBindingWithTriggers::Trigger,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141710140 {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" void hkbAnimationBindingWithTriggers_Trigger_ctor(void* dst, void* src);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct Cls_141710140 {
    void* data;
    int32_t size;
    uint32_t flags;
};

extern "C" void hkArray_pushBack_2(Cls_141710140* self, void* src)
{
    uint32_t cap = self->flags & 0x3FFFFFFF;
    if (self->size == static_cast<int32_t>(cap)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x18);
    }
    int64_t idx = self->size;
    void* dst = static_cast<uint8_t*>(self->data) + idx * 0x18;
    if (dst != nullptr) {
        hkbAnimationBindingWithTriggers_Trigger_ctor(dst, src);
    }
    ++self->size;
}
}   // namespace f4m_141710140

// @f4 0x141710240
// hkbCharacter::setSetup   hkbcharacter.inl:90
namespace f4m_141710250 {
// A reference-counted object. The 32-bit word at +0x08 holds the number of owning
// references in its low half and the allocation size and flags in its high half;
// an object whose flags are zero takes part in no reference counting.
// src: reasoned name (16-bit count above 16 bits of flags, as the atomics show)
class RefCountedObject {
public:
    virtual void Unknown00();   // +0x00
    virtual void Unknown08();   // +0x08
    virtual void Unknown10();   // +0x10
    virtual void Destroy();     // +0x18 releases an object whose last reference goes

    union RefCountWord {
        uint32_t value;             // +0x08 the whole word the atomics compare and swap
        struct {
            uint16_t referenceCount;   // +0x08 number of owning references
            uint16_t memSizeAndFlags;  // +0x0A allocation size and flags, zero for an untracked object
        };
    };
    RefCountWord refCount;   // +0x08
};

extern "C" long _InterlockedCompareExchange(long*, long, long);

// Tells the owner that one of its references changed.  src: reasoned name
void hkbCharacter_refreshOutput(void* owner);

// An object that holds one reference-counted child at +0x78.
class RefCountedOwner {
public:
    uint32_t unk00;   // +0x00
    uint32_t unk04;   // +0x04
    uint32_t unk08;   // +0x08
    uint32_t unk0C;   // +0x0C
    uint32_t unk10;   // +0x10
    uint32_t unk14;   // +0x14
    uint32_t unk18;   // +0x18
    uint32_t unk1C;   // +0x1C
    uint32_t unk20;   // +0x20
    uint32_t unk24;   // +0x24
    uint32_t unk28;   // +0x28
    uint32_t unk2C;   // +0x2C
    uint32_t unk30;   // +0x30
    uint32_t unk34;   // +0x34
    uint32_t unk38;   // +0x38
    uint32_t unk3C;   // +0x3C
    uint32_t unk40;   // +0x40
    uint32_t unk44;   // +0x44
    uint32_t unk48;   // +0x48
    uint32_t unk4C;   // +0x4C
    uint32_t unk50;   // +0x50
    uint32_t unk54;   // +0x54
    uint32_t unk58;   // +0x58
    uint32_t unk5C;   // +0x5C
    uint32_t unk60;   // +0x60
    uint32_t unk64;   // +0x64
    uint32_t unk68;   // +0x68
    uint32_t unk6C;   // +0x6C
    uint32_t unk70;   // +0x70
    uint32_t unk74;   // +0x74
    RefCountedObject* child;   // +0x78
};

// Replaces the owner's child reference with `object`: one reference is added for the
// new child, the reference the slot held is dropped, and the owner is notified.
void hkbCharacter_setSetup(RefCountedOwner* owner, RefCountedObject* object)
{
    // The slot itself, so the old reference is read once and the slot is written once.
    RefCountedObject** slot = &owner->child;

    if (object != 0) {
        if (object->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = object->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue + 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&object->refCount.value,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
        }
    }

    if (*slot != 0) {
        RefCountedObject* oldObject = *slot;
        if (oldObject->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = oldObject->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&oldObject->refCount.value,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                oldObject->Destroy();
        }
    }

    *slot = object;
    return hkbCharacter_refreshOutput(owner);
}
}   // namespace f4m_141710250

// @f4 0x142ae1020
// `dynamic initializer for 'BSAnimationConstants::IgnorePrefixSC''   bshkbutils.cpp:66
namespace f4m_142ae1030 {
class BSFixedString;

extern BSFixedString BSAnimationConstants_IgnorePrefixSC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_IgnorePrefixSC();

// src: The initializer's string literal supplies the name.
void InitializeX_FixedString()
{
    BSFixedString_ctor(&BSAnimationConstants_IgnorePrefixSC, "x_");
    atexit_f(destroy_IgnorePrefixSC);
}
}   // namespace f4m_142ae1030

// @f4 0x142ae1070
// `anonymous namespace'::`dynamic initializer for 'StateNamePrefixSC''   bshkbutils.cpp:70
namespace f4m_142ae1080 {
class BSFixedString;

extern BSFixedString StateNamePrefixSC_f;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_StateNamePrefixSC();

// src: The initializer's string literal supplies the name.
void InitializeIState_FixedString()
{
    BSFixedString_ctor(&StateNamePrefixSC_f, "iState_");
    atexit_f(destroy_StateNamePrefixSC);
}
}   // namespace f4m_142ae1080

// @f4 0x142bfc890
// `dynamic atexit destructor for 'BSAnimationConstants::IgnorePrefixSC''
namespace f4m_142bfc8a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSAnimationConstants_IgnorePrefixSC;
void BSFixedString_dtor(void *object);

void destroy_IgnorePrefixSC() { BSFixedString_dtor(&BSAnimationConstants_IgnorePrefixSC); }
}   // namespace f4m_142bfc8a0

// @f4 0x142bfc8b0
// `anonymous namespace'::`dynamic atexit destructor for 'StateNamePrefixSC''
namespace f4m_142bfc8c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StateNamePrefixSC_f;
void BSFixedString_dtor(void *object);

void destroy_StateNamePrefixSC() { BSFixedString_dtor(&StateNamePrefixSC_f); }
}   // namespace f4m_142bfc8c0
