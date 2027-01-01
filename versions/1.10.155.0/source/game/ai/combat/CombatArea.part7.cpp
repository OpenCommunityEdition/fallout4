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

// @f4 0x140ffb480
// CombatArea::LoadGame   combatarea.cpp:103
namespace f4m_140ffb490 {
class AreaBaseLoadBuffer;
void BGSLoadGameBuffer_LoadFormID(AreaBaseLoadBuffer* buffer, uint32_t* formID);                               // reads a form ID
void BGSLoadGameBuffer_LoadDataEndian(AreaBaseLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void AITimer_LoadGame(void* value, AreaBaseLoadBuffer* buffer);                                   // loads the member at +0x20
void* TESForm_GetFormByNumericID(uint32_t formID);                                                          // TESForm::GetFormByID

// src: RTTI (.?AVCombatArea@@, a CombatObject); fields from this function
struct CombatAreaLoadView {
    void* vtable;
    void* unk08;
    void* unk10;        // 10 (cleared on load)
    void* unk18;        // 18 (a form)
    uint8_t unk20[8];   // 20
    uint32_t unk28;     // 28
    uint8_t unk2C;      // 2C
    uint8_t unk2D;      // 2D
};

void CombatObjectT_LoadGame(CombatAreaLoadView* area, AreaBaseLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatArea's vtable); the function's name is not known. Loads the base object, clears +0x10,
// then reads the form at +0x18 (as an ID), the value at +0x28, the bytes at +0x2C and +0x2D and the member at +0x20.
void CombatArea_LoadGame(CombatAreaLoadView* area, AreaBaseLoadBuffer* buffer)
{
    CombatObjectT_LoadGame(area, buffer);
    area->unk10 = 0;
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(buffer, &formID);
        area->unk18 = TESForm_GetFormByNumericID(formID);
    }
    BGSLoadGameBuffer_LoadDataEndian(buffer, &area->unk28, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &area->unk2C, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &area->unk2D, 1, 1);
    AITimer_LoadGame(area->unk20, buffer);
}
}   // namespace f4m_140ffb490

// @f4 0x140ffb540
// CombatAreaShape::CheckLocation   combatarea.cpp:144
namespace f4m_140ffb550 {
namespace CombatMathUtilities
{
    struct Shape;
    typedef bool (*OverlapFunc)(const Shape&, const Shape&);
}

extern CombatMathUtilities::OverlapFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;
extern unsigned int CombatMathUtilities_ShapeT_uiShapeType;
extern unsigned int CombatMathUtilities_ShapeT_uiShapeType_2;

namespace CombatMathUtilities
{
    struct Shape
    {
        unsigned short usUnused;
        unsigned char ucType;
        unsigned char ucPad;

        Shape() {}
        Shape(unsigned char aucType)
            : usUnused(0)
            , ucType(aucType)
            , ucPad(0)
        {
        }

        bool CheckOverlap(const Shape& arOther) const
        {
            return CombatMathUtilities_pCheckIntersectionFunctionArray[ucType][arOther.ucType](*this, arOther);
        }
    };

    struct Point : public Shape
    {
        NiPoint3 Location;

        Point() {}
        Point(const NiPoint3& arLocation)
            : Shape(static_cast<unsigned char>(CombatMathUtilities_ShapeT_uiShapeType))
        {
            Location.x = arLocation.x;
            Location.y = arLocation.y;
            Location.z = arLocation.z;
        }
    };

    struct Sphere : public Shape
    {
        NiPoint3 Center;
        float fRadius;

        Sphere() {}
        Sphere(const NiPoint3& arCenter, float afRadius)
            : Shape(static_cast<unsigned char>(CombatMathUtilities_ShapeT_uiShapeType_2))
            , Center(arCenter)
            , fRadius(afRadius)
        {
        }
    };

    struct GenericShape : public Shape
    {
        unsigned char aData[0x9C];
    };
}

class CombatArea
{
public:
    virtual ~CombatArea();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual bool CheckLocation(const NiPoint3& arLocation, float afBufferRadius) const;

    unsigned char pad08[0x28];
};

class CombatAreaShape : public CombatArea
{
public:
    virtual bool CheckLocation(const NiPoint3& arLocation, float afBufferRadius) const;

    CombatMathUtilities::GenericShape Shape;
};

// src: PC_PDB_2019 0x140ffb550
bool CombatAreaShape::CheckLocation(const NiPoint3& arLocation, float afBufferRadius) const
{
    return (afBufferRadius > 0.0f)
        ? Shape.CheckOverlap(CombatMathUtilities::Sphere(arLocation, afBufferRadius))
        : Shape.CheckOverlap(CombatMathUtilities::Point(arLocation));
}
}   // namespace f4m_140ffb550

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

// @f4 0x140ffb6a0
// CombatAreaShape::CheckStraightLine   combatarea.cpp:180
namespace f4m_140ffb6b0 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; return *this; }
    NiPoint3 operator+(const NiPoint3& arRhs) const { return NiPoint3(x + arRhs.x, y + arRhs.y, z + arRhs.z); }
    NiPoint3 operator-(const NiPoint3& arRhs) const { return NiPoint3(x - arRhs.x, y - arRhs.y, z - arRhs.z); }
    NiPoint3 operator*(float fScale) const { return NiPoint3(x * fScale, y * fScale, z * fScale); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

class NiPoint2
{
public:
    float x;
    float y;
};

class TESForm;
class CombatController;
class BSPathingLocation;
class BGSWorldLocation;
class BGSSaveGameBuffer;

class AITimer
{
public:
    float fStartTime, fDuration;  // names inferred
};

namespace CombatMathUtilities
{
    class LineSegment
    {
    public:
        NiPoint3 Start;
        NiPoint3 Vector;
        float fSquaredLength;
    };

    class GenericShape
    {
    public:
        unsigned char pBuffer[160];  // real pdb field: raw shape storage; byte 2 holds the shape type (guess)
    };
}

// Per shape type, a row of eight operation functions; only the ones used in this unit are named (guesses).
typedef void (*ShapeSetLocationFunc)(CombatMathUtilities::GenericShape&, const NiPoint3&);
typedef bool (*ShapeCalculateIntersectionFunc)(const CombatMathUtilities::LineSegment&,
                                               const CombatMathUtilities::GenericShape&, float&, float&);
struct GenericShapeFunctions
{
    void* pUnknown00;                                     // meaning unknown
    void* pUnknown08;                                     // meaning unknown
    ShapeSetLocationFunc pSetLocation;                    // +10
    void* pUnknown18;                                     // meaning unknown
    ShapeCalculateIntersectionFunc pCalculateIntersection; // +20
    void* pUnknown28;                                     // meaning unknown
    void* pUnknown30;                                     // meaning unknown
    void* pUnknown38;                                     // meaning unknown
};
extern GenericShapeFunctions* CombatMathUtilities_pShapeDataArray;

class CombatArea : public NiRefObject
{
public:
    virtual void UnknownVirtual10();  // placeholder: not used here
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void UnknownVirtual20();  // placeholder: not used here
    // The overloads are declared in reverse of their vtable order (+0x38, +0x30, +0x28).
    virtual bool CheckLocation(const NiPoint3& arLocation, float afRadius) const;
    virtual bool CheckLocation(const BGSWorldLocation& arLocation, float afRadius) const;  // guess from 0x140ffb610
    virtual bool CheckLocation(const BSPathingLocation& arLocation, float afRadius) const;
    virtual bool CheckStraightLine(const NiPoint3& arStart, NiPoint3& arEnd) const;

    CombatController* pCombatController;  // name inferred
    TESForm* pForm;                       // name inferred
    AITimer Timer;                        // name inferred
    unsigned uiUnknown28;       // meaning unknown
    unsigned char uiUnknown2C;  // meaning unknown
    unsigned char uiUnknown2D;  // meaning unknown
};

class CombatAreaShape : public CombatArea
{
public:
    virtual bool CheckStraightLine(const NiPoint3& arStart, NiPoint3& arEnd) const;

protected:
    CombatMathUtilities::GenericShape Shape;
};

// src: PC_PDB_2019 0x140ffb6b0
bool CombatAreaShape::CheckStraightLine(const NiPoint3& arStart, NiPoint3& arEnd) const
{
    bool bInside = CheckLocation(arEnd, 0.0f);
    if (!bInside)
    {
        CombatMathUtilities::LineSegment lineSegment;
        lineSegment.Start = arStart;
        lineSegment.Vector = arEnd - arStart;
        lineSegment.fSquaredLength = lineSegment.Vector.SqrLength();

        NiPoint2 fintersection;  // x: where the line enters the shape, y: where it leaves (fractions of the line)
        if (CombatMathUtilities_pShapeDataArray[Shape.pBuffer[2]].pCalculateIntersection(lineSegment, Shape, fintersection.x, fintersection.y))
            arEnd = arStart + lineSegment.Vector * fintersection.y;
        else
            arEnd = arStart;
    }
    return bInside;
}
}   // namespace f4m_140ffb6b0

