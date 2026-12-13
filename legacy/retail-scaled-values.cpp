struct ScaledValues {
    unsigned char preceding[0x934];
    float first, second, third;
    short GetSecond();
    short GetFirst();
    short GetThird();
    void SetSecond(short);
    void SetFirst(short);
    void SetThird(short);
    int Query914();
    int Query92C();
};

short ScaledValues::GetSecond() {
    short value = (short)(second * 65535.0f);
    return value;
}
short ScaledValues::GetFirst() {
    short value = (short)(first * 65535.0f);
    return value;
}
short ScaledValues::GetThird() {
    short value = (short)(third * 16.0f);
    return value;
}
void ScaledValues::SetSecond(short value) { second = value / 65535.0f; }
void ScaledValues::SetFirst(short value) { first = value / 65535.0f; }
void ScaledValues::SetThird(short value) { third = value / 16.0f; }
int ScaledValues::Query914() { return 0; }
int ScaledValues::Query92C() { return 0; }

struct SceneProgress {
    void Advance(float amount);
};
extern SceneProgress* currentSceneProgress;

extern "C" void AdvanceSceneProgress(float amount) {
    currentSceneProgress->Advance(amount);
}

struct SpatialSettings;
struct SpatialSettingsTarget {
    long Apply(SpatialSettings* settings);
    long Apply0468(SpatialSettings* settings);
    long Apply0492(SpatialSettings* settings);
};

long SpatialSettingsTarget::Apply0468(SpatialSettings* settings) {
    long result = Apply(settings);
    return result;
}

long SpatialSettingsTarget::Apply0492(SpatialSettings* settings) {
    long result = Apply(settings);
    return result;
}
