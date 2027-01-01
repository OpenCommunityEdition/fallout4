#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <float.h>
#include "BSFixedString.h"
#include <type_traits>

// @f4 0x140ffb390
// CombatArea::~CombatArea   combatarea.cpp:78
namespace f4m_140ffb3a0 {
struct DispatchObject140ffb3a0 { const void* dispatch; };
extern const char DAT_142d0e418[];
void CombatObjectBase_dtor(DispatchObject140ffb3a0* self);

void CombatArea_dtor(DispatchObject140ffb3a0* self)
{
    self->dispatch = DAT_142d0e418;
    CombatObjectBase_dtor(self);
}
}   // namespace f4m_140ffb3a0

// @f4 0x140ffb3b0
// CombatArea::Update   combatarea.cpp:79
namespace f4m_140ffb3c0 {
class CombatArea;

// src: RTTI (slot 12 of CombatArea's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatArea_Update(CombatArea* object)
{
}
}   // namespace f4m_140ffb3c0

// @f4 0x140ffb3c0
// CombatArea::SaveGame   combatarea.cpp:89
namespace f4m_140ffb3d0 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct CombatAreaBaseSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(CombatAreaBaseSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void CombatAreaBaseWrite(CombatAreaBaseSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

void BGSSaveGameBuffer_SaveFormID(CombatAreaBaseSaveBuffer* buffer, void* form, int unk);  // writes a form reference
void BGSSaveGameBuffer_SaveDataEndian(CombatAreaBaseSaveBuffer* buffer, const void* data, uint32_t size, uint32_t writeSize, int unk);  // writes raw bytes
void AITimer_SaveGame(void* value, CombatAreaBaseSaveBuffer* buffer);  // saves the member at +0x20

// src: RTTI (.?AVCombatArea@@, a CombatObject); fields from this function
struct CombatAreaSaveView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;        // 18
    uint8_t unk20[8];   // 20
    uint32_t unk28;     // 28
    uint8_t unk2C;      // 2C
    uint8_t unk2D;      // 2D
};

void CombatObjectT_SaveGame(CombatAreaSaveView* area, CombatAreaBaseSaveBuffer* buffer);  // the base object's save

// src: RTTI (slot 3 of CombatArea's vtable); the function's name is not known. Saves the base object, the form at
// +0x18, the 4 bytes at +0x28, the bytes at +0x2C and +0x2D, then the member at +0x20.
void CombatArea_SaveGame(CombatAreaSaveView* area, CombatAreaBaseSaveBuffer* buffer)
{
    CombatObjectT_SaveGame(area, buffer);
    BGSSaveGameBuffer_SaveFormID(buffer, area->unk18, 0);
    BGSSaveGameBuffer_SaveDataEndian(buffer, &area->unk28, 4, 4, 0);
    CombatAreaBaseWrite(buffer, area->unk2C);
    CombatAreaBaseWrite(buffer, area->unk2D);
    AITimer_SaveGame(area->unk20, buffer);
}
}   // namespace f4m_140ffb3d0

// @f4 0x140ffb520
// CombatArea::FinishLoadGame   combatarea.cpp:118
namespace f4m_140ffb530 {
class CombatArea;

// src: RTTI (slot 14 of CombatArea's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatArea_FinishLoadGame(CombatArea* object)
{
}
}   // namespace f4m_140ffb530

// @f4 0x140ffb530
// CombatArea::GetShapeID   combatarea.cpp:80
namespace f4m_140ffb540 {
// CombatArea_GetShapeID: reads a global word.
// src: reasoned â€” movzx of a DAT_-bound global.
extern "C" unsigned short usCombatAreaShapeIDConst_f;
unsigned short CombatArea_GetShapeID(void* self) { return usCombatAreaShapeIDConst_f; }
}   // namespace f4m_140ffb540

