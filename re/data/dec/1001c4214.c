// ==== PlayClickSfx @ 1001c4214 ====

/* DlgAuction::PlayClickSfx(gameswf::character*, int) */

void __thiscall DlgAuction::PlayClickSfx(DlgAuction *this,character *param_1,int param_2)

{
  long *plVar1;
  
  plVar1 = *(long **)(this + 600);
  if ((plVar1[1] != 0) && (*(char *)(plVar1[1] + 0x103) == '\x01')) {
    (**(code **)(*plVar1 + 0x50))(plVar1,param_1,param_2);
  }
  plVar1 = *(long **)(this + 0x260);
  if ((plVar1[1] != 0) && (*(char *)(plVar1[1] + 0x103) == '\x01')) {
    (**(code **)(*plVar1 + 0x50))(plVar1,param_1,param_2);
  }
  plVar1 = *(long **)(this + 0x268);
  if ((plVar1[1] != 0) && (*(char *)(plVar1[1] + 0x103) == '\x01')) {
                    /* WARNING: Could not recover jumptable at 0x0001001c42bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar1 + 0x50))(plVar1,param_1,param_2);
    return;
  }
  return;
}
