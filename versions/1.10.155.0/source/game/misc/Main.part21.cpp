#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <time.h>
#include <windows.h>
#include "Setting.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140d496d0
// BGSGrassManager::`scalar deleting destructor'
namespace f4m_140d496e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSGrassManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSGrassManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSGrassManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d496e0

// @f4 0x140d49be0
// BackgroundScreenModel::`scalar deleting destructor'
namespace f4m_140d49bf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BackgroundScreenModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BackgroundScreenModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BackgroundScreenModel_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140d49bf0

// @f4 0x140d4d4d0
// BSTSingletonSDM<BGSDecalManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d4e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4660;
extern SingletonSource DAT_145aa8960;
Singleton* BGSDecalManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_10()
{
    if (!DAT_1458d4660)
        DAT_1458d4660 = BGSDecalManager_ctor(&DAT_145aa8960);
}
}   // namespace f4m_140d4d4e0

// @f4 0x140d4d560
// BSTSingletonSDM<BGSGrassManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d570 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0a98;
extern SingletonSource DAT_145ab30e0;
Singleton* BGSGrassManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_13()
{
    if (!DAT_1458d0a98)
        DAT_1458d0a98 = BGSGrassManager_ctor(&DAT_145ab30e0);
}
}   // namespace f4m_140d4d570

// @f4 0x140d4d840
// BSTSingletonSDM<BackgroundScreenModel,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d850 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5f890;
extern SingletonSource DAT_145abc110;
Singleton* BackgroundScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_28()
{
    if (!DAT_145a5f890)
        DAT_145a5f890 = BackgroundScreenModel_ctor(&DAT_145abc110);
}
}   // namespace f4m_140d4d850

// @f4 0x140d4d9c0
// BSTSingletonSDM<FlatScreenModel,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d9d0 {
extern unsigned char DAT_145abc140[];
extern void* DAT_145a600f0;
void* FlatScreenModel_ctor(void*);

void BSTSingletonSDM_InitSDM_35()
{
    if (DAT_145a600f0 == 0)
    {
        DAT_145a600f0 = FlatScreenModel_ctor(DAT_145abc140);
    }
}
}   // namespace f4m_140d4d9d0

// @f4 0x140d4da50
// BSTSingletonSDM<HUDScreenModel,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4da60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a60168;
extern SingletonSource DAT_145abc260;
Singleton* HUDScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_38()
{
    if (!DAT_145a60168)
        DAT_145a60168 = HUDScreenModel_ctor(&DAT_145abc260);
}
}   // namespace f4m_140d4da60

// @f4 0x140d4e160
// BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager,BSTSingletonSDMOpStaticBuffer<BGSDecalManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e170 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4660;
extern SingletonSource DAT_145aa8960;
Singleton* BGSDecalManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_11()
{
    if (!DAT_1458d4660)
        DAT_1458d4660 = BGSDecalManager_ctor(&DAT_145aa8960);
}
}   // namespace f4m_140d4e170

// @f4 0x140d4e1f0
// BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager,BSTSingletonSDMOpStaticBuffer<BGSGrassManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e200 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0a98;
extern SingletonSource DAT_145ab30e0;
Singleton* BGSGrassManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_14()
{
    if (!DAT_1458d0a98)
        DAT_1458d0a98 = BGSGrassManager_ctor(&DAT_145ab30e0);
}
}   // namespace f4m_140d4e200

// @f4 0x140d4e4d0
// BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel,BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e4e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5f890;
extern SingletonSource DAT_145abc110;
Singleton* BackgroundScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_29()
{
    if (!DAT_145a5f890)
        DAT_145a5f890 = BackgroundScreenModel_ctor(&DAT_145abc110);
}
}   // namespace f4m_140d4e4e0

// @f4 0x140d4e650
// BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel,BSTSingletonSDMOpStaticBuffer<FlatScreenModel> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e660 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a600f0;
extern SingletonSource DAT_145abc140;
Singleton* FlatScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_36()
{
    if (!DAT_145a600f0)
        DAT_145a600f0 = FlatScreenModel_ctor(&DAT_145abc140);
}
}   // namespace f4m_140d4e660

// @f4 0x140d4e6e0
// BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel,BSTSingletonSDMOpStaticBuffer<HUDScreenModel> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e6f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a60168;
extern SingletonSource DAT_145abc260;
Singleton* HUDScreenModel_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_39()
{
    if (!DAT_145a60168)
        DAT_145a60168 = HUDScreenModel_ctor(&DAT_145abc260);
}
}   // namespace f4m_140d4e6f0

// @f4 0x140d4eeb0
// BSTSingletonSDM<BGSDecalManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4eec0 {
extern void* DAT_1458d4660;
void BGSDecalManager_dtor(void*);

void BSTSingletonSDM_KillSDM_5()
{
    if (DAT_1458d4660 != 0)
    {
        BGSDecalManager_dtor(DAT_1458d4660);
        DAT_1458d4660 = 0;
    }
}
}   // namespace f4m_140d4eec0

