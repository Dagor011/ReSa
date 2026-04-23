#include "temperature.h"
#include <optional>
#include <Wbemidl.h> // Оставляем только wbemidl.h

#define _ATL_NO_AUTOMATIC_NAMESPACE // Это тоже оставляем

TemperatureMonitor::TemperatureMonitor()
    : isInitialized(false), pWmiLocator(nullptr), pWmiServices(nullptr)
{
    HRESULT hres = CoInitializeEx(0, COINIT_MULTITHREADED);
    if (FAILED(hres)) {
        return;
    }

    hres = CoCreateInstance(
        CLSID_WbemLocator,
        0,
        CLSCTX_INPROC_SERVER,
        IID_IWbemLocator, (LPVOID *)&pWmiLocator);

    if (SUCCEEDED(hres) && pWmiLocator) {
        BSTR namespaceStr = SysAllocString(L"ROOT\\CIMV2");
        if (namespaceStr) {
            hres = pWmiLocator->ConnectServer(
                namespaceStr, // Используем SysAllocString вместо _bstr_t
                NULL,
                NULL,
                0,
                0,
                0,
                0,
                &pWmiServices);
            SysFreeString(namespaceStr); // Освобождаем память
        }

        if (SUCCEEDED(hres) && pWmiServices) {
            hres = CoSetProxyBlanket(
                pWmiServices,
                RPC_C_AUTHN_WINNT,
                RPC_C_AUTHZ_NONE,
                NULL,
                RPC_C_AUTHN_LEVEL_CALL,
                RPC_C_IMP_LEVEL_IMPERSONATE,
                NULL,
                EOAC_NONE);

            if (SUCCEEDED(hres)) {
                isInitialized = true;
            }
        }
    }
}

TemperatureMonitor::~TemperatureMonitor()
{
    if (isInitialized) {
        if (pWmiServices) pWmiServices->Release();
        if (pWmiLocator) pWmiLocator->Release();
        CoUninitialize();
    }
}

std::optional<double> TemperatureMonitor::getCpuTemperature()
{
    if (!isInitialized) {
        return std::nullopt;
    }

    IEnumWbemClassObject* pEnumerator = nullptr;

    // --- ИЗМЕНЕННАЯ ЧАСТЬ ---
    BSTR bstrLanguage = SysAllocString(L"WQL");
    BSTR bstrQueryText = SysAllocString(L"SELECT * FROM MSAcpi_ThermalZoneTemperature");
    HRESULT hres = E_FAIL; // Инициализируем на случай ошибки выделения памяти

    if (bstrLanguage && bstrQueryText) {
        hres = pWmiServices->ExecQuery(
            bstrLanguage,
            bstrQueryText,
            WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,
            NULL,
            &pEnumerator);
    }

    if (bstrLanguage) SysFreeString(bstrLanguage);
    if (bstrQueryText) SysFreeString(bstrQueryText);
    // --- КОНЕЦ ИЗМЕНЕННОЙ ЧАСТИ ---


    if (FAILED(hres)) {
        return std::nullopt;
    }

    IWbemClassObject *pclsObj = nullptr;
    ULONG uReturn = 0;

    while (pEnumerator && uReturn != 0) {
        HRESULT hr = pEnumerator->Next(WBEM_INFINITE, 1, &pclsObj, &uReturn);

        if (0 == uReturn) {
            break;
        }

        VARIANT vtProp;
        hr = pclsObj->Get(L"CurrentTemperature", 0, &vtProp, 0, 0);

        if (SUCCEEDED(hr) && vtProp.vt == VT_I4) {
            double tempK = vtProp.lVal / 10.0;
            double tempC = tempK - 273.15;
            VariantClear(&vtProp);
            pclsObj->Release();
            if (pEnumerator) pEnumerator->Release();
            return tempC;
        }
        pclsObj->Release();
    }
    if (pEnumerator) pEnumerator->Release();
    return std::nullopt;
}
