#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141940d00
// hkObjectResource::getContentsPointer   hkobjectresource.cpp:70
namespace f4m_141940d10 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t hkClass_getName(uint64_t);
extern uint64_t hkClass_isSuperClass(uint64_t, uint64_t, uint64_t);

uint64_t hkObjectResource_getContentsPointer(int64_t argument1,int64_t argument2)
{
  int64_t *value1;
  uint64_t value2;
  uint64_t value3;
  char *value4;
  uint8_t buffer10 [8];

  if (argument2 != 0) {
    value1 = *(int64_t **)(argument1 + 0x20);
    value2 = hkClass_getName((uint64_t)(*(uint64_t *)(argument1 + 0x18)));
    value2 = ((Callback2R)(*(uint64_t *)(*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(value2));
    value3 = ((Callback2R)(*(uint64_t *)(*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument2));
    value4 = (char *)hkClass_isSuperClass((uint64_t)(value3), (uint64_t)(buffer10), (uint64_t)(value2));
    if (*value4 == '\0') {
      return 0;
    }
  }
  return *(uint64_t *)(argument1 + 0x10);
}
}   // namespace f4m_141940d10

// @f4 0x141940d90
// hkObjectResource::stealContentsPointer   hkobjectresource.cpp:85
namespace f4m_141940da0 {
// An object resource: the vtable, then the two object pointers it can give away.
struct hkObjectResource {
    void** m_vtable;
    void* unk08;
    void* m_topLevelObject;   // 10
    void* m_secondaryObject;  // 18
};

// Calls the virtual function in slot 7 (taking the contents pointer); when it returns something, forgets both
// cached object pointers. Returns the pointer from the virtual call.
void* hkObjectResource_stealContentsPointer(hkObjectResource* self) {
    void* result = ((void* (*)(hkObjectResource*))self->m_vtable[7])(self);
    if (result) {
        self->m_topLevelObject = 0;
        self->m_secondaryObject = 0;
    }
    return result;
}
}   // namespace f4m_141940da0

// @f4 0x141940ef0
// baseOrSameClass   hkobjectresource.cpp:13
namespace f4m_141940f00 {
class hkBool
{
public:
	hkBool();
	hkBool(bool b);
	hkBool(const hkBool& b);
	operator bool() const { return m_bool != 0; }
	bool m_bool;
};

class hkClass
{
public:
	hkBool isSuperClass(const hkClass& klass) const;
};

class hkClassNameRegistry
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual const hkClass* getClassByName(const char* name) const;
};

// src: PC_PDB_2019 0x141940f00
bool baseOrSameClass(const char* typeName, const char* topLevelClassName, const hkClassNameRegistry& classReg)
{
	const hkClass* topLevelClass = classReg.getClassByName(topLevelClassName);
	const hkClass* typeClass = classReg.getClassByName(typeName);
	return typeClass->isSuperClass(*topLevelClass);
}
}   // namespace f4m_141940f00
