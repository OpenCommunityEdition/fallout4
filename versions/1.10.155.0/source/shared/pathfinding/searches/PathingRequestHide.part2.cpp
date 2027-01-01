#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1407965c0
// PathingRequestHide::PathingRequestHide   pathingrequesthide.cpp:25
namespace f4m_1407965d0 {
extern const void* const DAT_142d00ea8[];

struct RequestPart_1407965d0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
};

struct HideRequestState_1407965d0
{
    const void* const* vtable;       
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
    uint64_t unk48;                  
    uint64_t unk50;                  
    uint64_t unk58;                  
    uint64_t unk60;                  
    uint64_t unk68;                  
    uint64_t unk70;                  
    uint64_t unk78;                  
    uint16_t unk80;                  
    uint8_t flags;                   
    uint8_t unk83;                   
    uint64_t unk88;                  
    uint64_t unk90;                  
    uint64_t unk98;                  
    uint64_t unkA0;                  
    uint64_t unkA8;                  
    uint64_t unkB0;                  
    uint64_t unkB8;                  
    uint64_t unkC0;                  
    uint64_t unkC8;                  
    uint64_t unkD0;                  
    uint64_t unkD8;                  
    uint64_t unkE0;                  
    uint64_t unkE8;                  
    uint64_t unkF0;                  
    uint64_t unkF8;                  
    uint64_t unk100;                 
    uint64_t unk108;                 
    uint64_t unk110;                 
    uint64_t unk118;                 
    uint64_t unk120;                 
    uint64_t unk128;                 
    uint64_t unk130;                 
    uint64_t unk138;                 
    RequestPart_1407965d0 part;      
    uint32_t value;                  
};

void PathingRequest_ctor(HideRequestState_1407965d0* object);
void BSPathingLocation_ctor(RequestPart_1407965d0* part);

HideRequestState_1407965d0* PathingRequestHide_ctor(HideRequestState_1407965d0* object)
{
    PathingRequest_ctor(object);
    object->vtable = DAT_142d00ea8;
    BSPathingLocation_ctor(&object->part);
    uint32_t* valueSlot = &object->value;
    *valueSlot = 0x43000000;
    object->flags |= 2;
    return object;
}
}   // namespace f4m_1407965d0

// @f4 0x140796610
// PathingRequestHide::PathingRequestHide   pathingrequesthide.cpp:34
namespace f4m_140796620 {
// Stand-in for the PathingRequest base copy constructor (PathingRequest_ctor_2).
class PathingRequestBase_FUN_14077b5c0
{
public:
    PathingRequestBase_FUN_14077b5c0(const PathingRequestBase_FUN_14077b5c0& other) throw();
    virtual void Dummy0();

    char pad08[0x82 - 8];
    uint8_t flags;                  // 0x82
    char pad83[0x140 - 0x83];
};

struct PathingLocation_FUN_142488da0
{
    PathingLocation_FUN_142488da0() throw();
    char data[0x30];
};

void BSPathingLocation_op_assign(PathingLocation_FUN_142488da0* dst, const PathingLocation_FUN_142488da0& src) throw();

class PathingRequestHide : public PathingRequestBase_FUN_14077b5c0
{
public:
    PathingRequestHide(const PathingRequestHide& other);
    virtual void Dummy1();

    PathingLocation_FUN_142488da0 location;     // 0x140
    uint32_t extra;                             // 0x170
};

PathingRequestHide::PathingRequestHide(const PathingRequestHide& other)
    : PathingRequestBase_FUN_14077b5c0(other)
{
    BSPathingLocation_op_assign(&location, other.location);
    uint32_t* p = &extra;
    *p = other.extra;
    flags |= 2;
}
}   // namespace f4m_140796620

// @f4 0x140796680
// PathingRequestHide::operator=   pathingrequesthide.cpp:43
namespace f4m_140796690 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestHide_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140796690

// @f4 0x1407966b0
// PathingRequestHide::CopyTo   pathingrequesthide.cpp:53
namespace f4m_1407966c0 {
struct Object;
struct Arg1;

struct Member140_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	unsigned int u170;
};

struct Member140_Arg1
{
	char data[0x30];
};

struct Arg1
{
	char pad00[0x140];
	Member140_Arg1 k140;
	unsigned int u170;
};

