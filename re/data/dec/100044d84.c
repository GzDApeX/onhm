// ==== HandleVerifyExchangeCode @ 100044d84 ====

/* CGameSession::HandleVerifyExchangeCode(INetPacket&) */

void __thiscall CGameSession::HandleVerifyExchangeCode(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  long lVar3;
  long *plVar4;
  STOREM *this_00;
  int iVar5;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
LAB_100044dac:
    iVar5 = 0;
    iVar2 = 0x8bb;
  }
  else {
    lVar3 = 0;
    iVar5 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    if (iVar5 < 3) {
      if (iVar5 == 0) goto LAB_100044dac;
      if (iVar5 == 1) {
        iVar2 = 0x8bc;
      }
      else {
        if (iVar5 != 2) goto LAB_100044dbc;
        iVar2 = 0x8bd;
      }
    }
    else if (iVar5 < 5) {
      if (iVar5 == 3) {
        iVar2 = 0x8be;
      }
      else {
        if (iVar5 != 4) goto LAB_100044dbc;
        iVar2 = 0x8bf;
      }
    }
    else if (iVar5 == 5) {
      iVar2 = 0x8c0;
    }
    else {
      if (iVar5 != 6000) goto LAB_100044dbc;
      iVar2 = 0x8c1;
    }
  }
  lVar3 = CStringManager::GetString(iVar2);
LAB_100044dbc:
  this_00 = *(STOREM **)PTR_s_instance_100f7dba0;
  if (this_00 == (STOREM *)0x0) {
    this_00 = operator_new(0x6f8);
    STOREM::STOREM(this_00);
    (**(code **)(*(long *)this_00 + 0x10))(this_00,0);
  }
  if (*(long *)(this_00 + 0x268) != 0 && lVar3 != 0) {
    DlgMsgBox::ShowMsg(*(long *)(this_00 + 0x268),lVar3,0,10,2,1,0,1,1,"","",0,0x10,DAT_100fdb150,
                       DAT_100fdb150,0);
  }
  if ((((iVar5 == 6000) && (*(long *)PTR_s_instance_100f7db78 != 0)) &&
      (plVar4 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x540), plVar4 != (long *)0x0)) &&
     (*(int *)((long)plVar4 + 0x2ec) == 1)) {
                    /* WARNING: Could not recover jumptable at 0x000100044ea4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar4 + 0x88))(plVar4,0,1);
    return;
  }
  return;
}
