#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x141c48d00
// BSLookIKNote::IsEqual   bslookiknote.cpp:138
namespace f4m_141c48d10 {
// src: PC_PDB_2019 0x141c48d10


// An animation note: its type and the time it fires at.
class BSAnimNote : public NiObject
{
public:
    virtual bool IsEqual(NiObject* apObject);

    int m_eType;    // +0x10
    float m_fTime;  // +0x14
};

// A note that drives the look-IK: the gain the head weights the target with and the state it is in.
class BSLookIKNote : public BSAnimNote
{
public:
    enum LOOKIK_STATE
    {
        LOOKIK_STATE_NONE = 0
    };

    virtual bool IsEqual(NiObject* apObject);

    float fGain;          // +0x18
    LOOKIK_STATE eState;  // +0x1C
};

// Two look-IK notes are equal when the note data, the gain and the state all match.
bool BSLookIKNote::IsEqual(NiObject* apObject)
{
    BSLookIKNote* pNote = static_cast<BSLookIKNote*>(apObject);
    return BSAnimNote::IsEqual(apObject) && fGain == pNote->fGain && eState == pNote->eState;
}
}   // namespace f4m_141c48d10
