#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <xmmintrin.h>
#include <type_traits>
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x141c3aba0
// NiFloatsExtraDataPoint3Controller::IsEqual   nifloatsextradatapoint3controller.cpp:189
namespace f4m_141c3abb0 {
struct ComparedRecord_141c3abb0;
bool NiExtraDataController_IsEqual(const ComparedRecord_141c3abb0* a_left, const ComparedRecord_141c3abb0* a_right);

// A record compared field by field: the base comparison, then the value at +0x60.
struct ComparedRecord_141c3abb0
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

	unsigned char NiFloatsExtraDataPoint3Controller_IsEqual(const ComparedRecord_141c3abb0* a_other) const;
};

// Equal when the base comparison holds and the values at +0x60 are the same.
unsigned char ComparedRecord_141c3abb0::NiFloatsExtraDataPoint3Controller_IsEqual(const ComparedRecord_141c3abb0* a_other) const
{
	if (!NiExtraDataController_IsEqual(this, a_other))
		return false;
	return m_unk60 == a_other->m_unk60;
}
}   // namespace f4m_141c3abb0

// @f4 0x141c3abe0
// NiFloatsExtraDataPoint3Controller::CreateObject   nifloatsextradatapoint3controller.cpp:162
namespace f4m_141c3abf0 {
struct MemoryManager;
struct FixedString
{
    const char* text;
};

struct FloatsExtraDataController
{
    const void* dispatch;
    std::aligned_storage<0x58, 8>::type controllerState;
    int32_t extraDataIndex;
    FixedString extraDataName;
};

extern const void* const DAT_142e22058[];
extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void NiExtraDataController_ctor(FloatsExtraDataController* controller);
void BSFixedString_ctor(FixedString* name);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t value)
    {
        previous = etMemContextS;
        etMemContextS = value;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

FloatsExtraDataController* NiFloatsExtraDataPoint3Controller_CreateObject()
{
    AllocationContext context;
    context.Enter(0x74);
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    FloatsExtraDataController* controller = static_cast<FloatsExtraDataController*>(
        MemoryManager_Allocate(&DAT_1438cc980, sizeof(FloatsExtraDataController), 0, false));

    if (controller)
    {
        NiExtraDataController_ctor(controller);
        controller->dispatch = DAT_142e22058;
        controller->extraDataIndex = -1;
        BSFixedString_ctor(&controller->extraDataName);
        context.Leave();
        return controller;
    }
    context.Leave();
    return 0;
}
}   // namespace f4m_141c3abf0

// @f4 0x141c3ad10
// NiFloatsExtraDataPoint3Controller::Update   nifloatsextradatapoint3controller.cpp:105
namespace f4m_141c3ad20 {
// Slot 42 of the NiFloatsExtraDataPoint3Controller vtable (src: RTTI). The controller
// refreshes the float value it drives and writes the resulting point into a point array.

extern float NiInterpController_INVALID_TIME;

struct TargetObject {
    void** vtable;
};

struct Point3 {
    float x;
    float y;
    float z;
};

struct PointArray {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t count;
    uint32_t unk1c;
    float* data;
};

struct Controller {
    void* vtable;
    void* unk08;
    uint16_t flags;
    uint16_t unk12;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    float unk28;
    uint32_t unk2c;
    float value;
    uint32_t unk34;
    void* unk38;
    uint32_t unk40;
    uint32_t unk44;
    TargetObject* target;
    uint32_t unk50;
    uint32_t unk54;
    PointArray* points;
    uint32_t index;
};

bool NiTimeController_DontDoUpdate(Controller* self, float value);
bool NiFloatsExtraData_SetValue(PointArray* points, uint32_t index, float value);

typedef bool (*IsReadyFn)(TargetObject*);
typedef bool (*GetPointFn)(TargetObject*, float, void*, Point3*);

void NiFloatsExtraDataPoint3Controller_Update(Controller* self, float* newValue)
{
    bool valueSet = (self->flags >> 5) & 1;

    if (valueSet) {
        self->value = NiInterpController_INVALID_TIME;
    } else if (NiTimeController_DontDoUpdate(self, *newValue)) {
        if (!self->target)
            return;
        if (!((IsReadyFn)self->target->vtable[0x1c8 / 8])(self->target))
            return;
    }

    if (!self->target)
        return;

    Point3 point;
    if (!((GetPointFn)self->target->vtable[0x150 / 8])(self->target, self->value, self->unk38, &point))
        return;

    PointArray* points = self->points;
    if (points) {
        NiFloatsExtraData_SetValue(points, self->index, point.x);
        NiFloatsExtraData_SetValue(points, self->index + 1, point.y);
        NiFloatsExtraData_SetValue(points, self->index + 2, point.z);
    }
}
}   // namespace f4m_141c3ad20

