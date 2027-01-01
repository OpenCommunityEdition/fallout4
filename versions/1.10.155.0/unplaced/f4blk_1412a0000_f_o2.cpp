#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>


// 1.10.163: 0x1412af674
namespace f4m_1412af674 {
namespace MessageBoxMenu {

struct FXMessageBoxMenuPrimaryBase_1412af674 {
    virtual ~FXMessageBoxMenuPrimaryBase_1412af674();
    char pad[0x48];
};

struct FXMessageBoxMenuSecondaryBase_1412af674 {
    virtual ~FXMessageBoxMenuSecondaryBase_1412af674();
};

class FXMessageBoxMenu : public FXMessageBoxMenuPrimaryBase_1412af674, public FXMessageBoxMenuSecondaryBase_1412af674 {
public:
    // src: RTTI 0x1412af674
    virtual ~FXMessageBoxMenu();
};

} // namespace MessageBoxMenu

template <class T>
void InstantiateVtable_1412af674() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1412af674<MessageBoxMenu::FXMessageBoxMenu>();
}   // namespace f4m_1412af674

// 1.10.163: 0x1412af680
namespace f4m_1412af680 {
struct ThunkPrimaryBase_1412af680 {
    virtual ~ThunkPrimaryBase_1412af680();
    virtual void FUN_1412af770();
    char pad[0x8];
};

struct ThunkSecondaryBase_1412af680 {
    virtual void FUN_1412af770();
};

class MessageBoxMenu : public ThunkPrimaryBase_1412af680, public ThunkSecondaryBase_1412af680 {
public:
    // src: RTTI 0x1412af680
    virtual void FUN_1412af770();
};

template <class T>
void InstantiateVtable_1412af680() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1412af680<MessageBoxMenu>();
}   // namespace f4m_1412af680