// @f4 0x140ffb600
// CombatAreaShape::CheckLocation   combatarea.cpp:153
namespace f4m_140ffb610 {
// CombatAreaShape::CheckLocation  // src: PDB 1.10.155
// Minimal declaration of the argument's layout; only the space pointer is read.
struct BGSWorldLocation {
    char m_pad0[0x10];
    void* pSpace;  // +0x10
};

// CombatAreaShape  // src: RTTI
struct CombatAreaShape {
    void** m_vtable;                    // +0x00
    char m_pad[0xd0 - sizeof(void**)];
    void* pSpace;                       // +0xd0
};

typedef bool (*CheckLocationFn)(CombatAreaShape*, const BGSWorldLocation*, float);

bool CombatAreaShape_CheckLocation(CombatAreaShape* pShape, const BGSWorldLocation* arWorldLoc, float afBufferRadius)
{
    if (arWorldLoc->pSpace == pShape->pSpace)
        return ((CheckLocationFn)pShape->m_vtable[7])(pShape, arWorldLoc, afBufferRadius);
    return false;
}
}   // namespace f4m_140ffb610

// @f4 0x140ffb620
// CombatAreaShape::CheckLocation   combatarea.cpp:166
namespace f4m_140ffb630 {
class TESForm;
class PathingCell
{
public:
    TESForm* GetParentSpace() const;
};

class BSPathingCell : public PathingCell
{
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;
};

class CombatArea
{
public:
    virtual ~CombatArea();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool CheckLocation(const BSPathingLocation& arPathingLocation, float afBufferRadius) const;
    virtual void Slot6();
    virtual bool Slot7(const BSPathingLocation& arPathingLocation, float afBufferRadius) const;

    char pad08[0x30 - 0x08];
};

class CombatAreaShape : public CombatArea
{
public:
    virtual bool CheckLocation(const BSPathingLocation& arPathingLocation, float afBufferRadius) const;

    char Shape[0xd0 - 0x30];
    TESForm* pSpace;                // 0xd0
};

// src: PC_PDB_2019 0x140ffb630
bool CombatAreaShape::CheckLocation(const BSPathingLocation& arPathingLocation, float afBufferRadius) const
{
    bool result = false;
    if (arPathingLocation.GetCell().pObject && arPathingLocation.GetCell().pObject->GetParentSpace() == pSpace)
        result = Slot7(arPathingLocation, afBufferRadius);
    return result;
}
}   // namespace f4m_140ffb630

// @f4 0x140ffb9c0
// CombatAreaShape::SaveGame   combatarea.cpp:251
namespace f4m_140ffb9d0 {
struct Object;

struct Member30_Object
{
	char data[0xa0];
};

struct Object
{
	char pad00[0x30];
	Member30_Object k30;
	unsigned __int64 ud0;
};

void CombatArea_SaveGame();
void CombatMathUtilities_Save(unsigned __int64, void*);
void BGSSaveGameBuffer_SaveFormID(unsigned __int64, unsigned __int64, unsigned int);

void CombatAreaShape_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatArea_SaveGame();
	CombatMathUtilities_Save(auiArg1, &apThis->k30);
	BGSSaveGameBuffer_SaveFormID(auiArg1, apThis->ud0, 0);
}
}   // namespace f4m_140ffb9d0

// @f4 0x140ffba10
// CombatAreaShape::LoadGame   combatarea.cpp:261
namespace f4m_140ffba20 {
extern "C" void CombatArea_LoadGame(void* self);
extern "C" void CombatMathUtilities_Load(void* self, void* src);
extern "C" void BGSLoadGameBuffer_LoadFormID(void* self, uint32_t* out);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

struct Cls_140ffba20 {
    uint8_t unk00[0x30];
    uint8_t field30[0xa0];
    void* fieldD0;
};

extern "C" void CombatAreaShape_LoadGame(Cls_140ffba20* self, void* arg)
{
    CombatArea_LoadGame(self);
    CombatMathUtilities_Load(arg, self->field30);
    uint32_t local = 0;
    BGSLoadGameBuffer_LoadFormID(arg, &local);
    self->fieldD0 = TESForm_GetFormByNumericID(local);
}
}   // namespace f4m_140ffba20

