// Windows x64, Unicode. Сборка в Visual Studio или с помощью Zig.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <wchar.h>
#include <stdarg.h>
#include "model.h"
#include "examples.h"
#ifdef _MSC_VER
#pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif

namespace {
HINSTANCE instance;
HWND win,box[59],report,results;
HFONT body,bold,printFont;
HBRUSH lavender,pink,white;
int scale=100;
int px(int n){return MulDiv(n,scale,100);}
const wchar_t* labels[]={L"",
    L"Нарушения мочеиспускания",
    L"Снижение фертильности",
    L"Нарушение менструального цикла",
    L"Боль внизу живота",
    L"Мигрень",
    L"Слабость",
    L"Перенесённые аборты",
    L"Лихорадка неясного генеза",
    L"Признаки анемии",
    L"Кровянистые выделения вне цикла",
    L"Наследственная предрасположенность",
    L"Симптомы, похожие на эндометриоз матки",
    L"Симптомы, похожие на фибромиому матки",
    L"Симптомы, похожие на аденомиоз матки",
    L"Симптомы, похожие на аденокарциному матки",
    L"Увеличение матки при осмотре",
    L"Увеличение регионарных лимфоузлов",
    L"Болезненность матки при осмотре",
    L"Узловатость матки при пальпации",
    L"Подслизистый узел в канале шейки матки",
    L"Бугристая поверхность матки",
    L"Осмотр врача при подозрении на эндометриоз матки",
    L"Осмотр врача при подозрении на фибромиому матки",
    L"Осмотр врача при подозрении на аденомиоз матки",
    L"Осмотр врача при подозрении на аденокарциному матки",
    L"Увеличение размеров матки",
    L"Деформация контура матки узлами",
    L"Неоднородная эхоструктура миометрия",
    L"Множественные узлы",
    L"Единичные узлы",
    L"Кальцинаты в узле миометрия",
    L"Асимметричное утолщение стенок матки",
    L"Эндометрий > 4 мм при кровотечении после менопаузы",
    L"Гиперэхогенные островки в миометрии",
    L"Нечёткие контуры матки",
    L"УЗИ, характерное для эндометриоза матки",
    L"УЗИ, характерное для фибромиомы матки",
    L"УЗИ, характерное для аденомиоза матки",
    L"УЗИ, характерное для аденокарциномы матки",
    L"Подозрение на опухоль",
    L"Контраст накапливается",
    L"Контраст не накапливается",
    L"Эндометриоз матки",
    L"Фибромиома матки",
    L"Аденомиоз матки",
    L"Аденокарцинома матки",
    L"Использование гормональной терапии",
    L"Планируется",
    L"Не планируется",
    L"Приём прогестагенов",
    L"Снижение гормональной стимуляции (ВМС, КОК, аГнРГ)",
    L"Симптоматическая помощь",
    L"Приём НПВС",
    L"Приём препаратов железа",
    L"УЗИ и осмотр гинеколога каждые 6–12 месяцев",
    L"Проведение оперативного вмешательства",
    L"Проведение лучевой терапии",
    L"Проведение химиотерапии"};

constexpr COLORREF inputBG=RGB(198,199,251);
const wchar_t* upper[]={L"ЭНДОМЕТРИОЗ МАТКИ",L"ФИБРОМИОМА МАТКИ",L"АДЕНОМИОЗ МАТКИ",L"АДЕНОКАРЦИНОМА МАТКИ"};
wchar_t text[16384];
void append(const wchar_t* fmt,...){
    size_t i=wcslen(text);va_list args;va_start(args,fmt);
    vswprintf(text+i,16384-i,fmt,args);va_end(args);
}
const wchar_t* points(int n){
    if(n%100>=11 && n%100<=14)return L"баллов";
    if(n%10==1)return L"балл";
    if(n%10>=2 && n%10<=4)return L"балла";
    return L"баллов";
}
void formatResult(const Diagnosis& d){
    text[0]=0;
    append(L"=== РЕЗУЛЬТАТЫ ДИАГНОСТИКИ ===\r\n\r\n");
    for(int j=0;j<4;++j)
        append(L"%ls: %d %ls\r\n",labels[43+j],d.scores[j],points(d.scores[j]));
    append(L"\r\nВероятный диагноз: ");
    if (d.winner) append(L"%ls\r\n",upper[d.winner-43]);
    else if(d.tie) append(L"НЕОДНОЗНАЧНЫЙ РЕЗУЛЬТАТ\r\n");
    else append(L"НЕДОСТАТОЧНО ДАННЫХ\r\n");
    if (d.candidates>1){
        append(L"Варианты по сети: ");
        bool first=true;
        for(int j=0;j<4;++j) if(d.reached[j]){
            append(L"%ls%ls",first?L"":L", ",labels[43+j]);first=false;
        }
        append(L".\r\n");
    }
    if (d.awaitingMRI) append(L"Для уточнения опухолевой ветви нужны сведения о контрастировании на МРТ.\r\n");
    append(L"\r\nМЕТОДЫ ЛЕЧЕНИЯ:\r\n");
    if (!d.winner){
        append(L"Методы лечения не определены. Требуется уточнение диагноза.\r\n");
    } else if (d.winner==46){
        append(L"1. Хирургическое лечение.\r\n2. Лучевая терапия.\r\n3. Химиотерапия.\r\n");
        append(L"Тактику определяет онколог после подтверждения диагноза и уточнения стадии.\r\n");
    } else {
        if(tokens(50))append(L"1. Гормональная терапия прогестагенами с учётом планирования беременности.\r\n");
        else if(tokens(51))append(L"1. Гормональная терапия с учётом противопоказаний и репродуктивных планов.\r\n");
        else append(L"1. Выбор гормональной терапии после уточнения планов беременности.\r\n");
        append(L"2. Симптоматическая помощь при боли, в том числе НПВС по назначению врача.\r\n");
        append(L"3. Препараты железа при подтверждённом дефиците.\r\n");
        if(tokens(55))append(L"4. Наблюдение у гинеколога и контрольное УЗИ по плану врача.\r\n");
    }
    append(L"\r\n\r\nОБЩИЕ РЕКОМЕНДАЦИИ:\r\n");
    append(L"• Обратиться к гинекологу для уточнения диагноза.\r\n");
    if(d.reached[3] || d.awaitingMRI)append(L"• Обсудить с врачом консультацию онкогинеколога и гистологическое исследование.\r\n");
    append(L"• Взять на консультацию результаты обследований.\r\n");
    append(L"• При обильном кровотечении или резкой боли обратиться за неотложной помощью.\r\n");
    append(L"\r\n\r\nПРИМЕЧАНИЕ: ");
    if(d.tie)append(L"У нескольких вариантов одинаковая сумма баллов.\r\n");
    else if(d.candidates>1)append(L"Совпали признаки нескольких заболеваний. Нужна оценка специалиста.\r\n");
    else if(!d.winner)append(L"Отсутствие результата не исключает заболевания.\r\n");
    else append(L"Баллы отражают число совпадений с таблицей признаков.\r\n");
    append(L"Это учебная модель. Вывод программы не заменяет диагноз и назначения врача.");
}

HFONT font(int size,int weight){
    return CreateFontW(-px(size),0,0,0,weight,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Arial");
}
HWND item(const wchar_t* type,const wchar_t* name,int x,int y,int w,int h,DWORD style,int id,HFONT f){
    HWND control=CreateWindowExW(0,type,name,WS_CHILD|WS_VISIBLE|style,px(x),px(y),px(w),px(h),
        win,(HMENU)(INT_PTR)id,instance,nullptr);
    SendMessageW(control,WM_SETFONT,(WPARAM)f,TRUE);
    return control;
}
bool checked(HWND h){return SendMessageW(h,BM_GETCHECK,0,0)==BST_CHECKED;}
void check(HWND h,bool v){SendMessageW(h,BM_SETCHECK,v?BST_CHECKED:BST_UNCHECKED,0);}
void group(const wchar_t* name,int a,int b,int x,int y){
    item(L"STATIC",name,x,y,460,24,SS_LEFT,0,bold);
    for(int p=a;p<=b;++p)
        box[p]=item(L"BUTTON",labels[p],x,y+26+(p-a)*25,470,24,WS_TABSTOP|BS_AUTOCHECKBOX,100+p,body);
}
void button(const wchar_t* name,int x,int w,int id){
    item(L"BUTTON",name,x,584,w,38,WS_TABSTOP|(id==7?BS_DEFPUSHBUTTON:BS_PUSHBUTTON),id,id==7?bold:body);
}
void load(int k){
    for(int p=1;p<=58;++p)if(box[p]){
        bool v=false;
        for(int j:examples[k])if(j==p)v=true;
        check(box[p],v);
    }
}
void init(){
    bold=font(17,700);body=font(16,400);printFont=font(18,400);
    group(L"Анамнез пациентки",1,11,26,21);
    group(L"Осмотр гинеколога",16,21,26,344);
    group(L"УЗИ",26,35,521,21);
    group(L"МРТ",41,42,521,317);
    group(L"Планирование беременности",48,49,521,421);
    item(L"STATIC",L"Отметьте выявленные признаки или выберите учебный пример.",26,547,920,24,SS_LEFT,0,body);
    for(int i=1;i<=4;++i){
        wchar_t s[24];swprintf(s,24,L"Пример %d",i);
        button(s,26+(i-1)*115,105,i);
    }
    button(L"Сбросить",608,136,5);
    button(L"Выполнение",763,220,7);
    load(0);
}
LRESULT CALLBACK resultProc(HWND h,UINT msg,WPARAM wp,LPARAM lp){
    switch(msg){
    case WM_CREATE:
        report=CreateWindowExW(WS_EX_CLIENTEDGE,L"EDIT",text,
            WS_CHILD|WS_VISIBLE|WS_TABSTOP|ES_MULTILINE|ES_READONLY|ES_AUTOVSCROLL|WS_VSCROLL,
            0,0,0,0,h,(HMENU)80,instance,nullptr);
        SendMessageW(report,WM_SETFONT,(WPARAM)printFont,TRUE);
        SendMessageW(report,EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELPARAM(px(6),px(6)));
        SendMessageW(report,EM_SETSEL,0,0);
        return 0;
    case WM_SIZE:
        if(wp!=SIZE_MINIMIZED)MoveWindow(report,px(12),px(12),LOWORD(lp)-px(24),HIWORD(lp)-px(24),TRUE);
        return 0;
    case WM_GETMINMAXINFO:{
        MINMAXINFO* m=(MINMAXINFO*)lp;m->ptMinTrackSize={px(420),px(310)};return 0;
    }
    case WM_CTLCOLORSTATIC:case WM_CTLCOLOREDIT:
        SetTextColor((HDC)wp,RGB(14,14,18));SetBkColor((HDC)wp,RGB(255,255,255));return (LRESULT)white;
    case WM_COMMAND: if(LOWORD(wp)==IDCANCEL){SendMessageW(h,WM_CLOSE,0,0);return 0;} break;
    case WM_CLOSE:EnableWindow(win,TRUE);DestroyWindow(h);SetActiveWindow(win);return 0;
    case WM_DESTROY:results=nullptr;report=nullptr;return 0;
    }
    return DefWindowProcW(h,msg,wp,lp);
}
void calculate(){
    bool input[59]{};
    for(int p=1;p<=58;++p)input[p]=box[p] && checked(box[p]);
    formatResult(diagnose(input));
    RECT r{0,0,px(910),px(650)},parent{};
    GetWindowRect(win,&parent);
    AdjustWindowRect(&r,WS_OVERLAPPEDWINDOW,FALSE);
    int w=r.right-r.left,h=r.bottom-r.top;
    results=CreateWindowW(L"PetriReport",L"Результаты диагностики и рекомендации",WS_OVERLAPPEDWINDOW,
        (parent.left+parent.right-w)/2,(parent.top+parent.bottom-h)/2,w,h,win,nullptr,instance,nullptr);
    if(!results){MessageBoxW(win,L"Не удалось открыть результаты.",L"Ошибка",MB_ICONERROR);return;}
    EnableWindow(win,FALSE);ShowWindow(results,SW_SHOW);SetFocus(report);
    SendMessageW(report,EM_SETSEL,0,0);
    SendMessageW(report,EM_SCROLLCARET,0,0);
}
LRESULT CALLBACK proc(HWND h,UINT msg,WPARAM wp,LPARAM lp){
    switch(msg){
    case WM_CREATE:win=h;init();return 0;
    case WM_CTLCOLORSTATIC:case WM_CTLCOLORBTN:
        SetTextColor((HDC)wp,RGB(16,17,46));SetBkColor((HDC)wp,inputBG);return (LRESULT)lavender;
    case WM_COMMAND:{
        if(HIWORD(wp)!=BN_CLICKED)break;
        int id=LOWORD(wp);
        if(id>=1&&id<=4)load(id);
        else if(id==5)load(0);
        else if(id==7)calculate();
        else if(id>=101&&id<=158){
            int p=id-100;
            if(checked(box[p])){
                if(p==41||p==42)check(box[83-p],false);
                if(p==48||p==49)check(box[97-p],false);
                if(p==29||p==30)check(box[59-p],false);
            }
        }
        return 0;
    }
    case WM_DESTROY:PostQuitMessage(0);return 0;
    }
    return DefWindowProcW(h,msg,wp,lp);
}
}
int WINAPI wWinMain(HINSTANCE hi,HINSTANCE,LPWSTR,int show){
    instance=hi;SetProcessDPIAware();InitCommonControls();
    HDC dc=GetDC(nullptr);scale=GetDeviceCaps(dc,LOGPIXELSY)*100/96;ReleaseDC(nullptr,dc);
    RECT desk{};SystemParametersInfoW(SPI_GETWORKAREA,0,&desk,0);
    if(desk.bottom>desk.top+80 && px(650)>desk.bottom-desk.top-80)scale=(desk.bottom-desk.top-80)*100/650;
    if(desk.right>desk.left+40 && px(1010)>desk.right-desk.left-40)scale=(desk.right-desk.left-40)*100/1010;
    lavender=CreateSolidBrush(inputBG);
    white=CreateSolidBrush(RGB(255,255,255));pink=CreateSolidBrush(RGB(250,198,211));
    WNDCLASSW w{};w.lpfnWndProc=proc;w.hInstance=hi;w.lpszClassName=L"PetriNet58";
    w.hCursor=LoadCursorW(nullptr,IDC_ARROW);w.hbrBackground=lavender;
    if(!RegisterClassW(&w))return 1;
    w.lpfnWndProc=resultProc;w.lpszClassName=L"PetriReport";w.hbrBackground=pink;
    if(!RegisterClassW(&w))return 1;
    DWORD style=WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
    RECT r{0,0,px(1010),px(650)};AdjustWindowRect(&r,style,FALSE);
    int width=r.right-r.left,height=r.bottom-r.top;
    HWND h=CreateWindowW(L"PetriNet58",L"Диагностика гинекологических заболеваний  •  Учебная модель",style,
        (desk.left+desk.right-width)/2,(desk.top+desk.bottom-height)/2,width,height,nullptr,nullptr,hi,nullptr);
    if(!h)return 2;
    ShowWindow(h,show);UpdateWindow(h);
    MSG msg{};
    while(GetMessageW(&msg,nullptr,0,0)>0){
        if(msg.message==WM_KEYDOWN){
            if(results && msg.wParam==VK_ESCAPE){SendMessageW(results,WM_CLOSE,0,0);continue;}
            if(results && msg.wParam=='A' && (GetKeyState(VK_CONTROL)&0x8000)){
                SendMessageW(report,EM_SETSEL,0,-1);continue;
            }
            if(!results && msg.wParam==VK_RETURN){calculate();continue;}
        }
        if(!IsDialogMessageW(results?results:h,&msg)){TranslateMessage(&msg);DispatchMessageW(&msg);}
    }
    DeleteObject(body);DeleteObject(bold);DeleteObject(printFont);
    DeleteObject(white);DeleteObject(pink);DeleteObject(lavender);
    return 0;
}
