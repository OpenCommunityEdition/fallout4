#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140f9a680
// AutoRegisterCreator<BGShkMatFadeController,BSTCreateFactoryManager<BSFixedString,BShkNonTransformController,32> >::AutoRegisterCreator<BGShkMatFadeController,BSTCreateFactoryManager<BSFixedString,BShk   bstcreatefactory.h:124
namespace f4m_140f9a690 {
class BGShkMatFadeController;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BShkNonTransformController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<BShkNonTransformController>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > > : public BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<BShkNonTransformController>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > >(key)
{
}
}   // namespace f4m_140f9a690

// @f4 0x140f9a6d0
// AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController,BShkNonTransformController>,BSTCreateFactoryManager<BSFixedString,BShkNonTransformController,32> >::AutoRegisterFactory<BSTDerivedCreator<B   bstfactory.h:205
namespace f4m_140f9a6e0 {
class BGShkMatFadeController;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BShkNonTransformController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<BShkNonTransformController>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BShkNonTransformController>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140f9a6e0

// @f4 0x140f9a7b0
// AutoRegisterCreator<BGShkMatFadeController,BSTCreateFactoryManager<BSFixedString,BShkNonTransformController,32> >::`scalar deleting destructor'
namespace f4m_140f9a7c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BGShkMatFadeController;

class BSFixedString;

class BShkNonTransformController;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBGShkMatFadeController@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
struct AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f9a7c0

// @f4 0x140f9a800
// AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController,BShkNonTransformController>,BSTCreateFactoryManager<BSFixedString,BShkNonTransformController,32> >::`scalar deleting destructor'
namespace f4m_140f9a810 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BGShkMatFadeController;

class BSFixedString;

class BShkNonTransformController;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f9a810

// @f4 0x140f9a850
// BSTDerivedCreator<BGShkMatFadeController,BShkNonTransformController>::`scalar deleting destructor'
namespace f4m_140f9a860 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BGShkMatFadeController;

class BShkNonTransformController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f9a860

// @f4 0x140f9a8a0
// BGShkMatFadeController::`scalar deleting destructor'
namespace f4m_140f9a8b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	NiRefObject* p10;
};
extern void* DAT_142ce9a18[];

Object* BGShkMatFadeController_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142ce9a18;
	if (NiRefObject* p10 = apThis->p10)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140f9a8b0

// @f4 0x140f9a910
// BSTDerivedCreator<BGShkMatFadeController,BShkNonTransformController>::Create   bstcreatefactory.h:110
namespace f4m_140f9a920 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: reasoned (stand-in layouts)
class BShkNonTransformController {
public:
    virtual ~BShkNonTransformController();
    uint32_t uiSource;
    void* spTarget;
    BShkNonTransformController() : uiSource(0), spTarget(0) {}
};

class BGShkMatFadeController : public BShkNonTransformController {
public:
    float fFade;
    BGShkMatFadeController() : fFade(3.402820018375656e+38f) {}
    virtual ~BGShkMatFadeController();
    static void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
};

template <class T, class B>
struct BSTDerivedCreator {
    virtual B* Create() const;
};

// src: PC_PDB_2019 0x140f9a920
template <class T, class B>
B* BSTDerivedCreator<T, B>::Create() const {
    return new T();
}

template BShkNonTransformController* BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>::Create() const;
}   // namespace f4m_140f9a920

// @f4 0x140f9a980
// BSTDerivedCreator<BGShkMatFadeController,BShkNonTransformController>::Destroy   bstcreatefactory.h:111
namespace f4m_140f9a990 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BGShkMatFadeController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVBShkNonTransformController@@)
class BShkNonTransformController {
public:
    virtual ~BShkNonTransformController() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>* creator, BShkNonTransformController* object)
{
    delete object;
}
}   // namespace f4m_140f9a990

// @f4 0x140f9a9a0
// BGShkMatFadeController::QAVObjectTarget   bgshkmatfadecontroller.cpp:92
namespace f4m_140f9a9b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BGShkMatFadeController_QAVObjectTarget(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140f9a9b0

// @f4 0x140f9a9b0
// BGShkMatFadeController::Reset   bgshkmatfadecontroller.cpp:89
namespace f4m_140f9a9c0 {
// BGShkMatFadeController_Reset: stores a constant dword at offset 0x18.
// src: reasoned â€” immediate dword store shape.
struct Self140f9a9c0 { void* f00; void* f08; void* f10; int value; };
void BGShkMatFadeController_Reset(Self140f9a9c0* self) { self->value = 0x7f7fffee; }
}   // namespace f4m_140f9a9c0

// @f4 0x142be7f50
// `dynamic atexit destructor for 'registerFadeController''
namespace f4m_142be7f60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ce9a90;
extern void* registerFadeController_f;

void destroy_registerFadeController()
{
    registerFadeController_f = &DAT_142ce9a90;
}
}   // namespace f4m_142be7f60
