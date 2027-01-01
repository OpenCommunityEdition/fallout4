#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14198c8f0
// hkbCharacter::clearLuaState   hkbcharacterinternal.cpp:57
namespace f4m_14198c900 {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    void* mc0; // +0xc0
};

void hkbLuaBase_closeLua(void*);

void hkbCharacter_clearLuaState(Object* apArg1)
{
    if (apArg1->mc0 != 0)
    {
        hkbLuaBase_closeLua(apArg1->mc0);
    }
    apArg1->mc0 = 0;
}
}   // namespace f4m_14198c900

// @f4 0x14198cb90
// hkbCharacter::rebuildLuaScripts   hkbcharacterinternal.cpp:190
namespace f4m_14198cba0 {
struct Object_14198cce0;
struct Object_14198cd00;
struct Outer_14198cca0;

struct Context_14198cba0
{
    uint8_t data[0x58];                    
};

struct Source_14198cba0
{
    uint8_t unk00[0xf0];                   
    uint64_t field_f0;                     
    uint64_t field_f8;                     
};

struct Interface_14198cba0
{
    virtual void unk00();                  
    virtual void unk08();                  
    virtual void unk10();                  
    virtual void unk18();                  
    virtual void unk20();                  
    virtual void unk28();                  
    virtual void unk30();                  
    virtual void unk38(void* context);     
    virtual void unk40();                  
    virtual void unk48();                  
    virtual void unk50(void* context);     
    uint8_t pad08[0x1a2];                  
    uint8_t flag1aa;                       
};

struct Task_14198cba0
{
    uint8_t unk00[0x80];                   
    Interface_14198cba0* listener;         
    uint8_t unk88[0x18];                   
    Source_14198cba0* source;              
    uint8_t unka8[0x18];                   
    uint64_t handle;                       
};

void hkbContext_ctor(Context_14198cba0* context, Task_14198cba0* task, uint64_t arg3, uint64_t arg4);
void hkbContext_dtor(Context_14198cba0* context);
bool hkbCharacter_isLuaDebuggerConnected(Object_14198cd00*);
void hkbCharacter_disconnectLuaDebugger(Object_14198cce0*);
void hkbCharacter_clearLuaState(Task_14198cba0* task);
uint64_t hkbLuaBase_initLua();
void hkbCharacter_initScriptFiles(Task_14198cba0* task);
bool hkbCharacter_connectLuaDebugger(Outer_14198cca0*);

void hkbCharacter_rebuildLuaScripts(Task_14198cba0* task)
{
    if (task->handle == 0)
        return;

    Context_14198cba0 context;

    uint64_t arg3 = 0;
    uint64_t arg4 = 0;
    Source_14198cba0* source = task->source;
    if (source != 0) {
        arg4 = source->field_f0;
        arg3 = source->field_f8;
    }
    hkbContext_ctor(&context, task, arg3, arg4);

    bool flag;
    Interface_14198cba0* listener = task->listener;
    if (listener != 0 && listener->flag1aa != 0) {
        flag = true;
        listener->unk50(&context);
    } else {
        flag = false;
    }

    bool changed = hkbCharacter_isLuaDebuggerConnected(reinterpret_cast<Object_14198cd00*>(task));
    hkbCharacter_disconnectLuaDebugger(reinterpret_cast<Object_14198cce0*>(task));
    hkbCharacter_clearLuaState(task);
    task->handle = hkbLuaBase_initLua();
    hkbCharacter_initScriptFiles(task);

    if (changed)
        hkbCharacter_connectLuaDebugger(reinterpret_cast<Outer_14198cca0*>(task));

    if (flag)
        task->listener->unk38(&context);

    hkbContext_dtor(&context);
}
}   // namespace f4m_14198cba0

