#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "../include/overflows.h"

#define ID_EDIT_INPUT   101
#define ID_EDIT_OUTPUT  102
#define ID_BTN_STRING   201
#define ID_BTN_NUMERIC  202
#define ID_BTN_ARRAY    203
#define ID_BTN_STACK    204
#define ID_BTN_RAM      205
#define ID_BTN_DISK     206
#define ID_BTN_CLEAR    207

static HWND hLblInput, hEditInput, hEditOutput;
static HWND hBtnString, hBtnNumeric, hBtnArray, hBtnStack, hBtnRam, hBtnDisk, hBtnClear;

static HBRUSH hBrushBg = NULL;
static HBRUSH hBrushInput = NULL;
static HBRUSH hBrushOutput = NULL;
static HFONT hFontUI = NULL;
static HFONT hFontMono = NULL;

static int IsNumericString(const char *s) {
    if (!s || *s == '\0') return 0;
    while (*s && isspace((unsigned char)*s)) s++;
    if (*s == '+' || *s == '-') s++;
    int has_digit = 0;
    while (*s) {
        if (isdigit((unsigned char)*s)) {
            has_digit = 1;
        } else if (*s != '.') {
            return 0;
        }
        s++;
    }
    return has_digit;
}

static void AppendOutput(const char *text) {
    int curLen = GetWindowTextLengthA(hEditOutput);
    size_t cap = (size_t)curLen + strlen(text) + 64;
    char *combined = (char *)malloc(cap);
    if (!combined) return;

    if (curLen > 0) {
        char *current = (char *)malloc((size_t)curLen + 1);
        if (current) {
            GetWindowTextA(hEditOutput, current, curLen + 1);
            snprintf(combined, cap, "%s\r\n-----------------------------\r\n%s", current, text);
            free(current);
        } else {
            snprintf(combined, cap, "%s", text);
        }
    } else {
        snprintf(combined, cap, "%s", text);
    }

    SetWindowTextA(hEditOutput, combined);
    SendMessageA(hEditOutput, EM_LINESCROLL, 0, SendMessageA(hEditOutput, EM_GETLINECOUNT, 0, 0));
    free(combined);
}

static COLORREF GetButtonColor(int id) {
    switch (id) {
        case ID_BTN_STRING:  return RGB(214, 69, 65);
        case ID_BTN_NUMERIC: return RGB(230, 126, 34);
        case ID_BTN_ARRAY:   return RGB(41, 128, 185);
        case ID_BTN_STACK:   return RGB(142, 68, 173);
        case ID_BTN_RAM:     return RGB(22, 160, 133);
        case ID_BTN_DISK:    return RGB(39, 174, 96);
        case ID_BTN_CLEAR:   return RGB(127, 140, 141);
        default:             return RGB(52, 73, 94);
    }
}

