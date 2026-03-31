// temperature.cpp

#include "temperature.h"
#include <wbemidl.h> // Оставляем только этот заголовок
#include <oleauto.h> // Для работы с BSTR

// === ОПРЕДЕЛЕНИЕ bstr_t ===
struct bstr_t {
    BSTR operator()(const wchar_t* wsz) const {
        return ::SysAllocString(wsz);
    }

    // === ДОБАВИЛИ КОНСТРУКТОР ===
    bstr_t(const wchar_t* wsz) : bstr(::SysAllocString(wsz)) {}
    ~bstr_t() { ::SysFreeString(bstr); }

    operator BSTR() const { return bstr; }

private:
    BSTR bstr;
};

double Temperature::getCpuTemperature()
{
    HRESULT hRes;

    // === ПЕРЕМЕННЫЕ ДЛЯ ЧИСТКИ ===
    IWbemLocator *pLoc = nullptr;
    IWbemServices *pSvc = nullptr;
    IEnumWbemClassObject *pEnumerator = nullptr;
    IWbemClassObject *pclsObj = nullptr;
    ULONG uReturn = 0;

      BSTR namespacePath = SysAllocString(L"ROOT\\WMI");
    // Инициализация COM
    hRes = CoInitializeEx(0, COINIT_MULTITHREADED);
    if (FAILED(hRes))
        return -1.0;

    // Получение указателя на службу WMI
    hRes = CoCreateInstance(CLSID_WbemLocator, 0, CLSCTX_INPROC_SERVER, IID_IWbemLocator, (LPVOID*)&pLoc);
    if (FAILED(hRes))
        goto cleanup;

    // === ИСПОЛЬЗУЕМ ЧИСТЫЙ WINAPI-КОД ===

    hRes = pLoc->ConnectServer(namespacePath, NULL, NULL, NULL, 0, NULL, NULL, &pSvc);
    SysFreeString(namespacePath); // Освобождаем память

    if (FAILED(hRes))
        goto cleanup;

    // Настройка безопасности
    hRes = CoSetProxyBlanket(
        pSvc,                       // Указатель на прокси
        RPC_C_AUTHN_WINNT,         // Механизм аутентификации
        RPC_C_AUTHZ_NONE,          // Сервис авторизации
        nullptr,                    // Имя сервера (NULL для локального)
        RPC_C_AUTHN_LEVEL_PKT_PRIVACY, // Уровень аутентификации
        RPC_C_IMP_LEVEL_IMPERSONATE,// Уровень имитации
        nullptr,                    // Информация о безопасности (NULL)
        EOAC_NONE                   // Атрибуты безопасности
        );
    if (FAILED(hRes))
        goto cleanup;

    // Запрос температуры
    hRes = pSvc->ExecQuery(bstr_t(L"WQL"), bstr_t(L"SELECT CurrentTemperature FROM MSAcpi_ThermalZoneTemperature"),
                           WBEM_FLAG_RETURN_IMMEDIATELY | WBEM_FLAG_FORWARD_ONLY, NULL, &pEnumerator);
    if (FAILED(hRes))
        goto cleanup;



    while (pEnumerator) {
        HRESULT hr = pEnumerator->Next(WBEM_INFINITE, 1, &pclsObj, &uReturn);

        if (0 == uReturn)
            break;

        VARIANT vtProp;
        hr = pclsObj->Get(L"CurrentTemperature", 0, &vtProp, 0, 0);
        if (SUCCEEDED(hr)) {
            // Температура в градусах Цельсия (десятитысячные доли Кельвина)
            double temperatureKelvin = 0.0;
            if (vtProp.vt == VT_I4) {
                temperatureKelvin = vtProp.lVal / 10.0;
            }
            else {
                OutputDebugString(L"Unexpected variant type!\n");
            }
            double temperatureCelsius = temperatureKelvin - 273.15;
            VariantClear(&vtProp);
            pclsObj->Release();
            pEnumerator->Release();
            CoUninitialize();
            return temperatureCelsius;
        }
    }

    // === ПРАВИЛЬНОЕ РАСПОЛОЖЕНИЕ МЕТКИ ===
cleanup:
    if (pLoc) pLoc->Release();
    if (pSvc) pSvc->Release();
    if (pEnumerator) pEnumerator->Release();
    CoUninitialize();
    return -1.0;
}
