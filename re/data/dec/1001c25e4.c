// ==== QueryCallback @ 1001c25e4 ====

/* DlgAuction::QueryCallback(void*) */

void __thiscall DlgAuction::QueryCallback(DlgAuction *this,void *param_1)

{
  uint uVar1;
  
  uVar1 = (int)param_1 + 1;
  if (uVar1 < 3) {
    *(undefined4 *)(this + 0x2e0) = *(undefined4 *)(&DAT_100d120e4 + (ulong)uVar1 * 4);
  }
  return;
}
