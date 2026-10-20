// ==== HandleSummonRequest @ 1000610d4 ====

/* CGameSession::HandleSummonRequest(INetPacket&) */

void __thiscall CGameSession::HandleSummonRequest(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  void *pvVar3;
  ulong uVar4;
  long lVar5;
  ulong unaff_x20;
  ulong uVar6;
  DlgSummon *unaff_d8;
  ulong unaff_d9;
  ulong unaff_d10;
  void *local_90;
  undefined8 uStack_88;
  long local_80;
  void *local_78;
  undefined8 uStack_70;
  long local_68;
  
  local_78 = (void *)0x0;
  uStack_70 = 0;
  local_68 = 0;
  uVar4 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar4 + 2;
  uVar6 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar6) {
    unaff_x20 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar1;
    local_68 = 0;
    uVar4 = uVar1;
    if ((unaff_x20 != 0) && (unaff_x20 <= uVar6 - uVar1)) {
      pvVar3 = operator_new__(unaff_x20);
      if (uVar1 + unaff_x20 <= uVar6) {
        _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + uVar1),unaff_x20);
        *(ulong *)(param_1 + 0x18) = uVar1 + unaff_x20;
      }
      std::string::append((char *)&local_78,(ulong)pvVar3);
      operator_delete__(pvVar3);
      uVar4 = *(ulong *)(param_1 + 0x18);
      uVar6 = *(ulong *)(param_1 + 0x28);
    }
  }
  uVar1 = uVar4 + 4;
  if (uVar1 <= uVar6) {
    unaff_x20 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar4 + 8;
    uVar4 = uVar1;
    uVar1 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar6) {
    unaff_d8 = (DlgSummon *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar4 = uVar1;
  }
  uVar1 = uVar2;
  if (uVar2 <= uVar6) {
    unaff_d9 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar1 = uVar2 + 4;
    uVar4 = uVar2;
  }
  if (uVar1 <= uVar6) {
    unaff_d10 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
     (lVar5 = *(long *)(*(long *)PTR_s_instance_100f7db78 + 0x528), lVar5 != 0)) {
    if (local_68 < 0) {
      FUN_10000f614(&local_90,local_78,uStack_70);
    }
    else {
      uStack_88 = uStack_70;
      local_90 = local_78;
      local_80 = local_68;
    }
    DlgSummon::SummonQuestion(unaff_d8,unaff_d9,unaff_d10,lVar5,&local_90,unaff_x20);
    if (local_80 < 0) {
      operator_delete(local_90);
    }
  }
  if (local_68 < 0) {
    operator_delete(local_78);
  }
  return;
}
