#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"


// 1.10.163: 0x14060d7d4
namespace f4m_14060d7d4 {
struct TESRacePrimaryBase_14060d7d4 {
    virtual ~TESRacePrimaryBase_14060d7d4();
    char pad[0x18];
};

struct TESRaceSecondaryBase_14060d7d4 {
    virtual ~TESRaceSecondaryBase_14060d7d4();
};

class TESRace : public TESRacePrimaryBase_14060d7d4, public TESRaceSecondaryBase_14060d7d4 {
public:
    // src: RTTI 0x14060d7d4
    virtual ~TESRace();
};


template <class T>
void InstantiateVtable_14060d7d4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14060d7d4<TESRace>();
}   // namespace f4m_14060d7d4

// 1.10.163: 0x14060d7e0
namespace f4m_14060d7e0 {
// src: RTTI, TESRace base classes in vtable order
class TESFullName : public BaseFormComponent
{
public:
    BSFixedString fullName;
};

class TESDescription : public BaseFormComponent
{
};

// src: reasoned layout of the components preceding TESDescription
class RaceFormWithName : public TESForm
{
public:
    TESFullName name;
};

class TESRace : public RaceFormWithName, public TESDescription
{
public:
    virtual ~TESRace();
};

// src: RTTI, TESRace slot zero through TESDescription
TESRace::~TESRace()
{
}
}   // namespace f4m_14060d7e0

// 1.10.163: 0x14060d7ec
namespace f4m_14060d7ec {
struct TESRacePrimaryBase_14060d7ec {
    virtual ~TESRacePrimaryBase_14060d7ec();
    char pad[0x40];
};

struct TESRaceSecondaryBase_14060d7ec {
    virtual ~TESRaceSecondaryBase_14060d7ec();
};

class TESRace : public TESRacePrimaryBase_14060d7ec, public TESRaceSecondaryBase_14060d7ec {
public:
    // src: RTTI 0x14060d7ec
    virtual ~TESRace();
};

template <class T>
void InstantiateVtable_14060d7ec() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14060d7ec<TESRace>();
}   // namespace f4m_14060d7ec

// 1.10.163: 0x14060d7f8
namespace f4m_14060d7f8 {
struct TESRacePrimaryBase_14060d7f8 {
    virtual ~TESRacePrimaryBase_14060d7f8();
    char pad[0x50];
};

struct TESRaceSecondaryBase_14060d7f8 {
    virtual ~TESRaceSecondaryBase_14060d7f8();
};

class TESRace : public TESRacePrimaryBase_14060d7f8, public TESRaceSecondaryBase_14060d7f8 {
public:
    // src: RTTI 0x14060d7f8
    virtual ~TESRace();
};


template <class T>
void InstantiateVtable_14060d7f8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14060d7f8<TESRace>();
}   // namespace f4m_14060d7f8

// 1.10.163: 0x14060d804
namespace f4m_14060d804 {
struct TESRacePrimaryBase_14060d804 {
    virtual ~TESRacePrimaryBase_14060d804();
    char pad[0x60];
};

struct TESRaceSecondaryBase_14060d804 {
    virtual ~TESRaceSecondaryBase_14060d804();
};

class TESRace : public TESRacePrimaryBase_14060d804, public TESRaceSecondaryBase_14060d804 {
public:
    // src: RTTI 0x14060d804
    virtual ~TESRace();
};


template <class T>
void InstantiateVtable_14060d804() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14060d804<TESRace>();
}   // namespace f4m_14060d804

// 1.10.163: 0x14060d810
namespace f4m_14060d810 {
struct TESRacePrimaryBase_14060d810 {
    virtual ~TESRacePrimaryBase_14060d810();
    char pad[0x70];
};

struct TESRaceSecondaryBase_14060d810 {
    virtual ~TESRaceSecondaryBase_14060d810();
};

class TESRace : public TESRacePrimaryBase_14060d810, public TESRaceSecondaryBase_14060d810 {
public:
    // src: RTTI 0x14060d810
    virtual ~TESRace();
};


template <class T>
void InstantiateVtable_14060d810() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14060d810<TESRace>();
}   // namespace f4m_14060d810
