// ==== GetLBThemeName @ 10024fe88 ====

/* DlgLeaderBoard::GetLBThemeName(unsigned short) */

char * DlgLeaderBoard::GetLBThemeName(ushort param_1)

{
  char *pcVar1;
  
  if ((param_1 < 9) && ((0x17fU >> (ulong)(param_1 & 0x1f) & 1) != 0)) {
    pcVar1 = (char *)CStringManager::GetString(*(int *)(&DAT_100d132e4 + (ulong)(uint)param_1 * 4));
    return pcVar1;
  }
  return "";
}