// @f4 0x140ffb7e0
// CombatAreaShape::GetWorldLocation   combatarea.cpp:199
namespace f4m_140ffb7f0 {
class TESForm;

struct BGSWorldLocation
{
    NiPoint3 Point;
    TESForm *pSpace;
};

namespace CombatMathUtilities
{
    struct Shape
    {
        unsigned __int8 pBuffer[160];
    };

    struct ShapeData
    {
        unsigned int uiShapeTypeID;
        void (__fastcall *pGetLocationFunction)(const Shape *, NiPoint3 *);
        void (__fastcall *pSetLocationFunction)(Shape *, const NiPoint3 *);
        bool (__fastcall *pCalculateLineIntersectionFunction)(const void *, const Shape *, float *, float *);
        bool (__fastcall *pCalculateSegmentIntersectionFunction)(const void *, const Shape *, float *, float *);
        void (__fastcall *pSaveFunction)(void *, const Shape *);
        void (__fastcall *pLoadFunction)(void *, Shape *);
        void (__fastcall *pCreateDebugGeometryFunction)(void *, const Shape *, const void *, bool);
    };
}

// The shape dispatch table, indexed by the shape type stored in the buffer.
extern CombatMathUtilities::ShapeData *CombatMathUtilities_pShapeDataArray;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class CombatAreaShape
{
public:
    void *__vftable;
    char basePadding[0x28];
    CombatMathUtilities::Shape Shape;
    TESForm *pSpace;

    BGSWorldLocation *GetWorldLocation(BGSWorldLocation *result);
};

// Returns the shape's world location in the caller's buffer.  // src: PDB 1.10.155
BGSWorldLocation *CombatAreaShape::GetWorldLocation(BGSWorldLocation *result)
{
    CombatMathUtilities::Shape *pShape = &Shape;
    unsigned __int8 shapeType = pShape->pBuffer[2];
    float x, y, z;

    if (shapeType < 0xFF)
    {
        NiPoint3 shapeLocation;

        CombatMathUtilities_pShapeDataArray[shapeType].pGetLocationFunction(pShape, &shapeLocation);
        z = shapeLocation.z;
        y = shapeLocation.y;
        x = shapeLocation.x;
    }
    else
    {
        x = NiPoint3_ZERO;
        y = DAT_145c08da4;
        z = DAT_145c08da8;
    }

    TESForm *spaceForm = pSpace;
    result->Point.x = x;
    result->Point.y = y;
    result->pSpace = spaceForm;
    result->Point.z = z;
    return result;
}
}   // namespace f4m_140ffb7f0

// @f4 0x140ffb950
// CombatAreaShape::CalculateDistance   combatarea.cpp:221
namespace f4m_140ffb960 {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct MessageData
{
    uint16_t unknown000;
    uint8_t unknown002;
    uint8_t unknown003;
    float x;
    float y;
    float z;
};

struct DispatchSubobject
{
    uint8_t unknown000[2];
    uint8_t unknown002;
};

struct DispatchEntry
{
    uint8_t unknown000[0x30];
    DispatchSubobject unknown030;
};

typedef void (*Handler)(DispatchSubobject* self, MessageData* data);

extern uint32_t CombatMathUtilities_ShapeT_uiShapeType;
extern Handler** CombatMathUtilities_pCalculateDistanceFunctionArray;

void CombatAreaShape_CalculateDistance(DispatchEntry* object, const Vector3* position)
{
    DispatchSubobject* sub = &object->unknown030;
    uint8_t index = sub->unknown002;

    MessageData message;
    message.unknown000 = 0;
    uint32_t slotValue = CombatMathUtilities_ShapeT_uiShapeType;
    message.x = position->x;
    message.unknown002 = slotValue;
    message.y = position->y;
    message.z = position->z;
    message.unknown003 = 0;

    uint8_t slot = slotValue;
    Handler* table = CombatMathUtilities_pCalculateDistanceFunctionArray[index];
    table[slot](sub, &message);
}
}   // namespace f4m_140ffb960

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

// @f4 0x140ffba70
// CombatAreaShape::GetObjectType   combatarea.cpp:81
namespace f4m_140ffba80 {
extern uint32_t DAT_145ad7384;
extern const char DAT_142d59c00[];
extern uint32_t DAT_145ad7380;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatAreaShape_GetObjectType()
{
    if ((DAT_145ad7384 & 1) == 0) {
        DAT_145ad7384 |= 1;
        DAT_145ad7380 = CombatObjectBase_GenerateClassType(DAT_142d59c00);
    }
    return DAT_145ad7380;
}
}   // namespace f4m_140ffba80

// @f4 0x140ffbf40
// CombatAreaReference::SaveGame   combatarea.cpp:342
namespace f4m_140ffbf50 {
struct BGSSaveGameBuffer;
struct TESObjectREFR;
struct AITimer;
struct CombatMathUtilitiesShape;

struct BSPointerHandle_TESObjectREFR
{
    unsigned int bits;
};

struct NiPointer_TESObjectREFR
{
    TESObjectREFR* object;
};

struct TESForm
{
    virtual void Dummy();
    char pad[0x18];
};

struct BSHandleRefObject
{
    virtual void Release();
    virtual void DeleteThis();
    long refCount;
};

struct TESObjectREFR : TESForm, BSHandleRefObject
{
};

class CombatArea
{
public:
    virtual void CombatArea_SaveGame(BGSSaveGameBuffer* buffer) const;
};

class CombatAreaReference : public CombatArea
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
};

// The resolver writes a distinct smart pointer; its outputs do not alias the handle.
void __declspec(noalias) BSPointerHandleManagerInterface_GetSmartPointer(BSPointerHandle_TESObjectREFR& handle, NiPointer_TESObjectREFR& outPointer);
void CombatMathUtilities_Save(BGSSaveGameBuffer* buffer, const CombatMathUtilitiesShape* shape);
void BGSSaveGameBuffer_SaveFormID(BGSSaveGameBuffer* buffer, const TESForm* form, unsigned int flags);
void AITimer_SaveGame(const AITimer* timer, BGSSaveGameBuffer* buffer);

// src: PC_PDB_2019 0x140ffbf50
void CombatAreaReference::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatArea::CombatArea_SaveGame(apSaveGameBuffer);
    CombatMathUtilities_Save(apSaveGameBuffer, (const CombatMathUtilitiesShape*)((const char*)this + 0x30));
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, *(TESForm**)((const char*)this + 0xd0), 0);

    TESObjectREFR* object;
    {
        BSPointerHandle_TESObjectREFR handle;
        handle.bits = *(unsigned int*)((const char*)this + 0xd8);
        NiPointer_TESObjectREFR smartPointer;
        smartPointer.object = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer(handle, smartPointer);
        object = smartPointer.object;
    }

    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, object, 0);
    if (object != nullptr)
    {
        BSHandleRefObject* refObject = object;
        if ((_InterlockedDecrement(&refObject->refCount) & 0x3ff) == 0)
            refObject->DeleteThis();
    }

    AITimer_SaveGame((const AITimer*)((const char*)this + 0xdc), apSaveGameBuffer);
}
}   // namespace f4m_140ffbf50

