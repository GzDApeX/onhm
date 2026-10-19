// ==== HandleSpellReadStaticObject @ 1000203ac ====

/* CGameSession::HandleSpellReadStaticObject(INetPacket&) */

void CGameSession::HandleSpellReadStaticObject(INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined *puVar3;
  long lVar4;
  long lVar5;
  char *pcVar6;
  size_t sVar7;
  undefined8 ****ppppuVar8;
  long in_x1;
  ulonglong in_x8;
  ulong uVar9;
  ulong uVar10;
  int unaff_w19;
  ulonglong unaff_x20;
  undefined8 ***local_48 [2];
  undefined8 local_38;
  
  uVar10 = *(ulong *)(in_x1 + 0x18);
  uVar1 = uVar10 + 8;
  uVar9 = *(ulong *)(in_x1 + 0x28);
  if (uVar1 <= uVar9) {
    in_x8 = *(ulonglong *)(*(long *)(in_x1 + 0x10) + uVar10);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar2 = uVar10 + 0x10;
    uVar10 = uVar1;
    uVar1 = uVar2;
  }
  if (uVar1 <= uVar9) {
    unaff_x20 = *(ulonglong *)(*(long *)(in_x1 + 0x10) + uVar10);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar10 = uVar1;
  }
  if (uVar10 + 4 <= uVar9) {
    unaff_w19 = *(int *)(*(long *)(in_x1 + 0x10) + uVar10);
    *(ulong *)(in_x1 + 0x18) = uVar10 + 4;
  }
  puVar3 = PTR_s_instance_100f7dbe0;
  lVar4 = ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,in_x8);
  lVar5 = ObjectMgr::GetUnit(*(ObjectMgr **)puVar3,unaff_x20);
  if ((lVar4 != 0 && lVar5 != 0) && (*(long *)(lVar4 + 8) == *(long *)(*(long *)puVar3 + 0x88))) {
    pcVar6 = (char *)CStringManager::GetString(unaff_w19);
    sVar7 = _strlen(pcVar6);
    if (0x7ffffffffffffff6 < sVar7) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar7 < 0x17) {
      local_38 = CONCAT17((char)sVar7,(undefined7)local_38);
      ppppuVar8 = local_48;
    }
    else {
      uVar1 = (sVar7 & 0x7ffffffffffffff8) + 8;
      uVar10 = 0x19;
      if (uVar1 != 0x18) {
        uVar10 = uVar1;
      }
      ppppuVar8 = operator_new(uVar10);
      local_38 = uVar10 | 0x8000000000000000;
      local_48[0] = ppppuVar8;
    }
    _memmove(ppppuVar8,pcVar6,sVar7);
    *(undefined1 *)((long)ppppuVar8 + sVar7) = 0;
    if ((long)local_38 < 0) {
      operator_delete(local_48[0]);
    }
  }
  return;
}
