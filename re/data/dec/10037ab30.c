// ==== QueryData @ 10037ab30 ====

/* CPageAuctionList::QueryData(int) */

void __thiscall CPageAuctionList::QueryData(CPageAuctionList *this,int param_1)

{
  undefined *puVar1;
  long lVar2;
  long *plVar3;
  uint uVar4;
  undefined1 unaff_w21;
  uint unaff_w22;
  undefined4 in_stack_ffffffffffffffc0;
  uint in_stack_ffffffffffffffc8;
  
  lVar2 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar2 != 0) {
    FUN_10037a4c4(this + 0x348);
    if (*(long *)(this + 0x2c0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2c0) + 0x103) = 0;
      *(undefined8 *)(this + 0x2c0) = 0;
    }
    puVar1 = PTR_s_instance_100f7da70;
    *(int *)(this + 0x664) = param_1;
    uVar4 = 7;
    if (param_1 != 0) {
      uVar4 = 8;
    }
    CGameSession::SendGetAuctionOfTypeOrderByType
              ((uint)*(undefined8 *)puVar1,uVar4,*(uint *)(lVar2 + 8),0,0,0,0,0,0,0,0,
               *(int *)(this + 0x658) * 0x19 - 0x19,
               CONCAT31((int3)((uint)in_stack_ffffffffffffffc0 >> 8),this[0x660]),
               in_stack_ffffffffffffffc8,unaff_w22,(bool)unaff_w21);
    plVar3 = *(long **)(this + 0x668);
    if (plVar3 != (long *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x00010037ac00. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*plVar3 + 0x10))(plVar3,(long)param_1);
      return;
    }
  }
  return;
}