// @f4 0x140d4ef40
// BSTSingletonSDM<BGSGrassManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4ef50 {
extern void* DAT_1458d0a98;
void BGSGrassManager_dtor(void*);

void BSTSingletonSDM_KillSDM_7()
{
    if (DAT_1458d0a98 != 0)
    {
        BGSGrassManager_dtor(DAT_1458d0a98);
        DAT_1458d0a98 = 0;
    }
}
}   // namespace f4m_140d4ef50

// @f4 0x140d4f2b0
// BSTSingletonSDM<BackgroundScreenModel,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f2c0 {
extern void* DAT_145a5f890;
void BackgroundScreenModel_dtor(void*);

void BSTSingletonSDM_KillSDM_19()
{
    if (DAT_145a5f890 != 0)
    {
        BackgroundScreenModel_dtor(DAT_145a5f890);
        DAT_145a5f890 = 0;
    }
}
}   // namespace f4m_140d4f2c0

// @f4 0x140d4f460
// BSTSingletonSDM<FlatScreenModel,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f470 {
// FlatScreenModel: the singleton object (destroyed through its virtual destructor).
class FlatScreenModel {
public:
    virtual ~FlatScreenModel();
};

extern FlatScreenModel* g_145a600f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<FlatScreenModel,BSTSingletonSDMOpStaticBuffer>
struct FlatScreenModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FlatScreenModelSDM::KillSDM()
{
    if (g_145a600f0) {
        g_145a600f0->~FlatScreenModel();
        g_145a600f0 = nullptr;
    }
}
}   // namespace f4m_140d4f470

// @f4 0x140d4f4f0
// BSTSingletonSDM<HUDScreenModel,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4f500 {
// HUDScreenModel: the singleton object (destroyed through its virtual destructor).
class HUDScreenModel {
public:
    virtual ~HUDScreenModel();
};

extern HUDScreenModel* g_145a60168;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<HUDScreenModel,BSTSingletonSDMOpStaticBuffer>
struct HUDScreenModelSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HUDScreenModelSDM::KillSDM()
{
    if (g_145a60168) {
        g_145a60168->~HUDScreenModel();
        g_145a60168 = nullptr;
    }
}
}   // namespace f4m_140d4f500

// @f4 0x140d4fc10
// BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager,BSTSingletonSDMOpStaticBuffer<BGSDecalManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fc20 {
extern void* DAT_1458d4660;
void BGSDecalManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_5()
{
    if (DAT_1458d4660 != 0)
    {
        BGSDecalManager_dtor(DAT_1458d4660);
        DAT_1458d4660 = 0;
    }
}
}   // namespace f4m_140d4fc20

// @f4 0x140d4fca0
// BSTSingletonSDMBase<BSTSDMTraits<BGSGrassManager,BSTSingletonSDMOpStaticBuffer<BGSGrassManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fcb0 {
extern void* DAT_1458d0a98;
void BGSGrassManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_7()
{
    if (DAT_1458d0a98 != 0)
    {
        BGSGrassManager_dtor(DAT_1458d0a98);
        DAT_1458d0a98 = 0;
    }
}
}   // namespace f4m_140d4fcb0

// @f4 0x140d50010
// BSTSingletonSDMBase<BSTSDMTraits<BackgroundScreenModel,BSTSingletonSDMOpStaticBuffer<BackgroundScreenModel> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50020 {
extern void* DAT_145a5f890;
void BackgroundScreenModel_dtor(void*);

void BSTSingletonSDMBase_KillSDM_19()
{
    if (DAT_145a5f890 != 0)
    {
        BackgroundScreenModel_dtor(DAT_145a5f890);
        DAT_145a5f890 = 0;
    }
}
}   // namespace f4m_140d50020

// @f4 0x140d501c0
// BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel,BSTSingletonSDMOpStaticBuffer<FlatScreenModel> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d501d0 {
// FlatScreenModel: the singleton object (destroyed through its virtual destructor).
class FlatScreenModel {
public:
    virtual ~FlatScreenModel();
};

extern FlatScreenModel* g_145a600f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<FlatScreenModel,BSTSingletonSDMOpStaticBuffer<FlatScreenModel>>>
struct FlatScreenModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void FlatScreenModelSDMBase::KillSDM()
{
    if (g_145a600f0) {
        g_145a600f0->~FlatScreenModel();
        g_145a600f0 = nullptr;
    }
}
}   // namespace f4m_140d501d0

// @f4 0x140d50250
// BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel,BSTSingletonSDMOpStaticBuffer<HUDScreenModel> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d50260 {
// HUDScreenModel: the singleton object (destroyed through its virtual destructor).
class HUDScreenModel {
public:
    virtual ~HUDScreenModel();
};

extern HUDScreenModel* g_145a60168;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<HUDScreenModel,BSTSingletonSDMOpStaticBuffer<HUDScreenModel>>>
struct HUDScreenModelSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HUDScreenModelSDMBase::KillSDM()
{
    if (g_145a60168) {
        g_145a60168->~HUDScreenModel();
        g_145a60168 = nullptr;
    }
}
}   // namespace f4m_140d50260
