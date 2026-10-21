// ==== HandleQuestFailed @ 100025828 ====

/* CGameSession::HandleQuestFailed(INetPacket&) */

void __thiscall CGameSession::HandleQuestFailed(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  ulong uVar3;
  size_t sVar4;
  size_t sVar5;
  ulong uVar6;
  undefined8 *****pppppuVar7;
  byte bVar8;
  Hero *this_00;
  char *****pppppcVar9;
  uint in_w8;
  long lVar10;
  undefined8 *puVar11;
  char ****local_a8;
  ulong uStack_a0;
  undefined8 local_98;
  char ****local_90;
  ulong uStack_88;
  ulong local_80;
  undefined8 ****local_78;
  size_t local_70;
  ulong local_68;
  
  this_00 = *(Hero **)(this + 0x5c0);
  if (this_00 != (Hero *)0x0) {
    lVar10 = *(long *)(param_1 + 0x18);
    uVar1 = lVar10 + 4;
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      in_w8 = *(uint *)(*(long *)(param_1 + 0x10) + lVar10);
      *(ulong *)(param_1 + 0x18) = uVar1;
      uVar1 = lVar10 + 8;
    }
    if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
      *(ulong *)(param_1 + 0x18) = uVar1;
    }
    lVar10 = Hero::GetQuestLogInSlot(this_00,in_w8);
    if (lVar10 != 0) {
      *(undefined1 *)(lVar10 + 9) = 1;
      local_78 = (undefined8 *****)0x0;
      local_70 = 0;
      local_68 = 0;
      std::string::assign((char *)&local_78);
      CStringManager::GetString(0x3f2);
      std::string::append((char *)&local_78);
      std::string::append((char *)&local_78);
      uVar1 = local_68;
      pppppuVar7 = (undefined8 *****)local_78;
      puVar11 = *(undefined8 **)(lVar10 + 0xd0);
      bVar8 = *(byte *)(lVar10 + 0xe7);
      sVar4 = *(size_t *)(lVar10 + 0xd8);
      if (-1 < (char)bVar8) {
        sVar4 = (ulong)bVar8;
      }
      sVar5 = local_70;
      if (-1 < (long)local_68) {
        sVar5 = local_68 >> 0x38;
      }
      uVar3 = sVar5 + sVar4;
      if (0x7ffffffffffffff6 < uVar3) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (uVar3 < 0x17) {
        local_98 = CONCAT17((char)uVar3,(undefined7)local_98);
        pppppcVar9 = &local_a8;
      }
      else {
        uVar2 = (uVar3 & 0x7ffffffffffffff8) + 8;
        uVar6 = 0x19;
        if (uVar2 != 0x18) {
          uVar6 = uVar2;
        }
        pppppcVar9 = operator_new(uVar6);
        local_98 = uVar6 | 0x8000000000000000;
        local_a8 = (char ****)pppppcVar9;
        uStack_a0 = uVar3;
      }
      if (-1 < (long)uVar1) {
        pppppuVar7 = &local_78;
      }
      if (-1 < (char)bVar8) {
        puVar11 = (undefined8 *)(lVar10 + 0xd0);
      }
      _memmove(pppppcVar9,puVar11,sVar4);
      _memmove((char *)((long)pppppcVar9 + sVar4),pppppuVar7,sVar5);
      ((char *)((long)pppppcVar9 + sVar4))[sVar5] = '\0';
      uStack_88 = uStack_a0;
      local_90 = local_a8;
      local_80 = local_98;
      pppppcVar9 = (char *****)local_a8;
      if (-1 < (long)local_98) {
        pppppcVar9 = &local_90;
      }
      Hero::ReportError((char *)pppppcVar9,0);
      if ((long)local_80 < 0) {
        operator_delete(local_90);
      }
      if ((long)local_68 < 0) {
        operator_delete(local_78);
      }
    }
  }
  return;
}
