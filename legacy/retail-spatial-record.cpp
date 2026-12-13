struct SceneAudioRecord {
    unsigned first, second;
    SceneAudioRecord();
    ~SceneAudioRecord();
};

struct AudioVector {
    float x, y, z;
    AudioVector() {}
    AudioVector(float a, float b, float c) : x(a), y(b), z(c) {}
};

struct SpatialAudioRecord : SceneAudioRecord {
    AudioVector position, direction;
    float parameters[6];
    int index;
    SpatialAudioRecord();
    ~SpatialAudioRecord();
};

SpatialAudioRecord::SpatialAudioRecord() {
    position = AudioVector(0, 0, 0);
    direction = AudioVector(0, 0, 1);
    parameters[0] = 1;
    parameters[1] = 1;
    parameters[3] = 10;
    parameters[2] = 10;
    parameters[4] = 10;
    parameters[5] = 1;
    index = -1;
}

SpatialAudioRecord::~SpatialAudioRecord() {}
