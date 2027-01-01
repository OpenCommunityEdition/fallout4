#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb360
// hkbDetectCloseToGroundModifier::createInternalState   hkbdetectclosetogroundmodifierinternalstate.cpp:16
namespace f4m_141fcb370 {
// src: PC_PDB_2019 0x141fcb370

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter {
    unsigned char m_pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned int m_memSizeAndRefCount;

    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001u) {}
};

class hkbDetectCloseToGroundModifierInternalState : public hkReferencedObject {
public:
    unsigned char m_pad[0x08];

    static void* operator new(std::size_t size) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->m_heap->blockAlloc(static_cast<int>(size));
    }

    hkbDetectCloseToGroundModifierInternalState() : hkReferencedObject() {}
    virtual ~hkbDetectCloseToGroundModifierInternalState();
};

class hkbDetectCloseToGroundModifier {
public:
    virtual hkReferencedObject* createInternalState();
};

hkReferencedObject* hkbDetectCloseToGroundModifier::createInternalState() {
    return new hkbDetectCloseToGroundModifierInternalState();
}
}   // namespace f4m_141fcb370

// @f4 0x141fcb3b0
// hkbDetectCloseToGroundModifier::getInternalState   hkbdetectclosetogroundmodifierinternalstate.cpp:21
namespace f4m_141fcb3c0 {
// hkbDetectCloseToGroundModifier, virtual slot 17: copies the modifier's
// one-byte setting at +0x78 into the output record's byte at +0x10.
struct hkbDetectCloseToGroundModifierOutput
{
    char pad00[0x10];
    unsigned char value;
};

struct hkbDetectCloseToGroundModifier
{
    char pad00[0x78];
    unsigned char value;

    void hkbDetectCloseToGroundModifier_getInternalState(hkbDetectCloseToGroundModifierOutput* out) const;
};

void hkbDetectCloseToGroundModifier::hkbDetectCloseToGroundModifier_getInternalState(hkbDetectCloseToGroundModifierOutput* out) const
{
    out->value = value;
}
}   // namespace f4m_141fcb3c0

// @f4 0x141fcb3c0
// hkbDetectCloseToGroundModifier::setInternalState   hkbdetectclosetogroundmodifierinternalstate.cpp:28
namespace f4m_141fcb3d0 {
// hkbDetectCloseToGroundModifier: loads the modifier's one-byte setting at 0x78 from the record's byte at +0x10.
struct hkbDetectCloseToGroundModifierRecord
{
    char pad00[0x10];
    unsigned char value;
};

struct hkbDetectCloseToGroundModifier
{
    char pad00[0x78];
    unsigned char value;

    void hkbDetectCloseToGroundModifier_setInternalState(const hkbDetectCloseToGroundModifierRecord* in);
};

void hkbDetectCloseToGroundModifier::hkbDetectCloseToGroundModifier_setInternalState(const hkbDetectCloseToGroundModifierRecord* in)
{
    value = in->value;
}
}   // namespace f4m_141fcb3d0
