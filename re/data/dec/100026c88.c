// ==== HandleGuildInviteRecv @ 100026c88 ====

/* WARNING: Type propagation algorithm not settling */
/* CGameSession::HandleGuildInviteRecv(INetPacket&) */

void __thiscall CGameSession::HandleGuildInviteRecv(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  char *******pppppppcVar2;
  char **ppcVar3;
  int iVar4;
  long lVar5;
  uint uVar6;
  ulong uVar7;
  ulong unaff_x20;
  void *unaff_x21;
  ulong uVar8;
  ulong uVar9;
  char *local_70;
  undefined8 local_68;
  ulong local_60;
  char *******local_58;
  undefined8 uStack_50;
  long local_48;
  
  uStack_50 = 0;
  local_70 = (char *)0x0;
  local_68 = 0;
  local_60 = 0;
  uVar7 = *(ulong *)(param_1 + 0x18);
  uVar9 = uVar7 + 2;
  uVar8 = *(ulong *)(param_1 + 0x28);
  if (uVar8 < uVar9) {
    local_58 = (char *******)0x0;
    local_48 = 0;
    uVar9 = uVar7;
  }
  else {
    unaff_x20 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar9;
    local_58 = (char *******)0x0;
    local_48 = 0;
    if ((unaff_x20 != 0) && (unaff_x20 <= uVar8 - uVar9)) {
      unaff_x21 = operator_new__(unaff_x20);
      if (uVar9 + unaff_x20 <= uVar8) {
        _memcpy(unaff_x21,(void *)(*(long *)(param_1 + 0x10) + uVar9),unaff_x20);
        *(ulong *)(param_1 + 0x18) = uVar9 + unaff_x20;
      }
      std::string::append((char *)&local_58,(ulong)unaff_x21);
      operator_delete__(unaff_x21);
      uVar9 = *(ulong *)(param_1 + 0x18);
      uVar8 = *(ulong *)(param_1 + 0x28);
    }
  }
  uVar7 = uVar9 + 2;
  if (uVar8 < uVar7) {
    uVar6 = 0;
  }
  else {
    uVar6 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar9 = uVar7;
  }
  if ((long)local_60 < 0) {
    *local_70 = '\0';
    local_68 = 0;
    uVar9 = *(ulong *)(param_1 + 0x18);
    uVar8 = *(ulong *)(param_1 + 0x28);
  }
  else {
    local_70 = (char *)((ulong)local_70 & 0xffffffffffffff00);
    local_60 = local_60 & 0xffffffffffffff;
  }
  if ((uVar6 != 0) && (unaff_x20 = (ulong)uVar6, unaff_x20 <= uVar8 - uVar9)) {
    if ((long)local_60 < 0) {
      *local_70 = '\0';
      local_68 = 0;
    }
    else {
      local_70 = (char *)((ulong)local_70 & 0xffffffffffffff00);
      local_60 = local_60 & 0xffffffffffffff;
    }
    unaff_x21 = operator_new__(unaff_x20);
    uVar9 = *(long *)(param_1 + 0x18) + unaff_x20;
    if (uVar9 <= *(ulong *)(param_1 + 0x28)) {
      _memcpy(unaff_x21,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),unaff_x20);
      *(ulong *)(param_1 + 0x18) = uVar9;
    }
    std::string::append((char *)&local_70,(ulong)unaff_x21);
    operator_delete__(unaff_x21);
    uVar9 = *(ulong *)(param_1 + 0x18);
    uVar8 = *(ulong *)(param_1 + 0x28);
  }
  uVar7 = uVar9 + 4;
  if (uVar7 <= uVar8) {
    unaff_x20 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar1 = uVar9 + 8;
    uVar9 = uVar7;
    uVar7 = uVar1;
  }
  if (uVar7 <= uVar8) {
    unaff_x21 = (void *)(ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar7;
  }
  iVar4 = DlgChatControl::IsPlayerMaskOff((string *)&local_58);
  uVar6 = (uint)unaff_x20;
  if (iVar4 == 0) {
    lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if (lVar5 == 0) {
      SendGuildInviteRespon(*(CGameSession **)PTR_s_instance_100f7da70,unaff_x21,unaff_x20,0xa013);
    }
    else if ((uVar6 != 0) && (*(IGM **)PTR_s_instance_100f7db78 != (IGM *)0x0)) {
      pppppppcVar2 = local_58;
      if (-1 < local_48) {
        pppppppcVar2 = (char *******)&local_58;
      }
      ppcVar3 = (char **)local_70;
      if (-1 < (long)local_60) {
        ppcVar3 = &local_70;
      }
      IGM::ReceiveGuildInviteInfo
                (*(IGM **)PTR_s_instance_100f7db78,(char *)pppppppcVar2,(char *)ppcVar3,uVar6,
                 (uint)unaff_x21);
    }
  }
  else {
    SendGuildInviteRecv(*(CGameSession **)PTR_s_instance_100f7da70,(uint)unaff_x21,uVar6,false);
  }
  if ((long)local_60 < 0) {
    operator_delete(local_70);
  }
  if (local_48 < 0) {
    operator_delete(local_58);
  }
  return;
}
