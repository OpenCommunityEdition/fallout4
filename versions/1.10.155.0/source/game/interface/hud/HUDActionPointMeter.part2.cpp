#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x140a03790
// HUDActionPointMeter::ProcessHUDMessage   hudactionpointmeter.cpp:113
namespace f4m_140a037a0 {
namespace Scaleform { namespace GFx {
class Value { public:
    class ObjectInterface { public: void ObjectRelease(Value*,void*); bool PushBack(void*,const Value&); };
    ObjectInterface* interface; unsigned type; union { void* object; double number; }; size_t auxiliary;
    Value():interface(0),type(0){} Value(double n):interface(0),type(5),number(n){}
    ~Value(){ if (static_cast<unsigned char>(type>>6)&1) interface->ObjectRelease(this,object); }
    bool PushBack(const Value& v){ return interface->PushBack(object,v); }
};
class Movie { public: void CreateArray(Value*); };
} }
class BSGFxObject { public: Scaleform::GFx::Movie& GetParentMovie(); bool Invoke(const char*,Scaleform::GFx::Value*,const Scaleform::GFx::Value*,unsigned); };
class HUDDataBase { public: char baseData[32]; unsigned type; };
class SegmentData : public HUDDataBase { public: unsigned alignStorage; unsigned flags; union { const float* heap; float small[16]; }; unsigned count;
    const float* data() const { return (flags & 0x80000000u) ? small : heap; }
    const float* begin() const { if(!count) return 0; return data(); } const float* end() const { if(!count) return 0; return data()+count; }
};
class HUDActorValueMeterBase { protected: virtual bool ProcessHUDMessage(const HUDDataBase&); BSGFxObject display; };
class HUDActionPointMeter : public HUDActorValueMeterBase { virtual bool ProcessHUDMessage(const HUDDataBase&); };
// src: PC_PDB_2019 0x140a037a0
bool HUDActionPointMeter::ProcessHUDMessage(const HUDDataBase& message) {
    bool handled=HUDActorValueMeterBase::ProcessHUDMessage(message);
    if(!handled && message.type==2) {
        Scaleform::GFx::Value gfxsegmentArray;
        display.GetParentMovie().CreateArray(&gfxsegmentArray);
        const SegmentData& segments=static_cast<const SegmentData&>(message);
        for(const float* i=segments.begin(), *end=segments.end();i!=end;++i) {
            Scaleform::GFx::Value gfxdata(*i);
            gfxsegmentArray.PushBack(gfxdata);
        }
        display.Invoke("AddSegments",0,&gfxsegmentArray,1);
        handled=true;
    }
    return handled;
}
}   // namespace f4m_140a037a0
