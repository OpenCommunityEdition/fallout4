// @f4 0x141329920
// <lambda_8d8b4e2798abf87307a0f1a2cd8e39d1>::operator()   bgsgamescriptinventoryeventhandler.cpp:282
#include "f4_common.h"

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t aFormID);
};

struct InventoryErrorFunctor;

namespace BSScript
{
    class ICachedErrorMessage;

    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0
        };

    private:
        void PostCachedError(const ICachedErrorMessage& aMessage, Severity aSeverity);
        friend struct ::InventoryErrorFunctor;
    };
}

extern const void* const DAT_142d90188[];
void BSScript_ICachedErrorMessage_ctor(void* message);
void BSFixedString_ctor(void* str);
void BSFixedString_dtor(void* str);
void BSScript_ICachedErrorMessage_dtor(void* message);

struct InnerCapture
{
    void* owner;
    TESForm* form;
};

struct CachedErrorMessageImpl
{
    const void* const* vtable;
    InnerCapture* capture;
    const char* cachedText;

    CachedErrorMessageImpl(InnerCapture* aCapture)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        vtable = DAT_142d90188;
        capture = aCapture;
        BSFixedString_ctor(&cachedText);
    }

    ~CachedErrorMessageImpl()
    {
        BSFixedString_dtor(&cachedText);
        BSScript_ICachedErrorMessage_dtor(this);
    }
};

struct InventoryErrorFunctor
{
    BSScript::ErrorLogger* logger;
    void** holder;

    int lambda_8d8b4e27_op_call(uint32_t aFormID) const;
};

int InventoryErrorFunctor::lambda_8d8b4e27_op_call(uint32_t aFormID) const
{
    TESForm* form = TESForm::GetFormByNumericID(aFormID);
    void* owner = *holder;
    BSScript::ErrorLogger* log = logger;

    InnerCapture capture;
    capture.form = form;
    capture.owner = owner;

    CachedErrorMessageImpl message(&capture);
    log->PostCachedError(*reinterpret_cast<const BSScript::ICachedErrorMessage*>(&message), BSScript::ErrorLogger::kInfo);
    return 1;
}
