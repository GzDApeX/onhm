// ==== GetText @ 1003578dc ====

/* MenuUI::CAuctionTimeData::GetText(int, std::string&) */

undefined8 __thiscall
MenuUI::CAuctionTimeData::GetText(CAuctionTimeData *this,int param_1,string *param_2)

{
  if ((-1 < param_1) &&
     (param_1 < (int)((ulong)(*(long *)(this + 0x10) - *(long *)(this + 8)) >> 3) * -0x33333333)) {
    std::string::operator=(param_2,(string *)(*(long *)(this + 8) + (ulong)(uint)param_1 * 0x28));
    return 1;
  }
  return 0;
}
