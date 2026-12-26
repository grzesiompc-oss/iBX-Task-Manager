#include "clocks.h"
#include "cpuguard.h"
#include "core.h"
const char *ibx_clock_reason(unsigned r)
{
    static const char *why[]={"Nie zlecono pomiaru", "Pomiar niedostepny", "Brak dostepnego CPUID", "CPUID: brak TSC",
        "Wymagana widoczna zakladka Sprzet bez pauzy", "Wyjatek instrukcji: RDTSC niedostepne", "Zbyt dluga otoczka odczytu zegara",
        "Nieprawidlowy czas / opoznienie ponad 10 s", "TSC nie wzrosl / przerwanie ciaglosci", "Wynik poza zakresem 10-10000 MHz",
        "Anulowano: zakladka, ukrycie, pauza lub zasilanie", "Pomiar TSC, wartosc przyblizona", "Pomiar w toku: oczekiwanie na drugi termin timera"};
    return why[r<sizeof(why)/sizeof(why[0])?r:0];
}
const char *ibx_clock_status(const IbxClock *c)
{
    static const char *cancel[]={"Anulowano na zadanie", "Anulowano: zmiana zakladki", "Anulowano: ukrycie/minimalizacja",
        "Anulowano: Wstrzymaj", "Anulowano: zdarzenie zasilania", "Anulowano: blad utworzenia timera", "Anulowano: nieaktywny kontekst"};
    if(c->reason==IBX_CLOCK_CANCEL)return cancel[c->cancel_source<sizeof(cancel)/sizeof(cancel[0])?c->cancel_source:0];
    return ibx_clock_reason(c->reason);
}
static void reject(IbxClock *c,unsigned reason)
{c->state=IBX_CLOCK_REJECTED;c->reason=reason;c->mhz=IBX_NA;++c->rejected;}
static int capture(IbxClock *c,uint64_t *tsc,DWORD *tick)
{
    ++c->reads;
    if(!ibx_tsc_capture(tsc,tick,&c->span,&c->exception)) {reject(c,IBX_CLOCK_EXCEPTION);return 0;}
    /* Odrzucamy odczyt przecinajacy takt zegara; bez usredniania otoczki. */
    if(c->span!=0) {reject(c,IBX_CLOCK_BRACKET);return 0;}return 1;
}
void ibx_clock_start(IbxClock *c,int cpuid,int tsc,int active)
{
    /* Kolejne klikniecie/WM_COMMAND nie zaczyna od nowa trwajacego cyklu. */
    if(c->state==IBX_CLOCK_PENDING)return;
    ++c->requests;c->first=0;c->start=0;c->mhz=IBX_NA;c->delta=0;c->elapsed=0;c->exception=0;c->span=0;c->cancel_source=0;
    if(!active) {reject(c,IBX_CLOCK_CONTEXT);return;}
    if(!cpuid) {reject(c,IBX_CLOCK_CPUID);return;}
    if(!tsc) {reject(c,IBX_CLOCK_TSC);return;}
    if(capture(c,&c->first,&c->start)) {c->state=IBX_CLOCK_PENDING;c->reason=IBX_CLOCK_WAIT;}
}
void ibx_clock_cancel(IbxClock *c)
{
    ibx_clock_cancel_reason(c,IBX_CANCEL_OTHER);
}
void ibx_clock_cancel_reason(IbxClock *c,unsigned source)
{
    if(c->state==IBX_CLOCK_PENDING) {
        c->elapsed=GetTickCount()-c->start;c->cancel_source=source;
        c->state=IBX_CLOCK_REJECTED;c->reason=IBX_CLOCK_CANCEL;c->mhz=IBX_NA;++c->rejected;
    }
}
DWORD ibx_clock_delay(const IbxClock *c,DWORD now)
{
    DWORD elapsed;
    if(c->state!=IBX_CLOCK_PENDING)return 0;
    elapsed=now-c->start;return elapsed>=IBX_CLOCK_WINDOW?1:IBX_CLOCK_WINDOW-elapsed;
}
int ibx_clock_step(IbxClock *c,DWORD now,int active)
{
    uint64_t end,mhz;DWORD tick;
    if(c->state!=IBX_CLOCK_PENDING)return 0;
    c->elapsed=now-c->start;
    if(!active) {ibx_clock_cancel_reason(c,IBX_CANCEL_CONTEXT);return 1;}
    if((DWORD)(now-c->start)<IBX_CLOCK_WINDOW)return 0;
    if((DWORD)(now-c->start)>IBX_CLOCK_LIMIT) {reject(c,IBX_CLOCK_TIME);return 1;}
    if(!capture(c,&end,&tick))return 1;
    c->elapsed=tick-c->start;
    if(c->elapsed<IBX_CLOCK_WINDOW || c->elapsed>IBX_CLOCK_LIMIT) {reject(c,IBX_CLOCK_TIME);return 1;}
    if(end<=c->first) {reject(c,IBX_CLOCK_ORDER);return 1;}
    c->delta=end-c->first;
    /* dzielenie przed zaokragleniem bez ryzyka przepelnienia mnozenia */
    mhz=c->delta/c->elapsed;
    mhz=(mhz+500)/1000;
    if(mhz<10 || mhz>10000) {reject(c,IBX_CLOCK_RANGE);return 1;}
    /* Rozdzielczosc 1 MHz nie ustanawia dokladnosci 1 MHz. Bez kalibracji. */
    c->mhz=(DWORD)mhz;c->last_mhz=c->mhz;c->last_valid=1;
    c->state=IBX_CLOCK_OK;c->reason=IBX_CLOCK_SUCCESS;return 1;
}
