#include <windows.h>
#ifdef BETAVERSION
#include "bssystem/bstsmartpointer.local.h"
#endif

int BSprintf(const char * apFormat, ...);

namespace BSTSmartPointerPrivate {

void IfHelperDummy() {
    BSprintf(&"Why did you call %s?\n"[0], "BSTSmartPointerPrivate::IfHelperDummy");
    DebugBreak();
}

}  // namespace BSTSmartPointerPrivate

namespace {

#ifdef BETAVERSION
TestObjectBase::TestObjectBase() : uiRefCount(0) {}

TestObjectBase::~TestObjectBase() {}

void TestObjectBase::IncRef() {
    ++uiRefCount;
}

unsigned int TestObjectBase::DecRef() {
    --uiRefCount;
    return uiRefCount;
}

void TestObjectBase::IncRefCount() {
    ++uiRefCount;
}

unsigned int TestObjectBase::DecRefCount() {
    --uiRefCount;
    return uiRefCount;
}

TestObjectDerived::TestObjectDerived() {
    uiRefCount = 0;
    uiTag = 0xF00DFEED;
}
#endif

}  // namespace

void UnitTestBSTSmartPointer() {}
