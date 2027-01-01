#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9420
// finishLoadedObjecthkcdPlanarEntity   hkcdplanarentityreflection.cpp:70
namespace f4m_141de9430 {
class hkcdPlanarGeometryDebugger;
struct DebuggerPtr
{
    explicit DebuggerPtr(hkcdPlanarGeometryDebugger* debugger) : m_debugger(debugger) {}

    hkcdPlanarGeometryDebugger* m_debugger;
};
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    explicit hkcdPlanarEntity(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_debugger(0) {}
    virtual ~hkcdPlanarEntity();

    DebuggerPtr m_debugger;     // 0x10
};

// src: STRING "!hkcdPlanarEntity" (type registry entry: runs the constructor for an object that was loaded from a file)
void finishLoadedObjecthkcdPlanarEntity(void* object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkcdPlanarEntity(flag);
}
}   // namespace f4m_141de9430

// @f4 0x141de9470
// hkcdPlanarEntity::hkcdPlanarEntity   hkcdplanarentity.h:80
namespace f4m_141de9480 {
// src: PC_PDB_2019 0x141de9480 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

struct hkRefPtr_hkcdPlanarEntityDebugger
{
    hkRefPtr_hkcdPlanarEntityDebugger() : unk00(0) {}

    uint64_t unk00;   // 00
};

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntity(hkFinishLoadedObjectFlag);

    hkRefPtr_hkcdPlanarEntityDebugger m_debugger;   // 10 hkRefPtr<hkcdPlanarEntityDebugger>
};

hkcdPlanarEntity::hkcdPlanarEntity(hkFinishLoadedObjectFlag flag)
    : m_debugger()
{
}
}   // namespace f4m_141de9480