// @f4 0x140ffc5b0
// CombatAreaStandard::SaveGame   combatarea.cpp:454
namespace f4m_140ffc5c0 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct CombatAreaSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(CombatAreaSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void CombatAreaWrite(CombatAreaSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

void CombatMathUtilities_Save(CombatAreaSaveBuffer* buffer, void* value);       // writes the area's shape
void BGSSaveGameBuffer_SaveFormID(CombatAreaSaveBuffer* buffer, void* form, int unk);  // writes a form reference

// src: RTTI (.?AVCombatAreaStandard@@, a CombatArea); fields from this function
struct CombatAreaStandardSaveView {
    uint8_t unk00[0x30];
    uint8_t unk30[0xa0];  // 30
    void* unkD0;          // D0
    float unkD8;          // D8
};

void CombatArea_SaveGame(CombatAreaStandardSaveView* area, CombatAreaSaveBuffer* buffer);  // CombatArea's save

// src: RTTI (slot 3 of CombatAreaStandard's vtable); the function's name is not known. Saves the base area, the value
// at +0x30, the form at +0xD0 and the float at +0xD8.
void CombatAreaStandard_SaveGame(CombatAreaStandardSaveView* area, CombatAreaSaveBuffer* buffer)
{
    CombatArea_SaveGame(area, buffer);
    CombatMathUtilities_Save(buffer, area->unk30);
    BGSSaveGameBuffer_SaveFormID(buffer, area->unkD0, 0);
    CombatAreaWrite(buffer, area->unkD8);
}
}   // namespace f4m_140ffc5c0

// @f4 0x1410009f0
// CombatAreaReference::`scalar deleting destructor'
namespace f4m_141000a00 {
struct MemoryManager;
class CombatArea;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, uint32_t);
void CombatObjectBase_dtor(CombatArea*);

class CombatArea {
public:
    virtual ~CombatArea() { CombatObjectBase_dtor(this); }
    CombatArea* CombatAreaReference_scalar_deleting_destructor(uint32_t deleteFlags);
};

CombatArea* CombatArea::CombatAreaReference_scalar_deleting_destructor(uint32_t deleteFlags)
{
    this->CombatArea::~CombatArea();
    if (deleteFlags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141000a00

// @f4 0x141000a50
// CombatAreaStandard::`scalar deleting destructor'
namespace f4m_141000a60 {
extern const void* const DAT_142d0e418;   // CombatArea vtable
extern int DAT_1438cce00;                 // memory manager initialisation state
extern uint8_t DAT_1438cc980[];           // memory manager
void CombatObjectBase_dtor(void* area);           // releases the area's members
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// src: RTTI CombatArea (vtable slot 0, the scalar deleting destructor)
void* CombatArea_ScalarDeletingDestructor(const void** area, uint32_t flags)
{
    *area = &DAT_142d0e418;
    CombatObjectBase_dtor(area);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, area, 0);
    }
    return area;
}
}   // namespace f4m_141000a60

// @f4 0x142ab7910
// `dynamic initializer for 'CombatAreaInvalidatedAreaSetKey''   combatarea.cpp:59
namespace f4m_142ab7920 {
extern char DAT_142d59e68;

struct KeyObject {
    void* vtable;
};

extern KeyObject CombatAreaInvalidatedAreaSetKey_f;
extern char DAT_142d59e28;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_2();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_CombatAreaInvalidatedAreaSetKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatAreaInvalidatedAreaSetKey() {
    CombatBlackboardMemberBase_ctor(&CombatAreaInvalidatedAreaSetKey_f, &DAT_142d59e68);
    CombatAreaInvalidatedAreaSetKey_f.vtable = &DAT_142d59e28;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_2();
    CombatBlackboardManager_AddMember(manager, &CombatAreaInvalidatedAreaSetKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_CombatAreaInvalidatedAreaSetKey);
}
}   // namespace f4m_142ab7920

// @f4 0x142ab7aa0
// `anonymous namespace'::`dynamic initializer for 'registerCombatAreaHoldPosition''   combatarea.cpp:68
namespace f4m_142ab7ab0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7350;
void AutoRegisterCombatObject_ctor(GlobalObject* object);
void destroy_registerCombatAreaHoldPosition();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatAreaHoldPosition()
{
    AutoRegisterCombatObject_ctor(&DAT_145ad7350);
    return atexit_f(destroy_registerCombatAreaHoldPosition);
}
}   // namespace f4m_142ab7ab0

