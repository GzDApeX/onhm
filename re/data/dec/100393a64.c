// ==== onClicked @ 100393a64 ====

/* CRandDungeonDlg::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void CRandDungeonDlg::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  undefined8 uVar2;
  undefined4 uVar3;
  character *pcVar4;
  int iVar5;
  int iVar6;
  
  pcVar4 = (character *)(ulong)(uint)param_3;
  if (pcVar4 == *(character **)(param_1 + 0xc0)) {
LAB_100393b44:
    if (IGM::s_randDungeon != 0) {
      return;
    }
  }
  else {
    if (pcVar4 == *(character **)(param_1 + 0x1a0)) {
      if (IGM::s_randDungeon != 1) {
        if (IGM::s_randDungeon == 3) goto LAB_100393b1c;
        goto LAB_100393b44;
      }
LAB_100393b24:
      uVar2 = 0;
LAB_100393b28:
      CRandDungeon::ShowMsgBox((CRandDungeon *)&IGM::s_randDungeon,uVar2,1);
      goto LAB_100393b44;
    }
    if (((param_1[0x180] == '\0') || (*(character **)(param_1 + 0x158) == (character *)0x0)) ||
       (iVar1 = IsCharacterOrDescendant(pcVar4,*(character **)(param_1 + 0x158)), iVar1 == 0))
    goto LAB_100393b44;
    if (IGM::s_randDungeon == 3) {
LAB_100393b1c:
      uVar2 = 2;
      goto LAB_100393b28;
    }
    if (IGM::s_randDungeon == 1) goto LAB_100393b24;
    if (IGM::s_randDungeon != 0) {
      return;
    }
    if (DAT_100fd79e0 < 0) {
      iVar1 = *(int *)(param_1 + 0x1cc);
      if (iVar1 - 2U < 2) {
        uVar3 = *(undefined4 *)(param_1 + 0x1d0);
        uVar2 = 2;
LAB_100393c64:
        CRandDungeon::SetType((CRandDungeon *)&IGM::s_randDungeon,uVar2,uVar3);
      }
      else {
        if (iVar1 == 0) {
          uVar2 = 0;
LAB_100393c60:
          uVar3 = 0xffffffff;
          goto LAB_100393c64;
        }
        if (iVar1 == 1) {
          uVar2 = 1;
          goto LAB_100393c60;
        }
      }
      uVar2 = 4;
      goto LAB_100393b28;
    }
  }
  if (pcVar4 == *(character **)(param_1 + 0x1a8)) {
    iVar5 = 0;
    iVar1 = 3;
    iVar6 = -1;
LAB_100393b7c:
    if (*(int *)(param_1 + 0x1cc) != iVar5) {
      iVar1 = *(int *)(param_1 + 0x1cc) + iVar6;
    }
    *(int *)(param_1 + 0x1cc) = iVar1;
    ChangeMap((CRandDungeonDlg *)param_1,true);
  }
  else if (pcVar4 == *(character **)(param_1 + 0x1b0)) {
    iVar1 = 0;
    iVar6 = 1;
    iVar5 = 3;
    goto LAB_100393b7c;
  }
  if ((*(uint *)(param_1 + 0x1cc) & 0xfffffffe) == 2) {
    if (pcVar4 == *(character **)(param_1 + 0x1b8)) {
      iVar1 = (int)((ulong)(DAT_100fd7a40 - DAT_100fd7a38) >> 6);
      if (0 < iVar1) {
        if (*(int *)(param_1 + 0x1c8) != 0) {
          iVar1 = *(int *)(param_1 + 0x1c8);
        }
        iVar1 = iVar1 + -1;
        goto LAB_100393c1c;
      }
    }
    else if ((pcVar4 == *(character **)(param_1 + 0x1c0)) &&
            (iVar5 = (int)((ulong)(DAT_100fd7a40 - DAT_100fd7a38) >> 6), 0 < iVar5)) {
      iVar1 = 0;
      if (iVar5 + -1 != *(int *)(param_1 + 0x1c8)) {
        iVar1 = *(int *)(param_1 + 0x1c8) + 1;
      }
LAB_100393c1c:
      *(int *)(param_1 + 0x1c8) = iVar1;
      ChangeMap((CRandDungeonDlg *)param_1,true);
      return;
    }
  }
  return;
}
