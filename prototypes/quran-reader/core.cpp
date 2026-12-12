#include <cassert>
#include <cstdint>
enum class Mode {Locked,Ready,Busy,Fault};
class Reader {
 unsigned limit=0, pending=0;
 uint32_t began=0;
 public:
 Mode mode=Mode::Locked;
 unsigned shown=0;
 bool boot(bool signed_ok,unsigned pages,unsigned resume){
   mode=Mode::Locked; shown=0;
   if(!signed_ok||!pages)return false;
   limit=pages; pending=resume&&resume<=pages?resume:1;
   mode=Mode::Ready;return true;
 }
 // 0 only for initial refresh. +1 = left button.
 unsigned request(int step,bool hash_ok,uint32_t now){
   if(mode!=Mode::Ready)return 0;
   if(!shown){if(step)return 0;}
   else if(step==1&&shown<limit)pending=shown+1;
   else if(step==-1&&shown>1)pending=shown-1;
   else return 0;
   if(!hash_ok){mode=Mode::Fault;return 0;}
   mode=Mode::Busy; began=now;return pending;
 }
 // Driver must qualify completion for this transfer, never a stale idle level.
 bool poll(uint32_t now,bool complete){
   if(mode!=Mode::Busy)return false;
   if(uint32_t(now-began)>=6000){mode=Mode::Fault;return false;}
   if(!complete)return false;
   shown=pending; mode=Mode::Ready;return true;
 }
};
#ifdef SELF_TEST
int main(){
 Reader r;assert(!r.boot(false,2,1)&&!r.request(0,true,0));
 assert(r.boot(true,2,9)&&r.request(0,true,0)==1&&r.poll(1,true));
 assert(!r.request(-1,true,2)&&r.request(1,true,3)==2);
 assert(!r.request(1,true,4)&&r.shown==1&&r.poll(10,true));
 assert(!r.request(1,true,11)&&r.request(-1,true,UINT32_MAX-10)==1);
 assert(!r.poll(5989,true)&&r.mode==Mode::Fault&&r.shown==2);
 assert(r.boot(true,2,2)&&!r.request(0,false,0)&&r.mode==Mode::Fault);
}
#endif
