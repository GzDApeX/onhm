// ==== GetCount @ 1003578c0 ====

/* MenuUI::CAuctionTimeData::GetCount() */

int __thiscall MenuUI::CAuctionTimeData::GetCount(CAuctionTimeData *this)

{
  return (int)((ulong)(*(long *)(this + 0x10) - *(long *)(this + 8)) >> 3) * -0x33333333;
}
