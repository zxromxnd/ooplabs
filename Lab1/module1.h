#pragma once
#include "framework.h"
// 1: підтвердження; 0: скасування/хрестик; -1: помилка створення.
// Значення result змінюється тільки після підтвердження.
extern int Func_MOD1(HWND hWnd, std::wstring& result);
