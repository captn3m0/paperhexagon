
void gameclass::switchtonormalmode()
{
  compl_a[0] = 0;
  compl_a[1] = 0;
  compl_a[2] = 0;
  compl_b[0] = 0;
  compl_b[1] = 0;
  compl_b[2] = 0;
  readgamescores();
  loadgamescores();
  besttimes[0] = arcade_besttimes[0];
  besttimes[1] = arcade_besttimes[1];
  besttimes[2] = arcade_besttimes[2];
  besttimes[3] = arcade_besttimes[3];
  besttimes[4] = arcade_besttimes[4];
  besttimes[5] = arcade_besttimes[5];
  savescore();
  return;
}