// @f4 0x140ffc000
// CombatAreaReference::LoadGame   combatarea.cpp:352
namespace f4m_140ffc010 {
class AreaReferenceLoadBuffer;
void CombatMathUtilities_Load(AreaReferenceLoadBuffer* buffer, void* value);       // reads the area's shape
void BGSLoadGameBuffer_LoadFormID(AreaReferenceLoadBuffer* buffer, uint32_t* formID);  // reads a form ID
void BGSLoadGameBuffer_LoadFormID_2(AreaReferenceLoadBuffer* buffer, uint32_t* handle);  // reads a reference handle
void AITimer_LoadGame(void* value, AreaReferenceLoadBuffer* buffer);       // loads the member at +0xDC
void* TESForm_GetFormByNumericID(uint32_t formID);                                   // TESForm::GetFormByID

// src: RTTI (.?AVCombatAreaReference@@, a CombatArea); fields from this function
struct CombatAreaReferenceLoadView {
    uint8_t unk00[0x30];
    uint8_t unk30[0xa0];  // 30
    void* unkD0;          // D0 (a form)
    uint32_t unkD8;       // D8 (a reference handle)
    uint8_t unkDC[8];     // DC
};

void CombatArea_LoadGame(CombatAreaReferenceLoadView* area, AreaReferenceLoadBuffer* buffer);  // CombatArea's load

// src: RTTI (slot 4 of CombatAreaReference's vtable); the function's name is not known. Loads the base area, the value
// at +0x30, the form at +0xD0 (as an ID), the handle at +0xD8 and the member at +0xDC.
void CombatAreaReference_LoadGame(CombatAreaReferenceLoadView* area, AreaReferenceLoadBuffer* buffer)
{
    CombatArea_LoadGame(area, buffer);
    CombatMathUtilities_Load(buffer, area->unk30);
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(buffer, &formID);
        area->unkD0 = TESForm_GetFormByNumericID(formID);
    }
    BGSLoadGameBuffer_LoadFormID_2(buffer, &area->unkD8);
    AITimer_LoadGame(area->unkDC, buffer);
}
}   // namespace f4m_140ffc010

// @f4 0x140ffc080
// CombatAreaReference::GetObjectType   combatarea.cpp:82
namespace f4m_140ffc090 {
extern uint32_t DAT_145ad738c;
extern const char DAT_142d59c90[];
extern uint32_t DAT_145ad7388;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatAreaReference_GetObjectType()
{
    if ((DAT_145ad738c & 1) == 0) {
        DAT_145ad738c |= 1;
        DAT_145ad7388 = CombatObjectBase_GenerateClassType(DAT_142d59c90);
    }
    return DAT_145ad7388;
}
}   // namespace f4m_140ffc090

// @f4 0x140ffc0c0
// CombatAreaStandard::CombatAreaStandard   combatarea.cpp:384
namespace f4m_140ffc0d0 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;
extern float DAT_143724cb0;

// src: PC_PDB_2019 CombatController
class CombatController;
// src: RTTI
class TESForm;

struct NiPoint3_140ffc0d0
{
    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 BGSWorldLocation
class BGSWorldLocation
{
public:
    NiPoint3_140ffc0d0 Point;
    TESForm* pSpace;
};

struct SphereData_140ffc0d0
{
    uint16_t type;
    uint8_t flag;
    uint8_t extra;
    NiPoint3_140ffc0d0 center;
    float radius;

    SphereData_140ffc0d0(const NiPoint3_140ffc0d0& arCenter, float afRadius)
        : type(0), flag(CombatMathUtilities_ShapeT_uiShapeType_2), extra(0), center(arCenter), radius(afRadius)
    {
    }
};

namespace CombatMathUtilities
{
    // src: PC_PDB_2019 CombatMathUtilities::GenericShape
    class GenericShape
    {
    public:
        uint8_t pBuffer[0xa0];

        // src: PC_PDB_2019 0x1408a3ca0
        template<class T>
        GenericShape(const T& s)
        {
            memcpy_s(pBuffer, sizeof(pBuffer), &s, sizeof(s));
        }
    };
}

// src: PC_PDB_2019 0x1408a70f0
class CombatAreaShape
{
public:
    CombatAreaShape(CombatController* apController, TESForm* apSpace, const CombatMathUtilities::GenericShape& arData);  // src: PC_PDB_2019 0x1408a70f0
    virtual ~CombatAreaShape();  // src: PC_PDB_2019 0x1408a82f0

    char pad08[0xd0];
};

// src: RTTI
class CombatAreaStandard : public CombatAreaShape
{
public:
    CombatAreaStandard(CombatController* apCombatController, const BGSWorldLocation& arWorldLoc);
    virtual ~CombatAreaStandard();  // src: PC_PDB_2019 0x141000a60

    float fBaseRadius;
};

// src: PC_PDB_2019 0x140ffc0d0
CombatAreaStandard::CombatAreaStandard(CombatController* apCombatController, const BGSWorldLocation& arWorldLoc)
    : CombatAreaShape(apCombatController, arWorldLoc.pSpace, CombatMathUtilities::GenericShape(SphereData_140ffc0d0(arWorldLoc.Point, DAT_143724cb0)))
{
    fBaseRadius = 0.0f;
}
}   // namespace f4m_140ffc0d0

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

// @f4 0x140ffc630
// CombatAreaStandard::LoadGame   combatarea.cpp:463
namespace f4m_140ffc640 {
class AreaLoadBuffer;
void CombatMathUtilities_Load(AreaLoadBuffer* buffer, void* value);                                    // reads the area's shape
void BGSLoadGameBuffer_LoadFormID(AreaLoadBuffer* buffer, uint32_t* formID);                               // reads a form ID
void BGSLoadGameBuffer_LoadDataEndian(AreaLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void* TESForm_GetFormByNumericID(uint32_t formID);                                                       // TESForm::GetFormByID

// src: RTTI (.?AVCombatAreaStandard@@, a CombatArea); fields from this function
struct CombatAreaStandardLoadView {
    uint8_t unk00[0x30];
    uint8_t unk30[0xa0];  // 30
    void* unkD0;          // D0
    float unkD8;          // D8
};

void CombatArea_LoadGame(CombatAreaStandardLoadView* area, AreaLoadBuffer* buffer);  // CombatArea's load

// src: RTTI (slot 4 of CombatAreaStandard's vtable); the function's name is not known. Loads the base area, the value
// at +0x30, the form at +0xD0 (read as an ID and looked up) and the float at +0xD8.
void CombatAreaStandard_LoadGame(CombatAreaStandardLoadView* area, AreaLoadBuffer* buffer)
{
    CombatArea_LoadGame(area, buffer);
    CombatMathUtilities_Load(buffer, area->unk30);
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(buffer, &formID);
        area->unkD0 = TESForm_GetFormByNumericID(formID);
    }
    BGSLoadGameBuffer_LoadDataEndian(buffer, &area->unkD8, 4, 4);
}
}   // namespace f4m_140ffc640

// @f4 0x140ffc6a0
// CombatAreaStandard::GetObjectType   combatarea.cpp:83
namespace f4m_140ffc6b0 {
extern uint32_t DAT_145ad7394;
extern const char DAT_142d59d30[];
extern uint32_t DAT_145ad7390;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatAreaStandard_GetObjectType()
{
    if ((DAT_145ad7394 & 1) == 0) {
        DAT_145ad7394 |= 1;
        DAT_145ad7390 = CombatObjectBase_GenerateClassType(DAT_142d59d30);
    }
    return DAT_145ad7390;
}
}   // namespace f4m_140ffc6b0

// @f4 0x140ffcdc0
// CombatAreaHoldPosition::~CombatAreaHoldPosition   combatarea.cpp:545
namespace f4m_140ffcdd0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct CombatAreaHoldPosition;

struct CombatAreaHoldPosition
{
    ~CombatAreaHoldPosition();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xd0];
    void* me8; // +0xe8
    uint8_t padf0[0x8];
    int mf8; // +0xf8
};

