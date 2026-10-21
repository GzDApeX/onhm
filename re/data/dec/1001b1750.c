// ==== onClicked @ 1001b1750 ====

/* DlgAchievement::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void DlgAchievement::onClicked(char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  byte bVar1;
  undefined *puVar2;
  bool bVar3;
  int iVar4;
  uint uVar5;
  ulong uVar6;
  undefined8 uVar7;
  ScrollCycle *this;
  character *this_00;
  character *pcVar8;
  long lVar9;
  long lVar10;
  char *pcVar11;
  char *pcVar12;
  char *pcVar13;
  Item *pIVar14;
  long *plVar15;
  float fVar16;
  float fVar17;
  float local_80;
  float fStack_7c;
  float local_78;
  float fStack_74;
  
  puVar2 = PTR_s_instance_100f7db78;
  this_00 = (character *)(ulong)(uint)param_3;
  plVar15 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 800);
  if ((plVar15 != (long *)0x0) && (iVar4 = (**(code **)(*plVar15 + 0xa0))(plVar15), iVar4 != 0)) {
    (**(code **)(*plVar15 + 0x88))(plVar15,0,1);
  }
  if (this_00 == *(character **)(param_1 + 0x4c0)) {
    if (param_1[0x9a9] != '\x01') {
      return;
    }
    if ((param_1[0x9a8] & 1U) == 0) {
      uVar5 = *(uint *)(*(long *)(param_1 + 0x698) + 0x168);
    }
    else {
      uVar5 = 0;
    }
    CGameSession::SendChangePlayerTitle(*(CGameSession **)PTR_s_instance_100f7da70,uVar5);
    return;
  }
  if (param_1[0x256] != '\x01') {
LAB_1001b1804:
    uVar6 = BaseMenu::IsChildOf((BaseMenu *)(*(long *)puVar2 + 8),
                                *(character **)(*(long *)(param_1 + 0x228) + 0x20),this_00);
    if (((uVar6 & 1) == 0) &&
       (iVar4 = BaseMenu::IsChildOf((BaseMenu *)(*(long *)puVar2 + 8),
                                    *(character **)(param_1 + 0x2a0),this_00), iVar4 == 0)) {
      if (this_00 == *(character **)(param_1 + 0xa28)) {
        pcVar11 = param_1 + 0x9b8;
        pcVar12 = *(char **)(param_1 + 0x9b8);
        pcVar13 = pcVar11;
        if (pcVar12 != (char *)0x0) {
          do {
            while (*(int *)(pcVar12 + 0x20) <= *(int *)(param_1 + 0x9d0)) {
              pcVar13 = pcVar12;
              if ((*(int *)(param_1 + 0x9d0) <= *(int *)(pcVar12 + 0x20)) ||
                 (pcVar12 = *(char **)(pcVar12 + 8), pcVar13 = pcVar11, pcVar12 == (char *)0x0))
              goto LAB_1001b1c64;
            }
            pcVar12 = *(char **)pcVar12;
            pcVar13 = pcVar11;
          } while (pcVar12 != (char *)0x0);
        }
LAB_1001b1c64:
        if (pcVar13 != *(char **)(param_1 + 0x9b0)) {
          pcVar11 = pcVar13;
        }
        pcVar13 = *(char **)pcVar11;
        if (*(char **)pcVar11 == (char *)0x0) {
          do {
            pcVar12 = *(char **)(pcVar11 + 0x10);
            bVar3 = pcVar11 == *(char **)pcVar12;
            pcVar11 = pcVar12;
          } while (bVar3);
        }
        else {
          do {
            pcVar12 = pcVar13;
            pcVar13 = *(char **)(pcVar12 + 8);
          } while (*(char **)(pcVar12 + 8) != (char *)0x0);
        }
        iVar4 = *(int *)(pcVar12 + 0x20);
      }
      else {
        if (this_00 != *(character **)(param_1 + 0xa30)) {
          return;
        }
        pcVar11 = *(char **)(param_1 + 0x9b8);
        if (pcVar11 != (char *)0x0) {
LAB_1001b1aec:
          do {
            if (*(int *)(param_1 + 0x9d0) < *(int *)(pcVar11 + 0x20)) goto LAB_1001b1ae4;
            if (*(int *)(param_1 + 0x9d0) <= *(int *)(pcVar11 + 0x20)) {
              if (pcVar11 != param_1 + 0x9b8) {
                pcVar13 = pcVar11;
                pcVar12 = *(char **)(pcVar11 + 8);
                if (*(char **)(pcVar11 + 8) == (char *)0x0) {
                  do {
                    pcVar11 = *(char **)(pcVar13 + 0x10);
                    bVar3 = pcVar13 != *(char **)pcVar11;
                    pcVar13 = pcVar11;
                  } while (bVar3);
                }
                else {
                  do {
                    pcVar11 = pcVar12;
                    pcVar12 = *(char **)pcVar11;
                  } while (*(char **)pcVar11 != (char *)0x0);
                }
              }
              if (pcVar11 != param_1 + 0x9b8) {
                iVar4 = *(int *)(pcVar11 + 0x20);
                goto LAB_1001b1cf4;
              }
              break;
            }
            pcVar11 = *(char **)(pcVar11 + 8);
          } while (pcVar11 != (char *)0x0);
        }
LAB_1001b1cf0:
        iVar4 = 0;
      }
LAB_1001b1cf4:
      ChangeCurType((DlgAchievement *)param_1,iVar4);
      SfxUI::Play2DSfx(8,0,0);
      return;
    }
    uVar5 = ScrollCycle::onClicked(*(char **)(param_1 + 0x228),param_2,param_3,param_4);
    iVar4 = ScrollCycle::GetElementItemData(*(ScrollCycle **)(param_1 + 0x228),uVar5);
    if (6 < uVar5) {
      return;
    }
    if (*(long *)(param_1 + 0xa50) != 0) {
      *(undefined1 *)(*(long *)(param_1 + 0xa50) + 0x103) = 0;
    }
    bVar1 = param_1[0x256];
    param_1[0x256] = bVar1 ^ 1;
    if ((bVar1 & 1) == 0) {
      *(undefined4 *)(param_1 + 0xa48) = *(undefined4 *)(*(ScrollCycle **)(param_1 + 0x228) + 0x58);
      ScrollCycle::SetCurItemPointer(*(ScrollCycle **)(param_1 + 0x228),iVar4,0.0);
      AchDesc::SetAchievement
                ((AchDesc *)(param_1 + 0x298),
                 *(Achievement **)(*(long *)(param_1 + 600) + (ulong)uVar5 * 0x50 + 0x40));
      *(undefined1 *)(*(long *)(param_1 + 0x2a0) + 0x103) = 1;
      lVar9 = *(long *)(param_1 + 0x228);
      lVar10 = *(long *)(lVar9 + 0x30);
      *(undefined1 *)(*(long *)(lVar9 + 0x28) + 0x103) = 0;
      *(undefined1 *)(lVar10 + 0x103) = 0;
      *(undefined1 *)(*(long *)(lVar9 + 0x38) + 0x103) = 0;
      SfxUI::Play2DSfx(5,0,0);
      uVar7 = (**(code **)(**(long **)(param_1 + 0x6a0) + 0x78))();
      *(undefined8 *)(param_1 + 0x150) = uVar7;
      if ((param_1[0x256] & 1U) != 0) goto LAB_1001b194c;
    }
    this = *(ScrollCycle **)(param_1 + 0x228);
    lVar10 = *(long *)(this + 0x28);
    *(undefined1 *)(*(long *)(this + 0x30) + 0x103) = 1;
    *(undefined1 *)(lVar10 + 0x103) = 1;
    *(undefined1 *)(*(long *)(this + 0x38) + 0x103) = 1;
    ScrollCycle::SetCurItemPointer(this,*(int *)(param_1 + 0xa48),0.0);
    param_1[0xa48] = '\0';
    param_1[0xa49] = '\0';
    param_1[0xa4a] = '\0';
    param_1[0xa4b] = '\0';
    SfxUI::Play2DSfx(6,0,0);
    *(undefined8 *)(param_1 + 0x150) = *(undefined8 *)(*(long *)(param_1 + 0x228) + 0x20);
LAB_1001b194c:
    lVar10 = *(long *)(param_1 + 600);
    if (*(long *)(lVar10 + 8) != 0) {
      *(byte *)(*(long *)(lVar10 + 8) + 0x103) = uVar5 == 0 | param_1[0x256] ^ 1U;
    }
    if (*(long *)(lVar10 + 0x58) != 0) {
      *(byte *)(*(long *)(lVar10 + 0x58) + 0x103) = uVar5 == 1 | param_1[0x256] ^ 1U;
    }
    if (*(long *)(lVar10 + 0xa8) != 0) {
      *(byte *)(*(long *)(lVar10 + 0xa8) + 0x103) = uVar5 == 2 | param_1[0x256] ^ 1U;
    }
    if (*(long *)(lVar10 + 0xf8) != 0) {
      *(byte *)(*(long *)(lVar10 + 0xf8) + 0x103) = uVar5 == 3 | param_1[0x256] ^ 1U;
    }
    if (*(long *)(lVar10 + 0x148) != 0) {
      *(byte *)(*(long *)(lVar10 + 0x148) + 0x103) = uVar5 == 4 | param_1[0x256] ^ 1U;
    }
    if (*(long *)(lVar10 + 0x198) != 0) {
      *(byte *)(*(long *)(lVar10 + 0x198) + 0x103) = uVar5 == 5 | param_1[0x256] ^ 1U;
    }
    if (*(long *)(lVar10 + 0x1e8) != 0) {
      *(byte *)(*(long *)(lVar10 + 0x1e8) + 0x103) = uVar5 == 6 | param_1[0x256] ^ 1U;
    }
    lVar10 = RenderFX::Find(*(RenderFX **)(*(long *)puVar2 + 0x28),"desc",
                            *(character **)(param_1 + 8));
    *(char *)(lVar10 + 0x103) = param_1[0x256];
    lVar10 = RenderFX::Find(*(RenderFX **)(*(long *)(param_1 + 0x60) + 0x20),"group.btnScroll",
                            *(character **)(param_1 + 8));
    *(byte *)(lVar10 + 0x103) = param_1[0x256] ^ 1;
    return;
  }
  if (this_00 == *(character **)(param_1 + 0x548)) {
    if (*(int *)(*(long *)(param_1 + 0x698) + 0x118) == 1) {
      pIVar14 = (Item *)(param_1 + 0x6a8);
      goto LAB_1001b1b7c;
    }
    pcVar8 = *(character **)(param_1 + 0x5c0);
LAB_1001b1b3c:
    if (this_00 == pcVar8) goto LAB_1001b1b44;
  }
  else {
    pcVar8 = *(character **)(param_1 + 0x5c0);
    if (this_00 != pcVar8) {
      if (this_00 != *(character **)(param_1 + 0x638)) goto LAB_1001b1804;
      goto LAB_1001b1b3c;
    }
LAB_1001b1b44:
    if (*(int *)(*(long *)(param_1 + 0x698) + 0x11c) == 1) {
      pIVar14 = (Item *)(param_1 + 0x7a8);
      goto LAB_1001b1b7c;
    }
  }
  if (this_00 != *(character **)(param_1 + 0x638)) {
    return;
  }
  if (*(int *)(*(long *)(param_1 + 0x698) + 0x120) != 1) {
    return;
  }
  pIVar14 = (Item *)(param_1 + 0x8a8);
LAB_1001b1b7c:
  lVar10 = gameswf::character::get_world_matrix(this_00);
  fVar16 = *(float *)(lVar10 + 8);
  fVar17 = *(float *)(lVar10 + 0x14);
  (**(code **)(*(long *)this_00 + 0x260))(this_00,&local_80);
  DlgItemInfo::SetItemInfoAndShow
            (*(DlgItemInfo **)(*(long *)puVar2 + 800),pIVar14,
             (int)(fVar16 / 20.0 + ((fStack_7c - local_80) / 20.0) * 0.5),
             (int)(fVar17 / 20.0 + ((fStack_74 - local_78) / 20.0) * 0.5),false,
             (_func_void_void_ptr *)0x0,(void *)0x0,(_func_void_void_ptr *)0x0,(void *)0x0);
  return;
LAB_1001b1ae4:
  pcVar11 = *(char **)pcVar11;
  if (pcVar11 == (char *)0x0) goto LAB_1001b1cf0;
  goto LAB_1001b1aec;
}
