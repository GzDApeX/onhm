// ==== HandlePlayerTradeUpdate @ 100071f90 ====

/* CGameSession::HandlePlayerTradeUpdate(INetPacket&) */

void __thiscall CGameSession::HandlePlayerTradeUpdate(CGameSession *this,INetPacket *param_1)

{
  Item *this_00;
  undefined8 extraout_x8;
  undefined8 uVar1;
  ulong uVar2;
  ulong uVar3;
  undefined4 extraout_w12;
  undefined4 uVar4;
  ulong uVar5;
  long lVar6;
  int unaff_w22;
  ulong uVar7;
  
  lVar6 = *(long *)(this + 0x5c0);
  if (lVar6 == 0) {
    return;
  }
  *(undefined1 *)(lVar6 + 0x8990) = 0;
  PlayerTradeTargetData::Reset((PlayerTradeTargetData *)(lVar6 + 0x8998));
  uVar3 = *(ulong *)(param_1 + 0x18);
  uVar7 = uVar3 + 8;
  uVar2 = *(ulong *)(param_1 + 0x28);
  uVar1 = extraout_x8;
  if (uVar7 <= uVar2) {
    uVar1 = *(undefined8 *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar3 = uVar7;
  }
  uVar7 = uVar3 + 4;
  if (uVar2 < uVar7) {
    uVar5 = uVar7;
    uVar4 = extraout_w12;
    if (uVar7 <= uVar2) goto LAB_100072004;
LAB_100072038:
    *(undefined8 *)(lVar6 + 0x8998) = uVar1;
    *(undefined4 *)(lVar6 + 0x89a0) = uVar4;
  }
  else {
    uVar4 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar5 = uVar3 + 8;
    uVar3 = uVar7;
    if (uVar2 < uVar5) goto LAB_100072038;
LAB_100072004:
    unaff_w22 = *(int *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar5;
    *(undefined8 *)(lVar6 + 0x8998) = uVar1;
    *(undefined4 *)(lVar6 + 0x89a0) = uVar4;
    if (unaff_w22 == 0) goto LAB_1000720d8;
  }
  uVar7 = 0;
  do {
    while( true ) {
      uVar3 = *(long *)(param_1 + 0x18) + 4;
      if (uVar3 <= *(ulong *)(param_1 + 0x28)) {
        uVar7 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(ulong *)(param_1 + 0x18) = uVar3;
      }
      this_00 = operator_new(0x100);
      Item::Item(this_00);
      if (*(long *)(param_1 + 0x18) + 8U <= *(ulong *)(param_1 + 0x28)) {
        *(ulong *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8U;
      }
      (**(code **)(*(long *)this_00 + 0x18))(this_00,param_1);
      if (5 < uVar7) break;
      *(Item **)(lVar6 + 0x89a8 + uVar7 * 8) = this_00;
      unaff_w22 = unaff_w22 + -1;
      if (unaff_w22 == 0) goto LAB_1000720d8;
    }
    (**(code **)(*(long *)this_00 + 8))(this_00);
    unaff_w22 = unaff_w22 + -1;
  } while (unaff_w22 != 0);
LAB_1000720d8:
  *(undefined1 *)(lVar6 + 0x89d8) = 0;
  lVar6 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
  if (((lVar6 != 0) && (*(char *)(lVar6 + 0x7fc) == '\x01')) &&
     (*(DlgTrade **)(lVar6 + 0x440) != (DlgTrade *)0x0)) {
    DlgTrade::UpdateItem(*(DlgTrade **)(lVar6 + 0x440));
    return;
  }
  return;
}