extern int CombatEventT_uiEventID;
extern int CombatEventT_uiEventID_2;
extern int CombatEventT_uiEventID_3;
extern unsigned char DAT_142d0e418[];
extern unsigned char DAT_142d59d58[];
void* CombatEventSource_Unregister(void*, int, void*);
void* CombatPtr_ctor(void*, CombatAreaHoldPosition*);
void CombatObjectBase_dtor(CombatAreaHoldPosition*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

// src: PC_PDB_2019 0x140ffcdd0
CombatAreaHoldPosition::~CombatAreaHoldPosition()
{
    this->m0 = DAT_142d59d58;
    {
        unsigned char tmp[16];
        if (this->m10 != 0)
        {
            CombatPtr_ctor(tmp, this);
            CombatEventSource_Unregister(this->m10, CombatEventT_uiEventID, tmp);
            CombatPtr_ctor(tmp, this);
            CombatEventSource_Unregister(this->m10, CombatEventT_uiEventID_2, tmp);
            CombatPtr_ctor(tmp, this);
            CombatEventSource_Unregister(this->m10, CombatEventT_uiEventID_3, tmp);
        }
    }
    if (this->me8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->me8);
        this->mf8 = 0;
    }
    BSTArrayBase_dtor(&this->mf8);
    BSTArrayHeapAllocator_dtor(&this->me8);
    this->m0 = DAT_142d0e418;
    CombatObjectBase_dtor(this);
}
}   // namespace f4m_140ffcdd0

// @f4 0x140ffcf90
// CombatAreaHoldPosition::ClearCombatController   combatarea.cpp:578
namespace f4m_140ffcfa0 {
// CombatAreaHoldPosition_ClearCombatController: CombatAreaHoldPosition, virtual function slot 13: removes this area's entries
// from the three tracked lists of its owner, then forgets the owner.

class CombatAreaHoldPosition;

struct CombatAreaKey
{
    CombatAreaKey* CombatPtr_ctor(CombatAreaHoldPosition* a_area);

    unsigned char data[0x10];
};

struct CombatAreaOwner
{
    void CombatEventSource_Unregister(unsigned int a_list, CombatAreaKey* a_key);
};

extern unsigned int CombatEventT_uiEventID;
extern unsigned int CombatEventT_uiEventID_2;
extern unsigned int CombatEventT_uiEventID_3;

class CombatAreaHoldPosition
{
public:
    void CombatAreaHoldPosition_ClearCombatController();

    unsigned char pad00[0x10];
    CombatAreaOwner* owner;
};

void CombatAreaHoldPosition::CombatAreaHoldPosition_ClearCombatController()
{
    if (owner) {
        CombatAreaKey key;
        key.CombatPtr_ctor(this);
        owner->CombatEventSource_Unregister(CombatEventT_uiEventID, &key);
        key.CombatPtr_ctor(this);
        owner->CombatEventSource_Unregister(CombatEventT_uiEventID_2, &key);
        key.CombatPtr_ctor(this);
        owner->CombatEventSource_Unregister(CombatEventT_uiEventID_3, &key);
    }
    owner = 0;
}
}   // namespace f4m_140ffcfa0

// @f4 0x140ffd0a0
// CombatAreaHoldPosition::ProcessEvent   combatarea.cpp:714
namespace f4m_140ffd0b0 {
struct StageEntry {
    int32_t state;
    uint8_t unk04[0xb4];
};

struct ActorData {
    uint8_t unk00[0xd0];
    uint8_t position[0xc];
};

class SceneAction {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual bool IsInRange(const void* position, float tolerance);

    void CombatAreaHoldPosition_InvalidateActiveArea();
    void CombatAreaHoldPosition_ProcessEvent(ActorData** actor);

    uint8_t unk08[0x24];
    bool active;
    uint8_t unk2d[0xe8 - 0x2d];
    StageEntry* stages;
    uint8_t unkf0[0x108 - 0xf0];
    int32_t currentStage;
};

// Advances when the current stage is waiting and the actor is in range.
void SceneAction::CombatAreaHoldPosition_ProcessEvent(ActorData** actor) {
    if (active) {
        int32_t stage = currentStage;
        if (stage >= 0 && stages[static_cast<uint32_t>(stage)].state == 2 && IsInRange((*actor)->position, 0.0f)) {
            CombatAreaHoldPosition_InvalidateActiveArea();
        }
    }
}
}   // namespace f4m_140ffd0b0

// @f4 0x140ffd110
// CombatAreaHoldPosition::ProcessEvent   combatarea.cpp:723
namespace f4m_140ffd120 {
extern "C" void* CombatAreaInvalidatedAreaSetKey_f;
extern "C" bool CombatBlackboard_HasData(void* self, void* a, void* b);
extern "C" void CombatAreaHoldPosition_SetActiveArea(void* self, int index);

struct Cls_140ffd120 {
    uint8_t unk00[0x2c];
    uint8_t unk2c;
    uint8_t unk2d[0xbb];
    void* unkE8;
    uint8_t unkF0[0x18];
    int unk108;
};

extern "C" void CombatAreaHoldPosition_ProcessEvent_2(Cls_140ffd120* self, void** arg)
{
    if (self->unk2c != 0) {
        int idx = self->unk108;
        if (idx >= 0) {
            uint64_t off = static_cast<uint64_t>(static_cast<uint32_t>(idx)) * 0xb8;
            uint8_t* r8 = static_cast<uint8_t*>(self->unkE8) + off;
            if (*reinterpret_cast<int*>(r8) == 2) {
                void* rax = *arg;
                void* rcx = *reinterpret_cast<void**>(static_cast<uint8_t*>(rax) + 0x78);
                if (CombatBlackboard_HasData(rcx, &CombatAreaInvalidatedAreaSetKey_f, r8 + 0xb0)) {
                    CombatAreaHoldPosition_SetActiveArea(self, self->unk108 - 1);
                }
            }
        }
    }
}
}   // namespace f4m_140ffd120

// @f4 0x140ffd180
// CombatAreaHoldPosition::SaveGame   combatarea.cpp:752
namespace f4m_140ffd190 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
    int8_t pade9[0xf];
    int mf8; // +0xf8
    uint8_t padfc[0x4];
    unsigned char m100; // +0x100
    uint8_t pad101[0x7];
    int m108; // +0x108
    __forceinline Object(const Object& rhs_) { me8 = rhs_.me8; mf8 = rhs_.mf8; m100 = rhs_.m100; m108 = rhs_.m108; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pade9, rhs_.pade9, sizeof(pade9)); memcpy(padfc, rhs_.padfc, sizeof(padfc)); memcpy(pad101, rhs_.pad101, sizeof(pad101)); }
    Object() {}
};

struct Object2
{
    void* __restrict m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x9f];
    void* ma8; // +0xa8
    int mb0; // +0xb0
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned int m10; // +0x10
    int m14; // +0x14
};

struct StackObj70
{
    void* m0; // +0x0
};


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void* CombatMathUtilities_Save(void*, void*);
void* BGSSaveGameBuffer_SaveFormID(void*, void*, int);
void* BGSSaveGameBuffer_SaveVariableSizedValue(void*, int);
void* BGSSaveGameBuffer_SaveDataEndian(void*, void*, int, int, int);
void* BGSSaveGameBuffer_ExpandBuffer(void*, int);
void* AITimer_SaveGame(void*, void*);
void* CombatAreaReference_SaveGame(void*, void*);

static __forceinline void Help_1(Object6*& apArg2, int& value22, int& value19, int& value23, int& value20)
{
    BGSSaveGameBuffer_ExpandBuffer(apArg2, apArg2->m14 + 4);
    value22 = value19;
    value23 = value20;
}

