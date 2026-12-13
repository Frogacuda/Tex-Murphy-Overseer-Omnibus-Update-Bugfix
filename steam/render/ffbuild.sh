set -eu
export PATH="/usr/bin:$PATH"
archive=build/ffmpeg-7.1.6.tar.xz
echo "d1406dea139dba8b99409d78222272fe25fe30cc5dad7e11c70874f45e4ed17f  $archive" | sha256sum -c -
if [ ! -f build/ffmpeg-7.1.6/configure ]; then
    tar -xf "$archive" -C build
fi
cd build/ffmpeg-7.1.6
./configure --toolchain=msvc --arch=x86_32 --target-os=win32 --disable-autodetect --disable-x86asm --disable-network --disable-everything --disable-programs --disable-doc --disable-static --enable-shared --disable-avfilter --disable-postproc --disable-avdevice --disable-swscale --enable-decoder=mpeg2video,ac3,mp2 --enable-demuxer=mpegps --enable-parser=mpegvideo,ac3,mpegaudio --enable-protocol=file --extra-cflags=-MT
make -j10 CONFIG_EAC3_DECODER=yes
cp lib*/*-*.dll ../
