#include "tray.h"
#include <string.h>
static HICON gauge(unsigned level, COLORREF color,unsigned *failure)
{
    struct { BITMAPINFOHEADER h; RGBQUAD colors[16]; } info;
    ICONINFO ii;
    HBITMAP image,mask;
    HICON icon;
    HDC display;
    BYTE bits[128];
    BYTE zero[64];
    unsigned x,y,index,pos;
    static const char *question[]={"01110","10001","00001","00010","00100","00000","00100"};
    memset(&info,0,sizeof(info)); memset(zero,0,sizeof(zero));
    info.h.biSize=sizeof(info.h); info.h.biWidth=16; info.h.biHeight=16;
    info.h.biSizeImage=128;info.h.biClrUsed=16;info.h.biClrImportant=3;
    info.h.biPlanes=1; info.h.biBitCount=4; info.h.biCompression=BI_RGB;
    info.colors[0].rgbRed=20; info.colors[0].rgbGreen=28; info.colors[0].rgbBlue=32;
    info.colors[1].rgbRed=GetRValue(color); info.colors[1].rgbGreen=GetGValue(color); info.colors[1].rgbBlue=GetBValue(color);
    info.colors[2].rgbRed=100; info.colors[2].rgbGreen=110; info.colors[2].rgbBlue=110;
    info.colors[3].rgbRed=250; info.colors[3].rgbGreen=220; info.colors[3].rgbBlue=130;
    memset(bits,0,128);
    for (y=0;y<16;++y) for (x=0;x<16;++x) {
        index=0;
        if(y==15 && x>=3 && x<=12) index=1;
        else if (!x || x==15 || !y || y==15) index=2;
        else if (level<=12 && x>=3 && x<=12 && y>=2 && y<=13 && y>=14-level) index=1;
        else if (level==13 && x>=5 && x<10 && y>=4 && y<11 && question[y-4][x-5]=='1') index=1;
        pos=(15-y)*8+x/2;
        if (!(x&1)) bits[pos]=(BYTE)(index<<4); else bits[pos]|=(BYTE)index;
    }
    display=GetDC(NULL);
    if(!display) { *failure=1;return NULL; }
    /* Jawna konwersja indeksów i RGB palety do formatu ekranu Win9x. */
    image=CreateDIBitmap(display,&info.h,CBM_INIT,bits,(BITMAPINFO*)&info,DIB_RGB_COLORS);
    ReleaseDC(NULL,display);
    if(!image) { *failure=2;return NULL; }
    mask=CreateBitmap(16,16,1,1,zero);
    if (!mask) { *failure=3;DeleteObject(image); return NULL; }
    memset(&ii,0,sizeof(ii)); ii.fIcon=TRUE; ii.hbmMask=mask; ii.hbmColor=image;
    icon=CreateIconIndirect(&ii);
    if(!icon) *failure=4;
    DeleteObject(mask); DeleteObject(image);
    return icon;
}
static BOOL notify(IbxTray *t, unsigned i, DWORD command, UINT flags, HICON icon, const char *tip)
{
    IbxNotifyV1 n;
    memset(&n,0,sizeof(n)); n.cbSize=sizeof(n); n.hWnd=t->owner; n.uID=i+1;
    n.uFlags=flags; n.uCallbackMessage=IBX_TRAY_MESSAGE; n.hIcon=icon;
    ibx_copy(n.szTip,tip,sizeof(n.szTip));
    return Shell_NotifyIconA(command,(PNOTIFYICONDATAA)&n);
}
static void percent(char *out, uint32_t v)
{
    if (v<=100) wsprintfA(out,"%lu%%",(DWORD)v); else lstrcpyA(out,"N/D");
}
void ibx_tray_init(IbxTray *t, HWND owner)
{
    memset(t,0,sizeof(*t)); t->owner=owner;
    t->taskbar_created=RegisterWindowMessageA("TaskbarCreated");
    t->colors[0]=RGB(240,190,70); t->colors[1]=RGB(80,160,240); t->colors[2]=RGB(240,190,70);
}
void ibx_tray_update(IbxTray *t, const IbxPoint *p, int paused)
{
    unsigned i,level;
    uint32_t value;
    char tip[64],a[12],b[12],c[12];
    const char *prefix=paused ? "[pauza] " : "";
    IbxTrayItem *it;
    HICON replacement;
    UINT flags;
    for (i=0;i<3;++i) {
        it=&t->item[i];
        if (!(t->enabled&(1u<<i))) {
            if (it->added) { if(!notify(t,i,NIM_DELETE,0,NULL,"")) { ++t->failures;t->last_failure=7; } ++t->deletes; }
            if (it->icon) { DestroyIcon(it->icon); ++t->destroys; }
            memset(it,0,sizeof(*it)); continue;
        }
        value=i==0 ? ibx_cpu_display(p->cpu_raw,t->cpu_strict) : i==1 ? p->ram : p->sys;
        level=ibx_level(value);
        if (i==0) {
            percent(a,p->cpu_raw);
            if(t->cpu_strict) wsprintfA(tip,"%sCPU N/D (tryb ścisły)",prefix);
            else wsprintfA(tip,"%sCPU: %s (obciążenie systemowe)",prefix,a);
        } else if (i==1) {
            percent(a,p->ram); wsprintfA(tip,"%sRAM zajęta: %s (system)",prefix,a);
        } else {
            percent(a,p->sys); percent(b,p->user); percent(c,p->gdi);
            wsprintfA(tip,"%sWolne SYS %s USER %s GDI %s",prefix,a,b,c);
        }
        if (it->added && it->level==level && it->color==t->colors[i] && !lstrcmpA(it->tip,tip)) continue;
        replacement=NULL;
        flags=NIF_MESSAGE|NIF_TIP;
        if (!it->icon || it->level!=level || it->color!=t->colors[i]) {
            replacement=gauge(level,t->colors[i],&t->last_failure);
            if (!replacement) { ++t->failures;continue; }
            ++t->creates; flags|=NIF_ICON;
        }
        if (!it->added) flags|=NIF_ICON;
        if (notify(t,i,it->added ? NIM_MODIFY : NIM_ADD,flags,replacement ? replacement : it->icon,tip)) {
            if (it->added) ++t->modifies; else ++t->adds;
            if (replacement) {
                if (it->icon) { DestroyIcon(it->icon); ++t->destroys; }
                it->icon=replacement;
            }
            it->added=1; it->level=level; it->color=t->colors[i]; ibx_copy(it->tip,tip,sizeof(it->tip));
        } else {
            ++t->failures;t->last_failure=it->added?6:5;
            if(replacement) { DestroyIcon(replacement); ++t->destroys; }
        }
    }
}
void ibx_tray_recreate(IbxTray *t, const IbxPoint *p, int paused)
{
    unsigned i;
    for (i=0;i<3;++i) t->item[i].added=0;
    ibx_tray_update(t,p,paused);
}
int ibx_tray_present(const IbxTray *t)
{
    return t->item[0].added || t->item[1].added || t->item[2].added;
}
void ibx_tray_close(IbxTray *t)
{
    IbxPoint p;
    memset(&p,0xff,sizeof(p)); t->enabled=0; ibx_tray_update(t,&p,1);
}