// @f4 0x14198cc90
// hkbCharacter::connectLuaDebugger   hkbcharacterinternal.cpp:160
namespace f4m_14198cca0 {
struct Inner_14198cca0
{
    uint8_t unk00[0x11c];
    uint32_t value;
};

struct Outer_14198cca0
{
    uint8_t unk00[0xa0];
    Inner_14198cca0* inner;
    uint8_t unkA8[0x18];
    void* target;
};

bool hkbLuaBase_initDebugger(void* target, uint32_t value);

bool hkbCharacter_connectLuaDebugger(Outer_14198cca0* obj)
{
    void* target = obj->target;
    if (target)
    {
        Inner_14198cca0* inner = obj->inner;
        uint32_t value = inner ? inner->value : 0xffffffff;
        return hkbLuaBase_initDebugger(target, value);
    }
    return false;
}
}   // namespace f4m_14198cca0

// @f4 0x14198ccd0
// hkbCharacter::disconnectLuaDebugger   hkbcharacterinternal.cpp:172
namespace f4m_14198cce0 {
struct Object_14198cce0 {
    char pad00[0xc0];
    void* pTarget;
};

void hkbLuaBase_closeLuaDebugger(Object_14198cce0* object);

void hkbCharacter_disconnectLuaDebugger(Object_14198cce0* object)
{
    Object_14198cce0* target = (Object_14198cce0*)object->pTarget;
    if (target != 0)
        hkbLuaBase_closeLuaDebugger(target);
}
}   // namespace f4m_14198cce0

// @f4 0x14198ccf0
// hkbCharacter::isLuaDebuggerConnected   hkbcharacterinternal.cpp:180
namespace f4m_14198cd00 {
struct Object_14198cd00 {
    char pad00[0xc0];
    void* pTarget;
};

bool hkbLuaBase_isLuaDebuggerConnected(void* target);

bool hkbCharacter_isLuaDebuggerConnected(Object_14198cd00* object)
{
    void* target = object->pTarget;
    if (target != 0)
        return hkbLuaBase_isLuaDebuggerConnected(target);
    return false;
}
}   // namespace f4m_14198cd00

// @f4 0x14198cd10
// hkbCharacter::getFilenameFromFunction   hkbcharacterinternal.cpp:291
namespace f4m_14198cd20 {
extern uint8_t DAT_142c4bb83[];
extern void hkStringPtr_ctor(uint64_t);
extern void hkStringPtr_ctor_2(uint64_t, uint64_t);
extern void hkStringPtr_ctor_3(uint64_t, uint64_t);
extern void hkStringPtr_dtor(uint64_t);
extern uint64_t hkbLuaBase_getFileInfoFromFunction(uint64_t, uint64_t, uint64_t);

uint64_t hkbCharacter_getFilenameFromFunction(int64_t argument1,uint64_t argument2,uint64_t *argument3)
{
  int value1;
  uint8_t buffer18 [16];

  if (*(int64_t *)(argument1 + 0xc0) != 0) {
    hkStringPtr_ctor((uint64_t)(buffer18));
    value1 = (int)hkbLuaBase_getFileInfoFromFunction((uint64_t)(*(uint64_t *)(argument1 + 0xc0)), (uint64_t)(*argument3 & 0xfffffffffffffffe), (uint64_t)(buffer18));
    if (value1 != 0) {
      hkStringPtr_ctor_3((uint64_t)(argument2), (uint64_t)(buffer18));
      hkStringPtr_dtor((uint64_t)(buffer18));
      return argument2;
    }
    hkStringPtr_dtor((uint64_t)(buffer18));
  }
  hkStringPtr_ctor_2((uint64_t)(argument2), (uint64_t)(DAT_142c4bb83));
  return argument2;
}
}   // namespace f4m_14198cd20

