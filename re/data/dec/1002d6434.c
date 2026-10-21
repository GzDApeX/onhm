// ==== RequestStone @ 1002d6434 ====

/* DlgStore::RequestStone() */

void DlgStore::RequestStone(void)

{
  long *plVar1;
  
  plVar1 = (long *)Game::GetStore(*(Game **)PTR_s_instance_100f7db88);
  if (plVar1 != (long *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x0001002d6464. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar1 + 0x70))(plVar1,CallBackExpiredTime);
    return;
  }
  return;
}