static void DrawColoredButton(const DRAWITEMSTRUCT *dis) {
    COLORREF baseColor = GetButtonColor((int)dis->CtlID);
    if (dis->itemState & ODS_SELECTED) {
        baseColor = RGB(
            GetRValue(baseColor) / 2,
            GetGValue(baseColor) / 2,
            GetBValue(baseColor) / 2
        );
    }

    HBRUSH brush = CreateSolidBrush(baseColor);
    FillRect(dis->hDC, &dis->rcItem, brush);
    DeleteObject(brush);

    HPEN pen = CreatePen(PS_SOLID, 1, RGB(240, 244, 248));
    HPEN oldPen = (HPEN)SelectObject(dis->hDC, pen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(dis->hDC, GetStockObject(NULL_BRUSH));
    Rectangle(dis->hDC, dis->rcItem.left, dis->rcItem.top, dis->rcItem.right, dis->rcItem.bottom);
    SelectObject(dis->hDC, oldBrush);
    SelectObject(dis->hDC, oldPen);
    DeleteObject(pen);

    char btnText[128] = {0};
    GetWindowTextA(dis->hwndItem, btnText, sizeof(btnText));

    SetBkMode(dis->hDC, TRANSPARENT);
    SetTextColor(dis->hDC, RGB(255, 255, 255));
    HFONT oldFont = (HFONT)SelectObject(dis->hDC, hFontUI);

    RECT textRect = dis->rcItem;
    if (dis->itemState & ODS_SELECTED) {
        OffsetRect(&textRect, 1, 1);
    }
    DrawTextA(dis->hDC, btnText, -1, &textRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(dis->hDC, oldFont);
}

static void LayoutControls(HWND hwnd, int width, int height) {
    int margin = 15;
    int contentW = width - (margin * 2);
    if (contentW < 300) contentW = 300;

    int inputH = 60; 

    MoveWindow(hLblInput, margin, 12, contentW, 22, TRUE);
    MoveWindow(hEditInput, margin, 36, contentW, inputH, TRUE);

    int gap = 10;
    int row1Y = 36 + inputH + 12; 
    int row2Y = row1Y + 42;       
    int btnH = 34;

    int w4 = (contentW - gap * 3) / 4;
    MoveWindow(hBtnString,  margin,                  row1Y, w4, btnH, TRUE);
    MoveWindow(hBtnNumeric, margin + (w4 + gap),     row1Y, w4, btnH, TRUE);
    MoveWindow(hBtnArray,   margin + (w4 + gap) * 2, row1Y, w4, btnH, TRUE);
    MoveWindow(hBtnStack,   margin + (w4 + gap) * 3, row1Y, contentW - (w4 + gap) * 3, btnH, TRUE);

    int w3 = (contentW - gap * 2) / 3;
    MoveWindow(hBtnRam,     margin,              row2Y, w3, btnH, TRUE);
    MoveWindow(hBtnDisk,    margin + (w3 + gap), row2Y, w3, btnH, TRUE);
    MoveWindow(hBtnClear,   margin + (w3 + gap) * 2, row2Y, contentW - (w3 + gap) * 2, btnH, TRUE);

    int outTop = row2Y + btnH + 12; 
    int outH = height - outTop - margin;
    if (outH < 120) outH = 120;

    MoveWindow(hEditOutput, margin, outTop, contentW, outH, TRUE);
    (void)hwnd;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            hBrushBg     = CreateSolidBrush(RGB(24, 28, 36));
            hBrushInput  = CreateSolidBrush(RGB(245, 247, 250));
            hBrushOutput = CreateSolidBrush(RGB(14, 20, 27));

            hFontUI = CreateFontA(
                -14, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI"
            );

            hFontMono = CreateFontA(
                -14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, "Consolas"
            );

            hLblInput = CreateWindowA(
                "STATIC", "Entree / Parametre (texte pour Chaine, ou nombre pour 2..5):",
                WS_VISIBLE | WS_CHILD, 15, 12, 650, 22, hwnd, NULL, NULL, NULL
            );
            SendMessageA(hLblInput, WM_SETFONT, (WPARAM)hFontUI, TRUE);

            hEditInput = CreateWindowExA(
                WS_EX_CLIENTEDGE, "EDIT",
                "Bonjour",
                WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL,
                15, 36, 650, 28, hwnd, (HMENU)ID_EDIT_INPUT, NULL, NULL
            );
            SendMessageA(hEditInput, WM_SETFONT, (WPARAM)hFontMono, TRUE);

            hBtnString  = CreateWindowA("BUTTON", "1. Chaine / Char",   WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 15,  76, 150, 34, hwnd, (HMENU)ID_BTN_STRING,  NULL, NULL);
            hBtnNumeric = CreateWindowA("BUTTON", "2. Entiers / Double", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 175, 76, 150, 34, hwnd, (HMENU)ID_BTN_NUMERIC, NULL, NULL);
            hBtnArray   = CreateWindowA("BUTTON", "3. Tableau / Matrice", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 335, 76, 160, 34, hwnd, (HMENU)ID_BTN_ARRAY,   NULL, NULL);
            hBtnStack   = CreateWindowA("BUTTON", "4. Listes / Pile",   WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 505, 76, 160, 34, hwnd, (HMENU)ID_BTN_STACK,   NULL, NULL);

            hBtnRam     = CreateWindowA("BUTTON", "5A. Memoire (RAM)",  WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 15,  118, 150, 34, hwnd, (HMENU)ID_BTN_RAM,     NULL, NULL);
            hBtnDisk    = CreateWindowA("BUTTON", "5B. Disque / Flash", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 175, 118, 150, 34, hwnd, (HMENU)ID_BTN_DISK,    NULL, NULL);
            hBtnClear   = CreateWindowA("BUTTON", "Effacer",            WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 505, 118, 160, 34, hwnd, (HMENU)ID_BTN_CLEAR,   NULL, NULL);

            hEditOutput = CreateWindowExA(
                WS_EX_CLIENTEDGE, "EDIT", "Bonjour",
                WS_VISIBLE | WS_CHILD | ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL ,
                15, 36, 650, 60, hwnd, (HMENU)ID_EDIT_OUTPUT, NULL, NULL
            );
            SendMessageA(hEditOutput, WM_SETFONT, (WPARAM)hFontMono, TRUE);

            RECT rc;
            GetClientRect(hwnd, &rc);
            LayoutControls(hwnd, rc.right - rc.left, rc.bottom - rc.top);
            break;
        }

        case WM_SIZE: {
            int w = LOWORD(lParam);
            int h = HIWORD(lParam);
            if (w > 0 && h > 0) {
                LayoutControls(hwnd, w, h);
            }
            break;
        }

        case WM_GETMINMAXINFO: {
            MINMAXINFO *mmi = (MINMAXINFO *)lParam;
            mmi->ptMinTrackSize.x = 560;
            mmi->ptMinTrackSize.y = 420;
            break;
        }

        case WM_CTLCOLORSTATIC: {
            HDC hdc = (HDC)wParam;
            HWND hCtl = (HWND)lParam;
            if (hCtl == hEditOutput) {
                SetTextColor(hdc, RGB(80, 250, 123));
                SetBkColor(hdc, RGB(14, 20, 27));
                return (LRESULT)hBrushOutput;
            }
            SetTextColor(hdc, RGB(236, 240, 241));
            SetBkColor(hdc, RGB(24, 28, 36));
            return (LRESULT)hBrushBg;
        }

        case WM_CTLCOLOREDIT: {
            HDC hdc = (HDC)wParam;
            HWND hCtl = (HWND)lParam;
            if (hCtl == hEditInput) {
                SetTextColor(hdc, RGB(20, 24, 28));
                SetBkColor(hdc, RGB(245, 247, 250));
                return (LRESULT)hBrushInput;
            }
            SetTextColor(hdc, RGB(80, 250, 123));
            SetBkColor(hdc, RGB(14, 20, 27));
            return (LRESULT)hBrushOutput;
        }

        case WM_DRAWITEM: {
            const DRAWITEMSTRUCT *dis = (const DRAWITEMSTRUCT *)lParam;
            if (dis->CtlType == ODT_BUTTON) {
                DrawColoredButton(dis);
                return TRUE;
            }
            break;
        }

        case WM_COMMAND: {
            char input_buf[2048] = {0};
            GetWindowTextA(hEditInput, input_buf, sizeof(input_buf));

            int is_num = IsNumericString(input_buf);
            long long num_val = is_num ? atoll(input_buf) : 200;
            double dbl_val    = is_num ? atof(input_buf)  : 1e200;

            char report[2048] = {0};

            switch (LOWORD(wParam)) {
                case ID_BTN_STRING:
                    test_string_overflow(input_buf, report, sizeof(report));
                    AppendOutput(report);
                    break;
                case ID_BTN_NUMERIC:
                    test_numeric_overflow(num_val, dbl_val, report, sizeof(report));
                    AppendOutput(report);
                    break;
                case ID_BTN_ARRAY:
                    test_array_matrix_overflow((int)num_val, (int)num_val, 1, 999, report, sizeof(report));
                    AppendOutput(report);
                    break;
                case ID_BTN_STACK:
                    test_stack_list_overflow((int)(num_val > 0 ? num_val : 1200), report, sizeof(report));
                    AppendOutput(report);
                    break;
                case ID_BTN_RAM:
                    test_ram_heap_overflow((size_t)(num_val > 0 ? num_val : 600), report, sizeof(report));
                    AppendOutput(report);
                    break;
                case ID_BTN_DISK:
                    test_storage_overflow((size_t)(num_val > 0 ? num_val : 15000), report, sizeof(report));
                    AppendOutput(report);
                    break;
                case ID_BTN_CLEAR:
                    SetWindowTextA(hEditOutput, "");
                    break;
            }
            break;
        }

        case WM_DESTROY:
            if (hBrushBg)     DeleteObject(hBrushBg);
            if (hBrushInput)  DeleteObject(hBrushInput);
            if (hBrushOutput) DeleteObject(hBrushOutput);
            if (hFontUI)      DeleteObject(hFontUI);
            if (hFontMono)    DeleteObject(hFontMono);
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    (void)hPrevInstance;
    (void)lpCmdLine;

    const char *CLASS_NAME = "PedsBufferOverflowGUI";

    WNDCLASSA wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = CreateSolidBrush(RGB(24, 28, 36));
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        0,
        CLASS_NAME,
        "TP PEDS (M1 SI) - Detection des Depassements de Tampon",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 720, 560,
        NULL, NULL, hInstance, NULL
    );

    if (!hwnd) return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    return (int)msg.wParam;
}