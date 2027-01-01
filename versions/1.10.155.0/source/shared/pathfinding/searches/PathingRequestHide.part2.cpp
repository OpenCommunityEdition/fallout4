#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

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
