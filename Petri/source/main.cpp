// Windows x64, Unicode. Сборка в Visual Studio или с помощью Zig.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <wchar.h>
#include <stdarg.h>
#include "model.h"
#ifdef _MSC_VER
#pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif

namespace {
HINSTANCE instance;
HWND win,box[59],report,numberLabel;
HFONT body,bold,title;
HBRUSH white;
int scale=100,steps=0;
int px(int n){return MulDiv(n,scale,100);}
const int presets[][14]={{},{1,2,3,4,5,6,18,26,27,29,48},{16,17,26,27,28,30,31,32,35,42,49},{1,3,4,5,16,18,26,28,32,34,48},{8,10,16,17,26,27,28,30,31,32,35,41}};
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
HWND caption;

HWND item(const wchar_t* type,const wchar_t* text,int x,int y,int w,int h,DWORD style,int id,HFONT font){
    HWND control=CreateWindowExW(0,type,text,WS_CHILD|WS_VISIBLE|style,px(x),px(y),px(w),px(h),
        win,(HMENU)(INT_PTR)id,instance,nullptr);
    SendMessageW(control,WM_SETFONT,(WPARAM)font,TRUE);
    return control;
}
void label(const wchar_t* text,int x,int y,int w,HFONT font){
    item(L"STATIC",text,x,y,w,26,SS_LEFT,0,font);
}
HWND button(const wchar_t* text,int x,int y,int w,int id,bool check=false){
    return item(L"BUTTON",text,x,y,w,check?27:36,WS_TABSTOP|(check?BS_AUTOCHECKBOX:BS_PUSHBUTTON),id,body);
}
bool checked(HWND h){return SendMessageW(h,BM_GETCHECK,0,0)==BST_CHECKED;}
void check(HWND h,bool v){SendMessageW(h,BM_SETCHECK,v?BST_CHECKED:BST_UNCHECKED,0);}
void group(const wchar_t* name,int a,int b,int x,int y){
    label(name,x,y,460,bold);
    for(int p=a;p<=b;++p){
        wchar_t s[200];swprintf(s,200,L"b%d    %ls",p,labels[p]);
        box[p]=button(s,x,y+25+(p-a)*25,480,100+p,true);
    }
}
void display(bool result){
    for(HWND c=GetWindow(win,GW_CHILD);c;c=GetWindow(c,GW_HWNDNEXT)) {
        int id=GetDlgCtrlID(c);
        if(c==report || id==9 || id==10 || id==8) ShowWindow(c,result?SW_SHOW:SW_HIDE);
        else if(id!=6 && id!=7 && c!=caption) ShowWindow(c,result?SW_HIDE:SW_SHOW);
    }
    SetWindowTextW(caption,result?L"Результат моделирования":L"Гинекология   •   Сеть Петри");
}
void changed(){
    steps=0;int n=0;
    for(int p=1;p<=58;++p)if(box[p]&&checked(box[p])) ++n;
    wchar_t s[64];swprintf(s,64,L"Выбрано %d из 31",n);SetWindowTextW(numberLabel,s);
    display(false);
}
void load(int k){
    for(int p=1;p<=58;++p)if(box[p]){
        bool v=false;
        if(!v)for(int j:presets[k])if(j==p)v=true;
        check(box[p],v);
    }
    changed();
}
wchar_t text[16384];
void append(const wchar_t* fmt,...){
    size_t i=wcslen(text);va_list args;va_start(args,fmt);
    vswprintf(text+i,16384-i,fmt,args);va_end(args);
}
void calculate(int limit){
    petri_reset(0);
    for(int p=1;p<=58;++p)if(box[p])mark(p,checked(box[p]));
    steps=0;
    while(steps<limit&&petri_step())++steps;
    text[0]=0;
    if(next_transition())append(L"Шаг %d. Следующий переход — d%d.\r\n",steps,next_transition());
    else append(L"Расчёт завершён. Срабатываний — %d.\r\n",steps);
    append(L"Учебная модель. Результат не является диагнозом или назначением лечения.\r\n\r\n");
    bool found=false;
    for(int p=43;p<=46;++p)if(maximum(p)){append(L"b%d    %ls\r\n",p,labels[p]);found=true;}
    if(tokens(40))append(L"b40    Подозрение на опухоль. Для продолжения ветви нужны данные МРТ.\r\n");
    else if(!found)append(L"Диагностические позиции пока не достигнуты.\r\n");
    append(L"\r\nТАКТИКА ПО СХЕМЕ\r\n");
    bool any=false;
    for(int p=50;p<=58;++p)if(p!=52&&tokens(p)){append(L"b%d    %ls    × %d\r\n",p,labels[p],tokens(p));any=true;}
    if(!any)append(L"На выходах нет фишек.");
    append(L"\r\n\r\nМАКСИМУМ ФИШЕК / ПОРОГ\r\nb36    %d / 5          b37    %d / 6\r\nb38    %d / 5          b39    %d / 4\r\n",maximum(36),maximum(37),maximum(38),maximum(39));
    append(L"\r\nПОСЛЕДОВАТЕЛЬНОСТЬ ПЕРЕХОДОВ\r\n");
    for(int i=0;i<steps;i++)append(L"d%d  ",event_at(i));
    append(L"\r\n\r\nТЕКУЩАЯ МАРКИРОВКА\r\n");
    for(int p=1;p<=58;++p)if(tokens(p))append(L"b%d × %d    ",p,tokens(p));
    append(L"\r\n\r\nЖУРНАЛ СРАБАТЫВАНИЙ\r\n");
    for(int i=0;i<steps;++i){
        int t=event_at(i);append(L"%d. d%d     ",i+1,t);
        for(int p=1;p<=58;++p)if(input_weight(t,p))append(L"%d×b%d ",input_weight(t,p),p);
        append(L"→ ");
        for(int p=1;p<=58;++p)if(output_weight(t,p))append(L"b%d ",p);
        append(L"\r\n");
    }
    SetWindowTextW(report,text);display(true);SendMessageW(report,EM_SETSEL,0,0);
}
HFONT font(int size,int weight){
    return CreateFontW(-px(size),0,0,0,weight,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
}
void init(){
    white=CreateSolidBrush(RGB(255,255,255));
    title=font(22,700);bold=font(17,700);body=font(16,400);
    caption=item(L"STATIC",L"",24,13,710,30,0,0,title);
    group(L"Анамнез",1,11,24,53);
    group(L"Осмотр гинеколога",16,21,24,365);
    group(L"УЗИ",26,35,521,53);
    group(L"МРТ",41,42,521,339);
    group(L"Планирование беременности",48,49,521,424);
    numberLabel=item(L"STATIC",L"",790,17,210,26,0,0,bold);
    label(L"Учебная модель. Отметьте признаки или загрузите один из четырёх примеров.",24,558,945,body);
    for(int i=1;i<=4;++i){
        wchar_t s[32];swprintf(s,32,L"Пример %d",i);
        button(s,24+(i-1)*110,597,103,i);
    }
    button(L"Сбросить",472,597,117,5);
    button(L"Один шаг",690,597,148,6);
    button(L"Выполнить",850,597,148,7);
    report=item(L"EDIT",L"",24,51,974,527,ES_LEFT|ES_MULTILINE|ES_READONLY|WS_VSCROLL|WS_TABSTOP|WS_BORDER|ES_AUTOVSCROLL,80,body);
    SendMessageW(report,EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELPARAM(px(10),px(10)));
    button(L"К вводу",24,597,136,10);
    button(L"Копировать результат",177,597,230,9);
    button(L"Назад на шаг",430,597,154,8);
    load(0);
}
LRESULT CALLBACK proc(HWND h,UINT msg,WPARAM wp,LPARAM lp){
    switch(msg){
    case WM_CREATE:win=h;init();return 0;
    case WM_CTLCOLORSTATIC:case WM_CTLCOLORBTN:
        SetTextColor((HDC)wp,RGB(20,50,82));SetBkColor((HDC)wp,RGB(255,255,255));return (LRESULT)white;
    case WM_COMMAND:{
        if(HIWORD(wp)!=BN_CLICKED)break;
        int id=LOWORD(wp);
        if(id>=1&&id<=4)load(id);
        else if(id==5)load(0);
        else if(id==6)calculate(steps+1);
        else if(id==7)calculate(256);
        else if(id==8)calculate(steps?steps-1:0);
        else if(id==9){SendMessageW(report,EM_SETSEL,0,-1);SendMessageW(report,WM_COPY,0,0);SendMessageW(report,EM_SETSEL,0,0);}
        else if(id==10)display(false);
        else if(id>=101&&id<=158){
            int p=id-100;
            if(checked(box[p])){
                if(p==41||p==42)check(box[83-p],false);
                if(p==48||p==49)check(box[97-p],false);
                if(p==29||p==30)check(box[59-p],false);
            }
            changed();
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
    RECT desktop{};SystemParametersInfoW(SPI_GETWORKAREA,0,&desktop,0);
    if(desktop.bottom>desktop.top+60 && px(654)>desktop.bottom-desktop.top-60)scale=(desktop.bottom-desktop.top-60)*100/654;
    if(desktop.right>desktop.left+30 && px(1022)>desktop.right-desktop.left-30)scale=(desktop.right-desktop.left-30)*100/1022;
    WNDCLASSW w{};w.lpfnWndProc=proc;w.hInstance=hi;w.lpszClassName=L"PetriNet58";
    w.hCursor=LoadCursorW(nullptr,IDC_ARROW);w.hbrBackground=(HBRUSH)GetStockObject(WHITE_BRUSH);
    if(!RegisterClassW(&w))return 1;
    DWORD style=WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
    RECT r{0,0,px(1022),px(654)};AdjustWindowRect(&r,style,FALSE);
    HWND h=CreateWindowW(w.lpszClassName,L"Сеть Петри   •   58 позиций и 47 переходов",style,CW_USEDEFAULT,CW_USEDEFAULT,r.right-r.left,r.bottom-r.top,nullptr,nullptr,hi,nullptr);
    if(!h)return 2;
    ShowWindow(h,show);UpdateWindow(h);
    MSG msg{};
    while(GetMessageW(&msg,nullptr,0,0)>0){
        if(!IsDialogMessageW(h,&msg)){TranslateMessage(&msg);DispatchMessageW(&msg);}
    }
    DeleteObject(body);DeleteObject(bold);DeleteObject(title);DeleteObject(white);
    return 0;
}
