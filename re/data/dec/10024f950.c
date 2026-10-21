// ==== ShowContent @ 10024f950 ====

/* DlgLeaderBoard::ShowContent() */

void __thiscall DlgLeaderBoard::ShowContent(DlgLeaderBoard *this)

{
  long lVar1;
  ushort uVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  long *plVar6;
  undefined8 *puVar7;
  char *pcVar8;
  undefined1 uVar9;
  undefined8 uVar10;
  long lVar11;
  undefined8 local_90;
  undefined4 local_88;
  void *local_80;
  undefined8 uStack_78;
  long local_70;
  undefined1 local_68;
  void *local_60;
  undefined8 uStack_58;
  long local_50;
  undefined4 local_48;
  
  ScrollCycle::Reset(*(ScrollCycle **)(this + 0x228));
  puVar3 = PTR_s_instance_100f7da78;
  iVar4 = CLeaderBoard::GetStartIndex((ushort)*(undefined8 *)PTR_s_instance_100f7da78);
  iVar5 = CLeaderBoard::GetCountTotal(*(CLeaderBoard **)puVar3,*(ushort *)(this + 600));
  plVar6 = (long *)CLeaderBoard::GetDataVec(*(CLeaderBoard **)puVar3,*(ushort *)(this + 600));
  lVar11 = *plVar6;
  lVar1 = plVar6[1];
  puVar7 = (undefined8 *)CLeaderBoard::GetSelfData(*(CLeaderBoard **)puVar3,*(ushort *)(this + 600))
  ;
  if (puVar7 == (undefined8 *)0x0) {
    uVar9 = 0;
  }
  else {
    local_90 = *puVar7;
    local_88 = *(undefined4 *)(puVar7 + 1);
    if (*(char *)((long)puVar7 + 0x27) < '\0') {
      FUN_10000f614(&local_80,puVar7[2],puVar7[3]);
    }
    else {
      uStack_78 = puVar7[3];
      local_80 = (void *)puVar7[2];
      local_70 = puVar7[4];
    }
    local_68 = *(undefined1 *)(puVar7 + 5);
    if (*(char *)((long)puVar7 + 0x47) < '\0') {
      FUN_10000f614(&local_60,puVar7[6],puVar7[7]);
    }
    else {
      uStack_58 = puVar7[7];
      local_60 = (void *)puVar7[6];
      local_50 = puVar7[8];
    }
    local_48 = *(undefined4 *)(puVar7 + 9);
    FUN_10024fb84(this + 0x278,&local_90,*(undefined2 *)(this + 600));
    if (local_50 < 0) {
      operator_delete(local_60);
    }
    if (local_70 < 0) {
      operator_delete(local_80);
    }
    uVar9 = 1;
  }
  *(undefined1 *)(*(long *)(this + 0x280) + 0x103) = uVar9;
  ScrollCycle::SetItems(*(ScrollCycle **)(this + 0x228),iVar5);
  if (iVar4 < 1) {
    iVar4 = 0;
  }
  else {
    iVar4 = iVar4 + ((int)((ulong)(lVar1 - lVar11) >> 4) * -0x33333333) / 2;
    if (iVar4 < 5) {
      iVar4 = 4;
    }
    iVar4 = iVar4 + -4;
  }
  ScrollCycle::SetCurTopOrLeftIndex(*(ScrollCycle **)(this + 0x228),iVar4);
  SetLeftTimeText(this);
  lVar11 = *(long *)PTR_s_instance_100f7db78;
  uVar10 = *(undefined8 *)(this + 0x350);
  uVar2 = *(ushort *)(this + 600);
  pcVar8 = "";
  if (((ulong)uVar2 < 9) && ((0x17fU >> (ulong)(uVar2 & 0x1f) & 1) != 0)) {
    pcVar8 = (char *)CStringManager::GetString(*(int *)(&DAT_100d132e4 + (ulong)uVar2 * 4));
  }
  BaseMenu::SetSWFText((BaseMenu *)(lVar11 + 8),uVar10,pcVar8,0,0,0);
  return;
}
