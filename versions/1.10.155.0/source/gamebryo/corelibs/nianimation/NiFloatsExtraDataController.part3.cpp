#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <xmmintrin.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x141c3a450
// NiFloatsExtraDataController::IsEqual   nifloatsextradatacontroller.cpp:178
namespace f4m_141c3a460 {
struct ComparedRecord;
bool NiExtraDataController_IsEqual(const ComparedRecord* a_left, const ComparedRecord* a_right);

// A record compared field by field: the base comparison, then the value at +0x60.
struct ComparedRecord
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	int m_unk60;

	unsigned char NiFloatsExtraDataController_IsEqual(const ComparedRecord* a_other) const;
};

// Equal when the base comparison holds and the values at +0x60 are the same.
unsigned char ComparedRecord::NiFloatsExtraDataController_IsEqual(const ComparedRecord* a_other) const
{
	if (!NiExtraDataController_IsEqual(this, a_other))
		return false;
	return m_unk60 == a_other->m_unk60;
}
}   // namespace f4m_141c3a460

// @f4 0x141c3a490
// NiFloatsExtraDataController::CreateObject   nifloatsextradatacontroller.cpp:151
namespace f4m_141c3a4a0 {
extern const unsigned char DAT_142e21e38[];        // NiFloatsExtraDataController vtable
extern unsigned char DAT_1438cc980[];              // MemoryManager cbuffer
extern unsigned DAT_1438cce00;                     // MemoryManager initFence
extern "C" __declspec(thread) int etMemContextS;   // dynamic-initialization guard

extern "C" {
void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned int* fence);              // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(unsigned char* buffer, unsigned int size, unsigned int alignment, bool flag);  // MemoryManager::Allocate
void NiExtraDataController_ctor(void* self);                                             // NiExtraDataController::NiExtraDataController
void BSFixedString_ctor(void* string, const char* value);                        // BSFixedString::BSFixedString
}

struct BSFixedString
{
    const char* m_pData;
};

struct NiFloatsExtraDataController          // src: PDB 1.10.155
{
    const unsigned char* m_vftable;         // 0x00
    unsigned char m_pad08[0x58];
    int m_iFloatsExtraDataIndex;            // 0x60
    BSFixedString m_kCtlrID;                // 0x68

    static NiFloatsExtraDataController* CreateObject();   // src: PDB 1.10.155
};

// Saves the thread-local allocation tag when constructed.
struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

// NiFloatsExtraDataController::CreateObject  // src: PDB 1.10.155
NiFloatsExtraDataController* NiFloatsExtraDataController::CreateObject()
{
    AllocationTagScope scope(0x74);

    if (DAT_1438cce00 != 2u)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    NiFloatsExtraDataController* object =
        (NiFloatsExtraDataController*)MemoryManager_Allocate(DAT_1438cc980, 0x70u, 0u, false);
    if (object != nullptr)
    {
        NiExtraDataController_ctor(object);
        object->m_vftable = DAT_142e21e38;
        object->m_iFloatsExtraDataIndex = -1;
        BSFixedString_ctor(&object->m_kCtlrID, nullptr);
        etMemContextS = scope.saved;
        return object;
    }

    etMemContextS = scope.saved;
    return object;
}
}   // namespace f4m_141c3a4a0

// @f4 0x141c3a6e0
// NiFloatsExtraDataController::SynchronizePoseInterpolator   nifloatsextradatacontroller.cpp:54
namespace f4m_141c3a6f0 {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct ColorControllerRTTI {
    const char* name;                  // 00
    const ColorControllerRTTI* base;   // 08
};

extern ColorControllerRTTI NiFloatInterpolator_ms_RTTI;  // NiFloatInterpolator::ms_RTTI (the class the interpolator must derive from)

// src: modding community (Gamebryo NiObject: GetRTTI is vtable slot 2)
class ColorControllerObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const ColorControllerRTTI* GetRTTI();  // slot 2
};

// src: reasoned layout: NiFloatsExtraData (an array of floats)
struct FloatsExtraDataView;

// src: RTTI (.?AVNiFloatsExtraDataController@@); fields from this function, names from the modding community
struct FloatsExtraDataControllerView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    FloatsExtraDataView* extraData;  // 58
    int floatsExtraDataIndex;        // 60
};

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const ColorControllerRTTI* rtti, ColorControllerObject* object)
{
    if (!object) {
        return false;
    }
    for (const ColorControllerRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

float NiFloatsExtraData_GetValue(FloatsExtraDataView* data, int index);           // NiFloatsExtraData::GetValue (modding-community name)
void NiFloatInterpolator_SetPoseValue(ColorControllerObject* interpolator, float value);  // NiFloatInterpolator::SetPoseValue (modding-community name)

// src: modding community (NiInterpController slot 59, overridden by NiFloatsExtraDataController) and RTTI. Gives the
// interpolator (when it is a NiFloatInterpolator) the controlled float of the extra data as its pose value.
void NiFloatsExtraDataController_SynchronizePoseInterpolator(FloatsExtraDataControllerView* controller, ColorControllerObject* interpolator)
{
    ColorControllerObject* target;
    if (!interpolator) {
        target = 0;
    } else {
        bool kind = IsKindOf(&NiFloatInterpolator_ms_RTTI, interpolator);
        target = kind ? interpolator : 0;
    }
    NiFloatInterpolator_SetPoseValue(target, NiFloatsExtraData_GetValue(controller->extraData, controller->floatsExtraDataIndex));
}
}   // namespace f4m_141c3a6f0

// @f4 0x141c3a7d0
// NiFloatsExtraDataController::GetCtlrID   nifloatsextradatacontroller.cpp:78
namespace f4m_141c3a7e0 {
class BSFixedString {
public:
    BSFixedString(const char* apString = nullptr) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& arOther) throw();
    const char* QString() const throw();
    const char* m_data;
};

void* NiMalloc(size_t stSizeInBytes) throw();
void NiFree(void* pvMem) throw();
int FormatTextBuffer(char* acBuffer, size_t stBufferSize, const char* pcFormat, ...) throw();

class NiFloatsExtraDataController {
public:
    char pad[0x48];
    BSFixedString m_kExtraDataName;
    char pad2[0x08];
    int m_iFloatsExtraDataIndex;
    BSFixedString m_kCtlrID;

    virtual const char* GetCtlrID();
};

// src: PC_PDB_2019 0x141c3a7e0
const char* NiFloatsExtraDataController::GetCtlrID() {
    if (m_kCtlrID.QString()) {
        return m_kCtlrID.QString();
    }
    m_kCtlrID = BSFixedString(nullptr);
    const char* pcName = m_kExtraDataName.QString();
    if (pcName) {
        size_t stLen = strlen(pcName) + 15;
        char* pcBuffer = (char*)NiMalloc(stLen);
        FormatTextBuffer(pcBuffer, stLen, "%s[%d]", pcName, m_iFloatsExtraDataIndex);
        m_kCtlrID = BSFixedString(pcBuffer);
        NiFree(pcBuffer);
    }
    return m_kCtlrID.QString();
}
}   // namespace f4m_141c3a7e0

// @f4 0x142af17c0
// `dynamic initializer for 'NiFloatsExtraDataController::ms_RTTI''   nifloatsextradatacontroller.cpp:24
namespace f4m_142af17d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatsExtraDataController_ms_RTTI;
extern TypeInfo NiExtraDataController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatsExtraDataController type by name.  src: STRING "NiFloatsExtraDataController"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatsExtraDataController_ms_RTTI, "NiFloatsExtraDataController", &NiExtraDataController_ms_RTTI);
}
}   // namespace f4m_142af17d0
