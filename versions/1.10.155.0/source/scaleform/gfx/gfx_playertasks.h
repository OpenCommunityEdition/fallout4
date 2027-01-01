#pragma once
#include "scaleform/gfx/gfx_taskmanager.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace GFx { class LoadBinaryTask; class LoadQueueEntry; class LoadQueueEntryMT; class LoadStates; class LoadVarsTask; class MovieDefImpl; class MovieImpl; }}

namespace Scaleform {

namespace GFx {

class LoadQueueEntry : public Scaleform::NewOverrideBase<327> {
public:
    enum LoadTypeFlags {
        LTF_None,
        LTF_UnloadFlag,
        LTF_LevelFlag,
        LTF_VarsFlag = 4,
        LTF_XMLFlag = 8,
        LTF_CSSFlag = 16,
        LTF_BinaryFlag = 32,
    };
    enum LoadType {
        LT_LoadMovie,
        LT_UnloadMovie,
        LT_LoadLevel,
        LT_UnloadLevel,
        LT_LoadXML = 8,
        LT_LoadCSS = 16,
        LT_LoadText = 4,
        LT_LoadBinary = 32,
    };
    enum LoadMethod {
        LM_None,
        LM_Get,
        LM_Post,
    };
    virtual ~LoadQueueEntry() {}
    void PConstruct(Scaleform::GFx::LoadQueueEntry::LoadType aeLoadType, const Scaleform::String &arString, Scaleform::GFx::LoadQueueEntry::LoadMethod aeLoadMethod, bool abValue) {
        Type = aeLoadType;
        Method = aeLoadMethod;
        pNext = 0;
        URL = arString;
        EntryTime = 0xFFFFFFFF;
        QuietOpen = abValue;
        Canceled = false;
    }
    LoadQueueEntry(const Scaleform::String & url, Scaleform::GFx::LoadQueueEntry::LoadMethod method, bool loadingVars, bool quietOpen) {
        if (loadingVars)
            Type = LT_LoadText;
        else
            Type = *url.ToCStr() == 0 ? LT_UnloadMovie : LT_LoadMovie;
        Method = method;
        pNext = NULL;
        URL = url;
        QuietOpen = quietOpen;
        EntryTime = ~0u;
        Canceled = false;
    }

    Scaleform::GFx::LoadQueueEntry * GetNext() const { return pNext; }
private:
    Scaleform::GFx::LoadQueueEntry * pNext;  // 0x8
public:
    Scaleform::GFx::LoadQueueEntry::LoadType Type;  // 0x10
    Scaleform::GFx::LoadQueueEntry::LoadMethod Method;  // 0x14
    Scaleform::String URL;  // 0x18
    unsigned long EntryTime;  // 0x20
    bool QuietOpen;  // 0x24
    bool Canceled;  // 0x25
};

class LoadQueueEntryMT : public Scaleform::NewOverrideBase<327> {
public:
    virtual ~LoadQueueEntryMT();
    virtual bool LoadFinished() = 0;
    virtual bool IsPreloadingFinished() { return true; }
    LoadQueueEntryMT(Scaleform::GFx::LoadQueueEntry *, Scaleform::GFx::MovieImpl *);
    void Cancel();
    Scaleform::GFx::LoadQueueEntry * GetQueueEntry() const { return pQueueEntry; }
    Scaleform::GFx::LoadQueueEntryMT * GetNext() const { return pNext; }
    Scaleform::GFx::LoadQueueEntryMT * GetPrev() const;
protected:
    Scaleform::GFx::LoadQueueEntryMT * pNext;  // 0x8
    Scaleform::GFx::LoadQueueEntryMT * pPrev;  // 0x10
    Scaleform::GFx::MovieImpl * pMovieImpl;  // 0x18
    Scaleform::GFx::LoadQueueEntry * pQueueEntry;  // 0x20
};

class MoviePreloadTask : public Scaleform::GFx::Task {
public:
    MoviePreloadTask(Scaleform::GFx::MovieImpl *, const Scaleform::String &, bool, bool);
    virtual void Execute();
    Scaleform::GFx::MovieDefImpl * GetMoiveDefImpl();
    bool IsDone() const;
private:
    Scaleform::Ptr<Scaleform::GFx::LoadStates> pLoadStates;  // 0x18
    unsigned int LoadFlags;  // 0x20
    Scaleform::String Level0Path;  // 0x28
    Scaleform::String Url;  // 0x30
    Scaleform::String UrlStrGfx;  // 0x38
    Scaleform::Ptr<Scaleform::GFx::MovieDefImpl> pDefImpl;  // 0x40
    volatile unsigned int Done;  // 0x48
};

class LoadVarsTask : public Scaleform::GFx::Task {
public:
    LoadVarsTask(Scaleform::GFx::LoadStates *, const Scaleform::String &, const Scaleform::String &);
    virtual void Execute();
    bool GetData(Scaleform::String *, int *, bool *) const;
private:
    Scaleform::Ptr<Scaleform::GFx::LoadStates> pLoadStates;  // 0x18
    Scaleform::String Level0Path;  // 0x20
    Scaleform::String Url;  // 0x28
    Scaleform::String Data;  // 0x30
    int FileLen;  // 0x38
    volatile unsigned int Done;  // 0x3c
    bool Succeeded;  // 0x40
};

class LoadQueueEntryMT_LoadVars : public Scaleform::GFx::LoadQueueEntryMT {
public:
    LoadQueueEntryMT_LoadVars(Scaleform::GFx::LoadQueueEntry *, Scaleform::GFx::MovieImpl *);
    virtual ~LoadQueueEntryMT_LoadVars();
    virtual bool LoadFinished();
private:
    Scaleform::Ptr<Scaleform::GFx::LoadVarsTask> pTask;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::LoadStates> pLoadStates;  // 0x30
};

class LoadBinaryTask : public Scaleform::GFx::Task {
public:
    LoadBinaryTask(Scaleform::GFx::LoadStates *, const Scaleform::String &, const Scaleform::String &);
    virtual void Execute();
    bool GetData(Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> *, int *, bool *) const;
private:
    Scaleform::Ptr<Scaleform::GFx::LoadStates> pLoadStates;  // 0x18
    Scaleform::String Level0Path;  // 0x20
    Scaleform::String Url;  // 0x28
    Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> Data;  // 0x30
    int FileLen;  // 0x48
    volatile unsigned int Done;  // 0x4c
    bool Succeeded;  // 0x50
};

class LoadQueueEntryMT_LoadBinary : public Scaleform::GFx::LoadQueueEntryMT {
public:
    LoadQueueEntryMT_LoadBinary(Scaleform::GFx::LoadQueueEntry *, Scaleform::GFx::MovieImpl *);
    virtual ~LoadQueueEntryMT_LoadBinary();
    virtual bool LoadFinished();
private:
    Scaleform::Ptr<Scaleform::GFx::LoadBinaryTask> pTask;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::LoadStates> pLoadStates;  // 0x30
};

}  // namespace GFx

}  // namespace Scaleform
