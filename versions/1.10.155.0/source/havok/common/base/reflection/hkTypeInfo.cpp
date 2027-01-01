#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1417c62f0
// hkTypeInfo::cleanupLoadedObject   hktypeinfo.cpp:50
namespace f4m_1417c6300 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkTypeInfo
{
    uint8_t unknown000[0x18];
    void (*cleanupFunction)(void*);

    void hkTypeInfo_cleanupLoadedObject(void* object) const;
};

void hkTypeInfo::hkTypeInfo_cleanupLoadedObject(void* object) const
{
    void (*callback)(void*) = cleanupFunction;
    if (callback != NULL)
        callback(object);
}
}   // namespace f4m_1417c6300

// @f4 0x1417c6310
// hkTypeInfo::finishLoadedObject   hktypeinfo.cpp:20
namespace f4m_1417c6320 {
struct CallbackHolder
{
    uint8_t unknown000[0x10];
    void (*callback)(void*, uint32_t);
};

void hkTypeInfo_finishLoadedObject(CallbackHolder* holder, void* context, uint32_t value)
{
    void (*callback)(void*, uint32_t) = holder->callback;
    if (callback != NULL)
        callback(context, value);
}
}   // namespace f4m_1417c6320

// @f4 0x1417c6330
// hkTypeInfo::finishLoadedObjectWithoutTracker   hktypeinfo.cpp:42
namespace f4m_1417c6340 {
struct hkTypeInfo
{
    const char* m_typeName;                                   // 0
    const char* m_scopedName;                                 // 8
    void (*m_finishLoadedObjectFunction)(void*, int);         // 16
    void (*m_cleanupLoadedObjectFunction)(void*, int);        // 24
    const void* m_vtable;                                     // 32
    unsigned __int64 m_size;                                  // 40

    void finishLoadedObjectWithoutTracker(void* ptr, int finishFlag) const;
};

void hkTypeInfo::finishLoadedObjectWithoutTracker(void* ptr, int finishFlag) const
// src: PC_PDB_2019 0x1417c6340
{
    if (m_finishLoadedObjectFunction)
    {
        m_finishLoadedObjectFunction(ptr, finishFlag);
    }
}
}   // namespace f4m_1417c6340
