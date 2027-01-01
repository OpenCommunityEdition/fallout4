#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <Windows.h>
#include "BSSpinLock.h"

// @f4 0x140109b20
// FloatToInt   bsutilities.h:163
namespace f4m_140109b30 {
int FloatToIntTruncate(float value)
{
    return (int)value;
}
}   // namespace f4m_140109b30

// @f4 0x140109b30
// FloatToIntTruncate   bsutilities.h:155
namespace f4m_140109b40 {
int32_t FloatToIntTruncate(float value)
{
    return (int32_t)value;
}
}   // namespace f4m_140109b40

// @f4 0x140109b40
// BSResource::EntryDB<BSMaterialDB::DBTraits>::Force   bsresourceentrydb.h:1569
namespace f4m_140109b50 {
struct BSFixedString { void* p; ~BSFixedString() throw(); };
void BSFixedString_ctor(BSFixedString*) throw();
struct Info { bool flag; BSFixedString name; Info() throw() : flag(false) { BSFixedString_ctor(&name); } };
struct Clip { char pad[0xc]; unsigned int flags; };
struct Graph { void* BSResource_Streamer_PopMatchingEntry(Clip*, Info*) throw(); };
struct Mgr {
    char pad[0x100]; Graph graph;
    void BSResource_EntryDBBase_LoadEntryFromQueue(Clip*, Info*, void*) throw();
};
struct Caps {
    char pad[0x100]; Mgr mgr;
    int BSResource_EntryDB_Force(Clip* const& clip);
};
int Caps::BSResource_EntryDB_Force(Clip* const& clip) {
    Clip* c = clip;
    int result = 0;
    unsigned int s = c->flags & 0x70000000;
    if (s == 0x10000000 || s == 0x20000000) {
        Mgr* m = &mgr;
        {
            Info info;
            if (m->graph.BSResource_Streamer_PopMatchingEntry(c, &info)) m->BSResource_EntryDBBase_LoadEntryFromQueue(c, &info, 0);
        }
        s = c->flags & 0x70000000;
        if (s != 0x30000000 && s != 0x40000000) result = 1;
    }
    return result;
}
}   // namespace f4m_140109b50

// @f4 0x140109bf0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::ForceLoadEntry   bsresourceentrydb.h:754
namespace f4m_140109c00 {
extern "C" {
void BSFixedString_ctor(uint64_t* scope);
void* BSResource_Streamer_PopMatchingEntry(void* entries, const void* key, bool* found);
void BSResource_EntryDBBase_LoadEntryFromQueue(void* owner, const void* key, bool* found, bool notify);
void BSFixedString_dtor(uint64_t* scope);
}

// src: reasoned name
void RemoveRegisteredEntry(uint8_t* owner, const void* key)
{
    struct {
        bool found;
        uint64_t scope;
    } state;

    state.found = false;
    BSFixedString_ctor(&state.scope);
    if (BSResource_Streamer_PopMatchingEntry(owner + 0x100, key, &state.found)) {
        BSResource_EntryDBBase_LoadEntryFromQueue(owner, key, &state.found, false);
    }
    BSFixedString_dtor(&state.scope);
}
}   // namespace f4m_140109c00

// @f4 0x140109d00
// TESObjectCELL::GetChildNode   tesobjectcell.h:1272
namespace f4m_140109d10 {
extern "C" const uint8_t* TESObjectCELL_Get3D(void* owner);

// src: reasoned name
void* GetEntryAtIndex(void* owner, uint32_t index)
{
    const uint8_t* table = TESObjectCELL_Get3D(owner);
    if (table && index < *reinterpret_cast<const uint16_t*>(table + 0x132))
        return (*reinterpret_cast<void* const* const*>(table + 0x128))[index];

    return nullptr;
}
}   // namespace f4m_140109d10

// @f4 0x140109f30
// BSShaderManager::GetShadowSceneNode   bsshadermanager.h:607
namespace f4m_140109f40 {
class ShadowSceneNode;
extern ShadowSceneNode* BSShaderManager_St[];

// src: directional shadow-light caller and the shadow scene node table in BSShaderManager.
ShadowSceneNode* GetShadowSceneNode(int sceneGraphIndex)
{
    return BSShaderManager_St[sceneGraphIndex];
}
}   // namespace f4m_140109f40

// @f4 0x140109f80
// Sky::GetSun   sky.h:450
namespace f4m_140109f90 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* Sky_GetSun(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_140109f90

// @f4 0x140109fd0
// BSShaderManager::GetTimer   bsshadermanager.h:297
namespace f4m_140109fe0 {
extern "C" float DAT_146721b98[];

float BSShaderManager_GetTimer(int32_t index)
{
    float val = DAT_146721b98[index];
    return val;
}
}   // namespace f4m_140109fe0
