#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"


// 1.10.163: 0x1411a5550
namespace f4m_1411a5550 {
// src: reasoned from the primary and secondary deleting destructor slots
struct PathingRequestCreator
{
    virtual void* FUN_1411a5a30(unsigned int flags) = 0;
};

struct PathingRequestRegistration
{
    virtual void* FUN_1411a5a30(unsigned int flags) = 0;
};

// src: RTTI AutoRegisterCombatPathingRequestGeneric
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

template <class GoalPolicy, class SearchPolicy, class Destination>
class AutoRegisterCombatPathingRequestGeneric : public PathingRequestCreator, public PathingRequestRegistration
{
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual void* FUN_1411a5a30(unsigned int flags);
};

template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
    CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>::AutoRegisterCombatPathingRequestGeneric();
}   // namespace f4m_1411a5550

// 1.10.163: 0x1411a555c
namespace f4m_1411a555c {
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a555c {
    virtual ~PrimaryBase_1411a555c();
    char pad[0x8];
};

struct SecondaryBase_1411a555c {
    virtual ~SecondaryBase_1411a555c();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a555c, public SecondaryBase_1411a555c {
public:
    // src: RTTI 0x1411a555c
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a555c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a555c<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a555c

// 1.10.163: 0x1411a5568
namespace f4m_1411a5568 {
// src: RTTI for the search request registration and its base classes.
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
class BSPathingRequest;
class CombatPathingRequestBuilder;

template <class Goal, class Search>
class CombatPathingRequestGeneric;

template <class Request, class Base, int Type>
class AutoRegisterSmartPtrDerivedPathingType {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();

private:
    // src: reasoned registration links from the primary base size.
    AutoRegisterSmartPtrDerivedPathingType* previous;
    AutoRegisterSmartPtrDerivedPathingType* next;
};

template <class Request, class Builder>
class AutoRegisterPathBuilderFactory {
public:
    virtual ~AutoRegisterPathBuilderFactory();
};

// src: RTTI AutoRegisterCombatPathingRequestGeneric, secondary deleting destructor.
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric
    : public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64>,
      public AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder> {
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric() {}
};

template class AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearch,
                                                       CombatPathingSearchPolicyStandard,
                                                       CombatPathDestinationNone>;
}   // namespace f4m_1411a5568

// 1.10.163: 0x1411a5574
namespace f4m_1411a5574 {
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a5574 {
    virtual ~PrimaryBase_1411a5574();
    char pad[0x18];
};

struct SecondaryBase_1411a5574 {
    virtual ~SecondaryBase_1411a5574();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a5574, public SecondaryBase_1411a5574 {
public:
    // src: RTTI 0x1411a5574
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a5574() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a5574<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a5574

// 1.10.163: 0x1411a5580
namespace f4m_1411a5580 {
// src: RTTI, combat pathing registration classes
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
class CombatPath;
class CombatCoveredPath;
template<class Path> class CombatSharedPathT;
template<class Goal, class Search> class CombatPathRequestGeneric;
template<class Path, class Request, class Destination> class CombatPathT;

template<class Object>
class AutoRegisterCombatObject
{
public:
    virtual Object* Create();
};

template<class Goal, class Search> class CombatPathingRequestGeneric;
class BSPathingRequest;
class CombatPathingRequestBuilder;

template<class Request, class Base, int Type>
class AutoRegisterSmartPtrDerivedPathingType
{
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();
};

template<class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    virtual Builder* Create();
};

template<class Goal, class Search, class Destination>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>,
    CombatPathRequestGeneric<Goal, Search>, Destination> >
{
public:
    virtual ~AutoRegisterCombatObject();
};

// src: RTTI, AutoRegisterCombatPathingRequestGeneric
template<class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric :
    public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64>,
    public AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder>,
    public AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<Goal, Search>, Destination> >,
    public AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<Goal, Search>, Destination> >,
    public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<Goal, Search>, Destination> >,
    public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<Goal, Search>, Destination> >
{
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearch,
    CombatPathingSearchPolicyStandard, CombatPathDestinationNone>::AutoRegisterCombatPathingRequestGeneric();
}   // namespace f4m_1411a5580

// 1.10.163: 0x1411a558c
namespace f4m_1411a558c {
// src: PC_PDB_2019 0x1411a5ab0
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

// src: reasoned from the secondary destructor and the size of the primary base
struct RegistrationBase
{
    virtual ~RegistrationBase();
};

struct RequestRegistration
{
    virtual ~RequestRegistration();
};

// src: RTTI 0x1411a558c
// The secondary base shares the complete object's deleting destructor.
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric : public RegistrationBase, public RequestRegistration
{
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric() {}
};

template class AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
    CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>;
}   // namespace f4m_1411a558c

// 1.10.163: 0x1411a5598
namespace f4m_1411a5598 {
// src: RTTI, registration bases of AutoRegisterCombatPathingRequestGeneric
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;
class BSPathingRequest;
class CombatPathingRequestBuilder;

template <class Goal, class Search>
class CombatPathingRequestGeneric;

template <class Request, class Base, int Capacity>
class AutoRegisterSmartPtrDerivedPathingType
{
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();
    AutoRegisterSmartPtrDerivedPathingType* next;  // src: reasoned registration link
};

template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    virtual ~AutoRegisterPathBuilderFactory();
};

template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric :
    public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64>,
    public AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder>
{
public:
    virtual ~AutoRegisterCombatPathingRequestGeneric() {}
};

// src: PC_PDB_2019 0x1411a5ab0
// The path builder factory shares its deleting destructor with the primary base.
template class AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
    CombatPathingSearchPolicyStandard, CombatPathDestinationLocation>;
}   // namespace f4m_1411a5598

// 1.10.163: 0x1411a55a4
namespace f4m_1411a55a4 {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase_1411a55a4 {
    virtual ~PrimaryBase_1411a55a4();
    char pad[0x10];
};

struct SecondaryBase_1411a55a4 {
    virtual ~SecondaryBase_1411a55a4();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a55a4, public SecondaryBase_1411a55a4 {
public:
    // src: RTTI 0x1411a55a4
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a55a4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a55a4<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace f4m_1411a55a4

// 1.10.163: 0x1411a55b0
namespace f4m_1411a55b0 {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase_1411a55b0 {
    virtual ~PrimaryBase_1411a55b0();
    char pad[0x18];
};

struct SecondaryBase_1411a55b0 {
    virtual ~SecondaryBase_1411a55b0();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a55b0, public SecondaryBase_1411a55b0 {
public:
    // src: RTTI 0x1411a55b0
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a55b0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a55b0<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace f4m_1411a55b0

// 1.10.163: 0x1411a55bc
namespace f4m_1411a55bc {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase_1411a55bc {
    virtual ~PrimaryBase_1411a55bc();
    char pad[0x20];
};

struct SecondaryBase_1411a55bc {
    virtual ~SecondaryBase_1411a55bc();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a55bc, public SecondaryBase_1411a55bc {
public:
    // src: RTTI 0x1411a55bc
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a55bc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a55bc<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace f4m_1411a55bc

// 1.10.163: 0x1411a55c8
namespace f4m_1411a55c8 {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a55c8 {
    virtual ~PrimaryBase_1411a55c8();
};

struct SecondaryBase_1411a55c8 {
    virtual ~SecondaryBase_1411a55c8();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a55c8, public SecondaryBase_1411a55c8 {
public:
    // src: RTTI 0x1411a55c8
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a55c8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a55c8<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a55c8

// 1.10.163: 0x1411a55d4
namespace f4m_1411a55d4 {
// src: RTTI, SearchWander registration and its pathing interfaces.
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
class BSPathingRequest;
class CombatPathingRequestBuilder;

template <class Goal, class Search>
class CombatPathingRequestGeneric;

template <class Request, class Base, int Type>
class AutoRegisterSmartPtrDerivedPathingType {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();

    // src: Inferred registration link from the secondary base position.
    AutoRegisterSmartPtrDerivedPathingType* next;
};

template <class Request, class Builder>
class AutoRegisterPathBuilderFactory {
public:
    virtual ~AutoRegisterPathBuilderFactory();
};

// src: RTTI, secondary deleting destructor for the SearchWander registration.
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric
    : public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64>,
      public AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder> {
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander,
                                                        CombatPathingSearchPolicyStandard,
                                                        CombatPathDestinationNone>::AutoRegisterCombatPathingRequestGeneric();
}   // namespace f4m_1411a55d4

// 1.10.163: 0x1411a55e0
namespace f4m_1411a55e0 {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a55e0 {
    virtual ~PrimaryBase_1411a55e0();
    char pad[0x10];
};

struct SecondaryBase_1411a55e0 {
    virtual ~SecondaryBase_1411a55e0();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a55e0, public SecondaryBase_1411a55e0 {
public:
    // src: RTTI 0x1411a55e0
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a55e0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a55e0<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a55e0

// 1.10.163: 0x1411a55ec
namespace f4m_1411a55ec {
// src: RTTI, registration classes and policy types
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;
class BSPathingRequest;
class CombatPathingRequestBuilder;
class CombatPath;
class CombatCoveredPath;
template <class Goal, class Search> class CombatPathingRequestGeneric;
template <class Goal, class Search> class CombatPathRequestGeneric;
template <class Path, class Request, class Destination> class CombatPathT;
template <class Path> class CombatSharedPathT;

template <class Request, class Base, int Capacity>
class AutoRegisterSmartPtrDerivedPathingType {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType();
};

template <class Request, class Builder>
class AutoRegisterPathBuilderFactory {
public:
    virtual ~AutoRegisterPathBuilderFactory();
};

template <class T>
class AutoRegisterCombatObject {
public:
    virtual ~AutoRegisterCombatObject();
};

// src: reasoned layout of the registrations preceding the shared path creator
template <class Goal, class Search, class Destination>
class PathingRegistrations :
    public AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<Goal, Search>, BSPathingRequest, 64> {
    AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<Goal, Search>, CombatPathingRequestBuilder> builder;
    AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<Goal, Search>, Destination> > path;
    AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<Goal, Search>, Destination> > coveredPath;
};

// src: RTTI, secondary virtual destructor of the shared path registration
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGeneric :
    public PathingRegistrations<Goal, Search, Destination>,
    public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<Goal, Search>, Destination> > {
public:
    AutoRegisterCombatPathingRequestGeneric() {}
    virtual ~AutoRegisterCombatPathingRequestGeneric() {}
};

// src: PC_PDB_2019 0x1411a55ec
// The suggested smart pointer name conflicts with the destructor slot identified by RTTI.
template class AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander,
    CombatPathingSearchPolicyStandard, CombatPathDestinationNone>;
}   // namespace f4m_1411a55ec

// 1.10.163: 0x1411a55f8
namespace f4m_1411a55f8 {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a55f8 {
    virtual ~PrimaryBase_1411a55f8();
    char pad[0x20];
};

struct SecondaryBase_1411a55f8 {
    virtual ~SecondaryBase_1411a55f8();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGeneric : public PrimaryBase_1411a55f8, public SecondaryBase_1411a55f8 {
public:
    // src: RTTI 0x1411a55f8
    virtual ~AutoRegisterCombatPathingRequestGeneric();
};

template <class T>
void InstantiateVtable_1411a55f8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a55f8<AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a55f8

// 1.10.163: 0x1411a5604
namespace f4m_1411a5604 {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase_1411a5604 {
    virtual ~PrimaryBase_1411a5604();
};

struct SecondaryBase_1411a5604 {
    virtual ~SecondaryBase_1411a5604();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase_1411a5604, public SecondaryBase_1411a5604 {
public:
    // src: RTTI 0x1411a5604
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable_1411a5604() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a5604<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace f4m_1411a5604

// 1.10.163: 0x1411a5610
namespace f4m_1411a5610 {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase_1411a5610 {
    virtual ~PrimaryBase_1411a5610();
    char pad[0x8];
};

struct SecondaryBase_1411a5610 {
    virtual ~SecondaryBase_1411a5610();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase_1411a5610, public SecondaryBase_1411a5610 {
public:
    // src: RTTI 0x1411a5610
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable_1411a5610() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a5610<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace f4m_1411a5610

// 1.10.163: 0x1411a561c
namespace f4m_1411a561c {
class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationLocation;

struct PrimaryBase_1411a561c {
    virtual ~PrimaryBase_1411a561c();
    char pad[0x10];
};

struct SecondaryBase_1411a561c {
    virtual ~SecondaryBase_1411a561c();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase_1411a561c, public SecondaryBase_1411a561c {
public:
    // src: RTTI 0x1411a561c
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable_1411a561c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a561c<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationLocation> >();
}   // namespace f4m_1411a561c

// 1.10.163: 0x1411a5628
namespace f4m_1411a5628 {
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a5628 {
    virtual ~PrimaryBase_1411a5628();
};

struct SecondaryBase_1411a5628 {
    virtual ~SecondaryBase_1411a5628();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase_1411a5628, public SecondaryBase_1411a5628 {
public:
    // src: RTTI 0x1411a5628
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable_1411a5628() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a5628<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a5628

// 1.10.163: 0x1411a5634
namespace f4m_1411a5634 {
// src: RTTI for the four registration bases and their path types
class CombatPath;
class CombatCoveredPath;
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

template <class Path> class CombatSharedPathT;
template <class Goal, class Search> class CombatPathRequestGeneric;
template <class Path, class Request, class Destination> class CombatPathT;

template <class T>
class AutoRegisterCombatObject
{
public:
    virtual ~AutoRegisterCombatObject();
};


// src: RTTI for the path and covered path registrations
template <class Request, class Destination>
class PathRegistrations : public AutoRegisterCombatObject<CombatPathT<CombatPath, Request, Destination> >
{
    AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, Request, Destination> > coveredPath;
};

// src: RTTI for the shared path registration base
template <class Goal, class Search, class Destination>
class AutoRegisterCombatPathingRequestGenericPath :
    public PathRegistrations<CombatPathRequestGeneric<Goal, Search>, Destination>,
    public AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>,
        CombatPathRequestGeneric<Goal, Search>, Destination> >
{
public:
    AutoRegisterCombatPathingRequestGenericPath() {}
    virtual ~AutoRegisterCombatPathingRequestGenericPath() {}

private:
    AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>,
        CombatPathRequestGeneric<Goal, Search>, Destination> > sharedCoveredPath;
};

// src: RTTI 0x1411a5634
template class AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearch,
    CombatPathingSearchPolicyStandard, CombatPathDestinationNone>;
}   // namespace f4m_1411a5634

// 1.10.163: 0x1411a5640
namespace f4m_1411a5640 {
class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a5640 {
    virtual ~PrimaryBase_1411a5640();
    char pad[0x10];
};

struct SecondaryBase_1411a5640 {
    virtual ~SecondaryBase_1411a5640();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase_1411a5640, public SecondaryBase_1411a5640 {
public:
    // src: RTTI 0x1411a5640
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable_1411a5640() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a5640<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a5640

// 1.10.163: 0x1411a564c
namespace f4m_1411a564c {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a564c {
    virtual ~PrimaryBase_1411a564c();
};

struct SecondaryBase_1411a564c {
    virtual ~SecondaryBase_1411a564c();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase_1411a564c, public SecondaryBase_1411a564c {
public:
    // src: RTTI 0x1411a564c
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable_1411a564c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a564c<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a564c

// 1.10.163: 0x1411a5658
namespace f4m_1411a5658 {
class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;
class CombatPathDestinationNone;

struct PrimaryBase_1411a5658 {
    virtual ~PrimaryBase_1411a5658();
    char pad[0x8];
};

struct SecondaryBase_1411a5658 {
    virtual ~SecondaryBase_1411a5658();
};

template <class T1, class T2, class T3>
class AutoRegisterCombatPathingRequestGenericPath : public PrimaryBase_1411a5658, public SecondaryBase_1411a5658 {
public:
    // src: RTTI 0x1411a5658
    virtual ~AutoRegisterCombatPathingRequestGenericPath();
};

template <class T>
void InstantiateVtable_1411a5658() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1411a5658<AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> >();
}   // namespace f4m_1411a5658
