// ==== GetDuelCountDown @ 100118d60 ====

/* Hero::GetDuelCountDown() */

void Hero::GetDuelCountDown(void)

{
  int iVar1;
  long in_x0;
  char *in_x8;
  
  iVar1 = *(int *)(in_x0 + 0x8630);
  *(int *)(in_x0 + 0x8630) = iVar1 + -1;
  if (0 < iVar1) {
    *in_x8 = (char)iVar1 + '0';
    in_x8[1] = '\0';
    in_x8[0x17] = '\x01';
    return;
  }
  *in_x8 = '\0';
  in_x8[0x17] = '\0';
  return;
}
