#include "play.cpp"
using namespace dvd;
int main(int argc, char **argv) try {
  ensure(argc == 3, "NativeTest GameDir inventory");
  string root = string(argv[1]) + "/";
  // The JPEG and the DVD encode neutral grey at different source levels.
  for (int y = 16; y <= 235; y++) {
    int movie = Filter::light(y, movieGrade) >> 8;
    auto photo = gradeStill(0xff000000u | (y + 3) * 0x010101u);
    ensure(photo == (0xff000000u | movie * 0x010101u), "notebook grey ramp");
  }
  ensure(gradeStill(0xff101010) == 0xff000000 &&
         gradeStill(0xffeeeeee) == 0xffffffff &&
         gradeStill(0x7f0c0c0c) == 0x7f000000, "notebook levels");
  // Decode a representative warm/cool palette using the two matrices.
  for (int y : {64,128,176}) {
    for (int u : {-20,0,20}) for (int v : {-20,0,20}) {
      auto rgb = [](int l,int r,int g,int b) {
        return 0xff000000u | ((l+r)>>8) | (((l+g)>>8)<<8) | (((l+b)>>8)<<16);
      };
      auto photo=gradeStill(rgb(256*(y+3)+128,359*v,-88*u-183*v,454*u));
      auto movie=rgb(Filter::light(y,movieGrade),409*v,-100*u-208*v,516*u);
      for (int c : {0,8,16})
        ensure(abs(int((photo>>c)&255)-int((movie>>c)&255))<=2,"notebook chroma");
    }
  }
  puts("Notebook DVD levels, grey ramp and chroma passed");
  Stream player;
  player.open(root + "DATA/C60/C60.001");
  player.seek(4 * rate);
  ensure(player.p->display.front().frame->grade == 2,
         "shadow grade after seek");
  auto before = player.p.get();
  bool failed = false;
  try {
    player.seek(3600 * rate);
  } catch (const runtime_error &) {
    failed = true;
  }
  ensure(failed && before == player.p.get() && player.now() == 4 * rate,
         "failed seek changed stream");
  for (int c = 0; c < 6; c++) {
    float src[6]{}, dst[6]{};
    src[c] = 1;
    Stream::Impl::route(dst, src, 6, 6);
    int order[] = {0, 2, 1, 4, 5, 3};
    for (int j = 0; j < 6; j++)
      ensure(dst[j] == float(j == order[c]), "speaker order");
  }
  ifstream input(argv[2]);
  string row;
  ensure(bool(getline(input, row)), "inventory");
  int movies = 0, frames = 0, repairs = 0, damaged = 0, six = 0;
  while (getline(input, row)) {
    istringstream record(row);
    string name, s;
    getline(record, name, ',');
    for (int i = 0; i < 3; i++)
      getline(record, s, ',');
    int expected[5];
    for (int &n : expected) {
      getline(record, s, ',');
      n = stoi(s);
    }
    if (name.find("C08.037") != string::npos ||
        name.find("C22.000") != string::npos)
      name[name.size() - 7] = 'c';
    Stream::Impl d;
    overseer::requestSurround = true;
    d.openSix = [](HWAVEOUT &) { return true; };
    try {
      d.init(root + name);
      int count[5]{};
      Tick next = 0;
      bool active[6]{};
      while (!d.eof) {
        d.read();
        for (auto &pic : d.pictures) {
          auto m = pic.meta;
          ensure(m.pts == next && pic.frame->grade == 2,
                 "frame timing or grade");
          next += m.fields() * field;
          count[0]++;
          count[m.top ? 1 : 2]++;
          count[3] += m.repeat;
          count[4] += m.progressive;
        }
        d.pictures.clear();
        for (auto &b : d.buffers)
          for (size_t j = 0; j < b.pcm.size(); j++)
            if (b.pcm[j])
              active[j % 6] = true;
        d.buffers.clear();
      }
      ensure(equal(count, count + 5, expected), "picture metadata");
      ensure(d.samples > 0 && d.samples == rescale(d.sourceSamples, 1000, 1001),
             "audio duration");
      for (int i = 2; i < 6; i++)
        ensure(active[i] == (d.sourceChannels == 6), "speaker activity");
      six += d.sourceChannels == 6;
      frames += count[0];
      repairs += d.repairs;
      damaged += d.damaged;
      movies++;
    } catch (...) {
      fprintf(stderr, "%s failed\n", name.c_str());
      throw;
    }
  }
  printf("%d movies, %d pictures, %d surround, %d pack repairs, %d concealed "
         "audio frames\n",
         movies, frames, six, repairs, damaged);
  return movies ? 0 : 1;
} catch (exception &e) {
  puts(e.what());
  return 1;
}
