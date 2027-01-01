#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140d48500
// MovementControllerSetDescriptions::~MovementControllerSetDescriptions
namespace f4m_140d48510 {
void BSTArray_dtor(void* storage);
void BSTArray_dtor_2(void* storage);
void BSTArray_dtor_3(void* storage);
void BSTArray_dtor_4(void* storage);

struct StorageRegistry;
extern StorageRegistry* DAT_145aa4728;
extern void* DAT_145ac6110;
extern void* DAT_145ac6118;
extern void* DAT_145ac6120;
extern void* DAT_145ac6128;
extern void* DAT_145ac6130;
extern void* DAT_145ac6138;
extern void* DAT_145ac6140;
extern void* DAT_145ac6148;
extern void* DAT_145ac6150;
extern void* DAT_145ac6158;
extern void* DAT_145ac6160;
extern void* DAT_145ac6168;
extern void* DAT_145ac6170;
extern void* DAT_145ac6178;
extern void* DAT_145ac6180;
extern void* DAT_145ac6188;
extern void* DAT_145ac6190;
extern void* DAT_145ac6198;
extern void* DAT_145ac61a0;
extern void* DAT_145ac61a8;
extern void* DAT_145ac61b0;
extern void* DAT_145ac61b8;
extern void* DAT_145ac61c0;
extern void* DAT_145ac61c8;

struct SmallStoragePair {
    uint8_t first[0x50];
    uint8_t second[0x110];

    void Clear(void*& active) {
        active = 0;
        BSTArray_dtor_3(second);
        BSTArray_dtor_4(first);
    }
};

template<size_t TailSize>
struct LargeStoragePair {
    uint8_t first[0x110];
    uint8_t second[TailSize];

    void Clear(void*& active) {
        active = 0;
        BSTArray_dtor_2(second);
        BSTArray_dtor(first);
    }
};

struct StorageRegistry {
    uint8_t unknown00[8];
    SmallStoragePair small[4];
    LargeStoragePair<0x538> group4;
    LargeStoragePair<0x510> group5;
    LargeStoragePair<0x530> group6;
    LargeStoragePair<0x530> group7;
    LargeStoragePair<0x528> group8;
    LargeStoragePair<0x518> group9;
    LargeStoragePair<0x510> group10;
    LargeStoragePair<0x510> group11;
    LargeStoragePair<0x520> group12;
    LargeStoragePair<0x518> group13;
    LargeStoragePair<0x518> group14;
    LargeStoragePair<0x538> group15;
    LargeStoragePair<0x538> group16;
    LargeStoragePair<0x518> group17;
    LargeStoragePair<0x518> group18;
    LargeStoragePair<0x510> group19;
    LargeStoragePair<0x510> group20;
    LargeStoragePair<0x410> group21;
    LargeStoragePair<0x410> group22;
    LargeStoragePair<0x410> group23;
};

// src: clears the active storage pointers and releases both containers of each group in reverse order.
void ReleaseStorageGroups(StorageRegistry* registry) {
    registry->group23.Clear(DAT_145ac61c8);
    registry->group22.Clear(DAT_145ac61c0);
    registry->group21.Clear(DAT_145ac61b8);
    registry->group20.Clear(DAT_145ac61b0);
    registry->group19.Clear(DAT_145ac61a8);
    registry->group18.Clear(DAT_145ac61a0);
    registry->group17.Clear(DAT_145ac6198);
    registry->group16.Clear(DAT_145ac6190);
    registry->group15.Clear(DAT_145ac6188);
    registry->group14.Clear(DAT_145ac6180);
    registry->group13.Clear(DAT_145ac6178);
    registry->group12.Clear(DAT_145ac6170);
    registry->group11.Clear(DAT_145ac6168);
    registry->group10.Clear(DAT_145ac6160);
    registry->group9.Clear(DAT_145ac6158);
    registry->group8.Clear(DAT_145ac6150);
    registry->group7.Clear(DAT_145ac6148);
    registry->group6.Clear(DAT_145ac6140);
    registry->group5.Clear(DAT_145ac6138);
    registry->group4.Clear(DAT_145ac6130);
    registry->small[3].Clear(DAT_145ac6128);
    registry->small[2].Clear(DAT_145ac6120);
    registry->small[1].Clear(DAT_145ac6118);
    registry->small[0].Clear(DAT_145ac6110);
    DAT_145aa4728 = 0;
}
}   // namespace f4m_140d48510

// @f4 0x140d488c0
// SubtitleManager::~SubtitleManager
namespace f4m_140d488d0 {
struct Object;

struct Member8_Object
{
	char data[0x20];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member28_Object k28;
};

extern unsigned __int64 DAT_1458d0ae0;
unsigned __int64 BSTValueEventSource_dtor(void*);
unsigned __int64 BSTArray_dtor_5(void*);

void SubtitleManager_dtor(Object* apThis)
{
	unsigned __int64 r0 = BSTValueEventSource_dtor(&apThis->k28);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = BSTArray_dtor_5(&apThis->k8);
	unsigned __int64 v1 = r1;
	DAT_1458d0ae0 = 0;
}
}   // namespace f4m_140d488d0
