#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>
#include "BSSimpleList.h"
#include <stddef.h>
#include "BSExtraData.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include <string.h>
#include "BSSpinLock.h"
#include <atomic>
#include "BSHandleRefObject.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <pshpack1.h>
#include <poppack.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "ENUM_FORM_ID.h"
#include <ctype.h>
#include "NiObject.h"
#include <cstdint>
#include <Windows.h>
#include <type_traits>
#include <float.h>

// @f4 0x1400b9ee0
// ExtraLinkedRef::LinkedRef::IsTransient   extradataobjects.cpp:2036
namespace f4m_1400b9ee0 {
extern void* DAT_1458df790;
extern void* DAT_1458df6b0;

struct Obj { void* ptr; };

bool ExtraLinkedRef_LinkedRef_IsTransient(Obj* self) {
    void* p = self->ptr;
    void* a = DAT_1458df790;
    void* b = DAT_1458df6b0;
    if ((a && p == a) || (b && p == b))
        return true;
    return false;
}
}   // namespace f4m_1400b9ee0

// @f4 0x1400c3780
// ExtraRefrPath::LoadGame   extradataobjects.cpp:5139
namespace f4m_1400c3780 {
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(void* apLoadGameBuffer, void* apData, unsigned int auiDataSize, unsigned int auiElementSize);

enum PATH_TYPE  // src: PDB 1.10.155
{
    PATH_TYPE_Path = 0,
    PATH_TYPE_Rotate = 1
};

struct ExtraRefrPath  // src: PDB 1.10.155
{
    unsigned char base[0x18];  // BSExtraData
    NiPoint3 StartPos;         // src: PDB 1.10.155
    NiPoint3 StartTangent;     // src: PDB 1.10.155
    NiPoint3 StartEuler;       // src: PDB 1.10.155
    NiPoint3 GoalPos;          // src: PDB 1.10.155
    NiPoint3 GoalTangent;      // src: PDB 1.10.155
    NiPoint3 GoalEuler;        // src: PDB 1.10.155
    float fSpeed;              // src: PDB 1.10.155
    float fMaxRotSpeed;        // src: PDB 1.10.155
    float fCurrentParameter;   // src: PDB 1.10.155
    PATH_TYPE eType;           // src: PDB 1.10.155

    void LoadGame(void* apLoadGameBuffer);
};

// ExtraRefrPath::LoadGame  // src: PDB 1.10.155
// Restores the reference path from a save-game buffer.
void ExtraRefrPath::LoadGame(void* apLoadGameBuffer)
{
    ExtraRefrPath* apThis = this;
    unsigned int itype;

    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartPos, sizeof(apThis->StartPos), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartTangent, sizeof(apThis->StartTangent), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->StartEuler, sizeof(apThis->StartEuler), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalPos, sizeof(apThis->GoalPos), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalTangent, sizeof(apThis->GoalTangent), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->GoalEuler, sizeof(apThis->GoalEuler), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fSpeed, sizeof(apThis->fSpeed), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fMaxRotSpeed, sizeof(apThis->fMaxRotSpeed), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->fCurrentParameter, sizeof(apThis->fCurrentParameter), sizeof(float));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &itype, sizeof(itype), sizeof(float));
    apThis->eType = (PATH_TYPE)itype;
}
}   // namespace f4m_1400c3780