void* CombatAreaHoldPosition_SaveGame(Object* apArg1, Object6* apArg2)
{
    __declspec(align(16)) StackObj70 tmp;
    
    CombatAreaReference_SaveGame(apArg1, apArg2);
    int value2;
    if (&apArg1->me8 != 0)
    {
        value2 = apArg1->mf8;
    }
    else
    {
        value2 = 0;
    }
    BGSSaveGameBuffer_SaveVariableSizedValue(apArg2, value2);
    if (value2 != 0)
    {
        int tmp2;
        unsigned __int64 cur;
        cur = (unsigned int)value2;
        
        
        
        Object4* value13;
        __int64 cur2 = 0;
        do
        {
            Object2* sub = (Object2*)&apArg1->me8;
            auto t3 = (uint8_t*)sub->m0;
            Object3* value7 = (Object3*)(t3 + cur2);
            BGSSaveGameBuffer_SaveDataEndian(apArg2, (uint8_t*)sub->m0 + cur2, 4, 4, 0);
            CombatMathUtilities_Save(apArg2, &value7->m8);
            auto t2 = value7->ma8;
            BGSSaveGameBuffer_SaveFormID(apArg2, t2, 0);
            tmp2 = value7->mb0;
            tmp.m0 = 0;
            BSPointerHandleManagerInterface_GetSmartPointer(&tmp2, &tmp);
            value13 = (Object4*)tmp.m0;
            BGSSaveGameBuffer_SaveFormID(apArg2, tmp.m0, 0);
            if (value13 != 0)
            {
                __declspec(align(16)) Object5* sub2 = (Object5*)&value13->m20;
                long result8 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
                if ((0x3ff & (result8 - 1)) == 0)
                {
                    sub2->vf1();
                }
            }
            cur2 = cur2 + 0xb8;
            cur = cur - 1;
        } while ((cur) != 0);
    }
    AITimer_SaveGame(&apArg1->m100, apArg2);
    auto t1 = apArg2->m14;
    int value22 = t1 + 4;
    int value23 = apArg1->m108;
    if (((unsigned int)(apArg2->m14 + 4)) > apArg2->m10)
    {
        int value19;
        value19 = apArg2->m14 + 4;
        int value20 = apArg1->m108;
        Help_1(apArg2, value22, value19, value23, value20);
    }
    void* __restrict value24 = apArg2->m8;
    (*(int*)((uint8_t*)apArg2->m8 + ((unsigned int)apArg2->m14))) = value23;
    apArg2->m14 = value22;
    return value24;
}
}   // namespace f4m_140ffd190

// @f4 0x140ffd2e0
// CombatAreaHoldPosition::LoadGame   combatarea.cpp:769
namespace f4m_140ffd2f0 {
struct NiObject;

struct Object
{
    uint8_t pad0[0xe8];
    void* me8;
    uint8_t padf0[0x10];
    unsigned char m100;
    uint8_t pad101[0x7];
    unsigned char m108;
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x9f];
    void* ma8;
    unsigned char mb0;
};

void BGSLoadGameBuffer_LoadFormID_2(void*, void*);
void* TESForm_GetFormByNumericID(int);
void CombatMathUtilities_Load(void*, void*);
bool BGSLoadGameBuffer_LoadFormID(void*, void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);
void AITimer_LoadGame(NiObject*, void*);
void CombatAreaReference_LoadGame(void*, void*);
bool BSTArray_SetSize(void*, uint32_t);

void CombatAreaHoldPosition_LoadGame(Object* apThis, void* buffer)
{
    CombatAreaReference_LoadGame(apThis, buffer);
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(buffer);
    BSTArray_SetSize(&apThis->me8, count);
    if (count != 0)
    {
        uint64_t index = 0;
        uint64_t remaining = count;
        do
        {
            Object2* entry = (Object2*)((uint8_t*)(&apThis->me8)[0] + index);
            BGSLoadGameBuffer_LoadDataEndian(buffer, entry, 4, 4);
            CombatMathUtilities_Load(buffer, &entry->m8);
            uint32_t formID = 0;
            BGSLoadGameBuffer_LoadFormID(buffer, &formID);
            (&entry->ma8)[0] = TESForm_GetFormByNumericID(formID);
            BGSLoadGameBuffer_LoadFormID_2(buffer, &entry->mb0);
            index += 0xb8;
            --remaining;
        } while (remaining != 0);
    }
    AITimer_LoadGame((NiObject*)&apThis->m100, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &apThis->m108, 4, 4);
}
}   // namespace f4m_140ffd2f0

// @f4 0x140ffd3e0
// CombatAreaHoldPosition::FinishLoadGame   combatarea.cpp:786
namespace f4m_140ffd3f0 {
struct WorkQueue;
struct WorkContext;
struct WorkRange
{
    WorkContext* context;
    uint32_t index;
};

struct WorkResult;
typedef void (*WorkCallback)(WorkRange* range, WorkResult* result);

struct WorkRequest
{
    WorkRange range;
    WorkCallback callback;
};

struct WorkContext
{
    unsigned char schedulerState[0x10];
    WorkQueue* queue;

    void CombatAreaHoldPosition_FinishLoadGame();
};

extern uint32_t CombatEventT_uiEventID;
extern uint32_t CombatEventT_uiEventID_2;
extern uint32_t CombatEventT_uiEventID_3;

WorkRange* CombatPtr_ctor(WorkRange* range, WorkContext* context);
void CombatEventSource_Register(WorkQueue* queue, uint32_t category, WorkRequest* request);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction(WorkRange* range, WorkResult* result);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_2(WorkRange* range, WorkResult* result);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_3(WorkRange* range, WorkResult* result);

inline void SubmitWork(WorkContext* context, const uint32_t& category, WorkCallback callback)
{
    WorkRequest request;
    CombatPtr_ctor(&request.range, context);
    request.callback = callback;
    CombatEventSource_Register(context->queue, category, &request);
}

void WorkContext::CombatAreaHoldPosition_FinishLoadGame()
{
    if (queue)
    {
        SubmitWork(this, CombatEventT_uiEventID, CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction);
        SubmitWork(this, CombatEventT_uiEventID_2, CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_2);
        SubmitWork(this, CombatEventT_uiEventID_3, CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_3);
    }
}
}   // namespace f4m_140ffd3f0

// @f4 0x140ffd490
// CombatAreaHoldPosition::GetObjectType   combatarea.cpp:84
namespace f4m_140ffd4a0 {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t DAT_145a5cce0;
extern uint32_t DAT_145a5cce4;

// Returns the type id of the combat area hold-position behaviour, looked up by name on first use.
uint32_t CombatAreaHoldPosition_GetObjectType()
{
    if (!(DAT_145a5cce4 & 1)) {
        DAT_145a5cce4 |= 1;
        DAT_145a5cce0 = CombatObjectBase_GenerateClassType("CombatAreaHoldPosition");
    }
    return DAT_145a5cce0;
}
}   // namespace f4m_140ffd4a0

// @f4 0x140ffd7a0
// CombatAreaHoldPosition::SetActiveArea   combatarea.cpp:684
namespace f4m_140ffd7b0 {
struct TESForm;

namespace CombatMathUtilities
{
class GenericShape // src: PDB 1.10.155
{
    unsigned char pBuffer[160];
};
}

struct BSPointerHandle // src: PDB 1.10.155
{
    int iBits;
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        iBits = other.iBits;
        return *this;
    }
};

struct CombatAreaShape // src: PDB 1.10.155
{
    char pad00[0x2c];
    bool bEnabled;
    char pad2d[0xa3];
    TESForm* pSpace;
    BSPointerHandle hRef;
    char padDC[0xc];

protected:
    void SetShape(const CombatMathUtilities::GenericShape& shape); // src: PC_PDB_2019
};

struct HoldArea // src: PDB 1.10.155
{
    int areaType;
    char pad04[4];
    CombatMathUtilities::GenericShape shape;
    TESForm* pSpace;
    BSPointerHandle hRef;
    char padB4[4];
};

struct AITimer // src: PDB 1.10.155
{
    float fStartTime;
    float fTargetTime;
};

class CombatAreaHoldPosition : public CombatAreaShape // src: PDB 1.10.155
{
public:
    void SetActiveArea(int aiAreaIndex); // src: PC_PDB_2019 0x140ffd7b0

private:
    HoldArea* holdAreas;
    char padF0[0x10];
    AITimer invalidateAreaTimer;
    int iActiveAreaIndex;
};

void CombatAreaHoldPosition::SetActiveArea(int aiAreaIndex) // src: PC_PDB_2019 0x140ffd7b0
{
    if (aiAreaIndex < 0)
    {
        bEnabled = false;
        return;
    }
    if (iActiveAreaIndex == aiAreaIndex)
        return;

    unsigned int index = static_cast<unsigned int>(aiAreaIndex);
    hRef = holdAreas[index].hRef;
    pSpace = holdAreas[index].pSpace;
    SetShape(holdAreas[index].shape);
    iActiveAreaIndex = aiAreaIndex;
    invalidateAreaTimer.fStartTime = -3.4028234663852886e+38f;
    invalidateAreaTimer.fTargetTime = -3.4028234663852886e+38f;
}
}   // namespace f4m_140ffd7b0

