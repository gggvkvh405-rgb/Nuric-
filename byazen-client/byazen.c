/*
 * ByAzen — концепт-клиент для DDNet
 * Нативный Windows-клиент (Win32, без зависимостей).
 * Цветовая палитра: строго чёрный / белый.
 *
 * Сборка (кросс-компиляция из Linux):
 *   zig cc -target x86_64-windows-gnu -O2 -mwindows -o ByAzen.exe byazen.c -luser32 -lgdi32 -ldwmapi
 */

#define UNICODE
#define _UNICODE
#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <wchar.h>
#include <wctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* ---------- палитра ---------- */
#define C_BG     RGB(0,0,0)
#define C_PANEL  RGB(13,13,13)
#define C_SURF   RGB(26,26,26)
#define C_HOVER  RGB(34,34,34)
#define C_SEL    RGB(18,18,18)
#define C_BORDER RGB(51,51,51)
#define C_GRAY   RGB(150,150,150)
#define C_DGRAY  RGB(110,110,110)
#define C_WHITE  RGB(255,255,255)

#define TOPH  56
#define BOTH  56
#define SIDEBARW 300
#define TABSW 200

/* ---------- идентификаторы элементов ---------- */
enum {
    ID_NONE = 0,
    ID_NAV_SERVERS = 1,
    ID_NAV_SETTINGS = 2,
    ID_REFRESH = 3,
    ID_CONNECT = 4,
    ID_RESET = 5,
    ID_SRV_ROW = 100,   /* + индекс видимой строки */
    ID_STAB = 300,      /* + индекс вкладки настроек */
    ID_MOD_ROW = 500,   /* + индекс модуля */
    ID_SEC = 700        /* + индекс подсекции */
};

/* ---------- данные серверов ---------- */
typedef struct { const wchar_t* name; const wchar_t* type; const wchar_t* map;
                 int pl; int mx; const wchar_t* ping; } Srv;
#define NSRV 30
static const Srv SRV[NSRV] = {
    {L"GameUp | Block +SLOW +MEGA +DUELS",   L"GameU",   L"Copy Love Box Mega", 45,127, L"47"},
    {L"[X2] МЕДЛЕННЫЙ ГОРЕЦ | SLOW | RUS",   L"0XF",     L"Lobby",              38,128, L"45"},
    {L"TeeHub | SlowNet",                    L"TestDDr", L"Stronghold",         18,64,  L"107"},
    {L"[X2] МЕДЛЕННЫЙ ГОРЕЦ | SLOW | RUS4",  L"0XF",     L"Caminata",           15,128, L"45"},
    {L"[X2] МЕДЛЕННЫЙ ГОРЕЦ | SLOW | RUS3",  L"0XF",     L"CrucifiedGCL",       13,128, L"45"},
    {L"Tanoshi Space | Slow Gores - GER #1", L"TSpace",  L"Rivers_of_Blood",     2,128, L"EUR"},
    {L"TeeSpace | SLOW GORES ~> 1",          L"Kube",    L"RedCastle",           1,128, L"EUR"},
    {L"DDNet 2 | [FNG]",                     L"DDNet",   L"Frozen",             12,64,  L"52"},
    {L"DDNet 1 | Main",                      L"DDNet",   L"Multeasymap",        41,64,  L"45"},
    {L"DDNet | Russia",                      L"DDNet",   L"Stronghold",         23,64,  L"61"},
    {L"King of Gores | KoG",                 L"DDNet",   L"Gores3",             19,128, L"48"},
    {L"[X2] МЕДЛЕННЫЙ ГОРЕЦ | SLOW | TEST",  L"0XF",     L"Lobby",               0,128, L"45"},
    {L"APX Slow Block [RUS] TOP KSB",        L"TestDD",  L"Copy Slow Box APX",    0,2,   L"EUR"},
    {L"SLOWNET | TEST",                      L"DDRace",  L"Lucifer",             1,128, L"45"},
    {L"Race | Easy",                         L"DDNet",   L"Beginner",            9,64,  L"44"},
    {L"TeeSpace | SLOW GORES ~> 3",          L"Kube",    L"012",                 0,128, L"EUR"},
    {L"Tanoshi Space | Slow Gores RU #2",    L"TSpace",  L"fregues4jey",         2,128, L"EUR"},
    {L"[X1.5] МЕДЛЕННЫЙ ГОРЕЦ | RUS1",       L"0XF",     L"Lobby",               0,128, L"45"},
    {L"DDNet | Fun",                         L"DDNet",   L"Sleepy",              7,64,  L"55"},
    {L"SlowHub | Slowed DDRace",             L"TestDDr", L"Stronghold 3",        0,64,  L"EUR"},
    {L"[X2] МЕДЛЕННЫЙ ГОРЕЦ | SLOW | FRA",   L"0XF",     L"Lobby",               0,128, L"45"},
    {L"Block | +RACE",                       L"GameU",   L"BlockBase",          11,127, L"47"},
    {L"FNG | Pro",                           L"DDNet",   L"Amazee",              4,64,  L"63"},
    {L"DDNet 3 | [UK]",                      L"DDNet",   L"Multeasymap",        16,64,  L"88"},
    {L"Gores | Only",                        L"0XF",     L"Gores1",              6,128, L"45"},
    {L"TeeSpace | SLOW GORES ~> 6",          L"Kube",    L"Impossible_2",        0,128, L"EUR"},
    {L"Duel Arena | 1v1",                    L"TestDD",  L"Duel",                8,32,  L"51"},
    {L"Solo | Newbie",                       L"DDNet",   L"LearnToSurvive",      3,64,  L"46"},
    {L"[X4] МЕДЛЕННЫЙ ГОРЕЦ | RUS1",         L"0XF",     L"RedCastle",           3,128, L"45"},
    {L"GameUp | +DUELS",                     L"GameU",   L"DuelArena",          21,127, L"47"}
};

