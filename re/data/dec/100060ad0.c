// ==== HandleItemUseNotLearnSpell @ 100060ad0 ====

/* CGameSession::HandleItemUseNotLearnSpell(INetPacket&) */

void __thiscall CGameSession::HandleItemUseNotLearnSpell(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  uint uVar3;
  bool bVar4;
  int iVar5;
  long lVar6;
  ulong uVar7;
  char *pcVar8;
  ulong uVar9;
  ulong extraout_x10;
  ulong uVar10;
  ulong uVar11;
  undefined4 *puVar12;
  undefined4 *puVar13;
  int unaff_w21;
  undefined4 local_358 [4];
  undefined1 local_348 [256];
  char acStack_248 [256];
  char acStack_148 [256];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar6 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar6 == 0) goto LAB_100060d20;
  uVar11 = *(ulong *)(param_1 + 0x18);
  uVar7 = uVar11 + 4;
  uVar9 = *(ulong *)(param_1 + 0x28);
  uVar10 = extraout_x10;
  if (uVar9 < uVar7) {
LAB_100060b3c:
    uVar7 = uVar11;
    lVar6 = *(long *)(param_1 + 0x10);
    uVar11 = uVar10 & 0xffffffff;
    puVar12 = local_358 + 2;
    puVar13 = local_358;
    do {
      uVar1 = uVar7 + 4;
      if (uVar1 <= uVar9) {
        *puVar12 = *(undefined4 *)(lVar6 + uVar7);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar2 = uVar7 + 8;
        uVar7 = uVar1;
        uVar1 = uVar2;
      }
      if (uVar1 <= uVar9) {
        *puVar13 = *(undefined4 *)(lVar6 + uVar7);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar7 = uVar1;
      }
      puVar12 = puVar12 + 1;
      puVar13 = puVar13 + 1;
      uVar11 = uVar11 - 1;
    } while (uVar11 != 0);
    bVar4 = (int)uVar10 == 2;
  }
  else {
    uVar3 = *(uint *)(*(long *)(param_1 + 0x10) + uVar11);
    uVar10 = (ulong)uVar3;
    *(ulong *)(param_1 + 0x18) = uVar7;
    uVar11 = uVar7;
    if (uVar3 != 0) goto LAB_100060b3c;
    bVar4 = false;
  }
  uVar11 = uVar7 + 4;
  if (uVar9 < uVar11) {
    uVar10 = uVar11;
    if (uVar9 < uVar11) goto LAB_100060c2c;
LAB_100060bd8:
    iVar5 = *(int *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar10;
    uVar7 = CDbStringMgr<String_Spell>::GetUtf8String
                      (local_358[2],local_348,*(undefined4 *)PTR_m_curLang_100f7d5c0);
    if ((uVar7 & 1) == 0) goto LAB_100060d20;
    if (iVar5 != 0) goto LAB_100060c48;
    pcVar8 = (char *)CStringManager::GetString(0x6b4);
  }
  else {
    unaff_w21 = *(int *)(*(long *)(param_1 + 0x10) + uVar7);
    *(ulong *)(param_1 + 0x18) = uVar11;
    uVar10 = uVar7 + 8;
    uVar7 = uVar11;
    if (uVar10 <= uVar9) goto LAB_100060bd8;
LAB_100060c2c:
    uVar7 = CDbStringMgr<String_Spell>::GetUtf8String
                      (local_358[2],local_348,*(undefined4 *)PTR_m_curLang_100f7d5c0);
    if ((uVar7 & 1) == 0) goto LAB_100060d20;
LAB_100060c48:
    pcVar8 = (char *)CStringManager::GetString(0x208e);
    _snprintf(acStack_148,0x100,pcVar8);
    if (unaff_w21 == 0) {
      CStringManager::GetString(0x289);
    }
    else {
      CStringManager::GetString(0x65c);
    }
    pcVar8 = "%s (%s %d)";
  }
  _snprintf(acStack_248,0x100,pcVar8);
  if (bVar4) {
    iVar5 = CDbStringMgr<String_Spell>::GetUtf8String
                      (local_358[3],local_348,*(undefined4 *)PTR_m_curLang_100f7d5c0);
    if (iVar5 == 0) goto LAB_100060d20;
    CStringManager::GetString(0x289);
    _snprintf(acStack_148,0x100,"\n[%s] (%s %d)");
    _strcat(acStack_248,acStack_148);
  }
  Hero::ReportError(acStack_248,0);
LAB_100060d20:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_48) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
