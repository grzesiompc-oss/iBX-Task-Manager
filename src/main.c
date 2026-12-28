#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>
#include <string.h>
#include "tasks.h"
#include "measure.h"
#include "tray.h"
#include "hardware.h"
#include "performance.h"
#include "settings.h"
#include "presentation.h"
#include "startup.h"
#include "navigation.h"
#include "launch.h"
#include "scheduler.h"
#include "tray_menu.h"
#include "licensing.h"
#include "commands.h"
#include "restart.h"
static HINSTANCE instance;
static HWND main_window,tabs,views[5],status,primary,secondary,middle,start_buttons[4];
static HMENU main_menu,main_tray_rate_menu;
static HFONT ui_font;
static IbxTasks tasks;
static IbxMeasure measure;
static IbxTray tray;
static IbxHardware hardware;
static char header_text[320];
static HWND hardware_buttons[2];
static int hardware_rendered;
static IbxUptime uptime;
static IbxSettings settings;
static IbxStartup autostart;
static IbxSwapConfig swap_config;
static IbxWindowResult last_go;
static HANDLE instance_mutex;
static UINT restore_message;
static int navigating,start_hidden;
static IbxEndResult last_end;
static IbxWindowResult last_window;
static DWORD session_start;
static int timer_active,app_scan,process_scan;
static DWORD perf_processes=IBX_NA;
static unsigned tab_index;
static DWORD interval_ms=1000,tray_interval_ms=2000;
static IbxScheduler scheduler;
static IbxSampleUse tray_used;
static int paused,minimize_tray,refreshing;
static int sort_column[3],sort_desc[3];
static int launch_autostart,notifications_ready;
static char last_status[220];
typedef struct { HWND edit; int done,ok; char text[512]; const char *label; } Input;
static LRESULT CALLBACK input_proc(HWND w,UINT msg,WPARAM a,LPARAM b)
{
    Input *in=(Input*)GetWindowLongA(w,GWL_USERDATA);
    HWND c[4]; unsigned i;
    if(msg==WM_CREATE) {
        in=(Input*)((CREATESTRUCTA*)b)->lpCreateParams; SetWindowLongA(w,GWL_USERDATA,(LONG)in);
        c[0]=CreateWindowA("STATIC",in->label,WS_CHILD|WS_VISIBLE,12,12,448,35,w,NULL,instance,NULL);
        c[1]=in->edit=CreateWindowExA(WS_EX_CLIENTEDGE,"EDIT",in->text,WS_CHILD|WS_VISIBLE|WS_TABSTOP|ES_AUTOHSCROLL,12,52,448,24,w,(HMENU)IBX_CTL_INPUT,instance,NULL);
        SendMessageA(in->edit,EM_LIMITTEXT,511,0);
        c[2]=CreateWindowA("BUTTON","OK",WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_DEFPUSHBUTTON,278,92,86,26,w,(HMENU)IDOK,instance,NULL);
        c[3]=CreateWindowA("BUTTON","Anuluj",WS_CHILD|WS_VISIBLE|WS_TABSTOP,374,92,86,26,w,(HMENU)IDCANCEL,instance,NULL);
        for(i=0;i<4;++i) SendMessageA(c[i],WM_SETFONT,(WPARAM)ui_font,TRUE);
        return 0;
    }
    if(msg==WM_COMMAND && (LOWORD(a)==IDOK || LOWORD(a)==IDCANCEL)) {
        if(LOWORD(a)==IDOK) { GetWindowTextA(in->edit,in->text,sizeof(in->text)); in->ok=1; }
        DestroyWindow(w); return 0;
    }
    if(msg==WM_CLOSE) { DestroyWindow(w); return 0; }
    if(msg==WM_DESTROY && in) { in->done=1; return 0; }
    return DefWindowProcA(w,msg,a,b);
}
static int input_box(const char *title,const char *label,char *out,unsigned cap)
{
    HWND w; MSG msg; Input in; int result;
    memset(&in,0,sizeof(in)); in.label=label; ibx_copy(in.text,out,sizeof(in.text));
    w=CreateWindowExA(WS_EX_DLGMODALFRAME,"IBXInput",title,WS_CAPTION|WS_SYSMENU,CW_USEDEFAULT,CW_USEDEFAULT,484,162,main_window,NULL,instance,&in);
    if(!w) return 0;
    EnableWindow(main_window,FALSE); ShowWindow(w,SW_SHOW); SetFocus(in.edit); SendMessageA(in.edit,EM_SETSEL,0,-1);
    while(!in.done) {
        result=GetMessageA(&msg,NULL,0,0);
        if(result<=0) { if(!result) PostQuitMessage((int)msg.wParam); if(IsWindow(w)) DestroyWindow(w); break; }
        if(!IsDialogMessageA(w,&msg)) { TranslateMessage(&msg); DispatchMessageA(&msg); }
    }
    EnableWindow(main_window,TRUE); SetForegroundWindow(main_window);
    if(in.ok) ibx_copy(out,in.text,cap);
    return in.ok;
}
static int visible(void) { return IsWindowVisible(main_window) && !IsIconic(main_window); }
static void restore(void) { ShowWindow(main_window,SW_RESTORE); SetForegroundWindow(main_window); }
static void tray_update_cached(void)
{
    unsigned demand=ibx_demand(0,0,tray.enabled);if(tray.cpu_strict)demand&=~IBX_CPU;
    ibx_tray_update(&tray,&measure.cached,paused);
    ibx_schedule_consumed(&tray_used,demand,measure.cache_seen,measure.generation);
}
static void menu_state(void)
{
    unsigned i;
    CheckMenuItem(main_menu,STRICT_CPU,MF_BYCOMMAND|(tray.cpu_strict?MF_CHECKED:MF_UNCHECKED));
    CheckMenuItem(main_menu,PAUSE,MF_BYCOMMAND|(paused?MF_CHECKED:MF_UNCHECKED));
    for(i=0;i<3;++i) CheckMenuItem(main_menu,CPU+i,MF_BYCOMMAND|((tray.enabled&(1u<<i))?MF_CHECKED:MF_UNCHECKED));
    CheckMenuItem(main_menu,STARTTRAY,MF_BYCOMMAND|(settings.value[7]?MF_CHECKED:MF_UNCHECKED));
    CheckMenuItem(main_menu,BALLOONS,MF_BYCOMMAND|(settings.value[9]?MF_CHECKED:MF_UNCHECKED));
    CheckMenuItem(main_menu,MINTRAY,MF_BYCOMMAND|(minimize_tray?MF_CHECKED:MF_UNCHECKED));
    CheckMenuItem(main_menu,FAST,MF_BYCOMMAND|(interval_ms==500?MF_CHECKED:MF_UNCHECKED));
    CheckMenuItem(main_menu,NORMAL,MF_BYCOMMAND|(interval_ms==1000?MF_CHECKED:MF_UNCHECKED));
    CheckMenuItem(main_menu,SLOW,MF_BYCOMMAND|(interval_ms==4000?MF_CHECKED:MF_UNCHECKED));
    ibx_tray_rate_check(main_tray_rate_menu,tray_interval_ms);
    DrawMenuBar(main_window);
}
static unsigned demand_now(void)
{
    unsigned d=ibx_demand(visible(),tab_index,tray.enabled);
    return tray.cpu_strict ? d&~IBX_CPU : d;
}
static void render_hardware(void);
static void schedule_timer(void)
{
    DWORD now=GetTickCount(),delay=ibx_schedule_delay(&scheduler,now),clock_delay=ibx_clock_delay(&hardware.clock,now);
    if(clock_delay && (!delay || clock_delay<delay))delay=clock_delay;
    KillTimer(main_window,1);timer_active=0;
    if(delay && !paused) {
        timer_active=SetTimer(main_window,1,delay,NULL)!=0;
        if(!timer_active) {
            paused=1;ibx_clock_cancel_reason(&hardware.clock,IBX_CANCEL_TIMER);ibx_hardware_update(&hardware);
            if(hardware.ready && visible() && tab_index==4)render_hardware();ibx_measure_demand(&measure,0);
            MessageBoxA(main_window,"Nie utworzono czasomierza. Odświeżanie ręczne: F5.","iBX",MB_OK|MB_ICONEXCLAMATION);
        }
    }
}
static void schedule(void)
{
    if(paused || !visible() || tab_index!=4) {
        ibx_clock_cancel_reason(&hardware.clock,paused?IBX_CANCEL_PAUSE:!visible()?IBX_CANCEL_HIDDEN:IBX_CANCEL_TAB);
        ibx_hardware_update(&hardware);
    }
    if(hardware.ready && visible() && tab_index==4)render_hardware();
    ibx_schedule_config(&scheduler,GetTickCount(),!paused && visible() && (tab_index<2 || tab_index==3),!paused && tray.enabled,
        interval_ms,tray_interval_ms);
    ibx_measure_demand(&measure,paused?0:demand_now());schedule_timer();menu_state();
}
static void column(HWND list,int index,const char *text,int width)
{
    LVCOLUMNA c;
    memset(&c,0,sizeof(c)); c.mask=LVCF_TEXT|LVCF_WIDTH; c.pszText=(LPSTR)text; c.cx=width;
    SendMessageA(list,LVM_INSERTCOLUMNA,index,(LPARAM)&c);
}
static int cell(HWND list,int row,int col,const char *text)
{
    LVITEMA item; char old[512];
    old[0]=0;
    memset(&item,0,sizeof(item)); item.iItem=row; item.iSubItem=col; item.pszText=old; item.cchTextMax=sizeof(old);
    SendMessageA(list,LVM_GETITEMTEXTA,row,(LPARAM)&item);
    if(!lstrcmpA(old,text)) return 0;
    item.pszText=(LPSTR)text; SendMessageA(list,LVM_SETITEMTEXTA,row,(LPARAM)&item); return 1;
}
static void count_rows(HWND list,unsigned count)
{
    LVITEMA it; int old=ListView_GetItemCount(list);
    while(old>(int)count) { ListView_DeleteItem(list,--old); }
    while(old<(int)count) {
        memset(&it,0,sizeof(it)); it.mask=LVIF_TEXT|LVIF_PARAM; it.iItem=old; it.lParam=old; it.pszText="";
        SendMessageA(list,LVM_INSERTITEMA,0,(LPARAM)&it); ++old;
    }
}
static int selected_index(HWND list)
{
    LVITEMA it; int row=ListView_GetNextItem(list,-1,LVNI_SELECTED);
    if(row<0) return -1;
    memset(&it,0,sizeof(it)); it.iItem=row; it.mask=LVIF_PARAM;
    return SendMessageA(list,LVM_GETITEMA,0,(LPARAM)&it)?(int)it.lParam:-1;
}
static const char *base_name(const char *p) { const char *s=strrchr(p,'\\'); return s?s+1:p; }
static int CALLBACK compare_rows(LPARAM a,LPARAM b,LPARAM which)
{
    int c=sort_column[which],result=0; DWORD x=0,y=0;
    if(!which) {
        if(!c) result=lstrcmpiA(tasks.apps[a].title,tasks.apps[b].title);
        else if(c==2) result=lstrcmpiA(tasks.apps[a].class_name,tasks.apps[b].class_name);
        else { x=tasks.apps[a].pid; y=tasks.apps[b].pid; }
    } else if(which==1) {
        PROCESSENTRY32 *p=&tasks.processes[a].entry,*q=&tasks.processes[b].entry;
        if(!c) result=lstrcmpiA(base_name(p->szExeFile),base_name(q->szExeFile));
        else if(c==1) { x=p->th32ProcessID; y=q->th32ProcessID; }
        else if(c==2) { x=p->cntThreads; y=q->cntThreads; }
        else if(c==3) result=p->pcPriClassBase<q->pcPriClassBase?-1:p->pcPriClassBase>q->pcPriClassBase?1:0;
    }
    if(which==2) {
        const IbxStartupItem *p,*q;
        if(a<0 || b<0 || (unsigned)a>=autostart.count || (unsigned)b>=autostart.count)return 0;
        p=&autostart.items[a];q=&autostart.items[b];
        result=lstrcmpiA(c==0?p->name:c==1?ibx_startup_state(p):c==2?p->command:p->location,
                        c==0?q->name:c==1?ibx_startup_state(q):c==2?q->command:q->location);
        if(!result)result=lstrcmpiA(p->location,q->location);
        if(!result)result=lstrcmpiA(p->name,q->name);
        if(!result)result=lstrcmpiA(p->command,q->command);
        if(!result)result=lstrcmpA(p->location,q->location);
        if(!result)result=lstrcmpA(p->name,q->name);
        if(!result)result=lstrcmpA(p->command,q->command);
        if(!result)result=a<b?-1:a>b?1:0;
    }
    if(!result) result=x<y?-1:x>y?1:0;
    return sort_desc[which]?-result:result;
}
static void render_tasks(unsigned which,DWORD selected_pid,HWND selected_window,const char *selected_class)
{
    HWND list=views[which]; LVITEMA it; unsigned i,j,gap,key,k,count=which?tasks.process_count:tasks.app_count;
    unsigned order[IBX_MAX_TASKS]; char text[40]; UINT oldstate,state;
    count_rows(list,count);
    for(i=0;i<count;++i) order[i]=i;
    for(gap=count/2;gap;gap/=2) for(i=gap;i<count;++i) {
        key=order[i]; j=i;
        while(j>=gap && compare_rows(order[j-gap],key,which)>0) { order[j]=order[j-gap]; j-=gap; }
        order[j]=key;
    }
    for(i=0;i<count;++i) {
        k=order[i]; memset(&it,0,sizeof(it)); it.mask=LVIF_PARAM; it.iItem=(int)i;
        SendMessageA(list,LVM_GETITEMA,0,(LPARAM)&it);
        if(it.lParam!=(LPARAM)k) { it.lParam=k;SendMessageA(list,LVM_SETITEMA,0,(LPARAM)&it); }
        if(which) {
            PROCESSENTRY32 *p=&tasks.processes[k].entry;
            cell(list,i,0,base_name(p->szExeFile));
            wsprintfA(text,"%lu",p->th32ProcessID); cell(list,i,1,text);
            wsprintfA(text,"%lu",p->cntThreads); cell(list,i,2,text);
            wsprintfA(text,"%ld",p->pcPriClassBase); cell(list,i,3,text);
            cell(list,i,4,"N/D"); cell(list,i,5,"N/D (wyłączone)");
        } else {
            cell(list,i,0,tasks.apps[k].title);wsprintfA(text,"%lu",tasks.apps[k].pid);cell(list,i,1,text);cell(list,i,2,tasks.apps[k].class_name);
        }
        state=0;
        if((which && tasks.processes[k].entry.th32ProcessID==selected_pid) ||
            (!which && tasks.apps[k].window==selected_window && tasks.apps[k].pid==selected_pid && !lstrcmpA(tasks.apps[k].class_name,selected_class))) state=LVIS_SELECTED|LVIS_FOCUSED;
        oldstate=ListView_GetItemState(list,i,LVIS_SELECTED|LVIS_FOCUSED);
        if(oldstate!=state) { ListView_SetItemState(list,i,state,LVIS_SELECTED|LVIS_FOCUSED); }
    }
}
static void render_hardware(void)
{
    unsigned i,row;int pending,gpu;
    static int old_pending=-1,old_gpu=-1;
    ibx_hardware_read(&hardware);ibx_hardware_update(&hardware);
    if(!hardware_rendered) {
        count_rows(views[4],hardware.count);
        for(i=0;i<hardware.count;++i) {
            cell(views[4],i,0,hardware.rows[i].name);cell(views[4],i,1,hardware.rows[i].value);cell(views[4],i,2,hardware.rows[i].source);
        }
        hardware_rendered=1;
    } else for(i=0;i<4;++i) {
        row=i?hardware.graphics_row+i-1:hardware.clock_row;
        cell(views[4],row,1,hardware.rows[row].value);cell(views[4],row,2,hardware.rows[row].source);
    }
    pending=hardware.clock.state==IBX_CLOCK_PENDING;
    gpu=hardware.graphics.ready?(hardware.graphics.model[0]?1:2):0;
    if(pending!=old_pending) {
        EnableWindow(hardware_buttons[0],!pending);
        SetWindowTextA(hardware_buttons[0],pending?"Pomiar CPU trwa...":"Zmierz CPU (~4 s)");
    }
    if(gpu!=old_gpu || pending!=old_pending) {
        EnableWindow(hardware_buttons[1],!gpu && !pending);
        SetWindowTextA(hardware_buttons[1],gpu==1?"GPU odczytano":gpu==2?"GPU: brak danych":"Odczytaj GPU");
        old_gpu=gpu;
    }
    old_pending=pending;
}
static void uptime_text(char *out)
{
    uint32_t days;unsigned hours,minutes,seconds;
    ibx_uptime_parts(&uptime,&days,&hours,&minutes,&seconds);
    wsprintfA(out,"%lu dni %02u:%02u:%02u",(DWORD)days,hours,minutes,seconds);
}
static void update_status(void)
{
    char text[220],cpu[24],clock[64];uint32_t value=ibx_cpu_display(measure.current.cpu_raw,tray.cpu_strict);
    if(value<=100) wsprintfA(cpu,"%lu%% system",(DWORD)value);else lstrcpyA(cpu,"N/D");
    uptime_text(clock);
    wsprintfA(text,"%s | %lu ms | CPU %s | Windows min. %s | A:%u%s P:%u%s",paused?"Pauza (F5)":"Gotowy",interval_ms,cpu,clock,tasks.app_count,tasks.app_truncated?"+":"",tasks.process_count,tasks.process_truncated?"+":"");
    if(tab_index==1 && !tasks.process_ok) wsprintfA(text,"Procesy N/D — błąd %lu | F5: ponów | %lu ms",tasks.process_error,interval_ms);
    if(tab_index==2) {
        int index=selected_index(views[2]);const char *reason=NULL;
        if(index>=0 && (unsigned)index<autostart.count)reason=ibx_startup_reason(&autostart,(unsigned)index,autostart.items[index].disabled);
        if(reason)ibx_copy(text,reason,sizeof(text));
        else wsprintfA(text,"Autostart: %u wpisów; pominięte %u; błędy %u (kod %lu). %s F5: odśwież.",autostart.count,autostart.omitted,autostart.errors,autostart.error,index<0?"Zaznacz wpis.":"Dostępna potwierdzana zmiana.");
    }
    if(lstrcmpA(text,last_status)) { SetWindowTextA(status,text);ibx_copy(last_status,text,sizeof(last_status)); }
}
static void refresh_run(unsigned force)
{
    unsigned window_demand=0,tray_demand=0;IbxDue due;IbxPoint saved,point;
    int index,window_due,tray_due;DWORD tick,selected_pid=0;HWND selected_window=NULL;char selected_class[80];
    if(refreshing)return;refreshing=1;selected_class[0]=0;tick=GetTickCount();ibx_uptime_observe(&uptime,tick);
    if(ibx_clock_step(&hardware.clock,tick,visible() && tab_index==4 && !paused) && visible() && tab_index==4)render_hardware();
    due=ibx_schedule_due(&scheduler,tick,force);window_due=(due.flags&IBX_DUE_WINDOW)!=0;tray_due=(due.flags&IBX_DUE_TRAY)!=0;
    if(window_due && visible() && tab_index<2) {
        index=selected_index(views[tab_index]);
        if(index>=0) {
            if(tab_index==0 && (unsigned)index<tasks.app_count) {selected_pid=tasks.apps[index].pid;selected_window=tasks.apps[index].window;ibx_copy(selected_class,tasks.apps[index].class_name,sizeof(selected_class));}
            else if(tab_index==1 && (unsigned)index<tasks.process_count)selected_pid=tasks.processes[index].entry.th32ProcessID;
        }
        if(!tab_index)app_scan=ibx_apps_read(&tasks,main_window)?1:-1;else process_scan=ibx_process_read(&tasks)?1:-1;
        render_tasks(tab_index,selected_pid,selected_window,selected_class);
    }
    if(window_due && visible() && tab_index==4)render_hardware();
    if(window_due && visible() && tab_index==3) {
        if(!ibx_process_total(&perf_processes))perf_processes=IBX_NA;
        window_demand=ibx_demand(1,3,0);
    }
    if(tray_due)tray_demand=ibx_demand(0,0,tray.enabled);
    if(tray.cpu_strict) {window_demand&=~IBX_CPU;tray_demand&=~IBX_CPU;}
    saved=measure.current;
    ibx_measure_refresh(&measure,&tray_used,window_demand,tray_demand,demand_now(),tick,(force&IBX_DUE_TRAY)!=0,
        !(visible() && tab_index==3 && !window_due));
    /* Tray moze pobrac tylko CPU. Nie podmieniamy przez to kompletnej probki
       Wydajnosci ani historii RAM/zasobow na niepelna probke. */
    if(visible() && tab_index==3 && !window_due)measure.current=saved;
    if(paused)ibx_measure_demand(&measure,0);
    if(tray_due) {point=measure.cached;point.tick=tick;ibx_tray_update(&tray,&point,paused);
        ibx_schedule_consumed(&tray_used,tray_demand,measure.cache_seen,measure.generation);}
    if(window_due) {
        update_status();if(visible() && tab_index==3)InvalidateRect(views[3],NULL,FALSE);
    }
    refreshing=0;schedule_timer();
}
static void refresh(void) {refresh_run((visible()?IBX_DUE_WINDOW:0)|(tray.enabled?IBX_DUE_TRAY:0));}
static void refresh_gui(void) {refresh_run(visible()?IBX_DUE_WINDOW:0);}
static void layout(void)
{
    RECT r; int width,height; unsigned i;
    GetClientRect(main_window,&r); width=r.right; height=r.bottom;
    MoveWindow(tabs,8,42,width-16,26,TRUE);
    for(i=0;i<5;++i) MoveWindow(views[i],8,76,width-16,height-150,TRUE);
    MoveWindow(primary,8,height-64,150,26,TRUE); MoveWindow(middle,166,height-64,170,26,TRUE);
    MoveWindow(secondary,tab_index==0?344:166,height-64,170,26,TRUE);
    for(i=0;i<4;++i)MoveWindow(start_buttons[i],8+(int)i*154,height-64,146,26,TRUE);
    MoveWindow(hardware_buttons[0],8,height-64,210,26,TRUE);MoveWindow(hardware_buttons[1],226,height-64,230,26,TRUE);
    MoveWindow(status,8,height-28,width-16,22,TRUE);
}
static void startup_buttons_state(void)
{
    int index=selected_index(views[2]),valid=index>=0 && (unsigned)index<autostart.count;
    EnableWindow(start_buttons[0],valid && ibx_startup_reason(&autostart,(unsigned)index,1)==NULL);
    EnableWindow(start_buttons[1],valid && ibx_startup_reason(&autostart,(unsigned)index,0)==NULL);
    EnableWindow(start_buttons[2],valid);
}
static void render_startup_rows(int selected)
{
    unsigned order[IBX_STARTUP_MAX],i,j,k;LVITEMA it;
    count_rows(views[2],autostart.count);
    for(i=0;i<autostart.count;++i)order[i]=i;
    for(i=1;i<autostart.count;++i) {k=order[i];j=i;while(j && compare_rows(order[j-1],k,2)>0) {order[j]=order[j-1];--j;}order[j]=k;}
    for(i=0;i<autostart.count;++i) {
        k=order[i];memset(&it,0,sizeof(it));it.mask=LVIF_PARAM;it.iItem=(int)i;it.lParam=k;
        SendMessageA(views[2],LVM_SETITEMA,0,(LPARAM)&it);
        cell(views[2],i,0,autostart.items[k].name);cell(views[2],i,1,ibx_startup_state(&autostart.items[k]));
        cell(views[2],i,2,autostart.items[k].command);cell(views[2],i,3,autostart.items[k].location);
        ListView_SetItemState(views[2],i,(int)k==selected?LVIS_SELECTED|LVIS_FOCUSED:0,LVIS_SELECTED|LVIS_FOCUSED);
    }
    startup_buttons_state();update_status();
}
static void render_startup(void)
{
    IbxStartupItem previous;int selected=selected_index(views[2]),found=-1;unsigned i,matches=0;
    int saved=selected>=0 && (unsigned)selected<autostart.count && autostart.items && autostart.items[selected].valid &&
        autostart.items[selected].source>=IBX_START_HKLM_RUN && autostart.items[selected].source<=IBX_START_HKCU_DISABLED;
    if(saved)previous=autostart.items[selected];
    ibx_startup_scan(&autostart);
    if(saved && !autostart.errors && !autostart.omitted)for(i=0;i<autostart.count;++i) {
        IbxStartupItem *now=&autostart.items[i];
        if(now->source==previous.source && now->disabled==previous.disabled && now->type==previous.type && now->bytes==previous.bytes &&
           now->valid && !now->collision && !strcmp(now->name,previous.name) && !strcmp(now->location,previous.location) &&
           now->bytes<=sizeof(now->command) && !memcmp(now->command,previous.command,now->bytes)) {found=(int)i;++matches;}
    }
    render_startup_rows(matches==1?found:-1);
}
static void select_tab(void)
{
    unsigned i; tab_index=(unsigned)TabCtrl_GetCurSel(tabs);
    for(i=0;i<5;++i) ShowWindow(views[i],i==tab_index?SW_SHOW:SW_HIDE);
    ShowWindow(middle,tab_index==0?SW_SHOW:SW_HIDE);
    for(i=0;i<4;++i)ShowWindow(start_buttons[i],tab_index==2?SW_SHOW:SW_HIDE);
    ShowWindow(primary,tab_index<2?SW_SHOW:SW_HIDE); ShowWindow(secondary,tab_index<2?SW_SHOW:SW_HIDE);
    SetWindowTextA(primary,tab_index==0?"Przełącz":"Zakończ proces...");
    SetWindowTextA(secondary,tab_index==0?"Zamknij okno...":"Informacje o procesie");
    for(i=0;i<2;++i)ShowWindow(hardware_buttons[i],tab_index==4?SW_SHOW:SW_HIDE);
    if(tab_index==4) render_hardware();
    if(tab_index==2) render_startup();
    layout();schedule(); if(!paused && !navigating) refresh_gui(); else update_status();
}
static HMENU rate_menu(void)
{
    HMENU rate=CreatePopupMenu();
    AppendMenuA(rate,MF_STRING,FAST,"Szybkie — 500 ms"); AppendMenuA(rate,MF_STRING,NORMAL,"Normalne — 1000 ms");
    AppendMenuA(rate,MF_STRING,SLOW,"Wolne — 4000 ms"); AppendMenuA(rate,MF_STRING,CUSTOM,"Własne (250–10000 ms)...");
    AppendMenuA(rate,MF_STRING,PAUSE,"Wstrzymaj"); AppendMenuA(rate,MF_STRING,REFRESH,"Odśwież teraz\tF5");
    return rate;
}
static void context_menu(void)
{
    HMENU menu=CreatePopupMenu(),rate; POINT p; UINT command;
    if(!menu)return;
    AppendMenuA(menu,MF_STRING,OPEN,"Otwórz iBX Task Manager"); AppendMenuA(menu,MF_STRING,REFRESH,"Odśwież teraz (F5)");
    rate=ibx_tray_rate_menu(tray_interval_ms);
    if(rate && !AppendMenuA(menu,MF_POPUP,(UINT_PTR)rate,"Odświeżanie zasobnika"))DestroyMenu(rate);
    AppendMenuA(menu,MF_STRING|(paused?MF_CHECKED:0),PAUSE,"Wstrzymaj"); AppendMenuA(menu,MF_SEPARATOR,0,NULL);
    AppendMenuA(menu,MF_STRING,EXIT,"Zakończ"); GetCursorPos(&p); SetForegroundWindow(main_window);
    command=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_RIGHTBUTTON,p.x,p.y,0,main_window,NULL);
    PostMessageA(main_window,WM_NULL,0,0); DestroyMenu(menu);
    if(command) PostMessageA(main_window,WM_COMMAND,command,0);
}
static void make_menu(void)
{
    HMENU file=CreatePopupMenu(),icons=CreatePopupMenu(),help=CreatePopupMenu(); main_menu=CreateMenu();
    AppendMenuA(file,MF_STRING,NEW,"Nowe zadanie...\tCtrl+N");
    AppendMenuA(file,MF_STRING,WINDOW_INFO,"Właściciel zaznaczonego okna...");
    AppendMenuA(file,MF_STRING,FORCE_RESTART,"Wymuś restart...");
    AppendMenuA(file,MF_SEPARATOR,0,NULL);AppendMenuA(file,MF_STRING,EXIT,"Zakończ");
    AppendMenuA(icons,MF_STRING,CPU,"CPU – obciążenie systemowe");
    AppendMenuA(icons,MF_STRING,STRICT_CPU,"CPU: tryb ścisły N/D"); AppendMenuA(icons,MF_STRING,RAM,"RAM"); AppendMenuA(icons,MF_STRING,RES,"Zasoby systemowe");
    main_tray_rate_menu=ibx_tray_rate_menu(tray_interval_ms);
    if(main_tray_rate_menu && !AppendMenuA(icons,MF_POPUP,(UINT_PTR)main_tray_rate_menu,"Odświeżanie zasobnika")) {DestroyMenu(main_tray_rate_menu);main_tray_rate_menu=NULL;}
    AppendMenuA(icons,MF_STRING,STARTTRAY,"Uruchamiaj w zasobniku");
    AppendMenuA(icons,MF_SEPARATOR,0,NULL); AppendMenuA(icons,MF_STRING,MINTRAY,"Minimalizuj do zasobnika"); AppendMenuA(icons,MF_SEPARATOR,0,NULL);
    AppendMenuA(icons,MF_STRING,COLORCPU,"Kolor CPU..."); AppendMenuA(icons,MF_STRING,COLORRAM,"Kolor RAM..."); AppendMenuA(icons,MF_STRING,COLOR_RESOURCE,"Kolor zasobów...");
    AppendMenuA(icons,MF_STRING,BALLOONS,"Dymki zasobnika");
    AppendMenuA(icons,MF_STRING,OWNSTART,"Autostart iBX w Windows...");
    AppendMenuA(help,MF_STRING,ABOUT,"O programie...");AppendMenuA(help,MF_STRING,USAGE_INFO,"Obsługa i ograniczenia...");
    AppendMenuA(help,MF_STRING,LICENSES,"Licencje...");
    AppendMenuA(main_menu,MF_POPUP,(UINT_PTR)file,"Plik"); AppendMenuA(main_menu,MF_POPUP,(UINT_PTR)rate_menu(),"Odświeżanie");
    AppendMenuA(main_menu,MF_POPUP,(UINT_PTR)icons,"Zasobnik");
    AppendMenuA(main_menu,MF_POPUP,(UINT_PTR)help,"Pomoc");SetMenu(main_window,main_menu);
}
typedef struct {int done;const char *text;} ReadView;
static LRESULT CALLBACK read_proc(HWND w,UINT msg,WPARAM a,LPARAM b)
{
    ReadView *v=(ReadView*)GetWindowLongA(w,GWL_USERDATA);RECT r;HWND edit,button;
    if(msg==WM_CREATE) {
        v=(ReadView*)((CREATESTRUCTA*)b)->lpCreateParams;SetWindowLongA(w,GWL_USERDATA,(LONG)v);
        edit=CreateWindowExA(WS_EX_CLIENTEDGE,"EDIT",v->text,WS_CHILD|WS_VISIBLE|WS_TABSTOP|WS_VSCROLL|ES_MULTILINE|ES_READONLY|ES_AUTOVSCROLL,8,8,700,400,w,(HMENU)IBX_CTL_READ,instance,NULL);
        button=CreateWindowA("BUTTON","Zamknij",WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_DEFPUSHBUTTON,610,420,100,26,w,(HMENU)IDOK,instance,NULL);
        if(!edit || !button)return -1;
        SendMessageA(edit,WM_SETFONT,(WPARAM)ui_font,TRUE);SendMessageA(button,WM_SETFONT,(WPARAM)ui_font,TRUE);return 0;
    }
    if(msg==WM_SIZE) {
        GetClientRect(w,&r);MoveWindow(GetDlgItem(w,IBX_CTL_READ),8,8,r.right-16,r.bottom-50,TRUE);
        MoveWindow(GetDlgItem(w,IDOK),r.right-108,r.bottom-34,100,26,TRUE);return 0;
    }
    if(msg==WM_CLOSE || (msg==WM_COMMAND && (LOWORD(a)==IDOK || LOWORD(a)==IDCANCEL))) {DestroyWindow(w);return 0;}
    if(msg==WM_DESTROY && v) {v->done=1;return 0;}
    return DefWindowProcA(w,msg,a,b);
}
static void show_read_text(const char *title,const char *text)
{
    HWND w;MSG msg;ReadView v;int result;v.done=0;v.text=text;
    w=CreateWindowExA(WS_EX_DLGMODALFRAME,"IBXRead",title,WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,740,500,main_window,NULL,instance,&v);
    if(!w) {MessageBoxA(main_window,"Nie utworzono okna tekstowego.","iBX",MB_OK|MB_ICONEXCLAMATION);return;}
    EnableWindow(main_window,FALSE);ShowWindow(w,SW_SHOW);
    while(!v.done) {
        result=GetMessageA(&msg,NULL,0,0);
        if(result<=0) {if(!result)PostQuitMessage((int)msg.wParam);if(IsWindow(w))DestroyWindow(w);break;}
        if(!IsDialogMessageA(w,&msg)) {TranslateMessage(&msg);DispatchMessageA(&msg);}
    }
    EnableWindow(main_window,TRUE);SetForegroundWindow(main_window);
}
static void save_setting(unsigned index,DWORD value)
{
    char text[160];
    if(!ibx_settings_set(&settings,index,value)) {
        wsprintfA(text,"Ustawienie działa w tej sesji, ale nie zapisano go. Kod rejestru: %lu.",settings.save_error);
        MessageBoxA(main_window,text,"Ustawienia",MB_OK|MB_ICONEXCLAMATION);
    }
}
static void startup_information(unsigned index)
{
    char text[2300];const IbxStartupItem *i=&autostart.items[index];
    /* wsprintfA ma limit 1024 B. Tutaj laczymy osobno pola o znanych
       granicach: 256+1024+340 + etykiety/powod < 2300 B. */
    lstrcpyA(text,"Nazwa: ");lstrcatA(text,i->name);lstrcatA(text,"\r\nStan: ");lstrcatA(text,ibx_startup_state(i));
    lstrcatA(text,"\r\nPolecenie: ");lstrcatA(text,i->command);lstrcatA(text,"\r\nLokalizacja: ");lstrcatA(text,i->location);
    lstrcatA(text,"\r\n\r\nDopuszczenie: ");
    {const char *reason=ibx_startup_reason(&autostart,index,i->disabled);lstrcatA(text,reason?reason:"Poprawny format Run/Run- na ME; bezpieczeństwo aplikacji oceniasz sam przed zgodą");}
    lstrcatA(text,".\r\n\r\niBX nie uruchamia polecenia i nie zmienia bieżącego procesu. Niepotwierdzone źródła i systemy pozostają tylko do odczytu. Własny wpis iBX: menu Zasobnik — Autostart iBX w Windows.");
    show_read_text("Informacje o autostarcie",text);
}
static void startup_change(unsigned index,int enable)
{
    IbxStartupAction *a;char *prompt;char result[760];int answer;
    a=ibx_startup_prepare(&autostart,index,enable);
    if(!a) {
        wsprintfA(result,"Odmowa zmiany. Etap: %s. Kod API %lu (0 = odmowa logiczna). Odśwież i sprawdź wpis.",autostart.move_phase,autostart.move_error);
        MessageBoxA(main_window,result,"Autostart",MB_OK|MB_ICONEXCLAMATION);return;
    }
    prompt=(char*)LocalAlloc(LMEM_FIXED|LMEM_ZEROINIT,3072);
    if(!prompt) {ibx_startup_action_free(a);MessageBoxA(main_window,"Brak pamięci na pełne potwierdzenie. Nie wykonano zmiany.","Autostart",MB_OK|MB_ICONEXCLAMATION);return;}
    /* Complete bounded fields + labels < 3072 B; never wsprintfA a long command. */
    lstrcpyA(prompt,enable?"Włączyć wpis autostartu?\r\n\r\nNazwa: ":"Wyłączyć wpis autostartu?\r\n\r\nNazwa: ");
    lstrcatA(prompt,a->item.name);lstrcatA(prompt,"\r\nPełne polecenie i argumenty: ");lstrcatA(prompt,a->item.command);
    lstrcatA(prompt,"\r\nŹródło: ");lstrcatA(prompt,a->item.location);lstrcatA(prompt,a->item.source<=IBX_START_HKLM_DISABLED?"\r\nCel: HKLM\\":"\r\nCel: HKCU\\");
    lstrcatA(prompt,enable?IBX_STARTUP_RUN:IBX_STARTUP_DISABLED);
    lstrcatA(prompt,"\r\n\r\nZmiana dotyczy przyszłego logowania/startu Windows. Bieżący proces pozostaje bez zmian. Nie jest wymagany restart.\r\niBX nie potwierdza bezpieczeństwa wyłączenia tej aplikacji w każdej konfiguracji. Nie zmieniaj tego wpisu równolegle w MSConfig lub innym programie. Kontynuować?");
    answer=MessageBoxA(main_window,prompt,"Potwierdzenie zmiany autostartu",MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2);
    LocalFree((HLOCAL)prompt);
    if(answer!=IDYES) {autostart.move_phase="Anulowano — bez zapisu";ibx_startup_action_free(a);return;}
    ibx_startup_move(&autostart,a);ibx_startup_action_free(a);render_startup();
    if(autostart.move_result==IBX_MOVE_OK)MessageBoxA(main_window,"Przeniesienie potwierdzone odczytem. Zmiana dotyczy przyszłego logowania/startu; bieżący proces nie został zmieniony.","Autostart",MB_OK|MB_ICONINFORMATION);
    else {
        wsprintfA(result,"%s\r\nEtap: %s\r\nAPI: %lu; zamknięcie: %lu\r\nWycofanie: %s; API: %lu\r\nW razie niepewnego stanu sprawdź oba klucze. Nie powtarzaj zmiany w ciemno.",
            ibx_startup_move_result(autostart.move_result),autostart.move_phase,autostart.move_error,autostart.move_close_error,
            autostart.rollback_phase?autostart.rollback_phase:"nie wykonywano / nie było bezpieczne",autostart.rollback_error);
        MessageBoxA(main_window,result,"Autostart — operacja niepotwierdzona",MB_OK|MB_ICONEXCLAMATION);
    }
}
static void action(UINT command)
{
    int index; char text[760],input[512],error[256]; uint32_t custom; STARTUPINFOA startup; PROCESS_INFORMATION process;
    CHOOSECOLORA color; static COLORREF custom_colors[16]; DWORD bytes; IbxApp app; IbxProcess selected;
    if(command==EXIT) { DestroyWindow(main_window); return; }
    if(command==OPEN) { restore(); schedule(); return; }
    if(command==CLOCK_REQUEST || command==GPU_REQUEST) {
        if(paused) {
            MessageBoxA(main_window,"Aby rozpocząć pomiar, wyłącz opcję Wstrzymaj w menu Odświeżanie.","Sprzęt",MB_OK);return;
        }
        if(tab_index!=4 || !visible() || paused) {
            MessageBoxA(main_window,"Wymagana aktywna zakładka Sprzęt bez pauzy.","Sprzęt",MB_OK);return;
        }
        ibx_hardware_read(&hardware);
        if(command==CLOCK_REQUEST)ibx_clock_start(&hardware.clock,hardware.cpuid_ok,hardware.tsc,1);
        else ibx_graphics_read(&hardware.graphics);
        render_hardware();schedule_timer();return;
    }
    if(command==REFRESH) { if(tab_index==2)render_startup();refresh();return; }
    if(command>=FAST && command<=CUSTOM) {
        if(command==CUSTOM) {
            wsprintfA(input,"%lu",interval_ms);
            if(!input_box("Odświeżanie","Odstęp w milisekundach, od 250 do 10000:",input,sizeof(input))) return;
            if(!ibx_interval(input,&custom)) { MessageBoxA(main_window,"Wpisz liczbę całkowitą 250–10000.","iBX",MB_OK|MB_ICONEXCLAMATION); return; }
            interval_ms=custom;
        } else interval_ms=command==FAST?500:command==NORMAL?1000:4000;
        paused=0;save_setting(4,interval_ms); schedule(); update_status(); return;
    }
    if(command>=TRAY_RATE0 && command<=TRAY_RATE3) {tray_interval_ms=ibx_tray_rates[command-TRAY_RATE0];save_setting(8,tray_interval_ms);schedule();return;}
    if(command==PAUSE) { paused=!paused; schedule(); tray_update_cached(); update_status(); return; }
    if(command>=CPU && command<=RES) {
        tray.enabled^=1u<<(command-CPU);save_setting(3,tray.enabled); tray_update_cached();
        if(!ibx_tray_present(&tray) && !visible()) restore();
        schedule(); return;
    }
    if(command==STRICT_CPU) {
        tray.cpu_strict=!tray.cpu_strict;save_setting(6,tray.cpu_strict);schedule();
        tray_update_cached();update_status();
        if(tab_index==3) InvalidateRect(views[3],NULL,FALSE);
        return;
    }
    if(command==WINDOW_INFO) {
        memset(&last_window,0,sizeof(last_window));
        if(tab_index!=0 || (index=selected_index(views[0]))<0 || (unsigned)index>=tasks.app_count) {
            last_window.phase="Brak zaznaczonego okna w zakładce Aplikacje";
            MessageBoxA(main_window,last_window.phase,"Właściciel okna",MB_OK|MB_ICONINFORMATION);return;
        }
        app=tasks.apps[index];
        if(!ibx_app_identity_checked(&app,&last_window)) {
            wsprintfA(text,"Nie potwierdzono właściciela okna.\r\nEtap: %s\r\nKod API: %lu (0 = brak kodu).\r\nOdśwież listę i zaznacz właściwe okno.",last_window.phase,last_window.error);
            MessageBoxA(main_window,text,"Właściciel okna",MB_OK|MB_ICONEXCLAMATION);return;
        }
        wsprintfA(text,"Tytuł: %s\r\nHWND: %08lX; PID: %lu\r\nKlasa: %s\r\nProces: %s",app.title,(DWORD)app.window,app.pid,app.class_name,last_window.path);
        MessageBoxA(main_window,text,"Właściciel okna",MB_OK);return;
    }
    if(command==GO_PROCESS) {
        memset(&last_go,0,sizeof(last_go));
        if(tab_index!=0 || (index=selected_index(views[0]))<0 || (unsigned)index>=tasks.app_count) {
            last_go.phase="Brak zaznaczonego okna";MessageBoxA(main_window,last_go.phase,"Przejdź do procesu",MB_OK);return;
        }
        app=tasks.apps[index];index=ibx_go_process(&tasks,&app,&last_go);
        if(index<0) {wsprintfA(text,"Nie wybrano procesu. Etap: %s. Kod API: %lu (0 = brak kodu).",last_go.phase,last_go.error);MessageBoxA(main_window,text,"Przejdź do procesu",MB_OK|MB_ICONEXCLAMATION);return;}
        process_scan=1;navigating=1;TabCtrl_SetCurSel(tabs,1);select_tab();navigating=0;
        render_tasks(1,last_go.pid,NULL,"");
        index=ListView_GetNextItem(views[1],-1,LVNI_SELECTED);
        if(index>=0)ListView_EnsureVisible(views[1],index,FALSE);
        else {last_go.ok=0;last_go.phase="Nie zaznaczono wiersza GUI";MessageBoxA(main_window,last_go.phase,"Przejdź do procesu",MB_OK|MB_ICONEXCLAMATION);}
        SetFocus(views[1]);return;
    }
    if(command==FORCE_RESTART) {ibx_restart_request(main_window);return;}
    if(command==BALLOONS) {save_setting(9,!settings.value[9]);tray.balloons=(int)settings.value[9];menu_state();return;}
    if(command==STARTTRAY) {save_setting(7,!settings.value[7]);menu_state();return;}
    if(command==OWNSTART) {
        IbxStartupAction *migration;char *prompt;
        ibx_startup_own_read(&autostart);
        if(autostart.own_state==3) {
            migration=ibx_startup_own_prepare(&autostart);
            if(!migration) {MessageBoxA(main_window,"Starsza nazwa jest czytelna, ale bezpieczna migracja nie została potwierdzona. Pozostawiono dane bez zmian. Migracja wymaga ME i jednoznacznego wpisu bieżącego EXE.","Autostart — bez migracji",MB_OK|MB_ICONEXCLAMATION);return;}
            prompt=(char*)LocalAlloc(LMEM_FIXED|LMEM_ZEROINIT,2048);
            if(!prompt) {ibx_startup_action_free(migration);return;}
            lstrcpyA(prompt,"Zmienić wyłącznie nazwę własnego wpisu?\r\n\r\nŹródło: ");lstrcatA(prompt,migration->item.location);
            lstrcatA(prompt,"\r\nStara nazwa: ");lstrcatA(prompt,migration->item.name);lstrcatA(prompt,"\r\nNowa nazwa: iBXTM\r\nPełne dane: ");lstrcatA(prompt,migration->item.command);
            lstrcatA(prompt,migration->item.disabled?"\r\nStan WYŁĄCZONY pozostaje wyłączony.":"\r\nStan WŁĄCZONY pozostaje włączony.");
            lstrcatA(prompt,"\r\nTen sam ul i klucz, pełne dane bez zmian. Nie dodaję argumentu ani nie zmieniam ścieżki instalacji. W razie niepewnego wyniku STOP, sprawdź oba wpisy. Nie edytuj równolegle w MSConfig. Kontynuować?");
            index=MessageBoxA(main_window,prompt,"Migracja nazwy autostartu",MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2);LocalFree((HLOCAL)prompt);
            if(index==IDYES) {
                ibx_startup_move(&autostart,migration);
                MessageBoxA(main_window,ibx_startup_move_result(autostart.move_result),"Migracja nazwy — wynik",MB_OK|(autostart.move_result==IBX_MOVE_OK?MB_ICONINFORMATION:MB_ICONEXCLAMATION));
                ibx_startup_own_read(&autostart);if(tab_index==2)render_startup();
            }
            ibx_startup_action_free(migration);return;
        }
        if(autostart.own_state<0 || autostart.own_state==2) {wsprintfA(text,"Powód: %s.\r\n\r\nNie nadpisano ani nie zdublowano wpisu. Sprawdź obie nazwy w Run i Run- w MSConfig.",ibx_startup_own_reason(autostart.own_reason));MessageBoxA(main_window,text,"Autostart iBX — konflikt",MB_OK|MB_ICONEXCLAMATION);return;}
        wsprintfA(text,"Własny wpis HKCU Run/iBXTM: %s.\r\n%s\r\n\r\n%s własny wpis? Nowe dodanie użyje argumentu /autostart. Nie dodawaj duplikatu, jeśli iBX już startuje przez inne źródło.",autostart.own_state?"obecny":"brak",autostart.own_state?autostart.own_existing:autostart.own_command,autostart.own_state?"Wyłączyć":"Dodać");
        if(MessageBoxA(main_window,text,"Autostart iBX",MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2)==IDYES) {
            if(!ibx_startup_own_set(&autostart,!autostart.own_state)) {wsprintfA(text,"Operacja niepotwierdzona. Etap: %s; kod API %lu (0 = odmowa logiczna).",autostart.last_phase,autostart.op_error);MessageBoxA(main_window,text,"Autostart iBX",MB_OK|MB_ICONEXCLAMATION);}
            if(tab_index==2)render_startup();
        }return;
    }
    if(command==START_REFRESH) {if(tab_index==2)render_startup();return;}
    if(command==START_ENABLE || command==START_DISABLE || command==START_INFO) {
        if(tab_index!=2 || (index=selected_index(views[2]))<0 || (unsigned)index>=autostart.count) {MessageBoxA(main_window,"Zaznacz wpis w zakładce Autostart.","Autostart",MB_OK);return;}
        if(command==START_INFO)startup_information((unsigned)index);
        else startup_change((unsigned)index,command==START_ENABLE);
        return;
    }
    if(command==MINTRAY) { minimize_tray=!minimize_tray;save_setting(5,minimize_tray); menu_state(); return; }
    if(command>=COLORCPU && command<=COLOR_RESOURCE) {
        memset(&color,0,sizeof(color)); color.lStructSize=sizeof(color); color.hwndOwner=main_window;
        color.rgbResult=tray.colors[command-COLORCPU]; color.lpCustColors=custom_colors; color.Flags=CC_RGBINIT;
        if(ChooseColorA(&color)) { tray.colors[command-COLORCPU]=color.rgbResult;save_setting(command-COLORCPU,color.rgbResult); tray_update_cached(); }
        return;
    }
    if(command==NEW) {
        input[0]=0;
        if(!input_box("Nowe zadanie","Program i argumenty (ścieżkę ze spacjami ujmij w cudzysłów):",input,sizeof(input)) || !*input) return;
        memset(&startup,0,sizeof(startup)); memset(&process,0,sizeof(process)); startup.cb=sizeof(startup);
        if(!CreateProcessA(NULL,input,NULL,NULL,FALSE,0,NULL,NULL,&startup,&process)) {
            wsprintfA(error,"Nie uruchomiono zadania. Błąd %lu.",GetLastError()); MessageBoxA(main_window,error,"iBX",MB_OK|MB_ICONEXCLAMATION);
        } else { CloseHandle(process.hThread); CloseHandle(process.hProcess); }
        return;
    }
    if(command==USAGE_INFO) {show_read_text("Obsługa i ograniczenia",ibx_help_text());return;}
    if(command==LICENSES) {
        const char *text=ibx_license_text(instance);
        if(text)show_read_text("Licencje",text);
        else MessageBoxA(main_window,"Nie odczytano pełnej informacji licencyjnej.","Licencje",MB_OK|MB_ICONEXCLAMATION);
        return;
    }
    if(command==ABOUT) {MessageBoxA(main_window,ibx_about_text(),"O programie",MB_OK|MB_ICONINFORMATION);return;}
    if((command!=PRIMARY && command!=SECONDARY) || tab_index>1) return;
    index=selected_index(views[tab_index]); if(index<0) return;
    if(tab_index==0 && (unsigned)index<tasks.app_count) {
        app=tasks.apps[index];
        if(command==SECONDARY) {
            wsprintfA(text,"Wysłać żądanie zamknięcia okna?\r\n\r\n%s",app.title);
            if(MessageBoxA(main_window,text,"Zamknij aplikację",MB_YESNO|MB_ICONQUESTION|MB_DEFBUTTON2)!=IDYES) return;
        }
        if(!ibx_app_action(&app,command==SECONDARY)) MessageBoxA(main_window,"Okno zmieniło tożsamość lub operacja się nie powiodła. Odśwież listę.","iBX",MB_OK|MB_ICONEXCLAMATION);
    } else if(tab_index==1 && (unsigned)index<tasks.process_count) {
        selected=tasks.processes[index];
        if(command==PRIMARY) {
            ibx_process_end_checked(main_window,&selected,&last_end);
            ibx_process_end_message(&last_end,error);
            if(*error) MessageBoxA(main_window,error,ibx_process_end_title(last_end.status),MB_OK|MB_ICONEXCLAMATION);
        } else {
            if(ibx_process_image(&selected,&bytes)) wsprintfA(text,"%s\r\nPID %lu\r\nObraz EXE: %lu KiB (system)\r\n\r\nTo rozmiar mapowanego obrazu, nie RAM procesu.\r\nRAM i CPU procesu: N/D.",selected.entry.szExeFile,selected.entry.th32ProcessID,bytes/1024);
            else wsprintfA(text,"%s\r\nObraz, RAM, CPU procesu: N/D.",selected.entry.szExeFile);
            MessageBoxA(main_window,text,"Informacje o procesie",MB_OK);
        }
    }
}
static LRESULT CALLBACK perf_proc(HWND w,UINT msg,WPARAM a,LPARAM b)
{
    PAINTSTRUCT ps;HDC dc;IbxPerfView view;
    if(msg==WM_ERASEBKGND) return 1;
    if(msg==WM_PAINT) {
        dc=BeginPaint(w,&ps);view.swap_config=&swap_config;view.measure=&measure;view.uptime=&uptime;view.font=ui_font;
        view.process_count=perf_processes;view.interval=interval_ms;view.cpu_strict=tray.cpu_strict;
        ibx_performance_draw(w,dc,&view);EndPaint(w,&ps);return 0;
    }
    if(msg==WM_DESTROY) {ibx_performance_free();return 0;}
    return DefWindowProcA(w,msg,a,b);
}
static LRESULT CALLBACK main_proc(HWND w,UINT msg,WPARAM a,LPARAM b)
{
    unsigned i; TCITEMA item; NMHDR *note; PAINTSTRUCT ps; HDC dc; RECT r,left,right; HBRUSH brush;HFONT old_font;
    static const char *names[]={"Aplikacje","Procesy","Autostart","Wydajność","Sprzęt"};
    if(restore_message && msg==restore_message) {restore();schedule();return 0;}
    if(tray.taskbar_created && msg==tray.taskbar_created) {
        ibx_tray_recreate(&tray,&measure.cached,paused);
        ibx_schedule_consumed(&tray_used,tray.cpu_strict?ibx_demand(0,0,tray.enabled)&~IBX_CPU:ibx_demand(0,0,tray.enabled),measure.cache_seen,measure.generation);
        if(!ibx_tray_present(&tray) && !visible()) restore();
        schedule(); return 0;
    }
    switch(msg) {
    case WM_CREATE:
        main_window=w; ui_font=(HFONT)GetStockObject(DEFAULT_GUI_FONT); make_menu();
        tabs=CreateWindowA(WC_TABCONTROLA,"",WS_CHILD|WS_VISIBLE|WS_TABSTOP,0,0,100,26,w,(HMENU)IBX_CTL_TABS,instance,NULL);
        for(i=0;i<5;++i) {
            memset(&item,0,sizeof(item)); item.mask=TCIF_TEXT; item.pszText=(LPSTR)names[i]; SendMessageA(tabs,TCM_INSERTITEMA,i,(LPARAM)&item);
            if(i!=3) views[i]=CreateWindowExA(WS_EX_CLIENTEDGE,WC_LISTVIEWA,"",WS_CHILD|WS_TABSTOP|LVS_REPORT|LVS_SINGLESEL|LVS_SHOWSELALWAYS,0,0,100,100,w,(HMENU)(IBX_CTL_VIEW0+i),instance,NULL);
            else views[i]=CreateWindowA("IBXPerf","",WS_CHILD,0,0,100,100,w,(HMENU)IBX_CTL_VIEW3,instance,NULL);
            SendMessageA(views[i],WM_SETFONT,(WPARAM)ui_font,TRUE);
        }
        if(!tabs || !views[0] || !views[1] || !views[2] || !views[3] || !views[4]) return -1;
        SendMessageA(tabs,WM_SETFONT,(WPARAM)ui_font,TRUE);
        column(views[0],0,"Tytuł okna / folderu",400); column(views[0],1,"PID właściciela",100);column(views[0],2,"Klasa okna",200);
        column(views[1],0,"Nazwa procesu",215); column(views[1],1,"PID",86); column(views[1],2,"Wątki",65);
        column(views[1],3,"Priorytet bazowy",110); column(views[1],4,"RAM",70); column(views[1],5,"CPU procesu",130);
        column(views[4],0,"Parametr",190); column(views[4],1,"Wartość",315); column(views[4],2,"Źródło i wiarygodność",340);
        column(views[2],0,"Nazwa",180);column(views[2],1,"Stan",180);column(views[2],2,"Polecenie",380);column(views[2],3,"Lokalizacja",420);
        status=CreateWindowA("STATIC","",WS_CHILD|WS_VISIBLE|SS_SUNKEN,0,0,100,22,w,(HMENU)IBX_CTL_STATUS,instance,NULL);
        primary=CreateWindowA("BUTTON","",WS_CHILD|WS_VISIBLE|WS_TABSTOP,0,0,150,26,w,(HMENU)PRIMARY,instance,NULL);
        secondary=CreateWindowA("BUTTON","",WS_CHILD|WS_VISIBLE|WS_TABSTOP,0,0,150,26,w,(HMENU)SECONDARY,instance,NULL);
        middle=CreateWindowA("BUTTON","Przejdź do procesu",WS_CHILD|WS_TABSTOP,0,0,170,26,w,(HMENU)GO_PROCESS,instance,NULL);
        for(i=0;i<4;++i) {
            static const char *labels[]={"Włącz","Wyłącz","Informacje","Odśwież"};
            start_buttons[i]=CreateWindowA("BUTTON",labels[i],WS_CHILD|WS_TABSTOP,0,0,146,26,w,(HMENU)(START_ENABLE+i),instance,NULL);
            if(!start_buttons[i])return -1;SendMessageA(start_buttons[i],WM_SETFONT,(WPARAM)ui_font,TRUE);
        }
        hardware_buttons[0]=CreateWindowA("BUTTON","Zmierz CPU (~4 s)",WS_CHILD|WS_TABSTOP,0,0,210,26,w,(HMENU)CLOCK_REQUEST,instance,NULL);
        hardware_buttons[1]=CreateWindowA("BUTTON","Odczytaj GPU",WS_CHILD|WS_TABSTOP,0,0,230,26,w,(HMENU)GPU_REQUEST,instance,NULL);
        for(i=0;i<2;++i) {if(!hardware_buttons[i])return -1;SendMessageA(hardware_buttons[i],WM_SETFONT,(WPARAM)ui_font,TRUE);}
        SendMessageA(middle,WM_SETFONT,(WPARAM)ui_font,TRUE);
        if(!status || !primary || !secondary || !middle) return -1;
        SendMessageA(status,WM_SETFONT,(WPARAM)ui_font,TRUE); SendMessageA(primary,WM_SETFONT,(WPARAM)ui_font,TRUE); SendMessageA(secondary,WM_SETFONT,(WPARAM)ui_font,TRUE);
        ibx_measure_init(&measure);ibx_tray_init(&tray,w);ibx_settings_load(&settings);ibx_swapconfig_read(&swap_config);ibx_startup_own_read(&autostart);
        for(i=0;i<3;++i)tray.colors[i]=settings.value[i];tray.enabled=settings.value[3];interval_ms=settings.value[4];tray_interval_ms=settings.value[8];
        tray.balloons=(int)settings.value[9];
        minimize_tray=(int)settings.value[5];tray.cpu_strict=(int)settings.value[6];select_tab(); return 0;
    case WM_PAINT:
        dc=BeginPaint(w,&ps);GetClientRect(w,&r);r.bottom=34;
        brush=CreateSolidBrush(RGB(31,64,70));if(brush) {FillRect(dc,&r,brush);DeleteObject(brush);}
        SetBkMode(dc,TRANSPARENT);SetTextColor(dc,RGB(235,240,225));old_font=(HFONT)SelectObject(dc,ui_font);
        left=right=r;left.left=14;right.right-=14;
        right.left=right.right-(r.right*45)/100;left.right=right.left-12;
        DrawTextA(dc,"iBX  /  TASK MANAGER",-1,&left,DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX|DT_END_ELLIPSIS);
        DrawTextA(dc,header_text,-1,&right,DT_SINGLELINE|DT_VCENTER|DT_RIGHT|DT_NOPREFIX|DT_END_ELLIPSIS);
        SelectObject(dc,old_font);EndPaint(w,&ps);return 0;
    case WM_GETMINMAXINFO: ((MINMAXINFO*)b)->ptMinTrackSize.x=780; ((MINMAXINFO*)b)->ptMinTrackSize.y=550; return 0;
    case WM_SIZE:
        if(a==SIZE_MINIMIZED && minimize_tray && ibx_tray_present(&tray) && IsWindowVisible(w)) {
            ShowWindow(w,SW_HIDE);if(!IsWindowVisible(w) && notifications_ready)ibx_tray_balloon(&tray,2);
        }
        if(a!=SIZE_MINIMIZED) layout();
        schedule(); return 0;
    case WM_POWERBROADCAST:
        ibx_clock_cancel_reason(&hardware.clock,IBX_CANCEL_POWER);ibx_hardware_update(&hardware);
        if(visible() && tab_index==4)render_hardware();schedule_timer();return TRUE;
    case WM_TIMER: if(a==1 && !paused) refresh_run(0); return 0;
    case WM_NOTIFY:
        note=(NMHDR*)b;
        if(note->hwndFrom==tabs && note->code==TCN_SELCHANGE) { select_tab(); return 0; }
        if(tab_index==2 && note->hwndFrom==views[2] && note->code==LVN_ITEMCHANGED) {startup_buttons_state();update_status();return 0;}
        if(tab_index<3 && note->hwndFrom==views[tab_index]) {
            if(note->code==LVN_COLUMNCLICK) {
                i=(unsigned)((NMLISTVIEW*)b)->iSubItem;
                if(i>=(tab_index==0?3U:tab_index==1?6U:4U))return 0;
                if(sort_column[tab_index]==(int)i) sort_desc[tab_index]=!sort_desc[tab_index];
                else { sort_column[tab_index]=(int)i; sort_desc[tab_index]=0; }
                ListView_SortItems(views[tab_index],compare_rows,tab_index);
            } else if(note->code==NM_DBLCLK && tab_index<2) action(tab_index?SECONDARY:PRIMARY);
        }
        return 0;
    case IBX_TRAY_MESSAGE:
        if(b==WM_LBUTTONDBLCLK) { restore(); schedule(); } else if(b==WM_RBUTTONUP) context_menu(); return 0;
    case WM_COMMAND: action(LOWORD(a)); return 0;
    case WM_DESTROY: ibx_startup_close(&autostart);KillTimer(w,1); ibx_tray_close(&tray); ibx_measure_close(&measure); PostQuitMessage(0); return 0;
    }
    return DefWindowProcA(w,msg,a,b);
}
void WINAPI IBXStart(void)
{
    WNDCLASSA wc; OSVERSIONINFOA os; MSG msg; HACCEL accelerator; ACCEL keys[2]; int result;
    const char *title="iBX Task Manager " IBX_VERSION
        ;
    session_start=GetTickCount();ibx_uptime_observe(&uptime,session_start);
    instance=GetModuleHandleA(NULL); memset(&os,0,sizeof(os)); os.dwOSVersionInfoSize=sizeof(os);
    if(!GetVersionExA(&os) || os.dwPlatformId!=VER_PLATFORM_WIN32_WINDOWS || os.dwMajorVersion!=4 || os.dwMinorVersion<10) {
        MessageBoxA(NULL,"Wymagany Windows 98, 98 SE lub ME.","iBX Task Manager",MB_OK|MB_ICONEXCLAMATION); ExitProcess(3);
    }
ibx_header_read(&os,header_text,sizeof(header_text));ibx_startup_platform(&autostart,&os);
    result=ibx_instance_begin(&instance_mutex,&restore_message);
    if(result<0) {MessageBoxA(NULL,"Nie utworzono blokady pojedynczej instancji.","iBX",MB_OK|MB_ICONEXCLAMATION);ExitProcess(5);}
    if(!result)ExitProcess(0);
    InitCommonControls(); memset(&wc,0,sizeof(wc)); wc.hInstance=instance; wc.hCursor=LoadCursor(NULL,IDC_ARROW);
    wc.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1); wc.lpfnWndProc=input_proc; wc.lpszClassName="IBXInput";
    if(!RegisterClassA(&wc)) ExitProcess(1);
    wc.lpfnWndProc=read_proc;wc.lpszClassName="IBXRead";if(!RegisterClassA(&wc))ExitProcess(1);
    wc.lpfnWndProc=perf_proc; wc.lpszClassName="IBXPerf"; if(!RegisterClassA(&wc)) ExitProcess(1);
    wc.lpfnWndProc=main_proc; wc.lpszClassName="IBXTM01"; wc.hIcon=LoadIconA(instance,MAKEINTRESOURCEA(1)); if(!RegisterClassA(&wc)) ExitProcess(1);
    main_window=CreateWindowA(wc.lpszClassName,title,WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,CW_USEDEFAULT,CW_USEDEFAULT,780,560,NULL,NULL,instance,NULL);
    if(!main_window) ExitProcess(2);
    memset(keys,0,sizeof(keys)); keys[0].fVirt=FVIRTKEY; keys[0].key=VK_F5; keys[0].cmd=REFRESH;
    keys[1].fVirt=FVIRTKEY|FCONTROL; keys[1].key='N'; keys[1].cmd=NEW; accelerator=CreateAcceleratorTableA(keys,2);
    SendMessageA(main_window,WM_SETICON,ICON_SMALL,(LPARAM)LoadImageA(instance,MAKEINTRESOURCEA(1),IMAGE_ICON,16,16,LR_SHARED));
    launch_autostart=ibx_launch_autostart_flag(GetCommandLineA());
    tray_update_cached();start_hidden=settings.value[7] && ibx_tray_present(&tray);
    ShowWindow(main_window,start_hidden?SW_HIDE:SW_SHOW);UpdateWindow(main_window);schedule();refresh();
    ibx_tray_balloon(&tray,ibx_startup_is_autostart(&autostart,launch_autostart)?1:0);notifications_ready=1;
    if(settings.load_error && settings.load_error!=ERROR_FILE_NOT_FOUND)MessageBoxA(main_window,"Nie odczytano części ustawień. Dla brakujących lub uszkodzonych wartości użyto ustawień domyślnych.","Ustawienia",MB_OK|MB_ICONEXCLAMATION);
    while((result=GetMessageA(&msg,NULL,0,0))>0) {
        if(!accelerator || !TranslateAcceleratorA(main_window,accelerator,&msg)) {
            if(!IsDialogMessageA(main_window,&msg)) { TranslateMessage(&msg); DispatchMessageA(&msg); }
        }
    }
    if(accelerator) DestroyAcceleratorTable(accelerator);
    if(instance_mutex)CloseHandle(instance_mutex);
    ExitProcess(result<0?4:(UINT)msg.wParam);
}
