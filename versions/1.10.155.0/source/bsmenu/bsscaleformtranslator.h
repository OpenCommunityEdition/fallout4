#pragma once
#include "bsmenu/bstranslator.h"
#include "scaleform/gfx/gfx_loader.h"

template <class T> class BSStreamParser;

class BSScaleformTranslator : public Scaleform::GFx::Translator {
public:
    virtual ~BSScaleformTranslator();
    void AddTranslations(BSStreamParser<wchar_t> & arParser);
    virtual void Translate(Scaleform::GFx::Translator::TranslateInfo * ptranslateInfo);
protected:
    void OverwriteTranslationFile();
    BSTranslator Translator;  // 0x20
};