// @f4 0x14198cdc0
// hkbCharacter::getLineNumberFromFunction   hkbcharacterinternal.cpp:307
namespace f4m_14198cdd0 {
struct LookupContext_14198cdd0 {
    uint8_t unk00[0xc0];      
    void* container;          
};

struct LookupResult_14198cdd0 {
    uint8_t unk00[8];         
    uint32_t value08;         
};

void hkStringPtr_ctor(LookupResult_14198cdd0* result);
void hkStringPtr_dtor(LookupResult_14198cdd0* result);
int hkbLuaBase_getFileInfoFromFunction(void* container, uint64_t key, LookupResult_14198cdd0* result);

int hkbCharacter_getLineNumberFromFunction(LookupContext_14198cdd0* context, uint64_t* keyPtr)
{
    if (context->container == 0)
        return -1;

    LookupResult_14198cdd0 result;
    hkStringPtr_ctor(&result);

    uint64_t key = *keyPtr & 0xfffffffffffffffe;
    if (hkbLuaBase_getFileInfoFromFunction(context->container, key, &result))
    {
        uint32_t value = result.value08;
        hkStringPtr_dtor(&result);
        return (int)value;
    }

    hkStringPtr_dtor(&result);
    return -1;
}
}   // namespace f4m_14198cdd0

// @f4 0x14198d0d0
// hkbCharacter::activateInternal   hkbcharacterinternal.cpp:22
namespace f4m_14198d0e0 {
struct LookupResult_14198cdd0;

struct Object_14198d0e0
{
    uint8_t unk00[0x78];             
    void* linkA;                     
    uint8_t unk80[0x8];              
    void* linkB;                     
    uint8_t unk90[0x30];             
    uint64_t active;                 
};

struct ChainA_14198d0e0
{
    uint8_t unk00[0x40];             
    void* next;                      
};

struct ChainB_14198d0e0
{
    uint8_t unk00[0xb0];             
    void* next;                      
};

struct ChainC_14198d0e0
{
    uint8_t unk00[0xc0];             
    uint64_t taggedValue;            
};

struct ChainD_14198d0e0
{
    uint8_t unk00[0x20];             
    void* next;                      
};

struct ChainE_14198d0e0
{
    uint8_t unk00[0x68];             
    uint64_t taggedValue;            
};

struct EventData_14198d0e0
{
    uint64_t first;                  
    uint64_t second;                 
    uint8_t unk10[0x28];             
    uint32_t code;                   
    uint64_t third;                  
    uint8_t unk48[0x8];              
};

struct Scratch_14198d0e0
{
    uint64_t result;                 
};

void hkbCharacter_initializeLua(Object_14198d0e0* source, void* argument);
void hkbLuaBase_LuaOptions_ctor(EventData_14198d0e0* data, void* argument);
uint64_t* hkbCharacter_getName(Object_14198d0e0* source, Scratch_14198d0e0* scratch);
void hkStringPtr_dtor(LookupResult_14198cdd0*);
void hkbLuaBase_callLua(EventData_14198d0e0* data, uint32_t first, uint32_t second);

void hkbCharacter_activateInternal(Object_14198d0e0* source, void* argument)
{
    hkbCharacter_initializeLua(source, argument);
    if (source->active == 0)
        return;

    EventData_14198d0e0 data;
    hkbLuaBase_LuaOptions_ctor(&data, argument);

    uint64_t first = ((ChainC_14198d0e0*)((ChainB_14198d0e0*)((ChainA_14198d0e0*)source->linkA)->next)->next)->taggedValue;
    data.first = first & ~1ULL;

    ChainE_14198d0e0* chain = (ChainE_14198d0e0*)((ChainD_14198d0e0*)source->linkB)->next;
    Scratch_14198d0e0 scratch;
    uint64_t second = chain->taggedValue;
    data.code = 0x7344ee80;
    data.second = second & ~1ULL;

    uint64_t* result = hkbCharacter_getName(source, &scratch);
    data.third = *result & ~1ULL;

    hkStringPtr_dtor((LookupResult_14198cdd0*)&scratch);
    hkbLuaBase_callLua(&data, 0, 0);
}
}   // namespace f4m_14198d0e0

