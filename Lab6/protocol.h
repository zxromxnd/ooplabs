#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <string>
#include <vector>
#include <windows.h>

constexpr wchar_t MANAGER_CLASS[] = L"IM51_Lab6_Manager";
constexpr wchar_t OBJECT2_CLASS[] = L"IM51_Lab6_Object2";
constexpr wchar_t OBJECT3_CLASS[] = L"IM51_Lab6_Object3";
constexpr ULONG_PTR PARAMETERS_ID = 0x4C364433;
constexpr UINT READ_VECTOR = WM_APP + 10;
struct Parameters
{
    int count;
    double minimum, maximum;
};
bool Valid(const Parameters &parameters);
bool ParseParameters(const wchar_t *count, const wchar_t *minimum,
                     const wchar_t *maximum, Parameters &result);
bool WriteVector(HWND owner, const std::vector<double> &values);
bool ReadVector(HWND owner, std::vector<double> &values);
HWND MakeWindow(HINSTANCE instance, const wchar_t *className,
                const wchar_t *title, WNDPROC procedure, void *context,
                DWORD style = WS_OVERLAPPEDWINDOW);
int MessageLoop();
bool SendRequest(HWND target, UINT message, WPARAM wParam, LPARAM lParam);