// @f4 0x140ffde30
// <lambda_134854665c055781aa8d818e013f4d88>::operator()   combatpathingrequest.h:70
namespace f4m_140ffde40 {
struct Node_140ffde40
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_140ffde40* a_node, Node_140ffde40* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_140ffde40
{
    Node_140ffde40* node;
};

uint32_t lambda_13485466_op_call(NodeRef_140ffde40* a_this, Node_140ffde40* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_140ffde40

// @f4 0x140ffdea0
// <lambda_ab7f036dbbe40727aca6132433d20e99>::operator()   combatpathingrequest.h:71
namespace f4m_140ffdeb0 {
struct Node_140ffdeb0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_140ffdeb0* a_node, Node_140ffdeb0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_140ffdeb0
{
    Node_140ffdeb0* node;
};

uint32_t lambda_ab7f036d_op_call(NodeRef_140ffdeb0* a_this, Node_140ffdeb0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_140ffdeb0

// @f4 0x140ffdf10
// <lambda_6b0a2e76a242d1bc8f5553276c7a5e57>::operator()   combatpathingrequest.h:72
namespace f4m_140ffdf20 {
struct Node_140ffdf20 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_140ffdf20)(Node_140ffdf20*, Node_140ffdf20*);
extern PredFn_140ffdf20** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int lambda_6b0a2e76_op_call(Node_140ffdf20** a, Node_140ffdf20* b) {
    if ((b->flags & 0x80) != 0) {
        Node_140ffdf20* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_140ffdf20

// @f4 0x140ffdf80
// <lambda_b33a9f2a1e85aab3c741d1357a7b3eb7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ffdf90 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b33a9f2a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ffdf90

// @f4 0x140ffe090
// <lambda_35465d256099823fd18090f20a920b34>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ffe0a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_35465d25_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ffe0a0

// @f4 0x140ffe0b0
// <lambda_35465d256099823fd18090f20a920b34>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ffe0c0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_35465d25(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140ffe0c0

// @f4 0x140ffe2f0
// CombatBlackboard::Add<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   combatblackboard.inl:204
namespace f4m_140ffe300 {
struct RecursiveLock
{
    uint32_t owner;
    long depth;
};

void BSReadWriteLock_LockForWrite(RecursiveLock* lock);
void BSReadWriteLock_UnlockWrite(RecursiveLock* lock);

struct LockScope
{
    RecursiveLock* lock;

    void Enter(RecursiveLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

struct GroupKey;

struct Binding
{
    uint32_t id;
};

struct BindingTable
{
    uint8_t tableData[0x28];
};

struct BindingGroup
{
    void* key;
    BindingTable bindings;
};

struct BindingRegistry
{
    uint8_t registryData[0x40];
    RecursiveLock lock;

    BindingGroup* CombatBlackboard_GetData(const GroupKey& key);
    void CombatBlackboard_Add(const GroupKey& key, const Binding& binding);
};

void BSTScatterTableBase_SetAtImpl(BindingTable* table, const uint32_t& id, const Binding& binding);

void BindingRegistry::CombatBlackboard_Add(const GroupKey& key, const Binding& binding)
{
    LockScope scope;
    scope.Enter(&lock);
    BindingGroup* group = CombatBlackboard_GetData(key);
    BSTScatterTableBase_SetAtImpl(&group->bindings, binding.id, binding);
    scope.Leave();
}
}   // namespace f4m_140ffe300

// @f4 0x140ffe490
// CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition,void,CombatActorKilledEvent const &>::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>   combatdelegate.h:88
namespace f4m_140ffe4a0 {
// src: PC_PDB_2019 0x140ffe4a0

class CombatActorKilledEvent
{
public:
    Actor& rActor;
    Actor* pAttacker;
};

namespace CombatDelegateUtilities
{
    template <class T, class R, class A>
    class CombatDelegateFactory1;
}

class CombatPtr
{
protected:
    void* GetObjectA() const;
    template <class T, class R, class A> friend class CombatDelegateUtilities::CombatDelegateFactory1;
private:
    const void* pPointer;
    unsigned int uiOffset;
};

struct HoldAreaEntry
{
    int32_t iHoldArea;
    uint8_t unk04[0xb4];
};

class CombatAreaHoldPosition
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void SaveGame(void* apBuffer);
    virtual void LoadGame(void* apBuffer);
    virtual void Unk28();
    virtual void Unk30();
    virtual bool CheckLocation(const NiPoint3& arPoint, float afRadius) const;

    void ProcessEvent(CombatActorKilledEvent const& arEvent);

protected:
    void InvalidateActiveArea();
    template <class T, class R, class A> friend class CombatDelegateUtilities::CombatDelegateFactory1;

private:
    uint8_t unk08[0x24];
    uint8_t bAreaEnabled;
    uint8_t unk2d[0xbb];
    HoldAreaEntry* pAreas;
    uint8_t unkF0[0x18];
    int32_t iActiveArea;
};

namespace CombatDelegateUtilities
{
    template <class T, class R, class A>
    class CombatDelegateFactory1
    {
    public:
        template <R (T::*F)(A)>
        static void EvaluateFunction(CombatPtr const& arObjectPtr, A aArgument1);
    };

    template <>
    template <>
    void CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatActorKilledEvent const&>
        ::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>(CombatPtr const& arObjectPtr, CombatActorKilledEvent const& aArgument1)
    {
        CombatAreaHoldPosition* pObject = (CombatAreaHoldPosition*)arObjectPtr.GetObjectA();
        if (!pObject->bAreaEnabled)
            return;
        if (pObject->iActiveArea < 0)
            return;
        if (pObject->pAreas[(uint32_t)pObject->iActiveArea].iHoldArea != 2)
            return;
        const NiPoint3& point = aArgument1.rActor.data.Location;
        if (pObject->CheckLocation(point, 0.0f))
            pObject->InvalidateActiveArea();
    }
}
}   // namespace f4m_140ffe4a0

// @f4 0x140ffe500
// CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition,void,CombatGroupMergedEvent const &>::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>   combatdelegate.h:88
namespace f4m_140ffe510 {
extern "C" unsigned char CombatAreaInvalidatedAreaSetKey_f[];

// src: PDB 1.10.155
struct HoldAreaEntry_140ffe510
{
    unsigned int areaType;               // +0x00
    unsigned char pad[0xac];             // +0x04
    unsigned __int64 invalidatedHandle;  // +0xb0
};

// src: PDB 1.10.155  CombatAreaHoldPosition
struct CombatAreaHoldPosition_140ffe510
{
    unsigned char pad0[0x2c];
    bool bEnabled;                        // +0x2c
    unsigned char pad1[0xe8 - 0x2d];
    HoldAreaEntry_140ffe510* holdAreas;   // +0xe8
    unsigned char pad2[0x108 - 0xf0];
    int activeAreaIndex;                  // +0x108
};

struct CombatGroup_140ffe510
{
    unsigned char pad[0x78];
    void* blackboard;    // +0x78
};

// src: PDB 1.10.155  CombatGroupMergedEvent
struct CombatGroupMergedEvent_140ffe510
{
    CombatGroup_140ffe510* newGroup;      // +0x00  (CombatGroup& rNewGroup)
    CombatGroup_140ffe510* mergingGroup;  // +0x08
};

extern "C" {
void* CombatPtr_GetObjectA(void* combatPtr);  // CombatPtr::GetObjectA
bool CombatBlackboard_HasData(void* blackboard, const unsigned char* key, const void* handle);
void CombatAreaHoldPosition_SetActiveArea(void* object, int index);  // CombatAreaHoldPosition::SetActiveArea
}

// CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void,
// CombatGroupMergedEvent const&>::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>
// src: PC_PDB_2019 0x140ffe510
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_3(void* arObjectPtr, CombatGroupMergedEvent_140ffe510* aArgument1)
{
    CombatAreaHoldPosition_140ffe510* objectA =
        (CombatAreaHoldPosition_140ffe510*)CombatPtr_GetObjectA(arObjectPtr);
    if (objectA->bEnabled)
    {
        int activeIndex = objectA->activeAreaIndex;
        if (activeIndex >= 0)
        {
            unsigned __int64 slot = (unsigned int)activeIndex;
            HoldAreaEntry_140ffe510* entries = objectA->holdAreas;
            if (entries[slot].areaType == 2)
            {
                void* blackboard = aArgument1->newGroup->blackboard;
                if (CombatBlackboard_HasData(blackboard, CombatAreaInvalidatedAreaSetKey_f,
                                  &entries[slot].invalidatedHandle))
                {
                    CombatAreaHoldPosition_SetActiveArea(objectA, objectA->activeAreaIndex - 1);
                }
            }
        }
    }
}
}   // namespace f4m_140ffe510

// @f4 0x140ffe580
// CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition,void,CombatHoldPositionAreaInvalidatedEvent const &>::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>   combatdelegate.h:88
namespace f4m_140ffe590 {
struct Entry_140ffe590 {
    int kind;
    char pad[0xac];
    int id;
    int pad2;
};

struct Info_140ffe590 {
    int pad[2];
    int id;
    int kind;
};

struct Arr_140ffe590 {
    Entry_140ffe590* data;
    uint32_t cap;
    uint32_t size;
};

struct State_140ffe590 {
    char pad0[0x2c];
    char active;
    char pad1[0xbb];
    Arr_140ffe590 entries;
    char pad2[0xc];
    float threshold;
    int index;
};

extern const float DAT_142c4b1f4;
State_140ffe590* CombatPtr_GetObjectA(void* self) throw();
void CombatAreaHoldPosition_SetActiveArea(State_140ffe590* state, int index) throw();

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction(void* self, Info_140ffe590* info) {
    State_140ffe590* s = CombatPtr_GetObjectA(self);
    if (s->active) {
        int idx = s->index;
        if (idx >= 0) {
            Entry_140ffe590* data = s->entries.data;
            uint32_t i = idx;
            if (data[i].kind == info->kind && data[i].id == info->id) {
                if (data[i].kind != 1 || !(DAT_142c4b1f4 >= s->threshold))
                    CombatAreaHoldPosition_SetActiveArea(s, idx - 1);
            }
        }
    }
}
}   // namespace f4m_140ffe590

// @f4 0x140ffe980
// CombatBlackboard::Get<BSTSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultHashPolicy> >   combatblackboard.inl:73
namespace f4m_140ffe990 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint8_t padc[0x4];
    Entry* next;
};

extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t key, int seed);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);

struct LockGuard {
    void* lock;
    LockGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~LockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

class HashTable {
public:
    uint32_t unk0;
    uint32_t unk4;
    uint32_t unk8;
    uint32_t capacity;
    uint64_t unk10;
    Entry* sentinel;
    uint64_t unk20;
    Entry* table;

    bool Find(uint64_t key, Entry** out) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* tbl = table;
        Entry* found = 0;
        if (tbl) {
            Entry* e = tbl + (uint64_t)((capacity - 1) & hash);
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok) {
            *out = found;
        }
        return ok;
    }
};

class Owner {
public:
    uint64_t CombatBlackboard_Get(uint64_t key);

    HashTable table;
    uint64_t base;
    uint64_t unk38;
    uint64_t lock;
};

uint64_t Owner::CombatBlackboard_Get(uint64_t key)
{
    LockGuard guard((uint8_t*)this + 0x40);
    uint64_t result = 0;
    Entry* found = 0;
    if (table.Find(key, &found)) {
        uint32_t val = found->value;
        if (!(val & 0xf0000000)) {
            result = base + val;
        }
    }
    return result;
}
}   // namespace f4m_140ffe990

// @f4 0x140ffea40
// CombatBlackboard::GetData<BSTSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultHashPolicy> >   combatblackboard.inl:102
namespace f4m_140ffea50 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class TESObjectREFR;

// src: symbol map (BSUntypedPointerHandle<IndexBits, AgeBits>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle;

// src: symbol map (BSPointerHandle<T, Handle>)
template <class T, class Handle>
class BSPointerHandle;

// src: symbol map (BSTSet<Key, HashPolicy>)
template <class Key, template <class> class HashPolicy>
class BSTSet;

typedef BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> RefHandleSet;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // A value slot on a stack: the stack and the slot's offset.  src: reasoned name
    struct Handle
    {
        Handle(CombatBehaviorStack* apStack, uint32_t auiOffset) : pStack(apStack), uiOffset(auiOffset) {}
        // Address of the slot (0 without a stack).  src: reasoned name
        void* GetData() const
        {
            void* pdata = 0;
            if (pStack)
                pdata = pStack->GetData(uiOffset);
            return pdata;
        }

        CombatBehaviorStack* pStack;    // 00
        uint32_t uiOffset;              // 08
    };

    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    Handle Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const Handle handle(this, uiSize);
        uiSize = uinewSize;
        return handle;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T& GetData(const CombatBlackboardKey<T>& arKey);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x140ffea50
template <>
RefHandleSet& CombatBlackboard::GetData<RefHandleSet>(const CombatBlackboardKey<RefHandleSet>& arKey)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset = 0;
    if (!Map.m_table.GetAt(&arKey, uiOffset) || (uiOffset & 0xf0000000)) {
        const uint32_t uiSize = arKey.GetSize();
        const CombatBehaviorStack::Handle handle = !(uiOffset & 0xf0000000) ? Stack.Allocate(uiSize)
                                                                             : CombatBehaviorStack::Handle(&Stack, uiOffset & 0x0fffffff);
        uiOffset = handle.uiOffset;
        void* pdata = handle.GetData();
        memset(pdata, 0, uiSize);
        arKey.Construct(pdata);
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    RefHandleSet& rdata = *(RefHandleSet*)Stack.GetData(uiOffset);
    lock.Release();
    return rdata;
}
}   // namespace f4m_140ffea50

// @f4 0x140ffed00
// CombatBlackboard::HasData<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >   combatblackboard.inl:217
namespace f4m_140ffed10 {
// The holder owns a lock at +0x40 and a table of entries searched by key.
// src: reasoned from the lock and lookup helpers the holder calls.
struct EntryHolder {
    char pad00[0x40];
    BSSpinLock lock;  // +0x40
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void* CombatBlackboard_Get(EntryHolder* holder, const void* key);
bool BSTSetBase_GetIsElement(const void* entry, const void* key);
}

// Keeps the holder's lock held until the guarded lookup leaves its scope.
struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* value) : lock(value) { BSReadWriteLock_LockForRead(lock); }
    ~SpinLockGuard() {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

bool CombatBlackboard_HasData(EntryHolder* holder, const void* key, const void* value)
{
    SpinLockGuard guard(&holder->lock);
    const void* entry = CombatBlackboard_Get(holder, key);
    bool result;
    if (entry && BSTSetBase_GetIsElement(entry, value))
        result = true;
    else
        result = false;
    return result;
}
}   // namespace f4m_140ffed10

// @f4 0x140fffcb0
// BSTTuple<enum CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>::BSTTuple<enum CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>   bsttuple.h:35
namespace f4m_140fffcc0 {
void CombatAreaHoldPosition_Area_ctor(void* apThis, void* apOther);

char* BSTTuple_ctor(char* apThis, char* apOther)
{
	*reinterpret_cast<int*>(apThis) = *reinterpret_cast<int*>(apOther);
	CombatAreaHoldPosition_Area_ctor(apThis + 8, apOther + 8);
	return apThis;
}
}   // namespace f4m_140fffcc0

// @f4 0x140fffce0
// BSTTuple<enum CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>::BSTTuple<enum CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>   bsttuple.h:30
namespace f4m_140fffcf0 {
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};

void CombatAreaHoldPosition_Area_ctor(void* container, void* other);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* BSTTuple_ctor_2(RecordHead* self, const int* value, void* other)
{
    self->value = *value;
    CombatAreaHoldPosition_Area_ctor((unsigned char*)self + 8, other);
    return self;
}
}   // namespace f4m_140fffcf0

// @f4 0x140fffea0
// CombatAreaHoldPosition::Area::Area
namespace f4m_140fffeb0 {
struct AlignedPayload
{
    __m128 vectors[10];
};

struct VectorRecord
{
    AlignedPayload payload;
    const void* metadata;
    uint32_t flags;
};

VectorRecord* CombatAreaHoldPosition_Area_ctor(VectorRecord* destination, const VectorRecord* source)
{
    destination->payload = source->payload;
    destination->metadata = source->metadata;
    destination->flags = source->flags;
    return destination;
}
}   // namespace f4m_140fffeb0

// @f4 0x141000350
// BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_7ac1b1199dc419   bstset.h:155
namespace f4m_141000360 {
void lambda_7ac1b119_op_call(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTSetBase_SetForEachConstShimFunctor_op_call_3(char* arg0, char* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    out1 = value1;
    lambda_7ac1b119_op_call(value2, &out1);
}
}   // namespace f4m_141000360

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

// @f4 0x141000ab0
// BSTArray<BSTTuple<enum CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_141000ac0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

struct Functor_141000ac0 {
    void* vftable;
    void* m_o08;
};

struct Elem_141000ac0 {
    uint32_t m_o00;
    uint32_t m_o04;
    uint8_t m_o08[0xb0];
};

struct Array_141000ac0 {
    Elem_141000ac0* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[1];
};

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, Functor_141000ac0* a2, uint32_t a3, uint32_t a4);
extern void CombatAreaHoldPosition_Area_ctor(void* a1, const void* a2);

uint32_t BSTArray_Add(Array_141000ac0* a1, const Elem_141000ac0* a2) {
    Functor_141000ac0 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_o08 = a1;
    uint32_t idx = BSTArrayBase_AddUninitialized(a1->m_o10, &functor, a1->m_o08, 0xb8);
    functor.vftable = &DAT_142c496c8;
    Elem_141000ac0* dst = a1->m_o00 + idx;
    if (dst) {
        dst->m_o00 = a2->m_o00;
        CombatAreaHoldPosition_Area_ctor(dst->m_o08, a2->m_o08);
    }
    return idx;
}
}   // namespace f4m_141000ac0