/* ---------- данные модулей ---------- */
#define NMOD 13
static const wchar_t* MOD_NAME[NMOD] = {
    L"HUD-таймер", L"Метка FPS", L"Скины", L"Графика", L"Звуки",
    L"Защита чата", L"Друзья онлайн", L"Быстрый переподключ", L"Автозапись демо",
    L"Производительность", L"Приватность", L"Обновления", L"Конфиги"
};
static const wchar_t* MOD_DESC[NMOD] = {
    L"Время попытки, сплиты и рекорд карты",
    L"FPS, пинг и график фреймов",
    L"Превью, своя папка и цвета tee",
    L"Частицы, зум камеры и ч/б фильтр",
    L"Свои звуки и баланс источников",
    L"Фильтр спама и быстрые ответы",
    L"Уведомления о входе друзей",
    L"Повтор к последнему серверу",
    L"Последние 2 минуты и маркер",
    L"Пресеты графики и лаг-детектор",
    L"Скрыть IP и режим «не беспокоить»",
    L"Автопроверка версии клиента",
    L"Профили, экспорт и импорт cfg"
};
static const wchar_t* MOD_KEY[NMOD] = {
    L"F6", L"F7", L"F8", L"F9", L"", L"", L"",
    L"F4", L"F5", L"", L"", L"", L""
};
static const char* MOD_ID[NMOD] = {
    "hud","fps","skins","graphics","sound","chat","friends","reconnect",
    "autorecord","performance","privacy","updates","configs"
};
static const int MOD_DEF[NMOD] = {1,1,1,1,1,1,1,0,0,0,1,1,1};
static int MOD_ON[NMOD];

/* подсекции вкладки */
#define NSEC 3
static const wchar_t* SEC_T[NSEC] = { L"Интерфейс", L"Конфиги", L"О клиенте" };
static const wchar_t* SEC_D[NSEC] = {
    L"Тема, масштаб HUD и позиции виджетов",
    L"Профили, экспорт и импорт настроек",
    L"ByAzen 1.0 · автор Azen · автобновление"
};

/* вкладки настроек */
#define NTABS 12
static const wchar_t* TABS[NTABS] = {
    L"ByAzen", L"Язык", L"Основное", L"Игрок", L"Тии", L"Отображение",
    L"Управление", L"Графика", L"Звук", L"DDNet", L"Текстуры", L"Авторы"
};

/* сообщества */
#define NCOM 4
static const wchar_t* COM_N[NCOM] = { L"DDNet DDraceNetwork", L"None", L"Axiom", L"King of Gores" };
static const wchar_t* COM_C[NCOM] = { L"3283", L"867", L"264", L"262" };

/* ---------- состояние ---------- */
enum { SCR_SERVERS = 0, SCR_SETTINGS = 1 };

static HINSTANCE g_hInst;
static HWND g_hwnd;
static HWND g_editSrv, g_editMod;
static int g_W = 1280, g_H = 760;
static int g_screen = SCR_SERVERS;
static int g_tab = 0;
static int g_hover = 0;
static int g_srvSel = 0;
static int g_srvScroll = 0;
static int g_modScroll = 0;
static wchar_t g_statusSrv[256];
static wchar_t g_statusSet[256];

static HFONT g_fLogo, g_fTitle, g_fNav, g_fBody, g_fBold, g_fSmall, g_fSec;
static HBRUSH g_brBg, g_brPanel, g_brSurf, g_brSel, g_brHover, g_brWhite, g_brBorder, g_brEdit;
static HPEN g_penWhite, g_penBorder, g_penGray, g_penBlack;

/* отфильтрованные списки */
static int g_srvVis[NSRV], g_srvN;
static int g_modVis[NMOD], g_modN;

/* хиты (для кликов) */
#define MAXH 320
typedef struct { int id; RECT rc; } Hit;
static Hit g_hits[MAXH];
static int g_nh;

