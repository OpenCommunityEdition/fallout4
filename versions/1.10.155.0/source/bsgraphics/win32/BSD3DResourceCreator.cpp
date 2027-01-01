#include <d3d11.h>
#include <windows.h>
#include "bsgraphics/win32/bsd3dresourcecreator.h"
#include "bsgraphics/win32/bsd3dresourcecreator.local.h"
#include "bsmain/xinisetting.h"

namespace BSGraphics { extern ID3D11Device *pDevice; }
namespace BSGraphics { extern volatile unsigned int PresentBarrier; }

SettingT<INISettingCollection> iMaxNumberOfCopiesPerFrame("iMaxNumberOfCopiesPerFrame:Display", 32);

namespace {

void WaitPresentBarrier() {
    while (BSGraphics::PresentBarrier != 0)
        Sleep(1);
}

DeviceProxy::DeviceProxy() : pDevice(0) {}

DeviceProxy::~DeviceProxy() {}

void DeviceProxy::SetDevice() {
    pDevice = BSGraphics::pDevice;
}

ID3D11Device *DeviceProxy::operator->() const {
    while (BSGraphics::PresentBarrier != 0)
        Sleep(1);
    return pDevice;
}

bool RBTNode::IsBlack() const {
    return (uiParentAndBlack & 1) != 0;
}

bool RBTNode::IsRed() const {
    return (~static_cast<unsigned int>(uiParentAndBlack) & 1) != 0;
}

void RBTNode::SetBlack(bool abBlack) {
    if (abBlack)
        uiParentAndBlack |= 1;
    else
        uiParentAndBlack &= ~0x1;
}

void RBTNode::SetRed(bool abRed) {
    if (abRed)
        uiParentAndBlack &= ~0x1;
    else
        uiParentAndBlack |= 1;
}

unsigned int AddrAccess::QMaxKeyValue() {
    return 0xFFFFFFFF;
}

unsigned int FreeAccess::QMaxKeyValue() {
    return 0xFFFFFFFF;
}

}  // namespace

BSD3DResourceCreator::BufferAllocator::~BufferAllocator() {}
