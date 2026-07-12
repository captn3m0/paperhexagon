
void gameclass::winlevel()
{
  int stage = curstage;                        // 0x53bc
  field_114 = 0;
  if (hyperflag == 0) {                        // 0x5410
    // self + (stage + 0x14f0)*4 + 8  ==  compl_a[stage]  (0x53c8)
    if (compl_a[stage] == 0) {
      compl_a[stage] = 1;
      field_551c = 1;
      field_5524 = stage;
      if (stage == 2) {
        field_551c = 2;
        field_5408 = 1;
      }
    }
  }
  else {
    // self + (stage + 0x14f8)*4  ==  compl_b[stage]  (0x53e0)
    if (compl_b[stage] == 0) {
      compl_b[stage] = 1;
      field_551c = 1;
      field_5524 = stage;
      if (stage == 2) {
        field_551c = 3;
        savescore();
        return;
      }
    }
  }
  savescore();
  return;
}


