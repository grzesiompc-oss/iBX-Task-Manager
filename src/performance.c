#include "performance.h"
#include <string.h>
static IbxPerfView view;
static HDC perf_dc;
static HBITMAP perf_bitmap,perf_old_bitmap;
static int perf_width,perf_height;
static void uptime_text(char *out)
{
    uint32_t days;unsigned hours,minutes,seconds;
    ibx_uptime_parts(view.uptime,&days,&hours,&minutes,&seconds);
    wsprintfA(out,"%lu dni %02u:%02u:%02u",(DWORD)days,hours,minutes,seconds);
}
static uint32_t series_value(const IbxPoint *p,unsigned series)
{
    switch(series) { case 0:return ibx_cpu_display(p->cpu_raw,view.cpu_strict);case 1:return p->ram;case 2:return p->virt;case 3:return p->sys;case 4:return p->user;default:return p->gdi; }
}
static void graph(HDC dc,RECT r,unsigned first,unsigned count)
{
    HBRUSH bg; HPEN pen,old; unsigned s,i,k; int x,y,connected; uint32_t age,value,previous_age=0;
    static const COLORREF colors[]={RGB(240,190,70),RGB(45,205,160),RGB(90,160,240),RGB(45,205,160),RGB(90,160,240),RGB(240,190,70)};
    bg=CreateSolidBrush(RGB(20,28,32));if(bg) { FillRect(dc,&r,bg);DeleteObject(bg); }
    pen=CreatePen(PS_SOLID,1,RGB(45,60,63));if(pen) {
        old=(HPEN)SelectObject(dc,pen);
        for(i=1;i<4;++i) { y=r.top+(r.bottom-r.top)*(int)i/4;MoveToEx(dc,r.left,y,NULL);LineTo(dc,r.right,y); }
        for(i=1;i<6;++i) { x=r.left+(r.right-r.left)*(int)i/6;MoveToEx(dc,x,r.top,NULL);LineTo(dc,x,r.bottom); }
        SelectObject(dc,old);DeleteObject(pen);
    }
    for(s=first;s<first+count;++s) {
        pen=CreatePen(PS_SOLID,1,colors[s]);if(!pen) continue;
        old=(HPEN)SelectObject(dc,pen);connected=0;
        for(i=0;i<view.measure->history.count;++i) {
            k=(view.measure->history.next+IBX_HISTORY-view.measure->history.count+i)%IBX_HISTORY;
            age=ibx_age(view.measure->current.tick,view.measure->history.point[k].tick);value=series_value(&view.measure->history.point[k],s);
            if(age>60000 || value>100) { connected=0;continue; }
            x=r.right-1-(int)(((uint64_t)age*(r.right-r.left-2))/60000);
            y=r.bottom-2-(int)(value*(r.bottom-r.top-3)/100);
            if(connected && previous_age-age<=view.interval*3) LineTo(dc,x,y);else MoveToEx(dc,x,y,NULL);
            connected=1;previous_age=age;
        }
        SelectObject(dc,old);DeleteObject(pen);
    }
}
static void number(char *out,uint32_t value)
{
    if(value<=100) wsprintfA(out,"%lu%%",(DWORD)value);else lstrcpyA(out,"N/D");
}
static void paint_line(HDC dc,const RECT *panel,int y,const char *text)
{
    RECT r=*panel;r.left+=8;r.right-=8;r.top+=y;r.bottom=r.top+16;
    DrawTextA(dc,text,-1,&r,DT_SINGLELINE|DT_NOPREFIX);
}
static void memory_number(char *out,DWORD value,int valid)
{
    if(valid) wsprintfA(out,"%lu KiB",value/1024);else lstrcpyA(out,"N/D");
}
static void draw_panel(HDC dc,RECT r,unsigned which)
{
    RECT head=r,g;HBRUSH brush;char text[512],v[6][24],clock[64];unsigned i;
    const IbxPoint *p=&view.measure->current;const IbxSwap *swap=&view.measure->swap.current;
    static const char *titles[]={"Procesor (CPU)","Pamięć RAM","System i wolne zasoby","Plik wymiany (SWAP)"};
    FillRect(dc,&r,(HBRUSH)(COLOR_BTNFACE+1));DrawEdge(dc,&r,EDGE_SUNKEN,BF_RECT);
    head.left+=2;head.right-=2;head.top+=2;head.bottom=head.top+22;
    brush=CreateSolidBrush(RGB(31,64,70));if(brush) {FillRect(dc,&head,brush);DeleteObject(brush);}
    SetTextColor(dc,RGB(235,240,225));paint_line(dc,&r,5,titles[which]);
    SetTextColor(dc,GetSysColor(COLOR_BTNTEXT));
    for(i=0;i<6;++i) number(v[i],series_value(p,i));
    if(which==0) {
        SetTextColor(dc,GetSysColor(COLOR_BTNTEXT));
        wsprintfA(text,"Obciążenie: %s%s",v[0],view.cpu_strict?" — tryb ścisły":"");paint_line(dc,&r,30,text);
        SetTextColor(dc,GetSysColor(COLOR_BTNTEXT));
        
        paint_line(dc,&r,66,"0–100%; bursztynowy; ostatnie 60 s próbek");
        g=r;g.left+=8;g.right-=8;g.top+=86;g.bottom-=8;graph(dc,g,0,1);
    } else if(which==1) {
        wsprintfA(text,"Zajętość: %s",v[1]);paint_line(dc,&r,30,text);
        if(p->ram<=100) wsprintfA(text,"RAM wolne/całe: %lu / %lu KiB",view.measure->memory.dwAvailPhys/1024,view.measure->memory.dwTotalPhys/1024);
        else lstrcpyA(text,"RAM wolne/całe: N/D");
        paint_line(dc,&r,49,text);paint_line(dc,&r,66,"0–100%; RAM zielona; ostatnie 60 s próbek");
        g=r;g.left+=8;g.right-=8;g.top+=86;g.bottom-=8;graph(dc,g,1,1);
    } else if(which==2) {
        if(view.process_count!=IBX_NA) wsprintfA(text,"Procesy: %lu",view.process_count);else lstrcpyA(text,"Procesy: N/D");
        paint_line(dc,&r,30,text);
        wsprintfA(text,"Wolne: SYSTEM %s | USER %s | GDI %s",v[3],v[4],v[5]);paint_line(dc,&r,48,text);
        uptime_text(clock);wsprintfA(text,"Czas pracy Windows: %s",clock);paint_line(dc,&r,66,text);
        paint_line(dc,&r,84,"Minimalny potwierdzony czas pracy systemu");
        paint_line(dc,&r,102,"Zasoby [%], 60 s: SYS ziel., USER nieb., GDI burszt.");
        g=r;g.left+=8;g.right-=8;g.top+=122;g.bottom-=8;graph(dc,g,3,3);
    } else {
        memory_number(v[0],swap->allocated,swap->valid&1);memory_number(v[1],swap->used,swap->valid&2);
        memory_number(v[2],swap->free_bytes,swap->valid&8);memory_number(v[3],swap->defective,swap->valid&4);
        wsprintfA(text,"Przydzielone: %s",v[0]);paint_line(dc,&r,30,text);
        ibx_swapconfig_text(view.swap_config,v[5]);wsprintfA(text,"Maksymalna wielkość: %s",v[5]);paint_line(dc,&r,48,text);
        wsprintfA(text,"Używane: %s | Wolne: %s",v[1],v[2]);paint_line(dc,&r,66,text);
        number(v[4],swap->percent);wsprintfA(text,"Niezdatne: %s | Wykorzystanie: %s",v[3],v[4]);paint_line(dc,&r,84,text);
        g=r;g.left+=8;g.right-=8;g.top+=106;g.bottom=g.top+14;
        brush=CreateSolidBrush(RGB(20,28,32));if(brush) {FillRect(dc,&g,brush);DeleteObject(brush);}
        if((swap->valid&16) && swap->percent<=100) {
            g.right=g.left+(int)((r.right-r.left-16)*swap->percent/100);
            brush=CreateSolidBrush(RGB(45,180,135));if(brush) {FillRect(dc,&g,brush);DeleteObject(brush);}
        }

    }
}
void ibx_performance_free(void)
{
    if(perf_dc && perf_old_bitmap) SelectObject(perf_dc,perf_old_bitmap);
    if(perf_bitmap) DeleteObject(perf_bitmap);
    if(perf_dc) DeleteDC(perf_dc);
    perf_dc=NULL;perf_bitmap=NULL;perf_old_bitmap=NULL;perf_width=perf_height=0;
}
void ibx_performance_draw(HWND w,HDC dc,const IbxPerfView *input)
{
    RECT client,r,local,gutter;IbxRect panels[4];HFONT old;unsigned i;int width,height,good;
    view=*input;
    GetClientRect(w,&client);ibx_panel_layout(client.right,client.bottom,panels);
    width=client.right/2;height=client.bottom/2;
    if(perf_width!=width || perf_height!=height) {
        ibx_performance_free();perf_dc=CreateCompatibleDC(dc);
        if(perf_dc) perf_bitmap=CreateCompatibleBitmap(dc,width,height);
        if(perf_bitmap) {
            perf_old_bitmap=(HBITMAP)SelectObject(perf_dc,perf_bitmap);
            if(!perf_old_bitmap || (HGDIOBJ)perf_old_bitmap==HGDI_ERROR) {perf_old_bitmap=NULL;ibx_performance_free();}
            else {perf_width=width;perf_height=height;}
        } else ibx_performance_free();
    }
    /* Czyścimy wyłącznie szczeliny; panele kopiujemy gotowe, bez białego błysku. */
    gutter=client;gutter.right=4;FillRect(dc,&gutter,(HBRUSH)(COLOR_BTNFACE+1));
    gutter=client;gutter.left=client.right-4;FillRect(dc,&gutter,(HBRUSH)(COLOR_BTNFACE+1));
    gutter=client;gutter.bottom=4;FillRect(dc,&gutter,(HBRUSH)(COLOR_BTNFACE+1));
    gutter=client;gutter.top=client.bottom-4;FillRect(dc,&gutter,(HBRUSH)(COLOR_BTNFACE+1));
    gutter=client;gutter.left=client.right/2-3;gutter.right=client.right/2+3;FillRect(dc,&gutter,(HBRUSH)(COLOR_BTNFACE+1));
    gutter=client;gutter.top=client.bottom/2-3;gutter.bottom=client.bottom/2+3;FillRect(dc,&gutter,(HBRUSH)(COLOR_BTNFACE+1));
    for(i=0;i<4;++i) {
        r.left=panels[i].left;r.top=panels[i].top;r.right=panels[i].right;r.bottom=panels[i].bottom;
        local.left=local.top=0;local.right=r.right-r.left;local.bottom=r.bottom-r.top;good=0;
        if(perf_dc) {
            old=(HFONT)SelectObject(perf_dc,view.font);SetBkMode(perf_dc,TRANSPARENT);
            draw_panel(perf_dc,local,i);SelectObject(perf_dc,old);
            good=BitBlt(dc,r.left,r.top,local.right,local.bottom,perf_dc,0,0,SRCCOPY)!=0;
        }
        if(!good) {old=(HFONT)SelectObject(dc,view.font);SetBkMode(dc,TRANSPARENT);draw_panel(dc,r,i);SelectObject(dc,old);}
    }
}
