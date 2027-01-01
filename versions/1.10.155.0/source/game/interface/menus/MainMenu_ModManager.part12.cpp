#include "f4_common.h"
#include "BSTArray.h"
#include <functional>

// @f4 0x140b67bb0
// ModManager::AddDataEntries   mainmenu_modmanager.cpp:1799
namespace f4m_140b67bc0 {
namespace Scaleform { namespace GFx {
struct Value {
    struct ObjectInterface {
        bool Value_ObjectInterface_GetMember(void* object, const char* member, Value* out, bool displayObject) throw();
        void Value_ObjectInterface_ObjectRelease(Value* value, void* object) throw();
        bool Value_ObjectInterface_PushBack(void* array, const Value* value) throw();
    };

    ObjectInterface* interface;
    uint32_t type;
    union {
        void* object;
        int32_t integer;
    } data;
    uint64_t valueStorage;
    Value() throw() : interface(0), type(0) {}
    ~Value() throw() {
        bool owned = (type >> 6) & 1;
        if (owned)
            interface->Value_ObjectInterface_ObjectRelease(this, data.object);
    }
};
}}
using Scaleform::GFx::Value;

struct Entry_140b67bc0 {
    char unknown00[0x48];
    const char* name;
    char unknown50[0x158 - 0x50];
};

void ModManager_AddModInfoToMap(Entry_140b67bc0* entry) throw();
bool BSPlatform_BSUserContent_IsDownloadable(Entry_140b67bc0* entry) throw();

extern Value::ObjectInterface* ModManager_ModsDataMap;
extern uint32_t DAT_145a67ac8;
extern void* DAT_145a67ad0;
extern const char DAT_142c4bb83[];

struct EntryList_140b67bc0 {
    Entry_140b67bc0* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    Entry_140b67bc0* begin() { return size == 0 ? 0 : data; }
};

void ModManager_AddDataEntries(EntryList_140b67bc0* list, Value* array)
{
    for (Entry_140b67bc0* it = list->begin(); it != (list->size == 0 ? 0 : list->data + list->size); ++it) {
        ModManager_AddModInfoToMap(it);
        Value member;
        if (BSPlatform_BSUserContent_IsDownloadable(it)) {
            const char* name = it->name;
            if (!name)
                name = "";
            if (ModManager_ModsDataMap->Value_ObjectInterface_GetMember(DAT_145a67ad0, name, &member, (DAT_145a67ac8 & 0x8f) == 10))
                array->interface->Value_ObjectInterface_PushBack(array->data.object, &member);
        }
    }
}
}   // namespace f4m_140b67bc0
