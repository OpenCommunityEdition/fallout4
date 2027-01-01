#include "bscore/memoryheap.h"
#include "scaleform/gfx/as3/abc/as3_abc.h"
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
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
#include "scaleform/gfx/as3/as3_gc.h"
#include "scaleform/gfx/as3/as3_gfxvalueimpl.local.h"
#include "scaleform/gfx/as3/as3_instance.h"
#include "scaleform/gfx/as3/as3_intervaltimer.h"
#include "scaleform/gfx/as3/as3_movieroot.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/as3_slot.h"
#include "scaleform/gfx/as3/as3_socketbuffer.h"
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
#include "scaleform/gfx/as3/obj/as3_obj_int.h"
#include "scaleform/gfx/as3/obj/as3_obj_number.h"
#include "scaleform/gfx/as3/obj/as3_obj_string.h"
#include "scaleform/gfx/as3/obj/as3_obj_uint.h"
#include "scaleform/gfx/as3/obj/as3_obj_xml.h"
#include "scaleform/gfx/as3/obj/as3_obj_xmllist.h"
#include "scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h"
#include "scaleform/gfx/gfx_asmovierootbase.h"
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
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_arraypaged.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_string.h"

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
                           aResourceId) {
    pRoot = 0;
}

FrameCounter::~FrameCounter() {}

int SocketBuffer::Seek(int aiValue, int aiValue2) {
    readPosition = aiValue;
    return aiValue;
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

Traits::~Traits() {}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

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

AvmBitmap::~AvmBitmap() {
    if (pDefImpl)
        pASRoot->GetMovieImpl()->AddMovieDefToKillList(pDefImpl);
    AvmObjOffset = 0;
}

__int64 SocketBuffer::LSeek(__int64 aiValue, int aiValue2) {
    return Seek(aiValue, aiValue2);
}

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

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {

void StackReader::CheckObject(const Value &arValue) const {}

}}}}  // namespace Scaleform::GFx::AS3::TR

namespace Scaleform { namespace GFx { namespace AS3 {

unsigned long UserDefinedFunction::GetMaxParamNum() const {
    return 4095;
}

void AvmInteractiveObj::CloneInternalData(const InteractiveObject *apInteractiveObject) {}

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

void VM::exec_nop() {}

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

CheckResult XMLSupportImpl::EqualsXMLList(bool &arValue, Instances::fl::XMLList &arXMLList, const Value &arValue2) const {
    return arXMLList.Equals(arValue, arValue2);
}

}}}  // namespace Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {

void Prototype::MakeObject(Value &arValue, Traits &arTraits) {}

}}}}  // namespace Scaleform::GFx::AS3::InstanceTraits

namespace Scaleform { namespace GFx { namespace AS3 {

bool AvmButton::OnButtonKeyEvent(const EventId &arEventId, int *apValue) {
    return true;
}

int SocketBuffer::GetReadPosition() {
    return readPosition;
}

Stage::~Stage() {}

int SocketBuffer::SeekToBegin() {
    return Seek(0, 0);
}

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

void AvmBitmap::SetResourceMovieDef(MovieDefImpl *apMovieDefImpl) {
    pDefImpl = apMovieDefImpl;
}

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

void VMAbcFile::Finalize_GC() {
    UnRegister();
}

MemoryHeap *AvmDisplayObj::GetHeap() const {
    return pDispObj->GetASMovieRoot()->GetMovieImpl()->pHeap;
}

Stage *AvmDisplayObj::GetStage() {
    return reinterpret_cast<Stage *>(pDispObj->GetASMovieRoot()[8].GetASSupport());
}

AvmMovieClip::~AvmMovieClip() {}

void AvmDisplayObj::SetAppDomain(VMAppDomain &arVMAppDomain) {
    if (VMAppDomain::IsEnabled())
        AppDomain = &arVMAppDomain;
}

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

void MovieRoot::NotifyGamePadAnalogEvent(const EventId *apEventId) {
    pStage->OnEvent(*apEventId);
}

void MovieRoot::NotifyQueueSetFocus(InteractiveObject *apInteractiveObject, unsigned int auiValue, FocusMovedType aeFocusMovedType) {
    pMovieImpl->TransferFocus(apInteractiveObject, auiValue, aeFocusMovedType);
}

void MovieRoot::NotifyTransferFocus(InteractiveObject *apInteractiveObject, InteractiveObject *apInteractiveObject2,
                                    unsigned int auiValue) {}

void MovieRoot::PrintObjectsReport(unsigned long aiValue, Log *apLog, const char *apString) {}

void MovieRoot::GetObjectsTree(Array<Ptr<AmpMovieObjectDesc>, 2, ArrayDefaultPolicy> *apArray, MemoryHeap *apMemoryHeap) {}

void Object::GetDescendants(Instances::fl::XMLList &arXMLList, const Multiname &arMultiname) {}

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

void MovieRoot::OnNextFrame() {
    mEventChains.QueueEvents(EventId::Event_EnterFrame);
}

}}}  // namespace Scaleform::GFx::AS3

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

bool VM::NeedToStepInto(unsigned __int64 aiValue, VM::State &arState) {
    if (aiValue != CallStack.GetSize()) {
        arState = sStepInto;
        return true;
    }
    return false;
}

}}}  // namespace Scaleform::GFx::AS3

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

void Tracer::EmitGetOuterScope(TR::State &arState, unsigned __int64 aiValue) {
    PushNewOpCode(Abc::Code::op_getouterscope, aiValue);
}

bool Tracer::OnOpCode(unsigned __int64 aiValue) {
    return false;
}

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