// @f4 0x142ab7ac0
// `anonymous namespace'::`dynamic initializer for 'registerCombatAreaReference''   combatarea.cpp:66
namespace f4m_142ab7ad0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7340;
void AutoRegisterCombatObject_ctor_2(GlobalObject* object);
void destroy_registerCombatAreaReference();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatAreaReference()
{
    AutoRegisterCombatObject_ctor_2(&DAT_145ad7340);
    return atexit_f(destroy_registerCombatAreaReference);
}
}   // namespace f4m_142ab7ad0

// @f4 0x142ab7ae0
// `anonymous namespace'::`dynamic initializer for 'registerCombatAreaShape''   combatarea.cpp:65
namespace f4m_142ab7af0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7338;
void AutoRegisterCombatObject_ctor_3(GlobalObject* object);
void destroy_registerCombatAreaShape();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatAreaShape()
{
    AutoRegisterCombatObject_ctor_3(&DAT_145ad7338);
    return atexit_f(destroy_registerCombatAreaShape);
}
}   // namespace f4m_142ab7af0

// @f4 0x142ab7b00
// `anonymous namespace'::`dynamic initializer for 'registerCombatAreaStandard''   combatarea.cpp:67
namespace f4m_142ab7b10 {
struct GlobalObject;
extern GlobalObject DAT_145ad7348;
void AutoRegisterCombatObject_ctor_4(GlobalObject* object);
void destroy_registerCombatAreaStandard();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatAreaStandard()
{
    AutoRegisterCombatObject_ctor_4(&DAT_145ad7348);
    return atexit_f(destroy_registerCombatAreaStandard);
}
}   // namespace f4m_142ab7b10

// @f4 0x142be9f00
// `dynamic atexit destructor for 'CombatAreaInvalidatedAreaSetKey''
namespace f4m_142be9f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatAreaInvalidatedAreaSetKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_CombatAreaInvalidatedAreaSetKey() { CombatBlackboardMemberBase_dtor(&CombatAreaInvalidatedAreaSetKey_f); }
}   // namespace f4m_142be9f10

// @f4 0x142be9f10
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatAreaHoldPosition''
namespace f4m_142be9f20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7350;

void destroy_registerCombatAreaHoldPosition()
{
    DAT_145ad7350 = &DAT_142d096b8;
}
}   // namespace f4m_142be9f20

// @f4 0x142be9f20
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatAreaReference''
namespace f4m_142be9f30 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7340;

void destroy_registerCombatAreaReference()
{
    DAT_145ad7340 = &DAT_142d096b8;
}
}   // namespace f4m_142be9f30

// @f4 0x142be9f30
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatAreaShape''
namespace f4m_142be9f40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7338;

void destroy_registerCombatAreaShape()
{
    DAT_145ad7338 = &DAT_142d096b8;
}
}   // namespace f4m_142be9f40

// @f4 0x142be9f40
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatAreaStandard''
namespace f4m_142be9f50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d096b8;
extern void* DAT_145ad7348;

void destroy_registerCombatAreaStandard()
{
    DAT_145ad7348 = &DAT_142d096b8;
}
}   // namespace f4m_142be9f50
