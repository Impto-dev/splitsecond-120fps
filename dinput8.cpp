// Split/Second high-FPS mod. dinput8.dll proxy.
// Patches the timing code in memory when the game first asks for DirectInput
// (by then it has unpacked itself). No game file is modified; DRM is untouched.
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <string.h>
#pragma comment(lib,"winmm.lib")
#pragma comment(lib,"user32.lib")

typedef HRESULT(WINAPI *DI8)(HINSTANCE,DWORD,REFIID,LPVOID*,LPUNKNOWN);
static HMODULE g_self; static DI8 g_real; static char g_dir[MAX_PATH];
static float g_period=1/60.f, g_unit=1/60.f;      // frame period, simulation step
static LARGE_INTEGER g_freq;

static void Log(const char*f,...){
    char p[MAX_PATH+32];sprintf_s(p,"%sSplitSecondFPS.log",g_dir);
    FILE*o;if(fopen_s(&o,p,"a"))return;va_list a;va_start(a,f);vfprintf(o,f,a);va_end(a);fputc('\n',o);fclose(o);
}
// Replaces Sleep() inside the limiter: waits precisely instead of in ~15ms lumps.
static void WINAPI LimiterWait(DWORD){
    LONGLONG last=*(LONGLONG*)0xD72348; float acc=*(float*)0xD747F4;
    LONGLONG end=last+(LONGLONG)((double)(g_period-acc)*g_freq.QuadPart);
    LARGE_INTEGER n;
    for(;;){QueryPerformanceCounter(&n);double ms=(end-n.QuadPart)*1000.0/g_freq.QuadPart;
        if(ms<=0||ms>100)break; if(ms>2)Sleep((DWORD)(ms-1.5));else YieldProcessor();}
}
static void (WINAPI*g_wait)(DWORD)=LimiterWait;

struct Patch{DWORD at;BYTE n;BYTE was[8];BYTE now[8];};
static Patch g_p[24];static int g_n;
static void Add(DWORD at,DWORD was,DWORD now,int n){Patch&p=g_p[g_n++];p.at=at;p.n=(BYTE)n;memcpy(p.was,&was,4);memcpy(p.now,&now,4);}
static bool Readable(DWORD a){MEMORY_BASIC_INFORMATION m;return VirtualQuery((void*)a,&m,sizeof m)&&m.State==MEM_COMMIT&&!(m.Protect&(PAGE_NOACCESS|PAGE_GUARD));}
static DWORD Bits(float f){DWORD d;memcpy(&d,&f,4);return d;}

static void Apply(){
    static bool done;if(done)return;done=true;
    char ini[MAX_PATH+32];sprintf_s(ini,"%sSplitSecondFPS.ini",g_dir);
    int fps=GetPrivateProfileIntA("SplitSecondFPS","FPS",120,ini);
    if(fps==30){Log("FPS=30: stock behaviour, nothing patched");return;}
    if(fps!=60&&fps!=120){Log("FPS=%d not supported (use 30, 60 or 120); using 120",fps);fps=120;}
    g_period=g_unit=1.f/fps;QueryPerformanceFrequency(&g_freq);
    DWORD P=(DWORD)&g_period,U=(DWORD)&g_unit;
    // frame limiter
    Add(0x5588C8,0xBA0C14,P,4);Add(0x558908,0xBA0C14,P,4);Add(0x558953,0xBA0C14,P,4);
    Add(0x5588CE,0xB9B120,(DWORD)&g_wait,4);
    Add(0x5588E8,2,1,1);              // ticks per elapsed period
    Add(0x55895D,2,1,4);              // ticks after a wait
    Add(0x55896C,0x7C,0xEB,1);        // no extra 5ms sleep when behind
    // seconds per simulation tick
    Add(0x4B5079,0xBA0D20,U,4);Add(0x4B53F0,0xBA0D20,U,4);
    Add(0x4B5465,0xBA0D20,U,4);Add(0x4B5569,0xBA0D20,U,4);
    Add(0xC18744,Bits(1/60.f),Bits(g_unit),4);   // replay quantum
    Add(0xC199C0,Bits(1/60.f),Bits(g_unit),4);   // rewind quantum
    Add(0xD199D8,10,fps/6,4);                    // max catch-up stays 1/6 s
    Add(0xCF7E54,1,0,1);                         // UI: real time, not >=2/60 per frame
    for(int i=0;i<g_n;i++)if(!Readable(g_p[i].at)||memcmp((void*)g_p[i].at,g_p[i].was,g_p[i].n)){
        Log("Unexpected bytes at %08X: different game version, nothing patched",g_p[i].at);return;}
    for(int i=0;i<g_n;i++){DWORD o;void*a=(void*)g_p[i].at;
        if(!VirtualProtect(a,g_p[i].n,PAGE_EXECUTE_READWRITE,&o)){Log("VirtualProtect failed at %08X",g_p[i].at);return;}
        memcpy(a,g_p[i].now,g_p[i].n);VirtualProtect(a,g_p[i].n,o,&o);}
    FlushInstructionCache(GetCurrentProcess(),0,0);timeBeginPeriod(1);
    Log("OK: %d patches applied, %d FPS",g_n,fps);
}
extern "C" HRESULT WINAPI Proxy_DirectInput8Create(HINSTANCE h,DWORD v,REFIID r,LPVOID*o,LPUNKNOWN u){
    if(!g_real){char p[MAX_PATH];GetSystemDirectoryA(p,MAX_PATH);strcat_s(p,"\\dinput8.dll");
        HMODULE m=LoadLibraryA(p);if(m)g_real=(DI8)GetProcAddress(m,"DirectInput8Create");}
    Apply();return g_real?g_real(h,v,r,o,u):E_FAIL;
}
BOOL WINAPI DllMain(HINSTANCE h,DWORD r,LPVOID){
    if(r==DLL_PROCESS_ATTACH){g_self=h;DisableThreadLibraryCalls(h);GetModuleFileNameA(h,g_dir,MAX_PATH);
        char*s=strrchr(g_dir,'\\');if(s)s[1]=0;}
    return TRUE;
}
