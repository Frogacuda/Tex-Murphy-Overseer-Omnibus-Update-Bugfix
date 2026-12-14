#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <process.h>
#include <stdlib.h>
unsigned ithread_get_handle_size(void){return sizeof(HANDLE);}
unsigned ithread_get_mutex_lock_size(void){return sizeof(CRITICAL_SECTION);}
unsigned ithread_get_mutex_struct_size(void){return sizeof(CRITICAL_SECTION);}
int ithread_mutex_init(void*p){InitializeCriticalSection(p);return 0;}
int ithread_mutex_destroy(void*p){DeleteCriticalSection(p);return 0;}
int ithread_mutex_lock(void*p){EnterCriticalSection(p);return 0;}
int ithread_mutex_unlock(void*p){LeaveCriticalSection(p);return 0;}
int ithread_get_cond_struct_size(void){return sizeof(CONDITION_VARIABLE);}
int ithread_cond_init(void*p){InitializeConditionVariable(p);return 0;}
int ithread_cond_destroy(void*p){return 0;}
int ithread_cond_wait(void*p,void*m){return !SleepConditionVariableCS(p,m,INFINITE);}
int ithread_cond_signal(void*p){WakeConditionVariable(p);return 0;}
int ithread_set_affinity(int c){return 0;}
void ithread_yield(void){SwitchToThread();}
void ithread_sleep(unsigned s){Sleep(s*1000);}
void ithread_msleep(unsigned s){Sleep(s);}
void ithread_usleep(unsigned u){if(u>=1000)Sleep(u/1000);else SwitchToThread();}
typedef struct {void *(__cdecl *fn)(void*);void *arg;} Job;
static unsigned __stdcall run(void*p){Job j=*(Job*)p;free(p);j.fn(j.arg);return 0;}
int ithread_create(void **p,void*attr,void *fn,void *arg){
 Job *j=malloc(sizeof(Job));if(!j)return -1;
 j->fn=(void *(__cdecl *)(void*))fn;j->arg=arg;
 *p=(void*)_beginthreadex(NULL,0,run,j,0,NULL);if(!*p){free(j);return -1;}return 0;
}
int ithread_join(void **p,void **r){WaitForSingleObject(*p,INFINITE);CloseHandle(*p);return 0;}
void ithread_exit(void*r){_endthreadex(0);}
