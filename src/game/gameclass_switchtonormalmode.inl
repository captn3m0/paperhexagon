
void gameclass::switchtonormalmode()

{
  char *self = reinterpret_cast<char *>(this);
  *(int *)(self + 0x53c8) = 0;
  *(int *)(self + 0x53cc) = 0;
  *(int *)(self + 0x53d0) = 0;
  *(int *)(self + 0x53e0) = 0;
  *(int *)(self + 0x53e4) = 0;
  *(int *)(self + 0x53e8) = 0;
  reinterpret_cast<gameclass *>(self)->readgamescores();
  reinterpret_cast<gameclass *>(self)->loadgamescores();
  *(int *)(self + 0x28a0) = *(int *)(self + 0x5728);
  *(int *)(self + 0x28a4) = *(int *)(self + 0x572c);
  *(int *)(self + 0x28a8) = *(int *)(self + 0x5730);
  *(int *)(self + 0x28ac) = *(int *)(self + 0x5734);
  *(int *)(self + 0x28b0) = *(int *)(self + 0x5738);
  *(int *)(self + 0x28b4) = *(int *)(self + 0x573c);
  reinterpret_cast<gameclass *>(self)->savescore();
  return;
}


