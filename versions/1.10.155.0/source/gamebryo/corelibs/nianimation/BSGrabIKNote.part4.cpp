#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c48650
// BSGrabIKNote::CreateClone   bsgrabiknote.cpp:59
namespace f4m_141c48660 {
// src: PC_PDB_2019 0x141c48660
// NiObject* BSGrabIKNote::CreateClone(NiCloningProcess& arCloneData) (Gamebryo/CoreLibs/NiAnimation/BSGrabIKNote.cpp):
// makes a new note and copies this note's settings into it.

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiCloningProcess;

// src: PC_PDB_2019 (NiObject)
class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

protected:
    NiObject() throw();
};

// src: PC_PDB_2019 (BSAnimNote)
class BSAnimNote : public NiObject
{
public:
    enum ANIM_NOTE_TYPE
    {
        ANT_INVALID = 0,
        ANT_GRABIK = 1,
        ANT_LOOKIK = 2
    };

    BSAnimNote(ANIM_NOTE_TYPE aeType) : eType(aeType), fTime(0.0f) {}

    void CopyMembers(BSAnimNote* apDest, NiCloningProcess& arCloneData);

    ANIM_NOTE_TYPE eType;   // 10
    float fTime;            // 14
};

// src: PC_PDB_2019 (BSGrabIKNote)
class BSGrabIKNote : public BSAnimNote
{
public:
    enum GRABIK_ARM
    {
        GRABIK_LEFT = 0,
        GRABIK_RIGHT = 1
    };

    enum GRABIK_STATE
    {
        GRABIK_OFF = 0,
        GRABIK_ON = 1
    };

    BSGrabIKNote() : BSAnimNote(ANT_GRABIK), eArm(GRABIK_LEFT), fGain(0.0f), eState(GRABIK_OFF) {}

    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

    void CopyMembers(BSGrabIKNote* apDest, NiCloningProcess& arCloneData)
    {
        BSAnimNote::CopyMembers(apDest, arCloneData);
        apDest->eArm = eArm;
        apDest->fGain = fGain;
        apDest->eState = eState;
    }

    GRABIK_ARM eArm;        // 18
    float fGain;            // 1c
    GRABIK_STATE eState;    // 20
};

NiObject* BSGrabIKNote::CreateClone(NiCloningProcess& arCloneData)
{
    BSGrabIKNote* pClone = new BSGrabIKNote;
    CopyMembers(pClone, arCloneData);
    return pClone;
}
}   // namespace f4m_141c48660

// @f4 0x141c48800
// BSGrabIKNote::BSGrabIKNote   bsgrabiknote.cpp:46
namespace f4m_141c48810 {
struct BSGrabIKNote;

struct BSGrabIKNote
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    __int64 m10; // +0x10
    void* m18; // +0x18
    unsigned int m20; // +0x20
    BSGrabIKNote() throw();
};

extern uint8_t DAT_142e24588[];
void NiObject_ctor(void*);

BSGrabIKNote::BSGrabIKNote()
{
    NiObject_ctor(this);
    (&this->m18)[0] = 0;
    (&this->m0)[0] = DAT_142e24588;
    (&this->m10)[0] = 1;
    this->m20 = 0;
}
}   // namespace f4m_141c48810

// @f4 0x142af1d80
// `dynamic initializer for 'BSGrabIKNote::ms_RTTI''   bsgrabiknote.cpp:29
namespace f4m_142af1d90 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSGrabIKNote_ms_RTTI;
extern TypeInfo BSAnimNote_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGrabIKNote type by name.  src: STRING "BSGrabIKNote"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSGrabIKNote_ms_RTTI, "BSGrabIKNote", &BSAnimNote_ms_RTTI);
}
}   // namespace f4m_142af1d90