// @f4 0x141000b30
// BSTArray<BSTTuple<enum CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141000b40 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 184);
}
}   // namespace f4m_141000b40

// @f4 0x141000c50
// BSTArray<BSTTuple<enum CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_141000c60 {
class CombatAreaHoldPosition
{
public:
    enum HOLD_AREA { };

    struct ReferenceHandle
    {
        unsigned int index;     // 0: no reference

        ReferenceHandle() : index(0) {}
    };

    struct ShapeData
    {
        unsigned short unk00;
        unsigned char shapeType;     // 0x02: 0xff when no shape is set
        unsigned char unk03;
        unsigned int unk04;
        uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
        uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;

        ShapeData() : shapeType(0xff) {}
    };

    class Area
    {
    public:
        ShapeData shape;                 // 0x00
        void* space;                     // 0xa0: the space the reference is in
        ReferenceHandle reference;       // 0xa8

        Area() : space(nullptr) {}
    };
};

template<class First, class Second> struct BSTTuple
{
    First first;
    Second second;

    BSTTuple() {}
};

typedef BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> HoldAreaEntry;

struct HoldAreaArrayData
{
    HoldAreaEntry* items;     // 0x00
};

// Builds new entries in place; called by BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>>::SetSize when the array grows.
void BSTArray_ConstructDefaultItems(HoldAreaArrayData* areas, unsigned int first, unsigned int count)
{
    HoldAreaEntry* entry = areas->items + first;
    for (unsigned int i = 0; i < count; ++i, ++entry)
        new (entry) HoldAreaEntry();
}
}   // namespace f4m_141000c60