// @f4 0x14198d190
// hkbCharacter::deactivateInternal   hkbcharacterinternal.cpp:40
namespace f4m_14198d1a0 {
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbLuaBase {
public:
    class LuaOptions {
    public:
        const char *m_script, *m_rootPath;
        const hkbContext *m_context;
        hkbGeneratorOutput *m_output;
        const hkbEvent *m_event;
        void *m_queryInterface;
        float m_timestep;
        int m_refId;
        unsigned m_internalData;
        const char *m_callerName;
        LuaOptions(const hkbContext *);
    };
    static int callLua(const LuaOptions *, bool, bool *);
};
struct hkbCharacterStringDataX { char pad[0xc8]; hkStringPtr m_script; };
struct hkbCharacterDataX { char pad[0xb0]; hkbCharacterStringDataX *m_stringData; };
struct hkbCharacterSetupX { char pad[0x40]; hkbCharacterDataX *m_data; };
struct hkbRoot2X { char pad[0x68]; hkStringPtr m_root; };
struct hkbBehaviorGraphX { char pad[0x20]; hkbRoot2X *m_next; };
class hkbCharacter {
public:
    char pad0[0x78];
    hkbCharacterSetupX *m_setup;
    char pad1[0x8];
    hkbBehaviorGraphX *m_graph;
    char pad2[0x30];
    void *m_world;
    hkStringPtr getName() const;
    void deactivateInternal(const hkbContext *context);
};

// src: PC_PDB_2019 0x14198d1a0
void hkbCharacter::deactivateInternal(const hkbContext *context)
{
    if (m_world) {
        hkbLuaBase::LuaOptions options(context);
        options.m_script = m_setup->m_data->m_stringData->m_script.cString();
        options.m_rootPath = m_graph->m_next->m_root.cString();
        options.m_internalData = 0x7344ee80;
        options.m_callerName = getName().cString();
        hkbLuaBase::callLua(&options, false, 0);
    }
}
}   // namespace f4m_14198d1a0

// @f4 0x14198d240
// hkbCharacter_hasScriptConditional   hkbcharacterinternal.cpp:67
namespace f4m_14198d250 {
struct Element_14198d250 {
    uint8_t unk00[0x28];
    void* unk28;             
    uint8_t unk30[0x48 - 0x30];
};

struct ElementOwner_14198d250 {
    Element_14198d250* items; 
    int32_t count;            
};

struct Checkable_14198d250 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool unk28();     
};

bool hkbCharacter_hasScriptConditional_f(ElementOwner_14198d250* owner)
{
    if (owner == 0)
        return false;

    int index = 0;
    if (owner->count > 0)
    {
        do
        {
            Checkable_14198d250* item = (Checkable_14198d250*)owner->items[index].unk28;
            if (item != 0 && item->unk28())
                return true;
            ++index;
        } while (index < owner->count);
    }
    return false;
}
}   // namespace f4m_14198d250

// @f4 0x14198d2c0
// hkbLuaBase::LuaFileInfo::LuaFileInfo
namespace f4m_14198d2d0 {
void hkStringPtr_ctor(void*);

void* hkbLuaBase_LuaFileInfo_ctor(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_14198d2d0

// @f4 0x14198d330
// hkStringMap<hkbScriptAssetLoader::ScriptEntry *,hkContainerHeapAllocator>::hasKey   hkstringmap.h:75
namespace f4m_14198d340 {
extern uint64_t hkCachedHashMap_findKey(uint64_t, uint64_t);
extern void hkCachedHashMap_isValid(uint64_t, uint64_t, uint64_t);

uint64_t hkStringMap_hasKey(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = hkCachedHashMap_findKey((uint64_t)(argument1), (uint64_t)(argument3));
  hkCachedHashMap_isValid((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}
}   // namespace f4m_14198d340
