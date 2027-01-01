#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

class BSScaleformImageLoader;
class BSScaleformManager;
class BSScaleformRenderer;
class BSScaleformTranslator;
class IMenu;
struct SFRendererInitializedEvent;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T> class BSStaticStringT;
namespace Scaleform { namespace GFx { class DrawTextManager; class Loader; class MovieDef; }}

class BSScaleformManager : public BSTSingletonSDM<BSScaleformManager, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<SFRendererInitializedEvent> {
public:
    BSScaleformManager();
    virtual ~BSScaleformManager();
    bool LoadMovie(IMenu & arMenu, Scaleform::Ptr<Scaleform::GFx::Movie> & aspMovie, const char * apMenuName, const char * apMenuObjPath, Scaleform::GFx::Movie::ScaleModeType aeScaleMode, float afBackgroundAlpha);
    void SetTranslator(BSScaleformTranslator * apTranslator);
    BSScaleformRenderer * QRenderer() { return pRenderer; }
    void GetTextManager(Scaleform::Ptr<Scaleform::GFx::DrawTextManager> & aspTextManager);
    BSScaleformImageLoader * QImageLoader() { return spImageLoader; }
    float GetScreenSafeX() const;
    float GetScreenSafeY() const;
    bool IsNameValid(const char * apName);
    virtual BSEventNotifyControl ProcessEvent(const SFRendererInitializedEvent &, BSTEventSource<SFRendererInitializedEvent> *);
    void ChangeMovieToDynamicViewport(Scaleform::GFx::Movie & arMovie);
protected:
    bool GetMovieFilename(const char * apMenuName, BSStaticStringT<260> & arFilepath);
    bool LoadMovieDef(Scaleform::Ptr<Scaleform::GFx::MovieDef> & aspMovieDef, const char * apMovieName);
    void InitMovieViewport(Scaleform::GFx::Movie & arMovie, const float afDynamicWidthRatio, const float afDynamicHeightRatio);
    void ParseFontConfig();
    void SetupTextManager(Scaleform::GFx::MovieDef * apFontLib);
    bool IsNameValidANSI(const char * astrName);
    bool IsNameValidUTF8(const char * astrName);
    Scaleform::GFx::Loader * pLoader;  // 0x10
    BSScaleformRenderer * pRenderer;  // 0x18
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> spTextManager;  // 0x20
    Scaleform::Ptr<BSScaleformImageLoader> spImageLoader;  // 0x28
    BSStringT<char, -1, DynamicMemoryManagementPol> ValidNameChars;  // 0x30
#ifdef BETAVERSION   // only for the debug pages
public:
    void SetTextManagerToThisThread();
#endif
};
