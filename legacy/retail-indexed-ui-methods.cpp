#pragma pack(1)
#if RETAIL_ROUTINE == 0x4aa75c
extern "C" void recover004aa75c(int * param_1)
{
  *param_1 = *param_1 + param_1[1];
  param_1[10] = param_1[10] + param_1[6];
  param_1[0xb] = param_1[0xb] + param_1[7];
  param_1[0xc] = param_1[0xc] + param_1[8];
  param_1[0xd] = param_1[0xd] + param_1[9];
  param_1[5] = param_1[5] + param_1[3];
  if (param_1[4] <= param_1[5]) {
    param_1[5] = param_1[5] - param_1[4];
    *param_1 = *param_1 + param_1[2];
    param_1[10] = param_1[10] + param_1[0xe];
    param_1[0xb] = param_1[0xb] + param_1[0xf];
    param_1[0xc] = param_1[0xc] + param_1[0x10];
    param_1[0xd] = param_1[0xd] + param_1[0x11];
  }
  if (param_1[0xb] < 0) {
    param_1[0xb] = 0;
  }
  if (param_1[0xc] < 0) {
    param_1[0xc] = 0;
  }
  return;
}
#endif