/* ---------- маленькие помощники ---------- */
static void HitAdd(int id, int x, int y, int w, int h) {
    if (g_nh >= MAXH) return;
    g_hits[g_nh].id = id;
    SetRect(&g_hits[g_nh].rc, x, y, x + w, y + h);
    g_nh++;
}
static int HitAt(int px, int py) {
    POINT pt; pt.x = px; pt.y = py;
    for (int i = g_nh - 1; i >= 0; i--)
        if (PtInRect(&g_hits[i].rc, pt)) return g_hits[i].id;
    return ID_NONE;
}
static void FillR(HDC dc, int x, int y, int w, int h, HBRUSH br) {
    RECT r; SetRect(&r, x, y, x + w, y + h); FillRect(dc, &r, br);
}
static void FrameR(HDC dc, int x, int y, int w, int h, HBRUSH br) {
    RECT r; SetRect(&r, x, y, x + w, y + h); FrameRect(dc, &r, br);
}
static void Txt(HDC dc, const wchar_t* s, int x, int y, int w, int h,
                HFONT f, COLORREF c, UINT fmt) {
    HGDIOBJ of = SelectObject(dc, f);
    SetTextColor(dc, c);
    SetBkMode(dc, TRANSPARENT);
    RECT r; SetRect(&r, x, y, x + w, y + h);
    DrawTextW(dc, s, -1, &r, fmt | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    SelectObject(dc, of);
}
static void RoundFill(HDC dc, int x, int y, int w, int h, HBRUSH br, HPEN pen) {
    HGDIOBJ ob = SelectObject(dc, br), op = SelectObject(dc, pen);
    RoundRect(dc, x, y, x + w, y + h, 10, 10);
    SelectObject(dc, ob); SelectObject(dc, op);
}
/* свёртка регистра, включая кириллицу */
static wchar_t fold(wchar_t c) {
    if (c >= L'A' && c <= L'Z') return c + 32;
    if (c >= 0x0410 && c <= 0x042F) return c + 32;   /* А..Я -> а..я */
    if (c == 0x0401) return 0x0451;                  /* Ё -> ё */
    return towlower(c);
}
static int wcontains(const wchar_t* hay, const wchar_t* needle) {
    if (!needle || !needle[0]) return 1;
    size_t nl = wcslen(needle);
    for (const wchar_t* p = hay; *p; p++) {
        size_t i = 0;
        while (i < nl && fold(p[i]) == fold(needle[i])) i++;
        if (i == nl) return 1;
    }
    return 0;
}

/* эмблема ByAzen — угловая «A» */
static void Emblem(HDC dc, int x, int y, int s, COLORREF c) {
    HPEN p = CreatePen(PS_SOLID, 2, c);
    HGDIOBJ op = SelectObject(dc, p);
    HGDIOBJ ob = SelectObject(dc, GetStockObject(NULL_BRUSH));
    int cx = x + s / 2;
    MoveToEx(dc, cx, y, NULL);
    LineTo(dc, x, y + s); LineTo(dc, x + s, y + s); LineTo(dc, cx, y);
    MoveToEx(dc, x + s / 4, y + s * 3 / 5, NULL);
    LineTo(dc, x + 3 * s / 4, y + s * 3 / 5);
    SelectObject(dc, op); SelectObject(dc, ob);
    DeleteObject(p);
}

/* кнопка */
static void Btn(HDC dc, int id, int x, int y, int w, int h, const wchar_t* t, int primary) {
    int hv = (g_hover == id);
    if (primary) {
        RoundFill(dc, x, y, w, h, g_brWhite, g_penWhite);
        Txt(dc, t, x, y, w, h, g_fBold, RGB(0,0,0), DT_CENTER | DT_VCENTER);
    } else {
        HBRUSH br = hv ? g_brHover : g_brPanel;
        HPEN pn = hv ? g_penWhite : g_penBorder;
        RoundFill(dc, x, y, w, h, br, pn);
        Txt(dc, t, x, y, w, h, g_fNav, C_WHITE, DT_CENTER | DT_VCENTER);
    }
    HitAdd(id, x, y, w, h);
}

/* тумблер */
static void Toggle(HDC dc, int x, int y, int on) {
    if (on) {
        HGDIOBJ ob = SelectObject(dc, g_brWhite), op = SelectObject(dc, g_penWhite);
        RoundRect(dc, x, y, x + 44, y + 22, 22, 22);
        SelectObject(dc, ob); SelectObject(dc, op);
        HGDIOBJ kb = SelectObject(dc, GetStockObject(BLACK_BRUSH));
        HGDIOBJ kp = SelectObject(dc, GetStockObject(BLACK_PEN));
        Ellipse(dc, x + 44 - 20, y + 3, x + 44 - 3, y + 19);
        SelectObject(dc, kb); SelectObject(dc, kp);
    } else {
        HBRUSH kb = CreateSolidBrush(RGB(120,120,120));
        HPEN   kp = CreatePen(PS_SOLID, 1, RGB(120,120,120));
        HGDIOBJ ob = SelectObject(dc, g_brSurf), op = SelectObject(dc, g_penBorder);
        RoundRect(dc, x, y, x + 44, y + 22, 22, 22);
        SelectObject(dc, ob); SelectObject(dc, op);
        HGDIOBJ ob2 = SelectObject(dc, kb), op2 = SelectObject(dc, kp);
        Ellipse(dc, x + 3, y + 3, x + 20, y + 19);
        SelectObject(dc, ob2); SelectObject(dc, op2);
        DeleteObject(kb); DeleteObject(kp);
    }
}

/* ---------- конфиг (рядом с exe) ---------- */
static wchar_t g_cfgPath[MAX_PATH] = L"byazen.cfg";
static void InitCfgPath(void) {
    wchar_t buf[MAX_PATH];
    DWORD n = GetModuleFileNameW(NULL, buf, MAX_PATH);
    if (n > 0 && n < MAX_PATH) {
        wchar_t* sl = wcsrchr(buf, L'\\');
        if (sl) {
            wcscpy(sl + 1, L"byazen.cfg");
            wcscpy(g_cfgPath, buf);
        }
    }
}
static void SaveCfg(void) {
    FILE* f = _wfopen(g_cfgPath, L"w");
    if (!f) return;
    fprintf(f, "# ByAzen 1.0 config\n");
    for (int i = 0; i < NMOD; i++)
        fprintf(f, "%s=%d\n", MOD_ID[i], MOD_ON[i]);
    fclose(f);
}
static void LoadCfg(void) {
    FILE* f = _wfopen(g_cfgPath, L"r");
    if (!f) return;
    char line[160];
    while (fgets(line, sizeof line, f)) {
        char* eq = strchr(line, '=');
        if (!eq) continue;
        *eq = 0;
        int val = atoi(eq + 1);
        for (int i = 0; i < NMOD; i++)
            if (strcmp(line, MOD_ID[i]) == 0) MOD_ON[i] = val ? 1 : 0;
    }
    fclose(f);
}

/* ---------- фильтры ---------- */
static void FilterSrv(void) {
    wchar_t q[96]; q[0] = 0;
    if (g_editSrv && IsWindow(g_editSrv)) GetWindowTextW(g_editSrv, q, 96);
    g_srvN = 0;
    for (int i = 0; i < NSRV; i++)
        if (wcontains(SRV[i].name, q)) g_srvVis[g_srvN++] = i;
    if (g_srvSel >= g_srvN) { /* keep original index; nothing */ }
}
static void FilterMod(void) {
    wchar_t q[96]; q[0] = 0;
    if (g_editMod && IsWindow(g_editMod)) GetWindowTextW(g_editMod, q, 96);
    g_modN = 0;
    for (int i = 0; i < NMOD; i++)
        if (wcontains(MOD_NAME[i], q) || wcontains(MOD_DESC[i], q)) g_modVis[g_modN++] = i;
}

/* ---------- отрисовка: верхняя панель ---------- */
static void PaintTop(HDC dc) {
    FillR(dc, 0, 0, g_W, TOPH, g_brPanel);
    Emblem(dc, 24, 15, 26, C_WHITE);
    Txt(dc, L"ByAzen", 60, 6, 150, 44, g_fLogo, C_WHITE, DT_LEFT | DT_VCENTER);

    Btn(dc, ID_NAV_SERVERS, 214, 12, 116, 32,
        L"Серверы", g_screen == SCR_SERVERS);
    Btn(dc, ID_NAV_SETTINGS, 342, 12, 116, 32,
        L"Настройки", g_screen == SCR_SETTINGS);

    Txt(dc, L"кадров/с: 60     Пинг: 45 мс     ByAzen 1.0",
        g_W - 420, 6, 396, 44, g_fSmall, C_GRAY, DT_RIGHT | DT_VCENTER);
    FillR(dc, 0, TOPH, g_W, 1, g_brBorder);
}

/* ---------- экран: список серверов ---------- */
static void PaintServers(HDC dc) {
    int tblW = g_W - SIDEBARW;
    int rowsY = TOPH + 42;
    int rowsBot = g_H - BOTH - 34;
    int rowH = 28;
    int vis = (rowsBot - rowsY) / rowH;
    if (vis < 1) vis = 1;
    int maxScroll = g_srvN - vis;
    if (maxScroll < 0) maxScroll = 0;
    if (g_srvScroll > maxScroll) g_srvScroll = maxScroll;
    if (g_srvScroll < 0) g_srvScroll = 0;

    /* заголовок таблицы */
    int tx = 16, tw = tblW - 32;
    int cName = tw * 42 / 100, cType = tw * 13 / 100, cMap = tw * 27 / 100;
    int cPlr = tw * 10 / 100, cPing = tw - cName - cType - cMap - cPlr;
    int xName = tx, xType = xName + cName, xMap = xType + cType;
    int xPlr = xMap + cMap, xPing = xPlr + cPlr;

    Txt(dc, L"Имя",    xName, TOPH + 10, cName, 26, g_fSmall, C_GRAY, DT_LEFT | DT_VCENTER);
    Txt(dc, L"Тип",    xType, TOPH + 10, cType, 26, g_fSmall, C_GRAY, DT_LEFT | DT_VCENTER);
    Txt(dc, L"Карта",  xMap,  TOPH + 10, cMap,  26, g_fSmall, C_GRAY, DT_LEFT | DT_VCENTER);
    Txt(dc, L"Игроки", xPlr,  TOPH + 10, cPlr - 8, 26, g_fSmall, C_GRAY, DT_RIGHT | DT_VCENTER);
    Txt(dc, L"Пинг",   xPing, TOPH + 10, cPing, 26, g_fSmall, C_GRAY, DT_RIGHT | DT_VCENTER);
    FillR(dc, tx, TOPH + 38, tw, 1, g_brBorder);

    /* строки */
    for (int j = 0; j < vis; j++) {
        int idx = g_srvScroll + j;
        if (idx >= g_srvN) break;
        int orig = g_srvVis[idx];
        const Srv* s = &SRV[orig];
        int y = rowsY + j * rowH;
        int selected = (orig == g_srvSel);

        int id = ID_SRV_ROW + j;
        if (g_hover == id && !selected) FillR(dc, tx - 8, y, tw + 16, rowH, g_brHover);
        if (selected) {
            FillR(dc, tx - 8, y, tw + 16, rowH, g_brSel);
            FrameR(dc, tx - 8, y, tw + 16, rowH, g_brWhite);
        }

        UINT fl = DT_LEFT | DT_VCENTER;
        Txt(dc, s->name, xName, y, cName - 12, rowH, g_fBody, C_WHITE, fl);
        Txt(dc, s->type, xType, y, cType - 8,  rowH, g_fSmall, C_GRAY,  fl);
        Txt(dc, s->map,  xMap,  y, cMap - 12,  rowH, g_fBody, C_WHITE, fl);

        wchar_t pl[32];
        swprintf(pl, 32, L"%d/%d", s->pl, s->mx);
        Txt(dc, pl, xPlr, y, cPlr - 8, rowH, g_fBody, C_WHITE, DT_RIGHT | DT_VCENTER);

        COLORREF pc = wcscmp(s->ping, L"EUR") == 0 ? C_DGRAY : C_WHITE;
        Txt(dc, s->ping, xPing, y, cPing, rowH, g_fBody, pc, DT_RIGHT | DT_VCENTER);

        HitAdd(id, tx - 8, y, tw + 16, rowH);
    }

    /* статус */
    wchar_t st[256];
    if (g_statusSrv[0]) wcscpy(st, g_statusSrv);
    else swprintf(st, 256, L"%d из 1465 серверов", g_srvN);
    Txt(dc, st, 24, g_H - BOTH - 30, tblW - 40, 24, g_fSmall, C_GRAY, DT_LEFT | DT_VCENTER);

    /* правая панель — сообщества */
    int sx = tblW, sw = SIDEBARW;
    FillR(dc, sx, TOPH, sw, g_H - TOPH - BOTH, g_brPanel);
    FillR(dc, sx, TOPH, 1, g_H - TOPH - BOTH, g_brBorder);
    Txt(dc, L"Сообщества", sx + 16, TOPH + 12, sw - 32, 26, g_fBold, C_WHITE, DT_LEFT | DT_VCENTER);
    int cy = TOPH + 44;
    for (int i = 0; i < NCOM; i++) {
        FrameR(dc, sx + 16, cy + 11, 18, 18, g_brBorder);
        Txt(dc, COM_N[i], sx + 44, cy, sw - 100, 42, g_fBody, C_WHITE, DT_LEFT | DT_VCENTER);
        Txt(dc, COM_C[i], sx + sw - 56, cy, 40, 42, g_fSmall, C_GRAY, DT_RIGHT | DT_VCENTER);
        cy += 42;
    }
    cy += 8;
    FillR(dc, sx + 16, cy, sw - 32, 1, g_brBorder);
    cy += 10;
    Txt(dc, L"Друзья в сети (2)", sx + 16, cy, sw - 32, 24, g_fSmall, C_GRAY, DT_LEFT | DT_VCENTER);
    cy += 28;
    const wchar_t* fr[2] = { L"Kotya", L"nidizy" };
    const wchar_t* fs[2] = { L"Copy Love Box | M-DDrace | 48", L"Copy Love Box | M-DDrace | 48" };
    for (int i = 0; i < 2; i++) {
        FillR(dc, sx + 12, cy, sw - 24, 44, g_brSurf);
        FrameR(dc, sx + 12, cy, sw - 24, 44, g_brBorder);
        Txt(dc, fr[i], sx + 24, cy + 4, sw - 48, 20, g_fBody, C_WHITE, DT_LEFT | DT_VCENTER);
        Txt(dc, fs[i], sx + 24, cy + 23, sw - 48, 16, g_fSmall, C_GRAY, DT_LEFT | DT_VCENTER);
        cy += 50;
    }
    cy += 6;
    Txt(dc, L"Участники клана (0)", sx + 16, cy, sw - 32, 24, g_fSmall, C_GRAY, DT_LEFT | DT_VCENTER);
    cy += 26;
    Txt(dc, L"Клан пуст — впишите имя сокланцев", sx + 16, cy, sw - 32, 40, g_fSmall, C_DGRAY, DT_LEFT | DT_TOP);

    /* нижняя панель */
    FillR(dc, 0, g_H - BOTH, g_W, 1, g_brBorder);
    Txt(dc, L"Поиск:", 24, g_H - 46, 56, 30, g_fBody, C_GRAY, DT_LEFT | DT_VCENTER);
    FrameR(dc, 82, g_H - 48, 264, 34, g_brBorder);

    Txt(dc, L"Адрес сервера:", 368, g_H - 46, 120, 30, g_fBody, C_GRAY, DT_LEFT | DT_VCENTER);
    FillR(dc, 496, g_H - 46, 220, 30, g_brSurf);
    FrameR(dc, 496, g_H - 46, 220, 30, g_brBorder);
    Txt(dc, L"45.150.10.222:8304", 508, g_H - 46, 200, 30, g_fBody, C_GRAY, DT_LEFT | DT_VCENTER);

    Btn(dc, ID_REFRESH,  g_W - 320, g_H - 46, 130, 32, L"Обновить", 0);
    Btn(dc, ID_CONNECT,  g_W - 176, g_H - 46, 152, 32, L"Подключиться", 1);
}

/* ---------- экран: настройки ---------- */
static void PaintSettings(HDC dc) {
    int contentR = g_W - TABSW;

    /* правая колонка вкладок */
    FillR(dc, contentR, TOPH, TABSW, g_H - TOPH - BOTH, g_brPanel);
    FillR(dc, contentR, TOPH, 1, g_H - TOPH - BOTH, g_brBorder);
    int ty = TOPH + 16;
    for (int i = 0; i < NTABS; i++) {
        int id = ID_STAB + i;
        int sel = (i == g_tab);
        int hv = (g_hover == id);
        if (sel) {
            RoundFill(dc, contentR + 14, ty, TABSW - 28, 38, g_brWhite, g_penWhite);
            Txt(dc, TABS[i], contentR + 14, ty, TABSW - 28, 38, g_fBold,
                RGB(0,0,0), DT_CENTER | DT_VCENTER);
        } else {
            if (hv) RoundFill(dc, contentR + 14, ty, TABSW - 28, 38, g_brSurf, g_penBorder);
            Txt(dc, TABS[i], contentR + 14, ty, TABSW - 28, 38, g_fNav,
                C_WHITE, DT_CENTER | DT_VCENTER);
        }
        HitAdd(id, contentR + 14, ty, TABSW - 28, 38);
        ty += 42;
    }

    if (g_tab != 0) {
        wchar_t msg[128];
        swprintf(msg, 128, L"Раздел «%s» — в разработке", TABS[g_tab]);
        int cy = TOPH + (g_H - TOPH - BOTH) / 2;
        Txt(dc, msg, 40, cy - 24, contentR - 80, 48, g_fTitle, C_WHITE,
            DT_CENTER | DT_VCENTER);
        Txt(dc, L"Все модули клиента — во вкладке ByAzen",
            40, cy + 30, contentR - 80, 30, g_fBody, C_GRAY, DT_CENTER | DT_VCENTER);
        return;
    }

    /* --- вкладка ByAzen --- */
    int x = 40, cw = contentR - 80;
    Emblem(dc, x, 76, 30, C_WHITE);
    Txt(dc, L"ByAzen", x + 42, 70, 240, 42, g_fTitle, C_WHITE, DT_LEFT | DT_VCENTER);
    RoundFill(dc, x + 240, 80, 56, 24, g_brPanel, g_penBorder);
    Txt(dc, L"v1.0", x + 240, 80, 56, 24, g_fSmall, C_GRAY, DT_CENTER | DT_VCENTER);
    FillR(dc, x, 120, cw, 1, g_brWhite);

    Txt(dc, L"Поиск:", x, 134, 56, 30, g_fBody, C_GRAY, DT_LEFT | DT_VCENTER);
    FrameR(dc, x + 62, 132, 304, 34, g_brBorder);

    Txt(dc, L"МОДУЛИ", x, 178, 300, 18, g_fSec, C_GRAY, DT_LEFT | DT_VCENTER);

    int rowsY = 204;
    int rowsBot = g_H - BOTH - 8;
    int rowH = 56, secH = 54, gap = 10;
    int contentH = g_modN * rowH + 18 + NSEC * (secH + gap);
    int viewH = rowsBot - rowsY;
    int maxScroll = contentH - viewH;
    if (maxScroll < 0) maxScroll = 0;
    if (g_modScroll > maxScroll) g_modScroll = maxScroll;
    if (g_modScroll < 0) g_modScroll = 0;

    SaveDC(dc);
    RECT clip; SetRect(&clip, 0, rowsY - 2, contentR, rowsBot);
    IntersectClipRect(dc, clip.left, clip.top, clip.right, clip.bottom);

    int cy = rowsY - g_modScroll;

    /* строки модулей */
    for (int j = 0; j < g_modN; j++) {
        int mi = g_modVis[j];
        int y = cy + j * rowH;
        if (y + rowH < rowsY || y > rowsBot) continue;
        int id = ID_MOD_ROW + mi;
        int hv = (g_hover == id);

        HBRUSH br = hv ? g_brHover : g_brPanel;
        HPEN pn = hv ? g_penWhite : g_penBorder;
        RoundFill(dc, x, y, cw, rowH - 8, br, pn);

        /* иконка */
        int ix = x + 14, iy = y + 10;
        FrameR(dc, ix, iy, 28, 28, hv ? g_brWhite : g_brBorder);
        wchar_t num[8];
        swprintf(num, 8, L"%d", mi + 1);
        Txt(dc, num, ix, iy, 28, 28, g_fSmall, C_WHITE, DT_CENTER | DT_VCENTER);

        /* имя и описание */
        Txt(dc, MOD_NAME[mi], x + 56, y + 6, cw - 240, 24, g_fBold, C_WHITE, DT_LEFT | DT_VCENTER);
        Txt(dc, MOD_DESC[mi], x + 56, y + 28, cw - 240, 18, g_fSmall, C_GRAY, DT_LEFT | DT_VCENTER);

        /* чип клавиши */
        if (MOD_KEY[mi][0]) {
            int kx = x + cw - 130;
            RoundFill(dc, kx, y + 14, 54, 24, g_brSurf, g_penBorder);
            Txt(dc, MOD_KEY[mi], kx, y + 14, 54, 24, g_fSmall, C_WHITE,
                DT_CENTER | DT_VCENTER);
        }

        /* тумблер */
        Toggle(dc, x + cw - 66, y + 13, MOD_ON[mi]);
        HitAdd(id, x, y, cw, rowH - 8);
    }

    /* подсекции */
    int sy = cy + g_modN * rowH + 18;
    for (int i = 0; i < NSEC; i++) {
        int y = sy + i * (secH + gap);
        if (y + secH < rowsY || y > rowsBot) continue;
        int id = ID_SEC + i;
        int hv = (g_hover == id);
        RoundFill(dc, x, y, cw, secH, hv ? g_brHover : g_brPanel,
                  hv ? g_penWhite : g_penBorder);
        Txt(dc, SEC_T[i], x + 18, y + 6, cw - 40, 24, g_fBold, C_WHITE, DT_LEFT | DT_VCENTER);
        Txt(dc, SEC_D[i], x + 18, y + 28, cw - 40, 18, g_fSmall, C_GRAY, DT_LEFT | DT_VCENTER);
        Txt(dc, L">", x + cw - 30, y, 20, secH, g_fBold, C_GRAY, DT_CENTER | DT_VCENTER);
        HitAdd(id, x, y, cw, secH);
    }
    RestoreDC(dc, -1);

    /* нижняя панель */
    FillR(dc, 0, g_H - BOTH, g_W, 1, g_brBorder);
    wchar_t st[256];
    if (g_statusSet[0]) wcscpy(st, g_statusSet);
    else wcscpy(st, L"Конфиг: byazen.cfg   ·   изменения сохраняются сразу");
    Txt(dc, st, 24, g_H - 46, g_W - 320, 30, g_fSmall, C_GRAY, DT_LEFT | DT_VCENTER);
    Btn(dc, ID_RESET, g_W - 200, g_H - 46, 176, 32, L"Сбросить настройки", 0);
}

/* ---------- сцена ---------- */
static void DrawScene(HDC dc) {
    g_nh = 0;
    FillR(dc, 0, 0, g_W, g_H, g_brBg);
    PaintTop(dc);
    if (g_screen == SCR_SERVERS) PaintServers(dc);
    else PaintSettings(dc);
}

static void Paint(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    RECT rc; GetClientRect(hwnd, &rc);
    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
    HGDIOBJ old = SelectObject(mem, bmp);
    DrawScene(mem);
    BitBlt(hdc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
    EndPaint(hwnd, &ps);
}

/* ---------- шрифты / кисти ---------- */
static void CreateAssets(void) {
    NONCLIENTMETRICSW ncm; memset(&ncm, 0, sizeof ncm);
    ncm.cbSize = sizeof ncm;
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof ncm, &ncm, 0);
    LOGFONTW lf = ncm.lfMessageFont;
    HDC dc = GetDC(NULL);

    g_fLogo  = CreateFontW(-26, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET,
                           0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g_fTitle = CreateFontW(-26, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET,
                           0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g_fNav   = CreateFontW(-15, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
                           0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g_fBody  = CreateFontW(-15, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
                           0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g_fBold  = CreateFontW(-15, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET,
                           0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g_fSmall = CreateFontW(-13, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET,
                           0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    g_fSec   = CreateFontW(-12, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET,
                           0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    ReleaseDC(NULL, dc);

    g_brBg     = CreateSolidBrush(C_BG);
    g_brPanel  = CreateSolidBrush(C_PANEL);
    g_brSurf   = CreateSolidBrush(C_SURF);
    g_brSel    = CreateSolidBrush(C_SEL);
    g_brHover  = CreateSolidBrush(C_HOVER);
    g_brWhite  = CreateSolidBrush(C_WHITE);
    g_brBorder = CreateSolidBrush(C_BORDER);
    g_brEdit   = CreateSolidBrush(C_SURF);

    g_penWhite  = CreatePen(PS_SOLID, 1, C_WHITE);
    g_penBorder = CreatePen(PS_SOLID, 1, C_BORDER);
    g_penGray   = CreatePen(PS_SOLID, 1, C_GRAY);
    g_penBlack  = CreatePen(PS_SOLID, 1, RGB(0,0,0));
    (void)lf;
}
static void DeleteAssets(void) {
    DeleteObject(g_fLogo); DeleteObject(g_fTitle); DeleteObject(g_fNav);
    DeleteObject(g_fBody); DeleteObject(g_fBold);  DeleteObject(g_fSmall);
    DeleteObject(g_fSec);
    DeleteObject(g_brBg);    DeleteObject(g_brPanel); DeleteObject(g_brSurf);
    DeleteObject(g_brSel);   DeleteObject(g_brHover); DeleteObject(g_brWhite);
    DeleteObject(g_brBorder);DeleteObject(g_brEdit);
    DeleteObject(g_penWhite);DeleteObject(g_penBorder);DeleteObject(g_penGray);
    DeleteObject(g_penBlack);
}

/* ---------- оконная процедура ---------- */
static void UpdateEdits(void) {
    if (!g_editSrv || !g_editMod) return;
    ShowWindow(g_editSrv, g_screen == SCR_SERVERS ? SW_SHOW : SW_HIDE);
    int showMod = (g_screen == SCR_SETTINGS && g_tab == 0);
    ShowWindow(g_editMod, showMod ? SW_SHOW : SW_HIDE);
    MoveWindow(g_editSrv, 84, g_H - 46, 260, 30, TRUE);
    MoveWindow(g_editMod, 102, 134, 300, 30, TRUE);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        CreateAssets();
        for (int i = 0; i < NMOD; i++) MOD_ON[i] = MOD_DEF[i];
        LoadCfg();
        g_editSrv = CreateWindowExW(0, L"EDIT", L"",
            WS_CHILD | WS_TABSTOP | ES_AUTOHSCROLL,
            84, 700, 260, 30, hwnd, (HMENU)(INT_PTR)101, g_hInst, NULL);
        g_editMod = CreateWindowExW(0, L"EDIT", L"",
            WS_CHILD | WS_TABSTOP | ES_AUTOHSCROLL,
            102, 134, 300, 30, hwnd, (HMENU)(INT_PTR)102, g_hInst, NULL);
        SendMessageW(g_editSrv, WM_SETFONT, (WPARAM)g_fBody, TRUE);
        SendMessageW(g_editMod, WM_SETFONT, (WPARAM)g_fBody, TRUE);
        SendMessageW(g_editSrv, EM_SETLIMITTEXT, 96, 0);
        SendMessageW(g_editMod, EM_SETLIMITTEXT, 96, 0);
        FilterSrv();
        FilterMod();
        wcscpy(g_statusSrv, L"Выберите сервер и нажмите «Подключиться»");
        g_statusSet[0] = 0;
        UpdateEdits();

        BOOL dark = TRUE;
        DwmSetWindowAttribute(hwnd, 20, &dark, sizeof dark);
        DwmSetWindowAttribute(hwnd, 19, &dark, sizeof dark);
        return 0;
    }
    case WM_SIZE: {
        g_W = LOWORD(lp); g_H = HIWORD(lp);
        if (g_W < 1) g_W = 1;
        if (g_H < 1) g_H = 1;
        UpdateEdits();
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
    }
    case WM_GETMINMAXINFO: {
        MINMAXINFO* m = (MINMAXINFO*)lp;
        m->ptMinTrackSize.x = 1024;
        m->ptMinTrackSize.y = 640;
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT:
        Paint(hwnd);
        return 0;
    case WM_CTLCOLOREDIT: {
        HDC ed = (HDC)wp;
        SetTextColor(ed, C_WHITE);
        SetBkColor(ed, C_SURF);
        return (LRESULT)g_brEdit;
    }
    case WM_MOUSEMOVE: {
        int hv = HitAt(GET_X_LPARAM(lp), GET_Y_LPARAM(lp));
        if (hv != g_hover) {
            g_hover = hv;
            InvalidateRect(hwnd, NULL, FALSE);
        }
        TRACKMOUSEEVENT tme; memset(&tme, 0, sizeof tme);
        tme.cbSize = sizeof tme; tme.dwFlags = TME_LEAVE;
        tme.hwndTrack = hwnd;
        TrackMouseEvent(&tme);
        return 0;
    }
    case WM_MOUSELEAVE:
        if (g_hover) { g_hover = 0; InvalidateRect(hwnd, NULL, FALSE); }
        return 0;
    case WM_LBUTTONDOWN: {
        SetFocus(hwnd);
        int id = HitAt(GET_X_LPARAM(lp), GET_Y_LPARAM(lp));
        if (id == ID_NAV_SERVERS) {
            g_screen = SCR_SERVERS;
            UpdateEdits();
        } else if (id == ID_NAV_SETTINGS) {
            g_screen = SCR_SETTINGS;
            UpdateEdits();
        } else if (id >= ID_SRV_ROW && id < ID_SRV_ROW + NSRV) {
            int j = id - ID_SRV_ROW;
            if (j < g_srvN) {
                g_srvSel = g_srvVis[j];
                swprintf(g_statusSrv, 256, L"Выбрано: %s  (%d/%d, пинг %s)",
                         SRV[g_srvSel].name, SRV[g_srvSel].pl, SRV[g_srvSel].mx,
                         SRV[g_srvSel].ping);
            }
        } else if (id >= ID_STAB && id < ID_STAB + NTABS) {
            g_tab = id - ID_STAB;
            g_modScroll = 0;
            UpdateEdits();
        } else if (id >= ID_MOD_ROW && id < ID_MOD_ROW + NMOD) {
            int mi = id - ID_MOD_ROW;
            MOD_ON[mi] = !MOD_ON[mi];
            SaveCfg();
            swprintf(g_statusSet, 256, L"%s: %s  ·  сохранено в byazen.cfg",
                     MOD_NAME[mi], MOD_ON[mi] ? L"вкл" : L"выкл");
        } else if (id >= ID_SEC && id < ID_SEC + NSEC) {
            int si = id - ID_SEC;
            swprintf(g_statusSet, 256, L"Раздел «%s» — в разработке", SEC_T[si]);
        } else if (id == ID_REFRESH) {
            wcscpy(g_statusSrv, L"Список обновлён: 30 серверов (демо-данные)");
        } else if (id == ID_CONNECT) {
            swprintf(g_statusSrv, 256,
                     L"Подключение к «%s» — ядро DDNet не входит в эту сборку",
                     SRV[g_srvSel].name);
        } else if (id == ID_RESET) {
            for (int i = 0; i < NMOD; i++) MOD_ON[i] = MOD_DEF[i];
            SaveCfg();
            wcscpy(g_statusSet, L"Настройки сброшены до значений по умолчанию");
        }
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
    }
    case WM_MOUSEWHEEL: {
        int d = GET_WHEEL_DELTA_WPARAM(wp);
        int rows = d / 120;
        if (g_screen == SCR_SERVERS) {
            g_srvScroll -= rows * 3;
            if (g_srvScroll < 0) g_srvScroll = 0;
        } else if (g_tab == 0) {
            g_modScroll -= rows * 56;
            if (g_modScroll < 0) g_modScroll = 0;
        }
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
    }
    case WM_COMMAND: {
        if (HIWORD(wp) == EN_CHANGE) {
            if ((HWND)lp == g_editSrv) { FilterSrv(); g_srvScroll = 0; }
            else if ((HWND)lp == g_editMod) { FilterMod(); g_modScroll = 0; }
            InvalidateRect(hwnd, NULL, FALSE);
        }
        return 0;
    }
    case WM_DESTROY:
        DeleteAssets();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

/* ---------- точка входа ---------- */
static int Run(void) {
    SetProcessDPIAware();
    InitCfgPath();

    WNDCLASSEXW wc;
    memset(&wc, 0, sizeof wc);
    wc.cbSize = sizeof wc;
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = g_hInst;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hIcon = LoadIconW(NULL, IDI_APPLICATION);
    wc.lpszClassName = L"ByAzenWnd";
    if (!RegisterClassExW(&wc)) return 1;

    HWND hwnd = CreateWindowExW(0, L"ByAzenWnd",
        L"ByAzen 1.0 — DDNet Client",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1300, 820,
        NULL, NULL, g_hInst, NULL);
    if (!hwnd) return 1;

    g_hwnd = hwnd;
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR cmd, int show) {
    (void)hPrev; (void)cmd; (void)show;
    g_hInst = hInst;
    return Run();
}

int main(void) {
    if (!g_hInst) g_hInst = GetModuleHandleW(NULL);
    return Run();
}
