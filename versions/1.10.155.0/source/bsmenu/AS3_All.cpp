#include "bscore/memoryheap.h"
#include "scaleform/gfx/as3/abc/as3_abc.h"
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_aotc2execute.h"
#include "scaleform/gfx/as3/as3_avmbitmap.h"
#include "scaleform/gfx/as3/as3_avmbutton.h"
#include "scaleform/gfx/as3/as3_avmdisplayobj.h"
#include "scaleform/gfx/as3/as3_avmdisplayobjcontainer.h"
#include "scaleform/gfx/as3/as3_avminteractiveobj.h"
#include "scaleform/gfx/as3/as3_avmsprite.h"
#include "scaleform/gfx/as3/as3_avmstage.h"
#include "scaleform/gfx/as3/as3_avmstage.local.h"
#include "scaleform/gfx/as3/as3_avmstatictext.h"
#include "scaleform/gfx/as3/as3_avmtextfield.h"
#include "scaleform/gfx/as3/as3_flashui.h"
#include "scaleform/gfx/as3/as3_gc.h"
#include "scaleform/gfx/as3/as3_gfxvalueimpl.local.h"
#include "scaleform/gfx/as3/as3_index.h"
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_intervaltimer.h"
#include "scaleform/gfx/as3/as3_marshalling.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_slot.h"
#include "scaleform/gfx/as3/as3_socketbuffer.h"
#include "scaleform/gfx/as3/as3_stringmanager.h"
#include "scaleform/gfx/as3/as3_tracer.h"
#include "scaleform/gfx/as3/as3_traits.h"
#include "scaleform/gfx/as3/as3_traits.local.h"
#include "scaleform/gfx/as3/as3_udbase.h"
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_valuestack.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/as3_vtable.h"
#include "scaleform/gfx/as3/as3_xmlsupport.local.h"
#include "scaleform/gfx/as3/obj/as3_obj_boolean.h"
#include "scaleform/gfx/as3/obj/as3_obj_function.h"
#include "scaleform/gfx/as3/obj/as3_obj_global.h"
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_namespace.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_qname.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/as3_obj_xml.h"
#include "scaleform/gfx/as3/obj/as3_obj_xmllist.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/as3/obj/events/as3_obj_events_eventdispatcher.h"
#include "scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer.h"
#include "scaleform/gfx/as3/obj/sensors/as3_obj_sensors_geolocation.h"
#include "scaleform/gfx/as3/obj/text/as3_obj_text_stylesheet.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_button.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_drawingcontext.h"
#include "scaleform/gfx/gfx_imageresource.h"
#include "scaleform/gfx/gfx_input.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_moviedef.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_playerimpl.h"
#include "scaleform/gfx/gfx_playertasks.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_shape.h"
#include "scaleform/gfx/gfx_statictext.h"
#include "scaleform/gfx/gfx_textfield.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/gfx/text/text_stylesheet.h"
#include "scaleform/kernel/sf_allocator.h"
#include "scaleform/kernel/sf_allocinfo.h"
#include "scaleform/kernel/sf_ampinterface.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_arraypaged.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_file.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_log.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace GFx { namespace AS3 { void FindGOProperty(Scaleform::GFx::AS3::PropRef &, Scaleform::GFx::AS3::VM &, const Scaleform::ArrayLH<Scaleform::GFx::AS3::Instances::fl::GlobalObject *, 2, Scaleform::ArrayDefaultPolicy> &, const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::ClassTraits::Traits *); } } }
namespace Scaleform { namespace GFx { namespace AS3 { void FindScopeProperty(Scaleform::GFx::AS3::PropRef &, Scaleform::GFx::AS3::VM &, unsigned __int64, const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &, const Scaleform::GFx::AS3::Multiname &); } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace fl { extern TypeInfo ErrorTI; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace fl { extern TypeInfo EvalErrorTI; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace fl { extern TypeInfo RangeErrorTI; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace fl { extern TypeInfo ReferenceErrorTI; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace fl { extern TypeInfo SecurityErrorTI; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace fl { extern TypeInfo SyntaxErrorTI; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace fl { extern TypeInfo TypeErrorTI; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace fl { extern TypeInfo URIErrorTI; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace fl { extern TypeInfo VerifyErrorTI; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace fl { extern TypeInfo UninitializedErrorTI; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace fl { extern TypeInfo ArgumentErrorTI; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace fl_errors { extern TypeInfo MemoryErrorTI; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { int ReadU30<unsigned char>(const unsigned char *, unsigned __int64 &); } } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { int ReadS24<unsigned char>(const unsigned char *, unsigned __int64 &); } } } }

namespace Scaleform { namespace GFx { namespace AS3 {

AvmDisplayObjContainer::~AvmDisplayObjContainer() {}

AvmStaticText::AvmStaticText(StaticTextCharacter *apStaticTextCharacter) : AvmDisplayObj(apStaticTextCharacter) {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace AOT {

const AOReg *GetAOReg(unsigned long ind, const AOReg *t, unsigned long size) {
    unsigned long lo = 0;
    unsigned long hi = size - 1;
    while (lo <= hi) {
        unsigned long mid = lo + hi >> 1;
        const AOReg *e = &t[mid];
        if (e->MBInd == ind) {
            lo = mid;
            break;
        }
        if (ind < e->MBInd)
            hi = mid - 1;
        else
            lo = mid + 1;
    }
    if (t[lo].MBInd == ind)
        return &t[lo];
    return 0;
}

}}}}  // namespace Scaleform::GFx::AS3::AOT

namespace Scaleform { namespace GFx { namespace AS3 {

VTable::VTable(Traits &arTraits) : pTraits(&arTraits) {}

int SocketBuffer::SkipBytes(int aiValue) {
    readPosition += aiValue;
    return aiValue;
}

AvmStaticText::~AvmStaticText() {}

SlotInfo::BindingType GetDataType(TCodeType aeTCodeType) {
    switch (aeTCodeType) {
    case CT_Set:
        return static_cast<SlotInfo::BindingType>(aeTCodeType + 11);
    case CT_Get:
        return SlotInfo::BT_Get;
    case CT_Method:
        return SlotInfo::BT_Code;
    }
    return SlotInfo::BT_Code;
}

AvmInteractiveObj::AvmInteractiveObj(InteractiveObject *apInteractiveObject) : AvmDisplayObj(apInteractiveObject), MouseOverCnt(0),
                                     Flags(0) {
    apInteractiveObject->SetTabIndex(0xFFFF);
}

AvmInteractiveObj::~AvmInteractiveObj() {}

FrameCounter::FrameCounter(MovieDefImpl *apMovieDefImpl, ASMovieRootBase *apASMovieRootBase, InteractiveObject *apInteractiveObject,
                           ResourceId aResourceId) : InteractiveObject(apMovieDefImpl, apASMovieRootBase, apInteractiveObject,
                           aResourceId) {}

FrameCounter::~FrameCounter() {}

int SocketBuffer::Seek(int aiValue, int aiValue2) {
    readPosition = aiValue;
    return aiValue;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

Traits::~Traits() {}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

bool Scaleform::GFx::AS3::AvmTextField::HasStyleSheet() const {
    CSSHolder *pCSSHolder = static_cast<CSSHolder *>(static_cast<TextField *>(pDispObj)->GetCSSData());
    if (!pCSSHolder || !pCSSHolder->pASStyleSheet)
        return false;
    return true;
}

namespace Scaleform { namespace GFx { namespace AS3 {

int FrameCounter::CheckAdvanceStatus(bool abValue) {
    return 1;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes {

void UDBase::InitPrototype(Object &arObject) const {
    AddConstructor(arObject);
}

}}}}  // namespace Scaleform::GFx::AS3::Classes

namespace Scaleform { namespace GFx { namespace AS3 {

void AvmInteractiveObj::OnEventUnload() {
    AvmDisplayObj::OnEventUnload();
}

unsigned int FrameCounter::GetLoadingFrame() const {
    return 1;
}

void IntervalTimer::Start(MovieImpl *apMovieImpl) {
    InvokeTime = Interval + apMovieImpl->TimeElapsed;
}

CharacterDef *FrameCounter::GetCharacterDef() const {
    return 0;
}

}}}  // namespace Scaleform::GFx::AS3

bool Scaleform::GFx::AS3::AvmSprite::IsLevelMovie() const {
    return !pDispObj->GetParent();
}

namespace Scaleform { namespace GFx { namespace AS3 {

AvmBitmap::~AvmBitmap() {
    if (pDefImpl)
        pASRoot->GetMovieImpl()->AddMovieDefToKillList(pDefImpl);
    AvmObjOffset = 0;
}

__int64 SocketBuffer::LSeek(__int64 aiValue, int aiValue2) {
    return Seek(aiValue, aiValue2);
}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::Slots::SetSlotInfo(Scaleform::GFx::AS3::AbsoluteIndex index, const Scaleform::GFx::ASString &key,
    const Scaleform::GFx::AS3::SlotInfo &info) {
    VArray.GetDataPtr()[static_cast<unsigned int>(index.Get()) - FirstOwnSlotNum].Value = info;
    SetKey(index, key);
}

const Scaleform::GFx::Text::StyleManager *Scaleform::GFx::AS3::AvmTextField::GetStyleSheet() const {
    CSSHolder *pCSSHolder = static_cast<CSSHolder *>(static_cast<TextField *>(pDispObj)->GetCSSData());
    if (HasStyleSheet())
        return (*pCSSHolder->pASStyleSheet).GetTextStyleManager();
    return 0;
}

namespace Scaleform { namespace GFx { namespace AS3 {

bool SocketBuffer::ChangeSize(int aiValue) {
    return false;
}

UserDefinedFunction::UserDefinedFunction(InstanceTraits::Traits &arTraits, FunctionHandler *apFunctionHandler, void *apBuffer) :
                                         Instances::FunctionBase(arTraits) {
    pContext = apFunctionHandler;
    pUserData = apBuffer;
}

void FrameCounter::ForceShutdown() {}

void Slots::Inherit(const Slots &arSlots) {
    Parent = &arSlots;
    FirstOwnSlotNum = arSlots.VArray.GetSize() + arSlots.FirstOwnSlotNum;
    Set.mHash.Assign(&Set, arSlots.Set.mHash);
}

void ASRefCountCollector::SetParams(unsigned int auiValue, unsigned int auiValue2, unsigned int auiValue3, unsigned int auiValue4,
                                    unsigned int auiValue5) {
    MaxFramesBetweenCollections = auiValue != 0xFFFFFFFF ? auiValue : 0;
    if (auiValue2 != 0xFFFFFFFF) {
        MaxRootCount = auiValue2;
        PresetMaxRootCount = auiValue2;
    } else {
        MaxRootCount = 1000;
        PresetMaxRootCount = 1000;
    }
    RunsToUpgradeGen = auiValue3 != 0xFFFFFFFF ? auiValue3 : 5;
    RunsToCollectYoung = auiValue4 != 0xFFFFFFFF ? auiValue4 : 5;
    RunsToCollectOld = auiValue5 != 0xFFFFFFFF ? auiValue5 : 10;
}

void AvmSprite::CloneInternalData(const InteractiveObject *apInteractiveObject) {}

bool AvmDisplayObjContainer::DetachChild(DisplayObjectBase *apDisplayObjectBase) {
    return RemoveChild(apDisplayObjectBase) != 0;
}

int SocketBuffer::CopyFromStream(File *apFile, int aiValue) {
    return -1;
}

void UserDefinedFunction::ExecuteUnsafe(const Value &arValue, Value &arValue2, unsigned int auiValue, const Value *apValue) {
    ExecuteImpl(arValue, arValue2, auiValue, apValue);
}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::SocketBuffer::Read(Scaleform::File &str) {
    unsigned long size = str.ReadUInt32();
    Data.Resize(size);
    for (unsigned long i = 0; i < size; ++i)
        Data.GetDataPtr()[i] = str.ReadUByte();
    SeekToBegin();
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {

void StackReader::CheckObject(const Value &arValue) const {}

}}}}  // namespace Scaleform::GFx::AS3::TR

namespace Scaleform { namespace GFx { namespace AS3 {

const char *AsString(Abc::NamespaceKind kind) {
    switch (kind) {
    case Abc::NS_Public:
        return "public";
    case Abc::NS_Protected:
        return "protected";
    case Abc::NS_StaticProtected:
        return "static protected";
    case Abc::NS_Private:
        return "private";
    case Abc::NS_Explicit:
        return "explicit";
    case Abc::NS_PackageInternal:
        return "package internal";
    }
    return "Invalid Namespace type";
}

unsigned long UserDefinedFunction::GetMaxParamNum() const {
    return 4095;
}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::ValueStack::Reserve(unsigned short n) {
    if (&pCurrent[n] < &pCurrentPage->Values[pCurrentPage->PageSize]) {
        pStack = &pCurrent[1];
    } else {
        Page *page = NewPage(n);
        page->pNext = 0;
        page->pPrev = pCurrentPage;
        pCurrentPage->pNext = page;
        pCurrentPage->pCurrent = pCurrent;
        pCurrentPage = page;
        pStack = pCurrentPage->Values;
        pCurrent = &pStack[-1];
    }
    ++pCurrentPage->ReservationNum;
}

namespace Scaleform { namespace GFx { namespace AS3 {

void AvmInteractiveObj::CloneInternalData(const InteractiveObject *apInteractiveObject) {}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::SocketBuffer::Write(Scaleform::File &obj) const {
    unsigned int count = Data.GetSize();
    unsigned int local = count;
    obj.Write(reinterpret_cast<const unsigned char *>(&local), 4);
    if (count)
        obj.Write(Data.GetDataPtr(), Data.GetSize());
}

namespace Scaleform { namespace GFx { namespace AS3 {

void AvmInteractiveObj::CopyPhysicalProperties(const InteractiveObject *apInteractiveObject) {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

bool Traits::SupportsInterface(const Traits &arTraits) const {
    return false;
}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 {

XMLSupportImpl::~XMLSupportImpl() {}

void XMLSupportImpl::ForEachChild_GC(RefCountCollector<328> *apRefCountCollector,
                                     void (*apValue)(RefCountCollector<328> *, const RefCountBaseGC<328> **)) const {}

void AvmSprite::OnEventUnload() {
    AvmDisplayObj::OnEventUnload();
}

}}}  // namespace Scaleform::GFx::AS3

unsigned long Scaleform::GFx::AS3::IntervalTimer::GetNextInterval(unsigned __int64 elapsed, unsigned __int64 limit) const {
    unsigned int active = RepeatCount;
    if (active && CurrentCount >= active)
        return 0;
    unsigned long count = Interval;
    if (10 * count < limit)
        count = static_cast<unsigned int>(limit) / 10;
    if (!count)
        return 0;
    return (count + (static_cast<unsigned int>(elapsed) - static_cast<unsigned int>(InvokeTime))) / count * count;
}

namespace Scaleform { namespace GFx { namespace AS3 {

void VM::exec_nop() {}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::ASRefCountCollector::AdvanceFrame(unsigned int *movieFrameCnt, unsigned int *movieLastCollectFrame,
    Scaleform::AmpStats *ampStats) {
    if (*movieLastCollectFrame != LastCollectionFrameNum) {
        *movieLastCollectFrame = LastCollectionFrameNum;
        *movieFrameCnt = 1;
        return;
    }
    unsigned int frame = FrameCnt;
    if (*movieFrameCnt < frame) {
        ++*movieFrameCnt;
        return;
    }
    unsigned int generation = 0;
    bool upgrade = false;
    if (RunsCnt) {
        if (!(RunsCnt % RunsToCollectOld)) {
            generation = 2;
        } else if (!(RunsCnt % RunsToCollectYoung))
            generation = 1;
        if (!(RunsCnt % RunsToUpgradeGen))
            upgrade = true;
    }
    unsigned int roots = GetRootsCount(generation);
    ++TotalFramesCount;
    FrameCnt = ++frame;
    PeakRootCount = roots < PeakRootCount ? PeakRootCount : roots;
    bool bResult = SuspendCnt <= 0 && ((PresetMaxRootCount && roots > MaxRootCount) || (MaxFramesBetweenCollections
        && FrameCnt >= MaxFramesBetweenCollections && roots > PresetMaxRootCount));
    if (bResult) {
        AS3::RefCountCollector<328>::Stats stats(ampStats);
        AS3::RefCountCollector<328>::Collect(generation, upgrade, &stats);
        ++RunsCnt;
        if (stats.RootsFreedTotal > PresetMaxRootCount) {
            PeakRootCount = roots;
            MaxRootCount = PresetMaxRootCount;
        }
        if (roots > stats.RootsFreedTotal) {
            unsigned int remaining = roots - stats.RootsFreedTotal;
            MaxRootCount = remaining < MaxRootCount ? MaxRootCount : remaining;
        }
        unsigned int threshold = static_cast<unsigned int>(0.7 * MaxRootCount);
        if (PeakRootCount < threshold)
            MaxRootCount = threshold;
        LastPeakRootCount = PeakRootCount;
        LastCollectionFrameNum = TotalFramesCount;
        FrameCnt = 0;
        LastCollectedRoots = stats.RootsFreedTotal;
    }
    LastRootCount = roots;
    *movieFrameCnt = FrameCnt;
    *movieLastCollectFrame = LastCollectionFrameNum;
}

namespace Scaleform { namespace GFx { namespace AS3 {

bool AvmSprite::OnUnloading(bool abValue) {
    return AvmDisplayObj::OnUnloading(abValue);
}

ButtonDef *AvmButton::GetButtonDef() const {
    return static_cast<Button *>(pDispObj)->GetButtonDef();
}

const unsigned char *SocketBuffer::GetBuffer() const {
    return &Data[0];
}

SlotInfo::~SlotInfo() {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

void Traits::AddInterfaceSlots2This(VMAbcFile *apVMAbcFile, Traits &arTraits) {}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 {

unsigned __int64 SocketBuffer::GetBufferSize() const {
    return Data.GetSize();
}

}}}  // namespace Scaleform::GFx::AS3

Scaleform::GFx::AS3::SlotInfo &Scaleform::GFx::AS3::SlotInfo::operator=(const Scaleform::GFx::AS3::SlotInfo &other) {
    if (this != &other) {
        ReadOnly = other.ReadOnly;
        DontEnum = other.DontEnum;
        DontDelete = other.DontDelete;
        Internal = other.Internal;
        CppBinding = other.CppBinding;
        BindType = other.BindType;
        pNs = other.pNs;
        CTraits = other.CTraits;
        File = other.File;
        TI = other.TI;
        ValueInd = other.ValueInd;
    }
    return *this;
}

namespace Scaleform { namespace GFx { namespace AS3 {

CheckResult XMLSupportImpl::EqualsXMLList(bool &arValue, Instances::fl::XMLList &arXMLList, const Value &arValue2) const {
    return arXMLList.Equals(arValue, arValue2);
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

void Prototype::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

Scaleform::GFx::InteractiveObject *Scaleform::GFx::AS3::AvmInteractiveObj::GetTopParent(bool ignoreLockRoot) const {
    bool bResult = pDispObj->GetParent() && pDispObj->GetParent()->IsAVM2();
    if (bResult)
        return pDispObj->GetParent()->GetTopParent(ignoreLockRoot);
    return static_cast<InteractiveObject *>(pDispObj);
}

namespace Scaleform { namespace GFx { namespace AS3 {

bool AvmButton::OnButtonKeyEvent(const EventId &arEventId, int *apValue) {
    return true;
}

int SocketBuffer::GetReadPosition() {
    return readPosition;
}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::Value::AddRefWeakRef() const {
    Bonus.pWeakProxy->AddRef();
}

namespace Scaleform { namespace GFx { namespace AS3 {

Stage::~Stage() {}

int SocketBuffer::SeekToBegin() {
    return Seek(0, 0);
}

}}}  // namespace Scaleform::GFx::AS3

bool Scaleform::GFx::AS3::AvmBitmap::PointTestLocal(const Scaleform::Render::Point<float> &pt, unsigned char hitTestMask) const {
    if (pImage) {
        Scaleform::Render::Rect<unsigned long> rect = (*pImage).GetImage()->GetRect();
        Scaleform::Render::Rect<float> bounds;
        bounds.x1 = 0.0f;
        bounds.y1 = 0.0f;
        bounds.x2 = 0.0f + (rect.x2 - rect.x1) * 20.0f;
        bounds.y2 = 0.0f + (rect.y2 - rect.y1) * 20.0f;
        if (pt.x <= bounds.x2 && pt.x >= bounds.x1 && pt.y <= bounds.y2 && pt.y >= bounds.y1)
            return true;
    }
    return false;
}

namespace Scaleform { namespace GFx { namespace AS3 {

void Stage::ForceShutdown() {
    FrameCounterObj->RemoveFromPlayList();
    mDisplayList.Clear(this);
    SetDirtyFlag();
    if (pRoot)
        pRoot->ForceShutdown();
    pRoot = 0;
    DisplayObjContainer::ForceShutdown();
}

bool AvmDisplayObj::HasEventHandler(const EventId &arEventId) const {
    return false;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx {

AmpStats *Value::ObjectInterface::GetAdvanceStats() const {
    return pMovieRoot->pASMovieRoot->GetMovieImpl()->AdvanceStats;
}

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::AS3::AvmTextField::IsTabable() const {
    if (!pDispObj->GetVisible())
        return false;
    TextField *owner = static_cast<TextField *>(pDispObj);
    if (owner->IsTabEnabledFlagDefined())
        return owner->IsTabEnabledFlagTrue();
    if (owner->IsTabIndexed())
        return true;
    return !owner->IsReadOnly();
}

namespace Scaleform { namespace GFx { namespace AS3 {

bool Traits::IsGlobal() const {
    return false;
}

CheckResult Traits::SetupSlotValues(Object &arObject) const {
    return CheckResult(true);
}

ValueRegisterFile::ValueRegisterFile() : VRFBase(0, 0), MaxReservedPageSize(0), MaxAllocatedPageSize(0), pCurrentPage(0), pReserved(0) {
    ValueRegisterFile::Page *pAllocPage = AllocPage(0);
    pCurrentPage = pAllocPage;
    pAllocPage->pNext = 0;
    pCurrentPage->pPrev = 0;
    pRF = pCurrentPage->Values;
}

Instances::fl::GlobalObjectScript *Traits::GetGlobalObjectScript() const {
    return 0;
}

}}}  // namespace Scaleform::GFx::AS3

void *Scaleform::GFx::AS3::Traits::Alloc() const {
    VM *pVM = this->pVM;
    unsigned int uiValue = MemSize;
    int iValue = 337;
    return pVM->GetMemoryHeap()->Alloc(uiValue, reinterpret_cast<const AllocInfo *>(&iValue));
}

namespace Scaleform { namespace GFx { namespace AS3 {

void ASRefCountCollector::ForceEmergencyCollect(AmpStats *apAmpStats) {
    if (SuspendCnt > 0) {
        CollectionScheduledFlags = 10;
    } else {
        ForceCollect(apAmpStats, 2);
        PeakRootCount = 0;
        MaxRootCount = PresetMaxRootCount;
    }
}

VarInfo::VarInfo() : _1(0), _4(0), _8(0), _value(0) {}

bool MovieRoot::Init(MovieDefImpl *apMovieDefImpl) {
    CheckAvm();
    CreateStage(apMovieDefImpl);
    pMovieImpl->SetLevelMovie(0, pStage);
    ResolveStickyVariables(pStage);
    return true;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

RTraits::~RTraits() {}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 {

void AvmInteractiveObj::InsertChildToPlayList(InteractiveObject *apInteractiveObject) {
    InteractiveObject *pInsertToPlayList = FindInsertToPlayList(apInteractiveObject);
    if (pInsertToPlayList)
        apInteractiveObject->InsertToPlayListAfter(pInsertToPlayList);
    else
        apInteractiveObject->AddToPlayList();
}

bool AvmTextField::OnEditorRemovingText(unsigned __int64 aiValue, unsigned __int64 aiValue2, unsigned int auiValue) {
    return true;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

unsigned int RTraits::GetFixedMemSize() const {
    if (GetParent())
        return GetParent()->GetFixedMemSize();
    return 64;
}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 {

void Stage::ExecuteFrameTags(unsigned int auiValue) {}

int VM::exec_jump(long aiValue) {
    return aiValue;
}

}}}  // namespace Scaleform::GFx::AS3

Scaleform::GFx::AS3::ValueRegisterFile::Page *Scaleform::GFx::AS3::ValueRegisterFile::NewPage(unsigned short pageSize) {
    if (pageSize <= MaxReservedPageSize) {
        for (Page *pPage = pReserved; pPage; pPage = pPage->pNext) {
            if (pPage->PageSize >= pageSize) {
                if (pPage == pReserved) {
                    pReserved = pPage->pNext;
                    if (pReserved)
                        pReserved->pPrev = 0;
                    pPage->pNext = 0;
                    return pPage;
                } else {
                    pPage->pPrev->pNext = pPage->pNext;
                    if (pPage->pNext)
                        pPage->pNext->pPrev = pPage->pPrev;
                    pPage->pNext = 0;
                    pPage->pPrev = 0;
                }
                return pPage;
            }
        }
    }
    return AllocPage(pageSize);
}

namespace Scaleform { namespace GFx { namespace AS3 {

void AvmBitmap::SetResourceMovieDef(MovieDefImpl *apMovieDefImpl) {
    pDefImpl = apMovieDefImpl;
}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::MovieRoot::Output(Scaleform::GFx::AS3::FlashUI::OutputMessageType type, const char *msg) {
    MovieImpl *movie = pMovieImpl;
    Log *log = movie->GetCachedLog();
    if (log) {
        unsigned int flags;
        switch (type) {
        case Output_Error:
            flags = 0x34000;
            break;
        case Output_Warning:
            flags = 0x24000;
            break;
        case Output_Action:
            flags = 24576;
            break;
        default:
            flags = 4096;
            break;
        }
        log->LogMessageById(LogMessageId(flags), "%s", msg);
    } else {
        return;
    }
}

namespace Scaleform { namespace GFx { namespace AS3 {

unsigned int Stage::GetCurrentFrame() const {
    if (pRoot)
        return pRoot->GetCurrentFrame();
    return 0;
}

bool Stage::GetLabeledFrame(const char *apString, unsigned int *apValue, bool abValue) {
    if (pRoot)
        return pRoot->GetLabeledFrame(apString, apValue, abValue);
    return false;
}

bool MovieRoot::OnOpCode(unsigned __int64 aiValue) {
    return false;
}

const String *Stage::GetFrameLabel(unsigned int auiValue, unsigned int *apValue) {
    if (pRoot)
        return pRoot->GetFrameLabel(auiValue, apValue);
    return 0;
}

void Stage::GotoFrame(unsigned int auiValue) {
    if (pRoot)
        pRoot->GotoFrame(auiValue);
}

AvmStage::~AvmStage() {}

void AvmStage::OnEventLoad() {}

VMFile::~VMFile() {}

void AvmStage::OnEventUnload() {
    AvmDisplayObj::OnEventUnload();
}

CheckResult Value::Convert2Number(double &arValue) const {
    return Convert2NumberInline(arValue);
}

void MovieRoot::NotifyOnResize() {
    mEventChains.QueueEvents(EventId::Event_Resize);
}

void AvmButton::SetUpStateObject(DisplayObject *apDisplayObject) {
    SetStateObject(Button::Up, apDisplayObject);
}

void AvmButton::SetOverStateObject(DisplayObject *apDisplayObject) {
    SetStateObject(Button::Over, apDisplayObject);
}

void AvmButton::SetDownStateObject(DisplayObject *apDisplayObject) {
    SetStateObject(Button::Down, apDisplayObject);
}

void AvmButton::SetHitStateObject(DisplayObject *apDisplayObject) {
    SetStateObject(Button::Hit, apDisplayObject);
}

MovieRoot *AvmDisplayObj::GetAS3Root() const {
    return static_cast<MovieRoot *>(pDispObj->GetASMovieRoot());
}

unsigned int AvmDisplayObj::CreateASInstance(bool abValue) {
    if (!pAS3RawPtr && !pAS3CollectiblePtr && CreateASInstanceNoCtor())
        return CallCtor(abValue);
    return 0;
}

bool AvmSprite::IsFocusEnabled(FocusMovedType aeFocusMovedType) const {
    switch (aeFocusMovedType) {
    case GFx_FocusMovedByAS:
        return true;
    case GFx_FocusMovedByMouse:
        return (Flags & 1) != 0 || IsTabable();
    }
    return ActsAsButton();
}

unsigned int AvmSprite::GetCursorType() const {
    return Flags & 1;
}

void AvmSprite::ExecuteFrame0Events() {}

}}}  // namespace Scaleform::GFx::AS3

Scaleform::GFx::AS3::VMAbcFile::~VMAbcFile() {
    GetVM().RemoveVMAbcFileWeak(this);
}

namespace Scaleform { namespace GFx { namespace AS3 {

void VMAbcFile::Finalize_GC() {
    UnRegister();
}

MemoryHeap *AvmDisplayObj::GetHeap() const {
    return pDispObj->GetASMovieRoot()->GetMovieImpl()->pHeap;
}

}}}  // namespace Scaleform::GFx::AS3

Scaleform::GFx::AS3::SlotInfo::BindingType Scaleform::GFx::AS3::Traits::GetNewBT(Scaleform::GFx::AS3::SlotInfo::BindingType bt,
    Scaleform::GFx::AS3::SlotInfo::BindingType new_bt) {
    if ((bt == SlotInfo::BT_Get && new_bt == SlotInfo::BT_Set) || (bt == SlotInfo::BT_Set && new_bt == SlotInfo::BT_Get))
        return SlotInfo::BT_GetSet;
    return bt;
}

namespace Scaleform { namespace GFx { namespace AS3 {

Stage *AvmDisplayObj::GetStage() {
    return reinterpret_cast<Stage *>(pDispObj->GetASMovieRoot()[8].GetASSupport());
}

AvmMovieClip::~AvmMovieClip() {}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::VM::exec_popscope() {
    ScopeStack.PopBack();
}

namespace Scaleform { namespace GFx { namespace AS3 {

void AvmDisplayObj::SetAppDomain(VMAppDomain &arVMAppDomain) {
    if (VMAppDomain::IsEnabled())
        AppDomain = &arVMAppDomain;
}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::VM::exec_pushshort(long v) {
    OpStack.Acquire1();
    OpStack.Top0().SetSInt32Unsafe(v);
}

namespace Scaleform { namespace GFx { namespace AS3 {

Instances::fl::Namespace &Traits::GetPublicNamespace() const {
    return pVM->GetPublicNamespace();
}

ShapeObject::~ShapeObject() {
    AvmObjOffset = 0;
}

const ClassTraits::Traits *XMLSupportImpl::GetClassTraitsXML() const {
    return TraitsXML;
}

const ClassTraits::Traits *XMLSupportImpl::GetClassTraitsXMLList() const {
    return TraitsXMLList;
}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::VM::exec_pushint(long v) {
    OpStack.Acquire1();
    OpStack.Top0().SetSInt32Unsafe(v);
}

Scaleform::GFx::DisplayObjectBase::TopMostResult Scaleform::GFx::AS3::ShapeObject::GetTopMostMouseEntity(const Scaleform::Render::Point<float> &pt, Scaleform::GFx::DisplayObjectBase::TopMostDescr *pdescr) {
    if (pDrawing) {
        Scaleform::Render::Point<float> kPoint;
        if (TransformPointToLocalAndCheckBounds(&kPoint, pt, true, 0) && (*pDrawing).DefPointTestLocal(kPoint, true, this)) {
            pdescr->pResult = pParent;
            return TopMost_Found;
        }
    } else {
        pdescr->pResult = GetTopMostMouseEntityDef(pDef, pt, pdescr->TestAll, pdescr->pIgnoreMC);
        if (pdescr->pResult)
            return TopMost_Continue;
    }
    return TopMost_FoundNothing;
}

void Scaleform::GFx::AS3::VM::exec_pushdouble(double v) {
    OpStack.Acquire1();
    OpStack.Top0().SetNumberUnsafe(v);
}

namespace Scaleform { namespace GFx { namespace AS3 {

bool ShapeObject::PointTestLocal(const Render::Point<float> &arPoint, unsigned char aucValue) const {
    if (pDrawing && pDrawing->DefPointTestLocal(arPoint, (aucValue & 1) != 0, this))
        return true;
    return pDef->DefPointTestLocal(arPoint, (aucValue & 1) != 0, this);
}

Ptr<Render::TreeNode> ShapeObject::CreateRenderNode(Render::ContextImpl::Context &arContext) const {
    return pDef->CreateTreeShape(arContext, GetResourceMovieDef());
}

void VM::exec_lf64() {}

unsigned int Traits::GetFixedMemSize() const {
    return MemSize;
}

void VM::exec_si8() {}

void Traits::InitOnDemand() const {}

void VM::exec_si16() {}

CheckResult VMAbcFile::Load(bool abValue) {
    if (RegisterUserDefinedClassTraits() && RegisterScrips(abValue))
        return CheckResult(true);
    return CheckResult(false);
}

void VM::exec_si32() {}

void VM::exec_sf32() {}

void VM::exec_sf64() {}

void VM::exec_sxi1() {}

void VM::exec_sxi8() {}

void SlotInfo::setNamespace(const Instances::fl::Namespace &arNamespace) {
    pNs.SetPtr(&arNamespace);
}

void VM::exec_sxi16() {}

SlotContainerType::SlotContainerType() : Size(0) {}

XMLSupport::~XMLSupport() {}

void XMLSupport::ForEachChild_GC(RefCountCollector<328> *apRefCountCollector,
                                 void (*apValue)(RefCountCollector<328> *, const RefCountBaseGC<328> **)) const {}

CheckResult XMLSupport::EqualsXML(bool &arValue, Instances::fl::XML &arXML, Instances::fl::XML &arXML2) const {
    arValue = false;
    return CheckResult(false);
}

CheckResult XMLSupport::EqualsXML(bool &arValue, bool &arValue2, Instances::fl::XML &arXML, const Value &arValue3) const {
    arValue = true;
    arValue2 = false;
    return CheckResult(false);
}

CheckResult XMLSupport::EqualsXMLList(bool &arValue, Instances::fl::XMLList &arXMLList, const Value &arValue2) const {
    arValue = false;
    return CheckResult(false);
}

CheckResult XMLSupport::EqualsQName(bool &arValue, Instances::fl::QName &arQName, Instances::fl::QName &arQName2) const {
    arValue = false;
    return CheckResult(false);
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {

void State::exec_convert_o() {
    pTracer->PushNewOpCode(Abc::Code::op_convert_o);
}

}}}}  // namespace Scaleform::GFx::AS3::TR

namespace Scaleform { namespace GFx { namespace AS3 {

bool XMLSupport::Add(Value &arValue, Object &arObject, Object &arObject2) const {
    return false;
}

void MovieRoot::RemoveActionQueueEntriesFor(MovieRoot::ActionLevel aeActionLevel, DisplayObject *apDisplayObject) {
    for (MovieRoot::ActionEntry *pActionRoot = ActionQueue.Entries[aeActionLevel].pActionRoot; pActionRoot; pActionRoot =
        pActionRoot->pNextEntry) {
        if (pActionRoot->pCharacter == apDisplayObject)
            pActionRoot->pCharacter = 0;
    }
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {

void State::exec_checkfilter() {
    pTracer->PushNewOpCode(Abc::Code::op_checkfilter);
}

}}}}  // namespace Scaleform::GFx::AS3::TR

namespace Scaleform { namespace GFx { namespace AS3 {

CheckResult XMLSupport::ToXMLString(VM &arVM, Value &arValue) const {
    return CheckResult(false);
}

void XMLSupport::DescribeType(VM &arVM, SPtr<Instances::fl::XML> &arSPtr, const Value &arValue) const {}

const ClassTraits::Traits *XMLSupport::GetClassTraitsXML() const {
    return 0;
}

InstanceTraits::Traits *XMLSupport::GetITraitsXML() const {
    return 0;
}

const ClassTraits::Traits *XMLSupport::GetClassTraitsXMLList() const {
    return 0;
}

InstanceTraits::Traits *XMLSupport::GetITraitsXMLList() const {
    return 0;
}

bool IsDigit(char acValue) {
    return static_cast<unsigned char>(acValue - 48) <= 9;
}

VMAbcFile *Traits::GetFilePtr() const {
    return 0;
}

}}}  // namespace Scaleform::GFx::AS3

Scaleform::GFx::AS3::VMAppDomain &Scaleform::GFx::AS3::Traits::GetAppDomain() const {
    VMAbcFile *pVMAbcFile = const_cast<Traits *>(this)->GetFilePtr();
    if (pVMAbcFile)
        return pVMAbcFile->GetAppDomain();
    return pVM->GetSystemAppDomain();
}

namespace Scaleform { namespace GFx { namespace AS3 {

void VM::exec_coerce_a() {}

const Class &Traits::GetConstructor() const {
    if (!pConstructor)
        InitOnDemand();
    return *pConstructor;
}

Class &Traits::GetConstructor() {
    if (!pConstructor)
        InitOnDemand();
    return *pConstructor;
}

}}}  // namespace Scaleform::GFx::AS3

bool Scaleform::GFx::AS3::Value::IsValidWeakRef() const {
    bool bResult = true;
    if (IsWeakRef())
        bResult = Bonus.pWeakProxy->IsAlive();
    return bResult;
}

namespace Scaleform { namespace GFx { namespace AS3 {

void MovieRoot::NotifyGamePadAnalogEvent(const EventId *apEventId) {
    pStage->OnEvent(*apEventId);
}

void MovieRoot::NotifyQueueSetFocus(InteractiveObject *apInteractiveObject, unsigned int auiValue, FocusMovedType aeFocusMovedType) {
    pMovieImpl->TransferFocus(apInteractiveObject, auiValue, aeFocusMovedType);
}

void MovieRoot::NotifyTransferFocus(InteractiveObject *apInteractiveObject, InteractiveObject *apInteractiveObject2,
                                    unsigned int auiValue) {}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::Traits::ForEachChild_GC_Slot(Scaleform::GFx::AS3::RefCountCollector<328> *prcc,
    const Scaleform::GFx::AS3::Object &obj, void (*op)(Scaleform::GFx::AS3::RefCountCollector<328> *,
    const Scaleform::GFx::AS3::RefCountBaseGC<328> **)) const {
    unsigned __int64 size = GetSlotInfoNum();
    for (unsigned __int64 i = 0; i < size; ++i) {
        const SlotInfo &si = GetSlotInfo(AbsoluteIndex(i));
        si.ForEachChild_GC(prcc, obj, op);
    }
}

namespace Scaleform { namespace GFx { namespace AS3 {

typedef ThunkFunc0<Class, 1358, Value> TFunc_Class_Class_prototypeGet;
template <> const TFunc_Class_Class_prototypeGet::TMethod TFunc_Class_Class_prototypeGet::Method = &Class::prototypeGet;

typedef ThunkFunc0<Class, 1359, long> TFunc_Class_Class_lengthGet;
template <> const TFunc_Class_Class_lengthGet::TMethod TFunc_Class_Class_lengthGet::Method = &Class::lengthGet;

void MovieRoot::PrintObjectsReport(unsigned long aiValue, Log *apLog, const char *apString) {}

typedef ThunkFunc0<Class, 1360, ASString> TFunc_Class_Class_toString;
template <> const TFunc_Class_Class_toString::TMethod TFunc_Class_Class_toString::Method = &Class::toString;

void MovieRoot::GetObjectsTree(Array<Ptr<AmpMovieObjectDesc>, 2, ArrayDefaultPolicy> *apArray, MemoryHeap *apMemoryHeap) {}

void Object::GetDescendants(Instances::fl::XMLList &arXMLList, const Multiname &arMultiname) {}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::MovieRoot::SuspendGC(bool suspend) {
    (*(*MemContext).ASGC).SuspendGC(suspend);
}

void Scaleform::GFx::AS3::MovieRoot::ScheduleGC(unsigned int mode) {
    switch (mode) {
    case 0:
        mode = 8;
        break;
    case 1:
        mode = 16;
        break;
    case 2:
        mode = 32;
        break;
    default:
        mode = 0;
        break;
    }
    (*(*MemContext).ASGC).ScheduleCollect(mode);
}

namespace Scaleform { namespace GFx { namespace AS3 {

CallFrame &CallFrame::operator=(const CallFrame &arCallFrame) {
    if (this != &arCallFrame) {
        bool bDiscardResult = arCallFrame.DiscardResult;
        ACopy = true;
        DiscardResult = bDiscardResult;
        ScopeStackBaseInd = arCallFrame.ScopeStackBaseInd;
        CP = arCallFrame.CP;
        pRegisterFile = arCallFrame.pRegisterFile;
        pHeap = arCallFrame.pHeap;
        pFile = arCallFrame.pFile;
        MBIIndex = arCallFrame.MBIIndex;
        pSavedScope = arCallFrame.pSavedScope;
        OriginationTraits = arCallFrame.OriginationTraits;
        pScopeStack = arCallFrame.pScopeStack;
        PrevInitialStackPos = arCallFrame.PrevInitialStackPos;
        DefXMLNamespace = arCallFrame.DefXMLNamespace;
        PrevFirstStackPos = arCallFrame.PrevFirstStackPos;
        Invoker.Assign(arCallFrame.Invoker);
    }
    return *this;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {

bool Traits::Coerce(const Value &arValue, Value &arValue2) const {
    return CoerceValue(arValue, arValue2);
}

}}}}  // namespace Scaleform::GFx::AS3::ClassTraits

namespace Scaleform { namespace GFx { namespace AS3 {

void MovieRoot::Update(const EventId &arEventId) {}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::MovieRoot::OnMovieFocus(bool set) {
    if (set)
        mEventChains.Dispatch(EventId::Event_Activate);
    else
        mEventChains.Dispatch(EventId::Event_Deactivate);
}

namespace Scaleform { namespace GFx { namespace AS3 {

void MovieRoot::OnNextFrame() {
    mEventChains.QueueEvents(EventId::Event_EnterFrame);
}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::MovieRoot::SetExternalInterfaceRetVal(const Scaleform::GFx::Value &apArg2) {
    GFxValue2ASValue(apArg2, &ExternalIntfRetVal);
}

void Scaleform::GFx::AS3::Object::AddDynamicSlotValuePair(const Scaleform::GFx::AS3::Value &prop_name,
    const Scaleform::GFx::AS3::Value &v, Scaleform::GFx::AS3::SlotInfo::Attribute a) {
    ASString name((*pTraits).GetVM().GetStringManager().GetStringManager()->GetEmptyStringNode());
    if (prop_name.Convert2String(name))
        DynAttrs.Set(DynAttrsKey(name, a == SlotInfo::aDontEnum), v);
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits {

ASString Traits::GetName() const {
    return ITraits->GetName();
}

ASString Traits::GetQualifiedName(Traits::QNameFormat aeQNameFormat) const {
    return ITraits->GetQualifiedName(aeQNameFormat);
}

}}}}  // namespace Scaleform::GFx::AS3::ClassTraits

namespace Scaleform { namespace GFx { namespace AS3 {

void VM::exec_inclocal_ti(unsigned long aiValue) {
    ++RegisterFile[aiValue].value.VS._1.VInt;
}

void Object::Call(const Value &arValue, Value &arValue2, unsigned int auiValue, Value const *const aValueconstconst) {}

void VM::exec_inclocal_tu(unsigned long aiValue) {
    ++RegisterFile[aiValue].value.VS._1.VInt;
}

void Object::AS3Constructor(unsigned int auiValue, const Value *apValue) {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx {

void Value::ObjectInterface::SetUserData(void *apBuffer, ASUserData *apASUserData, bool abValue) {
    if (apBuffer)
        static_cast<AS3::Object *>(apBuffer)->SetUserData(pMovieRoot, apASUserData, abValue);
}

}}  // namespace Scaleform::GFx

namespace Scaleform { namespace GFx { namespace AS3 {

void VM::exec_declocal_ti(unsigned long aiValue) {
    --RegisterFile[aiValue].value.VS._1.VInt;
}

void VM::exec_declocal_tu(unsigned long aiValue) {
    --RegisterFile[aiValue].value.VS._1.VInt;
}

const SlotInfo *Object::InitializeOnDemand(const SlotInfo *apSlotInfo, const ASString &arASString,
                                           const Instances::fl::Namespace &arNamespace, unsigned __int64 &arValue) {
    return apSlotInfo;
}

Object::UserDataHolder::~UserDataHolder() {}

void Object::UserDataHolder::NotifyDestroy(Object *apObject) {
    if (pUserData) {
        pUserData->SetLastObjectValue(0, 0, false);
        pUserData->OnDestroy(pMovieView, apObject);
        pUserData = 0;
    }
}

VMAppDomain::~VMAppDomain() {}

}}}  // namespace Scaleform::GFx::AS3

Scaleform::GFx::AS3::ClassTraits::Traits **Scaleform::GFx::AS3::VMAppDomain::GetClassTrait(const Scaleform::GFx::ASString &name,
    const Scaleform::GFx::AS3::Instances::fl::Namespace &ns) {
    VMAppDomain *parent = ParentDomain;
    if (parent) {
        AS3::ClassTraits::Traits **pData = parent->GetClassTrait(name, ns);
        if (pData)
            return pData;
    }
    return ClassTraitsSet.Get(name, ns);
}

namespace Scaleform { namespace GFx { namespace AS3 {

ClassTraits::Traits **VMAppDomain::GetClassTraitNoParent(const ASString &arASString, const Instances::fl::Namespace &arNamespace) {
    return ClassTraitsSet.Get(arASString, arNamespace);
}

void VMAppDomain::GetMultinames(Array<SPtr<const Instances::fl::Namespace>, 2, ArrayDefaultPolicy> &arArray) const {
    ClassTraitsSet.GetMultinames(arArray);
    for (unsigned __int64 i = 0; i < ChildDomains.GetSize(); ++i)
        ChildDomains[i]->GetMultinames(arArray);
}

void VMAppDomain::ForEachChild_GC(RefCountCollector<328> *apRefCountCollector,
                                  void (*apValue)(RefCountCollector<328> *, const RefCountBaseGC<328> **)) const {
    for (unsigned __int64 i = 0; i < ChildDomains.GetSize(); ++i)
        ChildDomains[i]->ForEachChild_GC(apRefCountCollector, apValue);
}

Class::~Class() {}

void VM::exec_debug() {}

CheckResult Class::PreInit(const Value &arValue) const {
    return CheckResult(true);
}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::Class::InitPrototype(Scaleform::GFx::AS3::Object &obj) const {
    if (ParentClass)
        (*ParentClass).InitPrototype(obj);
    InitPrototypeFromVTable(obj, &Class::ConvertCheckType);
    AddConstructor(obj);
}

namespace Scaleform { namespace GFx { namespace AS3 {

bool VM::RemoveAppDomain(VMAppDomain &arVMAppDomain) {
    if (!LoadingAbcFile)
        return SystemDomain->RemoveChild(arVMAppDomain);
    return false;
}

void Class::lengthGet(long &arValue) {
    arValue = 1;
}

Class &Class::ApplyTypeArgs(unsigned int auiValue, const Value *apValue) {
    return *this;
}

}}}  // namespace Scaleform::GFx::AS3

unsigned __int64 Scaleform::GFx::AS3::VM::GetAllLoadedAbcFiles(Scaleform::Array<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::VMAbcFile>, 2, Scaleform::ArrayDefaultPolicy> *destArray) const {
    unsigned __int64 i = 0;
    if (!InDestructor) {
        unsigned __int64 size = VMAbcFilesWeak.GetSize();
        for (; i < size; ++i)
            destArray->PushBack(AS3::SPtr<VMAbcFile>(VMAbcFilesWeak.GetDataPtr()[i]));
    }
    return i;
}

Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2,
    Scaleform::ArrayDefaultPolicy> &Scaleform::GFx::AS3::TR::State::GetValueArray(Scaleform::GFx::AS3::TR::MergeSet ms) {
    Scaleform::ArrayDH<Value, 2, ArrayDefaultPolicy> *pArray = 0;
    switch (ms) {
    case msOpStack:
        pArray = &OpStack;
        break;
    case msScopeStack:
        pArray = &ScopeStack;
        break;
    case msRegisterFile:
        pArray = &Registers;
        break;
    }
    return *pArray;
}

namespace Scaleform { namespace GFx { namespace AS3 {

bool VM::NeedToStepInto(unsigned __int64 aiValue, VM::State &arState) {
    if (aiValue != CallStack.GetSize()) {
        arState = sStepInto;
        return true;
    }
    return false;
}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::Value::PickUnsafe(Scaleform::GFx::AS3::Object *v) {
    Flags = Flags & 0xFFFFFFEC | 0xC;
    VU kVU;
    kVU.VS._1.VStr = reinterpret_cast<ASStringNode *>(v);
    value = kVU;
}

void Scaleform::GFx::AS3::Value::PickUnsafe(Scaleform::GFx::AS3::Class *v) {
    Flags = Flags & 0xFFFFFFED | 0xD;
    VU kVU;
    kVU.VS._1.VStr = reinterpret_cast<ASStringNode *>(v);
    value = kVU;
}

void Scaleform::GFx::AS3::VM::UnregisterGlobalObject(Scaleform::GFx::AS3::Instances::fl::GlobalObject &go) {
    for (unsigned __int64 i = 0; i < GlobalObjects.GetSize(); ++i) {
        if (GlobalObjects[i] == &go) {
            GlobalObjects.RemoveAt(i);
            break;
        }
    }
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {

void State::exec_swap(bool abValue) {
    if (!abValue)
        pTracer->PushNewOpCode(Abc::Code::op_swap);
    SwapOp();
}

}}}}  // namespace Scaleform::GFx::AS3::TR

namespace Scaleform { namespace GFx { namespace AS3 {

MovieRoot::ActionQueueType::ActionQueueType(MemoryHeap *apMemoryHeap) {
    Entries[0].pInsertEntry = 0;
    Entries[0].pLastEntry = 0;
    Entries[0].pActionRoot = 0;
    Entries[1].pInsertEntry = 0;
    Entries[1].pLastEntry = 0;
    Entries[1].pActionRoot = 0;
    Entries[2].pInsertEntry = 0;
    Entries[2].pLastEntry = 0;
    Entries[2].pActionRoot = 0;
    Entries[3].pInsertEntry = 0;
    Entries[3].pLastEntry = 0;
    Entries[3].pActionRoot = 0;
    Entries[4].pInsertEntry = 0;
    Entries[4].pLastEntry = 0;
    Entries[4].pActionRoot = 0;
    Entries[5].pInsertEntry = 0;
    Entries[5].pLastEntry = 0;
    Entries[5].pActionRoot = 0;
    Entries[6].pInsertEntry = 0;
    Entries[6].pLastEntry = 0;
    Entries[6].pActionRoot = 0;
    pFreeEntry = 0;
    FreeEntriesCount = 0;
    pHeap = apMemoryHeap;
    ModId = 1;
}

MovieRoot::ActionEntry *MovieRoot::ActionQueueType::InsertEntry(MovieRoot::ActionLevel aeActionLevel) {
    MovieRoot::ActionEntry *pNewEntry = GetNewEntry();
    if (!Entries[aeActionLevel].pInsertEntry) {
        pNewEntry->pNextEntry = Entries[aeActionLevel].pActionRoot;
        Entries[aeActionLevel].pActionRoot = pNewEntry;
    } else {
        pNewEntry->pNextEntry = Entries[aeActionLevel].pInsertEntry->pNextEntry;
        Entries[aeActionLevel].pInsertEntry->pNextEntry = pNewEntry;
    }
    Entries[aeActionLevel].pInsertEntry = pNewEntry;
    if (!pNewEntry->pNextEntry)
        Entries[aeActionLevel].pLastEntry = pNewEntry;
    ++ModId;
    return pNewEntry;
}

MovieRoot::ActionEntry *MovieRoot::ActionQueueType::PrependEntry(MovieRoot::ActionLevel aeActionLevel) {
    MovieRoot::ActionEntry *pNewEntry = GetNewEntry();
    pNewEntry->pNextEntry = Entries[aeActionLevel].pActionRoot;
    MovieRoot::ActionEntry *pInsertEntry = Entries[aeActionLevel].pInsertEntry;
    Entries[aeActionLevel].pActionRoot = pNewEntry;
    if (!pInsertEntry)
        Entries[aeActionLevel].pInsertEntry = pNewEntry;
    if (!pNewEntry->pNextEntry)
        Entries[aeActionLevel].pLastEntry = pNewEntry;
    ++ModId;
    return pNewEntry;
}

MovieRoot::ActionQueueIterator::ActionQueueIterator(MovieRoot::ActionLevel aeActionLevel, MovieRoot::ActionQueueType *apActionQueueType,
                                                    MovieRoot::ActionEntry *apActionEntry) {
    pActionQueue = apActionQueueType;
    Level = aeActionLevel;
    pRootEntry = apActionEntry;
    ModId = 0;
    pLastEntry = 0;
    if (apActionEntry)
        pCurEntry = apActionEntry->pNextEntry;
    else
        pCurEntry = apActionQueueType->Entries[aeActionLevel].pActionRoot;
}

MovieRoot::ActionQueueIterator::~ActionQueueIterator() {
    if (pLastEntry)
        pActionQueue->AddToFreeList(pLastEntry);
}

}}}  // namespace Scaleform::GFx::AS3

const Scaleform::GFx::AS3::MovieRoot::ActionEntry *Scaleform::GFx::AS3::MovieRoot::ActionQueueIterator::getNext() {
    if (pActionQueue->ModId != ModId) {
        ModId = pActionQueue->ModId;
        pCurEntry = pRootEntry ? pRootEntry->pNextEntry : pActionQueue->Entries[Level].pActionRoot;
    }
    ActionEntry *cur = pCurEntry;
    if (cur) {
        if (cur == pActionQueue->Entries[Level].pInsertEntry) {
            ActionEntry *next = cur->pNextEntry;
            pActionQueue->Entries[Level].pInsertEntry = next ? next : pRootEntry;
        }
        if (pCurEntry == pActionQueue->Entries[Level].pActionRoot) {
            pActionQueue->Entries[Level].pActionRoot = pCurEntry->pNextEntry;
        } else if (pRootEntry)
            pRootEntry->pNextEntry = pCurEntry->pNextEntry;
        pCurEntry = pCurEntry->pNextEntry;
    }
    if (!pActionQueue->Entries[Level].pActionRoot) {
        pActionQueue->Entries[Level].pInsertEntry = 0;
        pActionQueue->Entries[Level].pLastEntry = 0;
    }
    if (pLastEntry) {
        pLastEntry->pNextEntry = 0;
        pActionQueue->AddToFreeList(pLastEntry);
        ++pActionQueue->ModId;
        ModId = pActionQueue->ModId;
    }
    pLastEntry = cur;
    return cur;
}

void Scaleform::GFx::AS3::MovieRoot::AddScriptableMovieClip(Scaleform::GFx::DisplayObjContainer *pspr) {
    if (!pspr->GetParent()) {
        pspr->AddToPlayList();
        int status = pspr->CheckAdvanceStatus(pspr->IsOptAdvListFlagSet() && !pspr->IsMarkedToRemoveFromOptimizedPlayList());
        if (status != -1) {
            if (status == 1)
                pspr->AddToOptimizedPlayList();
        } else {
            pspr->MarkToRemoveFromOptimizedPlayList();
        }
    }
}

void Scaleform::GFx::AS3::MovieRoot::NotifyAccelerometerEvent(const Scaleform::GFx::EventId *id, int evtIdAcc) {
    if (AccelerometerArray.GetPtr()) {
        for (unsigned __int64 i = AccelerometerArray.GetPtr()->GetSize() - 1; static_cast<__int64>(i) >= 0; --i) {
            AS3::Instances::fl_sensors::Accelerometer *acc = AccelerometerArray.GetPtr()->GetDataPtr()[i];
            if (!acc) {
                AccelerometerArray.GetPtr()->RemoveAt(i);
            } else if (acc->AccelerometerId == evtIdAcc) {
                acc->Dispatch(*id, 0);
                break;
            }
        }
    }
}

void Scaleform::GFx::AS3::MovieRoot::NotifyGeolocationEvent(const Scaleform::GFx::EventId *id, int evtIdGeo) {
    if (GeolocationArray.GetPtr()) {
        for (unsigned __int64 i = GeolocationArray.GetPtr()->GetSize() - 1; static_cast<__int64>(i) >= 0; --i) {
            AS3::Instances::fl_sensors::Geolocation *geo = GeolocationArray.GetPtr()->GetDataPtr()[i];
            if (!geo) {
                GeolocationArray.GetPtr()->RemoveAt(i);
            } else if (geo->GeolocationId == evtIdGeo) {
                geo->Dispatch(*id, 0);
                break;
            }
        }
    }
}

namespace Scaleform { namespace GFx { namespace AS3 {

LoadQueueEntryMT_LoadMovie::~LoadQueueEntryMT_LoadMovie() {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {

void State::exec_jump(unsigned __int64 &arValue) {
    Tracer *pTracer2 = pTracer;
    pTracer2->PushNewOpCode(Abc::Code::op_jump);
    pTracer2->StoreOffset(arValue, *this, Abc::ReadS24(pTracer2->pCode, arValue), -1);
    pTracer2->AddBlock(*this, arValue, Block::tDead, true);
}

}}}}  // namespace Scaleform::GFx::AS3::TR

void Scaleform::GFx::AS3::VM::FindProperty(Scaleform::GFx::AS3::PropRef &result, const Scaleform::GFx::AS3::Multiname &mn,
    const Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy> &ss,
    Scaleform::GFx::AS3::VMAppDomain &appDomain) {
    AS3::FindScopeProperty(result, *this, GetScopeStackBaseInd(), GetScopeStack(), mn);
    if (!result.IsFound() && !ss.IsEmpty())
        AS3::FindScopeProperty(result, *this, 0, ss, mn);
    if (!result.IsFound()) {
        const AS3::ClassTraits::Traits *ctr = GetRegisteredClassTraits(mn, appDomain);
        AS3::FindGOProperty(result, *this, GetGlobalObjects(), mn, ctr);
    }
}

namespace Scaleform { namespace GFx { namespace AS3 {

bool LoadQueueEntryMT_LoadMovie::IsPreloadingFinished() {
    return pPreloadTask->IsDone();
}

bool MovieRoot::GetRootFilePath(String *apString) const {
    if (!pMovieImpl->pMainMovie) {
        apString->Clear();
        return false;
    }
    *apString = pMovieImpl->pMainMovieDef->GetFileURL();
    if (!URLBuilder::ExtractFilePath(apString)) {
        apString->Clear();
        return false;
    }
    return true;
}

void VM::exec_debugline(CallFrame &arCallFrame, unsigned long aiValue) {}

void VM::exec_debugfile(CallFrame &arCallFrame, unsigned long aiValue) {}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {

Block::Block(unsigned __int64 aiValue) : IsInitialized(1), Type(0), State(0), From(aiValue), CurOpStackSize(0) {}

Block::~Block() {}

}}}}  // namespace Scaleform::GFx::AS3::TR

void Scaleform::GFx::AS3::MovieRoot::GetMouseCursorTypeString(Scaleform::GFx::ASString &result, unsigned int cursorType) const {
    switch (cursorType) {
    case 0:
        result = GetStringManager()->CreateConstString("arrow");
        break;
    case 1:
        result = GetStringManager()->CreateConstString("hand");
        break;
    case 2:
        result = GetStringManager()->CreateConstString("ibeam");
        break;
    case 3:
        result = GetStringManager()->CreateConstString("button");
        break;
    default:
        result = GetStringManager()->CreateConstString("auto");
        break;
    }
}

namespace Scaleform { namespace GFx { namespace AS3 {

void MemoryContextImpl::HeapLimit::OnFreeSegment(MemoryHeap *apMemoryHeap, unsigned __int64 aiValue) {
    if (CurrentLimit > UserLevelLimit && CurrentLimit > aiValue) {
        CurrentLimit -= aiValue;
        apMemoryHeap->SetLimit(CurrentLimit);
    }
}

void MemoryContextImpl::HeapLimit::Reset(MemoryHeap *apMemoryHeap) {
    Collect(apMemoryHeap);
    apMemoryHeap->SetLimit(0x20000);
    CurrentLimit = apMemoryHeap->GetLimit();
}

}}}  // namespace Scaleform::GFx::AS3

Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Namespace> Scaleform::GFx::AS3::VM::MakeInternedNamespace(Scaleform::GFx::AS3::Abc::NamespaceKind flags, const Scaleform::StringDataPtr &pair) const {
    ASStringManager *manager = StringManagerRef.GetStringManager();
    ASStringNode *ref = manager->CreateStringNode(pair.Begin(), pair.GetSize());
    ++ref->RefCount;
    Scaleform::Pickable<AS3::Instances::fl::Namespace> kPickable = const_cast<VM *>(this)->MakeInternedNamespace(flags,
        *reinterpret_cast<const ASString *>(&ref));
    ASStringNode *local = ref;
    if (!--local->RefCount)
        local->ReleaseNode();
    return kPickable;
}

namespace Scaleform { namespace GFx { namespace AS3 {

bool VM::IsNumericType(const ClassTraits::Traits &arTraits) const {
    return &arTraits == TraitsInt || &arTraits == TraitsUint || &arTraits == TraitsNumber;
}

TR::Block *Tracer::GetBlock(unsigned __int64 aiValue) {
    TR::Block *pLast = Blocks.GetLast();
    for (; pLast; pLast = pLast->pPrev) {
        if (aiValue >= pLast->GetFrom())
            break;
    }
    return pLast;
}

bool VM::IsPrimitiveType(const ClassTraits::Traits &arTraits) const {
    return &arTraits == TraitsBoolean || &arTraits == TraitsString || &arTraits == TraitsInt || &arTraits == TraitsUint ||
        &arTraits == TraitsNumber;
}

void Tracer::SkipOrigOpCode(unsigned __int64 &arValue, unsigned __int64 aiValue) {
    if (arValue < CodeEnd) {
        OrigOpcodePos.PushBack(arValue);
        Orig2newPosMap[arValue] = MI.OpCode.GetSize();
    }
    arValue = aiValue;
}

Abc::Code::OpCode Tracer::GetOrigPrevOpCode(unsigned __int64 aiValue) const {
    if (OrigOpcodePos.GetSize() > aiValue)
        return static_cast<Abc::Code::OpCode>(pCode[OrigOpcodePos[OrigOpcodePos.GetSize() - aiValue + -1]]);
    return Abc::Code::op_nop;
}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::VM::GetCodeFileName(Scaleform::GFx::ASString &result) const {
    const String &name = CallStack.Back().GetFile().GetAbcFile().GetName();
    result.AssignNode(result.GetManager()->CreateStringNode(name.ToCStr(), name.GetSize()));
}

namespace Scaleform { namespace GFx { namespace AS3 {

void Tracer::JoinSNodesNoAssignment(unsigned __int64 aiValue, Value &arValue, const Value &arValue2, TR::MergeSet aeMergeSet) {}

void Tracer::JoinSNodesAssign(Value &arValue, const Value &arValue2) const {
    arValue.Assign(arValue2);
}

void VM::ThrowError(const VM::Error &arError) {
    ThrowErrorInternal(arError, fl::ErrorTI);
}

void VM::ThrowEvalError(const VM::Error &arError) {
    ThrowErrorInternal(arError, fl::EvalErrorTI);
}

void VM::ThrowRangeError(const VM::Error &arError) {
    ThrowErrorInternal(arError, fl::RangeErrorTI);
}

void VM::ThrowReferenceError(const VM::Error &arError) {
    ThrowErrorInternal(arError, fl::ReferenceErrorTI);
}

void VM::ThrowSecurityError(const VM::Error &arError) {
    ThrowErrorInternal(arError, fl::SecurityErrorTI);
}

void VM::ThrowSyntaxError(const VM::Error &arError) {
    ThrowErrorInternal(arError, fl::SyntaxErrorTI);
}

void VM::ThrowTypeError(const VM::Error &arError) {
    ThrowErrorInternal(arError, fl::TypeErrorTI);
}

void VM::ThrowURIError(const VM::Error &arError) {
    ThrowErrorInternal(arError, fl::URIErrorTI);
}

void VM::ThrowVerifyError(const VM::Error &arError) {
    ThrowErrorInternal(arError, fl::VerifyErrorTI);
}

void VM::ThrowUninitializedError(const VM::Error &arError) {
    ThrowErrorInternal(arError, fl::UninitializedErrorTI);
}

void VM::ThrowArgumentError(const VM::Error &arError) {
    ThrowErrorInternal(arError, fl::ArgumentErrorTI);
}

void VM::ThrowMemoryError(const VM::Error &arError) {
    ThrowErrorInternal(arError, fl_errors::MemoryErrorTI);
}

int Tracer::GetNextU30(unsigned __int64 aiValue) const {
    unsigned __int64 uiValue = OrigOpcodePos[OrigOpcodePos.GetSize() - aiValue + -1] + 1;
    return Abc::ReadU30(pCode, uiValue);
}

CheckResult Object::DeleteProperty(const Multiname &arMultiname) {
    if (pTraits->IsDynamic())
        return DeleteDynamicSlotValuePair(arMultiname);
    return CheckResult(false);
}

void Tracer::EmitGetAbsSlot(TR::State &arState, unsigned __int64 aiValue) {
    PushNewOpCode(Abc::Code::op_getabsslot, static_cast<unsigned int>(aiValue) + 1);
}

void Tracer::EmitSetAbsSlot(TR::State &arState, const SlotInfo &arSlotInfo, const Traits *apTraits, unsigned __int64 aiValue) {
    PushNewOpCode(Abc::Code::op_setabsslot, static_cast<unsigned int>(aiValue) + 1);
}

void Tracer::EmitInitAbsSlot(TR::State &arState, unsigned __int64 aiValue) {
    PushNewOpCode(Abc::Code::op_initabsslot, static_cast<unsigned int>(aiValue) + 1);
}

void Tracer::EmitGetOuterScope(TR::State &arState, unsigned __int64 aiValue) {
    PushNewOpCode(Abc::Code::op_getouterscope, aiValue);
}

bool Tracer::OnOpCode(unsigned __int64 aiValue) {
    return false;
}

}}}  // namespace Scaleform::GFx::AS3

void Scaleform::GFx::AS3::Tracer::PopNewOpCode() {
    unsigned __int64 pos = NewOpcodePos.Back();
    NewOpcodePos.PopBack(1);
    MI.OpCode.Resize(pos);
}

namespace Scaleform { namespace GFx { namespace AS3 {

unsigned __int64 Tracer::GetNewOpCode() const {
    return MI.OpCode[MI.OpCode.GetSize() + -1];
}

bool Tracer::IsOrigConstruct(Abc::Code::OpCode aeOpCode) {
    bool bResult = false;
    if (aeOpCode == Abc::Code::op_construct || static_cast<unsigned int>(aeOpCode - 73) <= 1)
        bResult = true;
    return bResult;
}

}}}  // namespace Scaleform::GFx::AS3
