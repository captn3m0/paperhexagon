
void gameclass::winlevel()

{
  char *self = reinterpret_cast<char *>(this);
  int iVar1;
  long lVar2;
  
  iVar1 = *(int *)(self + 0x53bc);
  *(int *)(self + 0x114) = 0;
  if (self[0x5410] == (char)0x0) {
    lVar2 = (long)iVar1 + 0x14f0;
    if (*(int *)(self + lVar2 * 4 + 8) == 0) {
      *(int *)(self + lVar2 * 4 + 8) = 1;
      *(int *)(self + 0x551c) = 1;
      *(int *)(self + 0x5524) = iVar1;
      if (iVar1 == 2) {
        *(int *)(self + 0x551c) = 2;
        *(int *)(self + 0x5408) = 1;
      }
    }
  }
  else {
    lVar2 = (long)iVar1 + 0x14f8;
    if (*(int *)(self + lVar2 * 4) == 0) {
      *(int *)(self + lVar2 * 4) = 1;
      *(int *)(self + 0x551c) = 1;
      *(int *)(self + 0x5524) = iVar1;
      if (iVar1 == 2) {
        *(int *)(self + 0x551c) = 3;
        reinterpret_cast<gameclass *>(self)->savescore();
        return;
      }
    }
  }
  reinterpret_cast<gameclass *>(self)->savescore();
  return;
}


