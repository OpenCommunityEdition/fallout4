#include "f4_common.h"


// @f4 0x140b687c0
// ModManager::AddModDataToPluginArray   mainmenu_modmanager.cpp:1897
namespace f4m_140b687d0 {
// Generic value record: object handle, type word with flags, and a data word.
struct GenericValue {
    void* obj;              // +0x00
    unsigned int type;      // +0x08 (low 5 bits: kind, bit 6: refcounted)
    unsigned int pad;       // +0x0c
    void* data;             // +0x10
    char tail[8];           // +0x18
};

extern GenericValue ModManager_LibraryPluginArray;

static inline bool IsObjectKind(unsigned int t) { return (t & 0x8f) == 0xa; }
static inline bool IsRefcounted(unsigned int t) { return ((t >> 6) & 1) != 0; }

unsigned int Value_ObjectInterface_GetArraySize(void* obj, void* data);
void Value_ObjectInterface_GetElement(void* obj, void* data, unsigned int index, GenericValue* out);
void Value_ObjectInterface_GetMember(void* obj, void* data, const char* name, GenericValue* out, bool isObject);
void Value_ObjectInterface_SetMember(void* obj, void* data, const char* name, GenericValue* in, bool isObject);
void Value_ObjectInterface_ObjectRelease(void* obj, GenericValue* value, void* data);

// Walks a generic array; for each element whose filename matches, stores the source value into its dataObj member.
void ModManager_AddModDataToPluginArray(const char* name, GenericValue* source)
{
    unsigned int count;
    if ((ModManager_LibraryPluginArray.type & 0x8f) == 9)
        count = Value_ObjectInterface_GetArraySize(ModManager_LibraryPluginArray.obj, ModManager_LibraryPluginArray.data);
    else
        count = 0;

    for (unsigned int i = 0; i < count; ++i) {
        GenericValue elem;
        GenericValue field;
        GenericValue member;
        elem.obj = nullptr; elem.type = 0;
        field.obj = nullptr; field.type = 0;
        member.obj = nullptr; member.type = 0;

        Value_ObjectInterface_GetElement(ModManager_LibraryPluginArray.obj, ModManager_LibraryPluginArray.data, i, &elem);
        Value_ObjectInterface_GetMember(elem.obj, elem.data, "filename", &field, IsObjectKind(elem.type));
        void* fieldData = IsRefcounted(field.type) ? *static_cast<void**>(field.data) : field.data;
        if (_stricmp(name, static_cast<const char*>(fieldData)) == 0) {
            Value_ObjectInterface_GetMember(source->obj, source->data, "text", &member, IsObjectKind(source->type));
            Value_ObjectInterface_SetMember(elem.obj, elem.data, "text", &member, IsObjectKind(elem.type));
            Value_ObjectInterface_SetMember(elem.obj, elem.data, "dataObj", source, IsObjectKind(elem.type));
        }
        if (IsRefcounted(member.type)) {
            Value_ObjectInterface_ObjectRelease(member.obj, &member, member.data);
            member.obj = nullptr;
        }
        bool fieldRef = IsRefcounted(field.type);
        member.type = 0;
        if (fieldRef) {
            Value_ObjectInterface_ObjectRelease(field.obj, &field, field.data);
            field.obj = nullptr;
        }
        bool elemRef = IsRefcounted(elem.type);
        field.type = 0;
        if (elemRef) {
            Value_ObjectInterface_ObjectRelease(elem.obj, &elem, elem.data);
            elem.obj = nullptr;
        }
    }
}




}   // namespace f4m_140b687d0
