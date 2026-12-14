#include "play.cpp"
using namespace dvd;
int main(int argc,char**argv) try {
  ensure(argc == 2, "ThreadTest movie-path");
  for (int pass=0;pass<6;pass++) {
    Stream clip;
    clip.open(argv[1]);
    clip.volume(0);
    clip.run();
    auto &d=*clip.p;
    ensure(d.worker.joinable(),"no worker");
    auto initial=d.lastPictureEnd;
    // Block the decoder inside its next file read while playback continues.
    _lock_file(d.file.get());
    int updates=0;
    auto start=Timer::now();
    while(Timer::now()-start<chrono::milliseconds(120)){
      if(clip.tick())++updates;
      Sleep(1);
    }
    bool busy;
    {lock_guard<mutex> lock(d.gate);busy=d.phase==Stream::Impl::Phase::decoding;}
    _unlock_file(d.file.get());
    ensure(busy && updates>=5,"no buffered presentation during blocked read");
    while(Timer::now()-start<chrono::milliseconds(340)){
      clip.tick();Sleep(1);
    }
    ensure(d.lastPictureEnd>initial,"failed refill");
    clip.pause();
    auto t=clip.now();
    Sleep(25);
    ensure(!clip.tick()&&clip.now()==t,"pause");
    clip.run();
    clip.seek(rate);
    ensure(clip.mode()==0x20e && clip.now()==rate,"playing seek");
    for(int i=0;i<30;i++){clip.tick();Sleep(2);}
    // Force a new request then dispose the stream immediately.
    clip.p->position+=rate/4;
    clip.p->replenish();
    printf("pass %d: %d updates during 120 ms blocked read, refill, pause and seek passed\n",pass,updates);
  }
  return 0;
} catch(const exception &e){puts(e.what());return 1;}
