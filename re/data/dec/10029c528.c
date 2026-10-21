// ==== ShowShareQuery @ 10029c528 ====

/* DlgQuestLog::ShowShareQuery(INetPacket&) */

void DlgQuestLog::ShowShareQuery(INetPacket *param_1)

{
  undefined8 ****ppppuVar1;
  uint uVar2;
  void *pvVar3;
  undefined8 *puVar4;
  size_t sVar5;
  undefined8 ****ppppuVar6;
  long lVar7;
  char *pcVar8;
  long lVar9;
  long lVar10;
  ulong uVar11;
  undefined4 *puVar12;
  ulong uVar13;
  undefined8 uVar14;
  undefined4 uVar15;
  ulong uVar16;
  int unaff_w24;
  undefined1 auVar17 [16];
  undefined8 ***local_11b0;
  size_t sStack_11a8;
  undefined8 local_11a0;
  undefined8 ***local_1198;
  undefined8 uStack_1190;
  long local_1188;
  undefined8 ***local_1180;
  undefined8 uStack_1178;
  long local_1170;
  char acStack_1168 [256];
  char acStack_1068 [4096];
  long local_68;
  
  auVar17 = (*(code *)PTR____chkstk_darwin_100f7c490)();
  lVar9 = auVar17._8_8_;
  lVar7 = auVar17._0_8_;
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  uStack_1178 = 0;
  uVar13 = *(ulong *)(lVar9 + 0x18);
  uVar16 = *(ulong *)(lVar9 + 0x28);
  if (uVar13 + 8 <= uVar16) {
    *(undefined8 *)(lVar7 + 0x1488) = *(undefined8 *)(*(long *)(lVar9 + 0x10) + uVar13);
    uVar13 = *(long *)(lVar9 + 0x18) + 8;
    *(ulong *)(lVar9 + 0x18) = uVar13;
    uVar16 = *(ulong *)(lVar9 + 0x28);
  }
  uVar11 = uVar13 + 4;
  if (uVar11 <= uVar16) {
    *(undefined4 *)(lVar7 + 0x1480) = *(undefined4 *)(*(long *)(lVar9 + 0x10) + uVar13);
    lVar10 = *(long *)(lVar9 + 0x18);
    uVar13 = lVar10 + 4;
    *(ulong *)(lVar9 + 0x18) = uVar13;
    uVar16 = *(ulong *)(lVar9 + 0x28);
    uVar11 = lVar10 + 8;
  }
  if (uVar11 <= uVar16) {
    unaff_w24 = *(int *)(*(long *)(lVar9 + 0x10) + uVar13);
    *(ulong *)(lVar9 + 0x18) = uVar11;
    uVar13 = uVar11;
  }
  uVar11 = uVar13 + 2;
  if (uVar16 < uVar11) {
    local_1180 = (undefined8 ****)0x0;
    local_1170 = 0;
    uVar11 = uVar13;
  }
  else {
    uVar13 = (ulong)*(ushort *)(*(long *)(lVar9 + 0x10) + uVar13);
    *(ulong *)(lVar9 + 0x18) = uVar11;
    local_1180 = (undefined8 ****)0x0;
    local_1170 = 0;
    if ((uVar13 != 0) && (uVar13 <= uVar16 - uVar11)) {
      pvVar3 = operator_new__(uVar13);
      if (uVar11 + uVar13 <= uVar16) {
        _memcpy(pvVar3,(void *)(*(long *)(lVar9 + 0x10) + uVar11),uVar13);
        *(ulong *)(lVar9 + 0x18) = uVar11 + uVar13;
      }
      std::string::append((char *)&local_1180,(ulong)pvVar3);
      operator_delete__(pvVar3);
      uVar11 = *(ulong *)(lVar9 + 0x18);
      uVar16 = *(ulong *)(lVar9 + 0x28);
    }
  }
  if (uVar16 < uVar11 + 4) {
    uVar15 = 0;
  }
  else {
    uVar15 = *(undefined4 *)(*(long *)(lVar9 + 0x10) + uVar11);
    *(ulong *)(lVar9 + 0x18) = uVar11 + 4;
  }
  uVar14 = *(undefined8 *)(*(long *)PTR_s_instance_100f7db78 + 0x3d0);
  puVar4 = operator_new(0x20);
  *puVar4 = &PTR_FUN_100e88d58;
  puVar4[1] = MsgBoxCallback;
  puVar4[2] = 0;
  puVar4[3] = lVar7;
  local_1198 = (undefined8 ****)0x0;
  uStack_1190 = 0;
  local_1188 = 0;
  CDbStringMgr<String_Quest>::GetUtf8String
            (uVar15,acStack_1068,*(undefined4 *)PTR_m_curLang_100f7d5a8);
  sVar5 = _strlen(acStack_1068);
  if (0x7ffffffffffffff6 < sVar5) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar5 < 0x17) {
    local_11a0 = CONCAT17((char)sVar5,(undefined7)local_11a0);
    ppppuVar6 = &local_11b0;
  }
  else {
    uVar13 = (sVar5 & 0x7ffffffffffffff8) + 8;
    uVar16 = 0x19;
    if (uVar13 != 0x18) {
      uVar16 = uVar13;
    }
    ppppuVar6 = operator_new(uVar16);
    local_11a0 = uVar16 | 0x8000000000000000;
    local_11b0 = ppppuVar6;
    sStack_11a8 = sVar5;
  }
  _memcpy(ppppuVar6,acStack_1068,sVar5);
  *(undefined1 *)((long)ppppuVar6 + sVar5) = 0;
  lVar7 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  uVar2 = unaff_w24 - *(int *)(*(long *)(lVar7 + 0x18) + 0xc);
  if ((int)uVar2 < 6) {
    if ((int)uVar2 < 3) {
      if ((int)uVar2 < -1) {
        puVar12 = &DAT_100feb80c;
        if (uVar2 < 0xfffffff8) {
          puVar12 = (undefined4 *)((long)&DAT_100feb7d1 + 3);
        }
      }
      else {
        puVar12 = &DAT_100feb808;
      }
    }
    else {
      puVar12 = &DAT_100feb7f0;
    }
  }
  else {
    puVar12 = (undefined4 *)((long)&DAT_100feb7cf + 1);
  }
  GetHtmlString(&local_11b0,&local_1198,0,*puVar12);
  pcVar8 = (char *)CStringManager::GetString(0x573);
  ppppuVar6 = (undefined8 ****)local_1180;
  if (-1 < local_1170) {
    ppppuVar6 = &local_1180;
  }
  _snprintf(acStack_1168,0x100,pcVar8);
  std::string::assign((char *)&local_11b0);
  std::string::append((char *)&local_11b0);
  ppppuVar1 = (undefined8 ****)local_1198;
  if (-1 < local_1188) {
    ppppuVar1 = &local_1198;
  }
  std::string::append((char *)&local_11b0,(ulong)ppppuVar1);
  GetHtmlString(&local_11b0,&local_1198,0,DAT_100feb81c);
  ppppuVar1 = (undefined8 ****)local_1198;
  if (-1 < local_1188) {
    ppppuVar1 = &local_1198;
  }
  DlgMsgBox::ShowMsg(uVar14,ppppuVar1,puVar4,0x66,2,0,1,0,
                     CONCAT62((uint6)((ulong)ppppuVar6 >> 0x10) & 0xffffffffff00,1),"","",0,0x10,
                     DAT_100feb7c0,DAT_100feb7c0,0);
  if ((long)local_11a0 < 0) {
    operator_delete(local_11b0);
  }
  if (local_1188 < 0) {
    operator_delete(local_1198);
  }
  if (local_1170 < 0) {
    operator_delete(local_1180);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