void BSPathingRequest_CopyTo();
void BSPathingLocation_op_assign(void*, void*);

void PathingRequestHide_CopyTo(Object* apThis, Arg1* apArg1)
{
	BSPathingRequest_CopyTo();
	BSPathingLocation_op_assign(&apArg1->k140, &apThis->k140);
	unsigned int v0 = apThis->u170;
	apArg1->u170 = v0;
}
}   // namespace f4m_1407966c0

// @f4 0x140796700
// PathingRequestHide::GetType   pathingrequesthide.cpp:64
namespace f4m_140796710 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestHide_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestHide", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140796710

// @f4 0x140796740
// PathingRequestHide::GetClassType   pathingrequesthide.cpp:71
namespace f4m_140796750 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestHide_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestHide", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140796750

// @f4 0x140796780
// PathingRequestHide::Write   pathingrequesthide.cpp:82
namespace f4m_140796790 {
struct Object;
class Arg1;

struct Member140_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	float f170;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
};

void PathingRequest_Write();
void BSPathingLocation_Write(void*, Arg1*);

void PathingRequestHide_Write(Object* apThis, Arg1* apArg1)
{
	PathingRequest_Write();
	BSPathingLocation_Write(&apThis->k140, apArg1);
	apArg1->V1(apThis->f170);
}
}   // namespace f4m_140796790

// @f4 0x1407967d0
// PathingRequestHide::Read   pathingrequesthide.cpp:95
namespace f4m_1407967e0 {
struct Object;
class Arg1;

struct Member140_Object
{
	char data[0x30];
};

struct Member170_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	Member170_Object k170;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(void*);
};

void PathingRequest_Read();
void BSPathingLocation_Read(void*, Arg1*);

void PathingRequestHide_Read(Object* apThis, Arg1* apArg1)
{
	PathingRequest_Read();
	BSPathingLocation_Read(&apThis->k140, apArg1);
	apArg1->V1(&apThis->k170);
}
}   // namespace f4m_1407967e0

// @f4 0x140796b30
// PathingRequestHide::`scalar deleting destructor'
namespace f4m_140796b40 {
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* PathingRequestHide_scalar_deleting_destructor(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingLocation_dtor(p + 0x140);
    PathingRequest_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140796b40

// @f4 0x140796ba0
// BSTDerivedCreator<PathingRequestHide,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140796bb0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

struct BSPathingLocation {
    float location[3];
    const void* navMesh;
    void* cell;
    void* worldSpace;
    unsigned short triangle;
    unsigned char flags, state;
    void SetUnused() { flags |= 2; }
};

class __declspec(novtable) BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    unsigned refCount;
    BSPathingLocation origin;
    unsigned char originParameters[0x18];
    BSPathingLocation destination;
    unsigned char requestParameters[0xb8];
};

class PathingRequest;
extern void PathingRequest_ctor(PathingRequest*) throw();
extern void BSPathingLocation_ctor(BSPathingLocation*) throw();

class __declspec(novtable) PathingRequest : public BSPathingRequest {
public:
    PathingRequest() { PathingRequest_ctor(this); }
};

class PathingRequestHide : public PathingRequest {
    BSPathingLocation ThreatLocation;
    float fMinHideDistance;
public:
    PathingRequestHide() {
        BSPathingLocation_ctor(&ThreatLocation);
        fMinHideDistance = 128.0f;
        destination.SetUnused();
    }
    virtual ~PathingRequestHide();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x140796bb0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template BSPathingRequest* BSTDerivedCreator<PathingRequestHide, BSPathingRequest>::Create() const;
}   // namespace f4m_140796bb0

// @f4 0x142a66450
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestHide''   pathingrequesthide.cpp:19
namespace f4m_142a66460 {
extern int icrc;
extern unsigned char DAT_145a075d0[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestHide();

void init_autoRegisterPathingRequestHide()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestHide", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a075d0, icrc);
    atexit_f(destroy_autoRegisterPathingRequestHide);
}
}   // namespace f4m_142a66460

// @f4 0x142bbe580
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestHide''
namespace f4m_142bbe590 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a075d0;

void destroy_autoRegisterPathingRequestHide()
{
    DAT_145a075d0 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe590