// @f4 0x141001070
// CombatMathUtilities::GetShapeLocation   combatmathutilities.h:460
namespace f4m_141001080 {
extern "C" void* CombatMathUtilities_pShapeDataArray;
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

struct Cls_141001080 {
    uint8_t unk00[2];
    uint8_t unk02;
};

extern "C" bool CombatMathUtilities_GetShapeLocation(Cls_141001080* self, float* out)
{
    uint8_t idx = self->unk02;
    if (idx < 0xFF) {
        uint64_t offset = static_cast<uint64_t>(idx) << 6;
        void (*fn)(Cls_141001080*, float*) = *reinterpret_cast<void (**)(Cls_141001080*, float*)>(
            reinterpret_cast<uint8_t*>(CombatMathUtilities_pShapeDataArray) + offset + 8);
        fn(self, out);
    } else {
        out[0] = NiPoint3_ZERO;
        out[1] = DAT_145c08da4;
        out[2] = DAT_145c08da8;
    }
    return self->unk02 < 0xFF;
}
}   // namespace f4m_141001080

// @f4 0x1410012a0
// BSTArray<BSTTuple<enum CombatAreaHoldPosition::HOLD_AREA,CombatAreaHoldPosition::Area>,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1410012b0 {
namespace CombatAreaHoldPosition
{
    enum HOLD_AREA
    {
        HOLD_AREA_NONE = 0
    };

    struct Area
    {
        unsigned char m_padding[0xb4];
    };
}

template <typename A, typename B>
struct BSTTuple
{
    A m_first;
    B m_second;
};

extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount,
                              uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
extern "C" void BSTArray_ConstructDefaultItems(void* array, uint32_t start, uint32_t count);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    bool CommitSize(uint32_t count, bool succeeded)
    {
        if (succeeded)
            size = count;
        return succeeded;
    }
};

// src: PC_PDB_2019 0x1410012b0
template <>
bool BSTArray<BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area>,
              BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    typedef BSTTuple<CombatAreaHoldPosition::HOLD_AREA, CombatAreaHoldPosition::Area> T;
    bool success = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else
    {
        const uint32_t oldSize = size;
        if (aiNewSize == oldSize)
        {
            success = true;
        }
        else
        {
            if (aiNewSize > capacity)
            {
                if (capacity == 0)
                    success = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
                else
                    success = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, sizeof(T));
                if (success)
                {
                    const uint32_t reloadSize = size;
                    BSTArray_ConstructDefaultItems(this, reloadSize, aiNewSize - reloadSize);
                }
            }
            else if (aiNewSize >= oldSize)
            {
                BSTArray_ConstructDefaultItems(this, oldSize, aiNewSize - oldSize);
            }
        }
    }
    return CommitSize(aiNewSize, success);
}
}   // namespace f4m_1410012b0

// @f4 0x142ab7880
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab7890 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab7890

// @f4 0x142ab78b0
// `dynamic initializer for 'CombatEventT<CombatAreaChangedEvent>::uiEventID''   combatevent.inl:23
namespace f4m_142ab78c0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t CombatEventT_uiEventID_4;

extern "C" uint32_t init_uiEventID_2()
{
    uint32_t value = DAT_145a594e0;
    CombatEventT_uiEventID_4 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142ab78c0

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

// @f4 0x142ab7a20
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab7a30 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab7a30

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

// @f4 0x142ab7b20
// `anonymous namespace'::`dynamic initializer for 'usCombatAreaShapeIDConst''   combatarea.cpp:74
namespace f4m_142ab7b30 {
extern unsigned short usCombatAreaShapeIDConst_f;
unsigned short CombatObjectBase_GenerateClassType(const char*);

void init_usCombatAreaShapeIDConst()
{
    usCombatAreaShapeIDConst_f = CombatObjectBase_GenerateClassType("Combat Area Shape");
}
}   // namespace f4m_142ab7b30

// @f4 0x142ab7b40
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab7b50 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad7374;
extern float DAT_145ad7378;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad7374 = fBS2HkScaleSC_f;
	DAT_145ad7378 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab7b50

// @f4 0x142ab7b70
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab7b80 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad7364;
extern float DAT_145ad7368;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad7364 = fHk2BSScaleSC;
	DAT_145ad7368 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab7b80

// @f4 0x142be9ef0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be9f00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be9f00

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
