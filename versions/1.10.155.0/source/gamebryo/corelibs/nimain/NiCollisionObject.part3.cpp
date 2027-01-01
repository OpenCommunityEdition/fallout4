#include "f4_common.h"
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>

// @f4 0x142971c10
// NiCollisionObject::CopyMembers   nicollisionobject.cpp:71
namespace f4m_142971c20 {
void NiObject_CopyMembers();

void NiCollisionObject_CopyMembers(void)
{
    NiObject_CopyMembers();
    return;
}
}   // namespace f4m_142971c20

// @f4 0x142971d80
// NiCollisionObject::NiCollisionObject   nicollisionobject.cpp:25
namespace f4m_142971d90 {
// src: RTTI (??_7NiCollisionObject@@6B@ at DAT_1430a2ed8, the vtable this constructor installs).
extern const void* DAT_1430a2ed8;

class NiCollisionObject;

// The scene object: its collision object is a counted pointer at +0x100.
struct NiAVObject
{
	void* m_vtable;  // 000
	uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040;  // 008-047
	uint64_t unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080;  // 048-087
	uint64_t unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0;  // 088-0C7
	uint64_t unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;          // 0C8-0FF
	NiCollisionObject* m_collisionObject;  // 100
};

// A collision object: reference counted (count at +8, deletion through the second virtual), its scene object at
// +0x10, told of a new scene object through the virtual at slot 0x28.
class NiCollisionObject
{
public:
	virtual ~NiCollisionObject();
	virtual void DeleteThis();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void SetSceneObject(NiAVObject* a_sceneObject);  // 28

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;   // 08
	NiAVObject* m_sceneObject;  // 10

	NiCollisionObject* NiCollisionObject_ctor(NiAVObject* a_sceneObject);
	void NiObject_ctor();
};

// The constructor written out: the base part's constructor, the vtable, the scene object; then the scene object
// takes this as its collision object (a counted assignment) and, if that object's scene object differs, tells it.
NiCollisionObject* NiCollisionObject::NiCollisionObject_ctor(NiAVObject* a_sceneObject)
{
	NiObject_ctor();
	*reinterpret_cast<const void**>(this) = &DAT_1430a2ed8;
	m_sceneObject = a_sceneObject;
	if (a_sceneObject) {
		NiCollisionObject* old = a_sceneObject->m_collisionObject;
		if (old != this) {
			_InterlockedIncrement(&m_refCount);
			a_sceneObject->m_collisionObject = this;
			if (old) {
				old->DecRefCount();
			}
			NiCollisionObject* collision = a_sceneObject->m_collisionObject;
			if (collision && collision->m_sceneObject != a_sceneObject) {
				collision->SetSceneObject(a_sceneObject);
			}
		}
	}
	return this;
}
}   // namespace f4m_142971d90

// @f4 0x142971e10
// NiCollisionObject::~NiCollisionObject   nicollisionobject.cpp:35
namespace f4m_142971e20 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142c4cc38;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void NiCollisionObject_dtor(Obj* self) { self->m_vt = &DAT_142c4cc38; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace f4m_142971e20

// @f4 0x142971e30
// NiCollisionObject::SetSceneGraphObject   nicollisionobject.cpp:39
namespace f4m_142971e40 {
struct UserObject;
struct SelfObject;

// The self object's virtual table: the release entry and a late notification entry.
// src: reasoned name
struct SelfVtbl {
    void (*unknown00)(SelfObject*);       // +0x00
    void (*release)(SelfObject*);         // +0x08
    char pad10[0x140 - 0x10];
    void (*adopted)(SelfObject*, UserObject*);  // +0x140
};

// The ref-counted object that is registered with a user.  src: reasoned name
struct SelfObject {
    SelfVtbl* vtbl;          // +0x00
    volatile long refCount;  // +0x08
    char pad0c[4];
    UserObject* owner;       // +0x10
};

// The user object: the object it currently uses.  src: reasoned name
struct UserObject {
    char pad00[0x100];
    SelfObject* self;  // +0x100
};

// Registers this object with the user, releasing the object it used before.
void NiCollisionObject_SetSceneGraphObject(SelfObject* self, UserObject* user)
{
    self->owner = user;
    if (user == NULL)
        return;

    SelfObject* previous = user->self;
    if (previous == self)
        return;

    _InterlockedIncrement(&self->refCount);
    user->self = self;

    if (previous != NULL && _InterlockedDecrement(&previous->refCount) == 0)
        previous->vtbl->release(previous);

    if (user->self != NULL && user->self->owner != user)
        return user->self->vtbl->adopted(user->self, user);
}
}   // namespace f4m_142971e40

// @f4 0x142b513f0
// `dynamic initializer for 'NiCollisionObject::ms_RTTI''   nicollisionobject.cpp:21
namespace f4m_142b51400 {
struct NiRTTI;

extern NiRTTI NiObject_ms_RTTI;
extern NiRTTI NiCollisionObject_ms_RTTI;

void NiRTTI_ctor(NiRTTI* type, const char* name, const NiRTTI* parent);

void init_ms_RTTI()
{
    NiRTTI_ctor(&NiCollisionObject_ms_RTTI, "NiCollisionObject", &NiObject_ms_RTTI);
}
}   // namespace f4m_142b51400
