// ==== GetData @ 100357970 ====

/* MenuUI::CAuctionTimeData::GetData(int) */

long __thiscall MenuUI::CAuctionTimeData::GetData(CAuctionTimeData *this,int param_1)

{
  long lVar1;
  
  if (-1 < param_1) {
    lVar1 = 0;
    if (param_1 < (int)((ulong)(*(long *)(this + 0x10) - *(long *)(this + 8)) >> 3) * -0x33333333) {
      lVar1 = *(long *)(this + 8) + (ulong)(uint)param_1 * 0x28;
    }
    return lVar1;
  }
  return 0;
}
