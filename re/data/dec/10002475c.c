// ==== HandleEmote @ 10002475c ====

/* CGameSession::HandleEmote(INetPacket&) */

void __thiscall CGameSession::HandleEmote(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined *puVar3;
  int iVar4;
  Creature *this_00;
  Unit *pUVar5;
  CTableCache *pCVar6;
  undefined8 uVar7;
  INetPacket *pIVar8;
  ulong uVar9;
  ulong uVar10;
  ulong unaff_x19;
  ulong unaff_x20;
  ulonglong unaff_x22;
  byte unaff_w23;
  float fVar11;
  float fVar12;
  float fVar13;
  undefined8 local_90;
  float local_88;
  undefined4 uStack_84;
  char local_71;
  undefined1 local_60 [8];
  float local_58;
  undefined1 local_50 [8];
  float local_48;
  
  uVar10 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar10 + 8;
  uVar9 = *(ulong *)(param_1 + 0x28);
  pIVar8 = param_1;
  if (uVar1 <= uVar9) {
    pIVar8 = *(INetPacket **)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar10 + 0x10;
    uVar10 = uVar1;
    uVar1 = uVar2;
  }
  if (uVar1 <= uVar9) {
    unaff_x22 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar10 = uVar1;
  }
  uVar1 = uVar10 + 4;
  if (uVar1 <= uVar9) {
    unaff_x19 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar10 + 8;
    uVar10 = uVar1;
    uVar1 = uVar2;
  }
  if (uVar1 <= uVar9) {
    unaff_x20 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar10 = uVar1;
  }
  if (uVar10 + 1 <= uVar9) {
    unaff_w23 = *(byte *)(*(long *)(param_1 + 0x10) + uVar10);
    *(ulong *)(param_1 + 0x18) = uVar10 + 1;
  }
  puVar3 = PTR_s_instance_100f7daa0;
  if (((((ulong)pIVar8 ^ 0xffffffffffffffff) & 0xa00000000) == 0) &&
     (this_00 = (Creature *)
                ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,(ulonglong)pIVar8),
     this_00 != (Creature *)0x0)) {
    pUVar5 = (Unit *)ObjectServer::GetUnit(*(ObjectServer **)puVar3,unaff_x22);
    if (pUVar5 != (Unit *)0x0) {
      if (((**(uint **)(this_00 + 0x18) ^ 0xffffffff) & 0x40a) == 0) {
        Creature::FaceTowards(this_00,pUVar5);
      }
      else {
        (**(code **)(*(long *)pUVar5 + 0x78))(local_50,pUVar5);
        (**(code **)(*(long *)this_00 + 0x78))(local_60,this_00);
        fVar11 = local_50._0_4_ - local_60._0_4_;
        fVar12 = local_50._4_4_ - local_60._4_4_;
        local_90 = CONCAT44(fVar12,fVar11);
        local_88 = local_48 - local_58;
        fVar13 = fVar12 * fVar12 + fVar11 * fVar11 + local_88 * local_88;
        if (fVar13 != 0.0) {
          fVar13 = 1.0 / SQRT(fVar13);
          local_90 = CONCAT44(fVar12 * fVar13,fVar11 * fVar13);
          local_88 = local_88 * fVar13;
        }
        (**(code **)(*(long *)this_00 + 0x48))(this_00,&local_90,0);
      }
    }
    if ((((this_00[0x110] == (Creature)0x1) &&
         (iVar4 = (**(code **)(*(long *)(this_00 + 0x20) + 0x70))(), iVar4 != 0)) &&
        (*(long *)(this_00 + 0x80) != 0)) &&
       ((*(byte *)(*(long *)(this_00 + 0x80) + 0x131) >> 4 & 1) == 0)) {
      pCVar6 = DatabaseMgr::GetTable<CreatureAnimation>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
      FUN_10002b118(&local_90);
      iVar4 = (**(code **)(*(long *)pCVar6 + 0x18))(pCVar6,unaff_x19,&local_90);
      if (iVar4 != 0) {
        if ((unaff_w23 & 1) == 0) {
          if (((**(uint **)(this_00 + 0x18) ^ 0xffffffff) & 0x20a) == 0) {
            uVar7 = GetVfxNameByEmoteAnimID((uint)unaff_x19);
          }
          else {
            uVar7 = 0;
          }
          (**(code **)(*(long *)this_00 + 0x2d8))(this_00,unaff_x19,unaff_x20,uVar7);
        }
        else if (((**(uint **)(this_00 + 0x18) ^ 0xffffffff) & 0x40a) == 0) {
          Creature::SetEmoteState(this_00,(uint)unaff_x19);
        }
      }
      if (local_71 < '\0') {
        operator_delete((void *)CONCAT44(uStack_84,local_88));
      }
    }
  }
  return;
}