// @f4 0x141c3ade0
// NiFloatsExtraDataPoint3Controller::CreatePoseInterpolator   nifloatsextradatapoint3controller.cpp:45
namespace f4m_141c3adf0 {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiPoint3Interpolator;
class NiFloatsExtraData;
float NiFloatsExtraData_GetValue(NiFloatsExtraData* data, uint32_t index);   // the float at that index

// src: Gamebryo (NiPoint3)
struct NiPoint3Value {
    float x;
    float y;
    float z;

    NiPoint3Value(float px, float py, float pz) throw() : x(px), y(py), z(pz) {}
};

NiPoint3Interpolator* NiPoint3Interpolator_ctor(void* memory, const NiPoint3Value& value);   // NiPoint3Interpolator's constructor; returns it

// src: RTTI (.?AVNiFloatsExtraDataPoint3Controller@@); the fields this function reads
struct NiFloatsExtraDataPoint3ControllerView {
    uint8_t unk00[0x58];
    NiFloatsExtraData* data;   // 58
    uint32_t index;            // 60 (the first of three floats)
};

// src: RTTI (slot 58 of NiFloatsExtraDataPoint3Controller's vtable) and Gamebryo (CreatePoseInterpolator): a new
// point interpolator on the engine heap holding the three controlled floats.
NiPoint3Interpolator* CreatePoseInterpolator(NiFloatsExtraDataPoint3ControllerView* controller)
{
    NiFloatsExtraData* data = controller->data;
    float z = NiFloatsExtraData_GetValue(data, controller->index + 2);
    float y = NiFloatsExtraData_GetValue(data, controller->index + 1);
    float x = NiFloatsExtraData_GetValue(data, controller->index);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false);
    if (memory) {
        return NiPoint3Interpolator_ctor(memory, NiPoint3Value(x, y, z));
    }
    return 0;
}
}   // namespace f4m_141c3adf0

// @f4 0x141c3aeb0
// NiFloatsExtraDataPoint3Controller::SynchronizePoseInterpolator   nifloatsextradatapoint3controller.cpp:58
namespace f4m_141c3aec0 {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct ColorControllerRTTI {
    const char* name;                  // 00
    const ColorControllerRTTI* base;   // 08
};

extern ColorControllerRTTI NiPoint3Interpolator_ms_RTTI;  // NiPoint3Interpolator::ms_RTTI (the class the interpolator must derive from)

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
// src: Gamebryo (NiPoint3)
struct Point3PoseValue {
    float x;
    float y;
    float z;

    Point3PoseValue(float px, float py, float pz) throw() : x(px), y(py), z(pz) {}
};

void NiPoint3Interpolator_SetPoseValue(ColorControllerObject* interpolator, const Point3PoseValue& value);  // NiPoint3Interpolator::SetPoseValue (modding-community name)

// src: modding community (NiInterpController slot 59, overridden by NiFloatsExtraDataPoint3Controller) and RTTI. Gives
// the interpolator (when it is a NiPoint3Interpolator) the three controlled floats as its pose value.
void NiFloatsExtraDataPoint3Controller_SynchronizePoseInterpolator(FloatsExtraDataControllerView* controller, ColorControllerObject* interpolator)
{
    ColorControllerObject* target;
    if (!interpolator) {
        target = 0;
    } else {
        bool kind = IsKindOf(&NiPoint3Interpolator_ms_RTTI, interpolator);
        target = kind ? interpolator : 0;
    }
    FloatsExtraDataView* data = controller->extraData;
    float z = NiFloatsExtraData_GetValue(data, controller->floatsExtraDataIndex + 2);
    float y = NiFloatsExtraData_GetValue(data, controller->floatsExtraDataIndex + 1);
    float x = NiFloatsExtraData_GetValue(data, controller->floatsExtraDataIndex);
    NiPoint3Interpolator_SetPoseValue(target, Point3PoseValue(x, y, z));
}
}   // namespace f4m_141c3aec0

// @f4 0x141c3aff0
// NiFloatsExtraDataPoint3Controller::GetCtlrID   nifloatsextradatapoint3controller.cpp:86
namespace f4m_141c3b000 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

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

    virtual const char* GetCtlrID_141c3b000();
};

// src: PC_PDB_2019 0x141c3b000
const char* NiFloatsExtraDataController::GetCtlrID_141c3b000() {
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
}   // namespace f4m_141c3b000

// @f4 0x142af17e0
// `dynamic initializer for 'NiFloatsExtraDataPoint3Controller::ms_RTTI''   nifloatsextradatapoint3controller.cpp:24
namespace f4m_142af17f0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatsExtraDataPoint3Controller_ms_RTTI;
extern TypeInfo NiExtraDataController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatsExtraDataPoint3Controller type by name.  src: STRING "NiFloatsExtraDataPoint3Controller"
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatsExtraDataPoint3Controller_ms_RTTI, "NiFloatsExtraDataPoint3Controller", &NiExtraDataController_ms_RTTI);
}
}   // namespace f4m_142af17f0
