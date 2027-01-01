#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/asyncoperationproxy.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/fixedvector.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/language.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/legal/legalformat.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"
#include "sdk/sdkenums.h"

namespace bnet {

class HttpResponseInfo;
class LegalDocument;
class User;

namespace Legal {

typedef Callback<UniquePtr<_impl::FixedVector<LegalDocument, 5> >, HttpResponseInfo> DocumentListCallback;
typedef Callback<bool, HttpResponseInfo> BoolCallback;

AsyncOperationProxy ListLegalDocuments(Language language, const DocumentFormat &format, Country country, bool downloadContent,
                                       const DocumentListCallback &callback);
AsyncOperationProxy ListUnacceptedLegalDocuments(const User &user, Language language, const DocumentFormat &format, Country country,
                                                 bool downloadContent, const DocumentListCallback &callback);
AsyncOperationProxy AcceptLegalDocument(const User &user, int documentId, const BoolCallback &callback);

}  // namespace Legal

}  // namespace bnet
