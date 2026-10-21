// ==== CallBackRuneStoneCount @ 1002de528 ====

/* DlgStore::CallBackRuneStoneCount(int) */

void DlgStore::CallBackRuneStoneCount(int param_1)

{
  DlgBase::g_arrIsDataGot = 1;
  s_heroStone = param_1 & (param_1 >> 0x1f ^ 0xffffffffU);
  return;
}
