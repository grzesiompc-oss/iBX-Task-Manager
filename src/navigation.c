#include "navigation.h"
int ibx_go_process(IbxTasks *t,const IbxApp *a,IbxWindowResult *r)
{
    unsigned i;IbxWindowResult after;
    if(!ibx_app_identity_checked(a,r))return -1;
    if(!ibx_process_read(t)) {r->ok=0;r->phase="Nie odczytano listy procesów";r->error=t->process_error;return -1;}
    if(!ibx_app_identity_checked(a,&after)) {*r=after;return -1;}
    for(i=0;i<t->process_count;++i)if(t->processes[i].entry.th32ProcessID==r->pid)return (int)i;
    r->ok=0;r->phase="PID okna nie występuje w aktualnej liście procesów";return -1;
}
