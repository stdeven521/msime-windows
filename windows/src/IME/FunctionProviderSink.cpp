#include "Private.h"
#include "MetasequoiaIME.h"
#include "SearchCandidateProvider.h"

//+---------------------------------------------------------------------------
//
// _InitFunctionProviderSink
//
//----------------------------------------------------------------------------

BOOL CMetasequoiaIME::_InitFunctionProviderSink()
{
    ITfSourceSingle *pSourceSingle = nullptr;
    BOOL ret = FALSE;
    if (SUCCEEDED(EarlyGameTrace::Result(L"FunctionProviderSink-QueryInterface", _pThreadMgr->QueryInterface(IID_ITfSourceSingle, (void **)&pSourceSingle))))
    {
        IUnknown *punk = nullptr;
        if (SUCCEEDED(QueryInterface(IID_IUnknown, (void **)&punk)))
        {
            if (SUCCEEDED(EarlyGameTrace::Result(L"FunctionProviderSink-AdviseSingleSink", pSourceSingle->AdviseSingleSink(_tfClientId, IID_ITfFunctionProvider, punk))))
            {
                if (SUCCEEDED(CSearchCandidateProvider::CreateInstance(&_pITfFnSearchCandidateProvider,
                                                                       (ITfTextInputProcessorEx *)this)))
                {
                    ret = TRUE;
                }
            }
            punk->Release();
        }
        pSourceSingle->Release();
    }
    return ret;
}

//+---------------------------------------------------------------------------
//
// _UninitFunctionProviderSink
//
//----------------------------------------------------------------------------

void CMetasequoiaIME::_UninitFunctionProviderSink()
{
    if (_pITfFnSearchCandidateProvider != nullptr)
    {
        _pITfFnSearchCandidateProvider->Release();
        _pITfFnSearchCandidateProvider = nullptr;
    }

    ITfSourceSingle *pSourceSingle = nullptr;
    if (SUCCEEDED(EarlyGameTrace::Result(L"FunctionProviderSink-QueryInterface", _pThreadMgr->QueryInterface(IID_ITfSourceSingle, (void **)&pSourceSingle))))
    {
        pSourceSingle->UnadviseSingleSink(_tfClientId, IID_ITfFunctionProvider);
        pSourceSingle->Release();
    }
}
