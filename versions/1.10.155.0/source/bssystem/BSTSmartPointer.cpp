#include <windows.h>

int BSprintf(const char * apFormat, ...);

namespace BSTSmartPointerPrivate {

void IfHelperDummy() {
    BSprintf(&"Why did you call %s?\n"[0], "BSTSmartPointerPrivate::IfHelperDummy");
    DebugBreak();
}

}  // namespace BSTSmartPointerPrivate

void UnitTestBSTSmartPointer() {}
