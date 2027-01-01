#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>


// 1.10.163: 0x140c99410
namespace f4m_140c99410 {
// The handle reference count part of a reference.  src: modding community (BSHandleRefObject)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

class TESObjectREFR : public TESForm, public HandleRefObject {
};

void FUN_14000ab60(const uint32_t* handle, TESObjectREFR** ref);
void FUN_140412cb0(TESObjectREFR* ref, uint8_t mode, void* unused);

struct ModeVisitor {
    uint8_t** mode;
};

// Visitor: applies the mode to the reference behind handle; always continues.
uint32_t FUN_140c99410(ModeVisitor* visitor, const uint32_t* handlePointer) {
    uint8_t** mode = visitor->mode;
    uint32_t handle = *handlePointer;
    TESObjectREFR* found = 0;
    FUN_14000ab60(&handle, &found);
    TESObjectREFR* ref = found;
    if (ref) {
        FUN_140412cb0(ref, **mode, 0);
        ref->DecRefHandle();
    }
    return 1;
}
}   // namespace f4m_140c99410

// 1.10.163: 0x140c99500
namespace f4m_140c99500 {
struct Arg1;
struct Object;
struct Type2_0;
struct Local8;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	unsigned char u0;
};

struct Local8
{
	char pad00[0x8];
};

void FUN_141aee0e0(void*, unsigned __int64);
void FUN_141aee0f0(void*, unsigned char, unsigned int);
void FUN_141aee160(void*, unsigned char, unsigned int);

unsigned int FUN_140c99500(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	unsigned __int64 v0 = apArg1->u0;
	Type2_0* v1 = apThis->p0;
	unsigned __int64 v2;
	v2 = v0;
	if (v0)
	{
	v2 = v0 + 0x30;
	}
	unsigned char v3 = v1->u0;
	if (v2)
	{
	FUN_141aee0e0(&kLocal8, v2);
	if ((unsigned char)v3)
	{
	FUN_141aee0f0(&kLocal8, 1, 0);
	return 1;
	}
	FUN_141aee160(&kLocal8, 1, 0);
	}
	return 1;
}
}   // namespace f4m_140c99500
