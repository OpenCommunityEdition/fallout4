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
