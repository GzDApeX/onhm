// ==== GetColor @ 10035792c ====

/* MenuUI::CAuctionTimeData::GetColor(int, glitch::video::SColor&) */

undefined8 __thiscall
MenuUI::CAuctionTimeData::GetColor(CAuctionTimeData *this,int param_1,SColor *param_2)

{
  if ((-1 < param_1) &&
     (param_1 < (int)((ulong)(*(long *)(this + 0x10) - *(long *)(this + 8)) >> 3) * -0x33333333)) {
    *(undefined4 *)param_2 =
         *(undefined4 *)(*(long *)(this + 8) + (ulong)(uint)param_1 * 0x28 + 0x18);
    return 1;
  }
  return 0;
}
