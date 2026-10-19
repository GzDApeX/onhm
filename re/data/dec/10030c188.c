// ==== UpdateTeamInfo @ 10030c188 ====

/* DlgTeamSetting::UpdateTeamInfo() */

void __thiscall DlgTeamSetting::UpdateTeamInfo(DlgTeamSetting *this)

{
  char cVar1;
  undefined *puVar2;
  DlgTeamSetting *pDVar3;
  DlgTeamSetting DVar4;
  long lVar5;
  DlgTeamSetting *pDVar6;
  long lVar7;
  long lVar8;
  long *plVar9;
  long lVar10;
  long *plVar11;
  long *plVar12;
  undefined8 uVar13;
  DlgTeamSetting *pDVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  DlgTeamSetting *pDVar18;
  
  this[0x861] = (DlgTeamSetting)0x1;
  lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  puVar2 = PTR_s_instance_100f7db78;
  lVar7 = *(long *)(lVar5 + 0x8918);
  if (lVar7 == 0) {
    if (*(long *)(this + 0x298) != 0) {
      *(undefined1 *)(*(long *)(this + 0x298) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2a0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2a0) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2a8) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2a8) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2b0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2b8) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2b8) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2c0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2c0) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2c8) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2c8) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2e8) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2e8) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2f0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2f0) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2f8) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2f8) + 0x103) = 0;
    }
    if (*(long *)(this + 0x300) != 0) {
      *(undefined1 *)(*(long *)(this + 0x300) + 0x103) = 0;
    }
    if (*(long *)(this + 0x308) != 0) {
      *(undefined1 *)(*(long *)(this + 0x308) + 0x103) = 0;
    }
    if (*(long *)(this + 0x310) != 0) {
      *(undefined1 *)(*(long *)(this + 0x310) + 0x103) = 0;
    }
    if (*(long *)(this + 0x318) != 0) {
      *(undefined1 *)(*(long *)(this + 0x318) + 0x103) = 0;
    }
    if (*(long *)(this + 0x338) != 0) {
      *(undefined1 *)(*(long *)(this + 0x338) + 0x103) = 0;
    }
    if (*(long *)(this + 0x7f0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x7f0) + 0x103) = 0;
    }
    if (*(long *)(this + 0x330) != 0) {
      *(undefined1 *)(*(long *)(this + 0x330) + 0x103) = 1;
    }
    if (*(long *)(this + 0x3f8) != 0) {
      *(undefined1 *)(*(long *)(this + 0x3f8) + 0x103) = 1;
    }
    if (*(long *)(this + 0x400) != 0) {
      *(undefined1 *)(*(long *)(this + 0x400) + 0x103) = 1;
    }
    iVar16 = 0;
    lVar5 = *(long *)(this + 0x408);
    iVar17 = 1;
  }
  else {
    lVar8 = *(long *)(lVar7 + 8);
    lVar10 = *(long *)(lVar5 + 8);
    *(long *)(this + 0x858) = lVar8;
    this[0x861] = (DlgTeamSetting)0x0;
    iVar16 = *(int *)(lVar7 + 0x10);
    DVar4 = (DlgTeamSetting)(lVar8 == lVar10);
    this[0x860] = DVar4;
    if ((bool)DVar4) {
      plVar12 = (long *)(lVar5 + 0x1d8);
      cVar1 = *(char *)(lVar5 + 0x1ef);
    }
    else {
      plVar12 = (long *)(lVar7 + 0x38);
      plVar11 = (long *)*plVar12;
      plVar9 = plVar12;
      if (plVar11 != (long *)0x0) {
        do {
          while ((ulong)plVar11[4] <= *(ulong *)(lVar7 + 8)) {
            plVar9 = plVar11;
            if ((*(ulong *)(lVar7 + 8) <= (ulong)plVar11[4]) ||
               (plVar11 = (long *)plVar11[1], plVar9 = plVar12, plVar11 == (long *)0x0))
            goto LAB_10030c820;
          }
          plVar11 = (long *)*plVar11;
          plVar9 = plVar12;
        } while (plVar11 != (long *)0x0);
      }
LAB_10030c820:
      plVar12 = plVar9 + 9;
      cVar1 = *(char *)((long)plVar9 + 0x5f);
    }
    if (cVar1 < '\0') {
      plVar12 = (long *)*plVar12;
    }
    iVar17 = *(int *)(lVar7 + 0x14);
    lVar5 = *(long *)puVar2;
    uVar13 = *(undefined8 *)(this + 0x300);
    pDVar3 = *(DlgTeamSetting **)(this + 0x800);
    if (*(DlgTeamSetting **)(this + 0x800) == (DlgTeamSetting *)0x0) {
      pDVar14 = this + 0x800;
      pDVar18 = this + 0x800;
    }
    else {
      do {
        while (pDVar6 = pDVar3, pDVar14 = pDVar6, *(int *)(pDVar6 + 0x20) <= iVar16) {
          if (iVar16 <= *(int *)(pDVar6 + 0x20)) goto LAB_10030c2a4;
          pDVar3 = *(DlgTeamSetting **)(pDVar6 + 8);
          if (*(DlgTeamSetting **)(pDVar6 + 8) == (DlgTeamSetting *)0x0) {
            pDVar18 = pDVar6 + 8;
            goto LAB_10030c258;
          }
        }
        pDVar3 = *(DlgTeamSetting **)pDVar6;
        pDVar18 = pDVar6;
      } while (*(DlgTeamSetting **)pDVar6 != (DlgTeamSetting *)0x0);
    }
LAB_10030c258:
    pDVar6 = operator_new(0x30);
    *(int *)(pDVar6 + 0x20) = iVar16;
    *(undefined8 *)(pDVar6 + 0x28) = 0;
    *(undefined8 *)pDVar6 = 0;
    *(undefined8 *)(pDVar6 + 8) = 0;
    *(DlgTeamSetting **)(pDVar6 + 0x10) = pDVar14;
    *(DlgTeamSetting **)pDVar18 = pDVar6;
    if (**(long **)(this + 0x7f8) != 0) {
      *(long *)(this + 0x7f8) = **(long **)(this + 0x7f8);
    }
    FUN_10000b484(*(undefined8 *)(this + 0x800),pDVar6);
    *(long *)(this + 0x808) = *(long *)(this + 0x808) + 1;
LAB_10030c2a4:
    BaseMenu::SetSWFText((BaseMenu *)(lVar5 + 8),uVar13,*(undefined8 *)(pDVar6 + 0x28),0,0,0);
    lVar5 = *(long *)puVar2;
    uVar13 = *(undefined8 *)(this + 0x308);
    pDVar3 = *(DlgTeamSetting **)(this + 0x818);
    if (*(DlgTeamSetting **)(this + 0x818) == (DlgTeamSetting *)0x0) {
      pDVar14 = this + 0x818;
      pDVar18 = this + 0x818;
    }
    else {
      do {
        while (pDVar6 = pDVar3, pDVar14 = pDVar6, iVar17 < *(int *)(pDVar6 + 0x20)) {
          pDVar3 = *(DlgTeamSetting **)pDVar6;
          pDVar18 = pDVar6;
          if (*(DlgTeamSetting **)pDVar6 == (DlgTeamSetting *)0x0) goto LAB_10030c30c;
        }
        if (iVar17 <= *(int *)(pDVar6 + 0x20)) goto LAB_10030c358;
        pDVar3 = *(DlgTeamSetting **)(pDVar6 + 8);
      } while (*(DlgTeamSetting **)(pDVar6 + 8) != (DlgTeamSetting *)0x0);
      pDVar18 = pDVar6 + 8;
    }
LAB_10030c30c:
    pDVar6 = operator_new(0x30);
    *(int *)(pDVar6 + 0x20) = iVar17;
    *(undefined8 *)(pDVar6 + 0x28) = 0;
    *(undefined8 *)pDVar6 = 0;
    *(undefined8 *)(pDVar6 + 8) = 0;
    *(DlgTeamSetting **)(pDVar6 + 0x10) = pDVar14;
    *(DlgTeamSetting **)pDVar18 = pDVar6;
    if (**(long **)(this + 0x810) != 0) {
      *(long *)(this + 0x810) = **(long **)(this + 0x810);
    }
    FUN_10000b484(*(undefined8 *)(this + 0x818),pDVar6);
    *(long *)(this + 0x820) = *(long *)(this + 0x820) + 1;
LAB_10030c358:
    BaseMenu::SetSWFText
              ((BaseMenu *)(lVar5 + 8),uVar13,*(undefined8 *)(pDVar6 + 0x28),
               *(undefined4 *)(&DAT_100fedfa0 + (long)iVar17 * 4),0,0);
    BaseMenu::SetSWFText
              ((BaseMenu *)(*(long *)puVar2 + 8),*(undefined8 *)(this + 0x310),plVar12,0xffe65000,0,
               0);
    lVar5 = *(long *)(this + 0x298);
    if (this[0x860] == (DlgTeamSetting)0x1) {
      if (lVar5 != 0) {
        *(undefined1 *)(lVar5 + 0x103) = 1;
      }
      if (*(long *)(this + 0x2a0) != 0) {
        *(undefined1 *)(*(long *)(this + 0x2a0) + 0x103) = 1;
      }
      if (*(long *)(this + 0x2a8) != 0) {
        *(undefined1 *)(*(long *)(this + 0x2a8) + 0x103) = 1;
      }
      if (*(long *)(this + 0x2b0) != 0) {
        *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 1;
      }
      if (*(long *)(this + 0x2b8) != 0) {
        *(undefined1 *)(*(long *)(this + 0x2b8) + 0x103) = 1;
      }
      if (*(long *)(this + 0x2c0) != 0) {
        *(undefined1 *)(*(long *)(this + 0x2c0) + 0x103) = 1;
      }
      if (*(long *)(this + 0x2c8) != 0) {
        *(undefined1 *)(*(long *)(this + 0x2c8) + 0x103) = 1;
      }
      if (*(long *)(this + 0x2e8) != 0) {
        *(undefined1 *)(*(long *)(this + 0x2e8) + 0x103) = 1;
      }
      if (*(long *)(this + 0x2f0) != 0) {
        *(undefined1 *)(*(long *)(this + 0x2f0) + 0x103) = 1;
      }
      if (*(long *)(this + 0x2f8) != 0) {
        *(undefined1 *)(*(long *)(this + 0x2f8) + 0x103) = 1;
      }
      if (*(long *)(this + 0x300) != 0) {
        *(undefined1 *)(*(long *)(this + 0x300) + 0x103) = 1;
      }
      if (*(long *)(this + 0x308) != 0) {
        *(undefined1 *)(*(long *)(this + 0x308) + 0x103) = 1;
      }
      if (*(long *)(this + 0x310) != 0) {
        *(undefined1 *)(*(long *)(this + 0x310) + 0x103) = 1;
      }
      if (*(long *)(this + 0x318) != 0) {
        *(undefined1 *)(*(long *)(this + 0x318) + 0x103) = 1;
      }
      if (*(long *)(this + 0x338) != 0) {
        *(undefined1 *)(*(long *)(this + 0x338) + 0x103) = 1;
      }
      if (*(long *)(this + 0x7f0) != 0) {
        *(undefined1 *)(*(long *)(this + 0x7f0) + 0x103) = 1;
      }
      if (*(long *)(this + 0x3f8) != 0) {
        *(undefined1 *)(*(long *)(this + 0x3f8) + 0x103) = 1;
      }
      if (*(long *)(this + 0x400) != 0) {
        *(undefined1 *)(*(long *)(this + 0x400) + 0x103) = 1;
      }
      lVar5 = *(long *)(this + 0x408);
      if (lVar5 != 0) {
        *(undefined1 *)(lVar5 + 0x103) = 1;
      }
      if (*(long *)(this + 0x330) != 0) {
        *(undefined1 *)(*(long *)(this + 0x330) + 0x103) = 0;
      }
      goto LAB_10030c73c;
    }
    if (lVar5 != 0) {
      *(undefined1 *)(lVar5 + 0x103) = 0;
    }
    if (*(long *)(this + 0x2a0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2a0) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2a8) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2a8) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2b0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2b8) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2b8) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2c0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2c0) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2c8) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2c8) + 0x103) = 0;
    }
    if (*(long *)(this + 0x2e8) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2e8) + 0x103) = 1;
    }
    if (*(long *)(this + 0x2f0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2f0) + 0x103) = 1;
    }
    if (*(long *)(this + 0x2f8) != 0) {
      *(undefined1 *)(*(long *)(this + 0x2f8) + 0x103) = 1;
    }
    if (*(long *)(this + 0x300) != 0) {
      *(undefined1 *)(*(long *)(this + 0x300) + 0x103) = 1;
    }
    if (*(long *)(this + 0x308) != 0) {
      *(undefined1 *)(*(long *)(this + 0x308) + 0x103) = 1;
    }
    if (*(long *)(this + 0x310) != 0) {
      *(undefined1 *)(*(long *)(this + 0x310) + 0x103) = 1;
    }
    if (*(long *)(this + 0x318) != 0) {
      *(undefined1 *)(*(long *)(this + 0x318) + 0x103) = 0;
    }
    if (*(long *)(this + 0x338) != 0) {
      *(undefined1 *)(*(long *)(this + 0x338) + 0x103) = 0;
    }
    if (*(long *)(this + 0x7f0) != 0) {
      *(undefined1 *)(*(long *)(this + 0x7f0) + 0x103) = 0;
    }
    if (*(long *)(this + 0x330) != 0) {
      *(undefined1 *)(*(long *)(this + 0x330) + 0x103) = 0;
    }
    if (*(long *)(this + 0x3f8) != 0) {
      *(undefined1 *)(*(long *)(this + 0x3f8) + 0x103) = 0;
    }
    if (*(long *)(this + 0x400) != 0) {
      *(undefined1 *)(*(long *)(this + 0x400) + 0x103) = 0;
    }
    lVar5 = *(long *)(this + 0x408);
  }
  if (lVar5 == 0) {
    lVar5 = 0;
  }
  else {
    *(undefined1 *)(lVar5 + 0x103) = 1;
  }
LAB_10030c73c:
  lVar7 = *(long *)puVar2;
  iVar15 = *(int *)(this + 0x84c);
  pDVar3 = *(DlgTeamSetting **)(this + 0x830);
  if (*(DlgTeamSetting **)(this + 0x830) == (DlgTeamSetting *)0x0) {
    pDVar14 = this + 0x830;
    pDVar18 = this + 0x830;
  }
  else {
    do {
      while (pDVar6 = pDVar3, pDVar14 = pDVar6, iVar15 < *(int *)(pDVar6 + 0x20)) {
        pDVar3 = *(DlgTeamSetting **)pDVar6;
        pDVar18 = pDVar6;
        if (*(DlgTeamSetting **)pDVar6 == (DlgTeamSetting *)0x0) goto LAB_10030c788;
      }
      if (iVar15 <= *(int *)(pDVar6 + 0x20)) goto LAB_10030c7d8;
      pDVar3 = *(DlgTeamSetting **)(pDVar6 + 8);
    } while (*(DlgTeamSetting **)(pDVar6 + 8) != (DlgTeamSetting *)0x0);
    pDVar18 = pDVar6 + 8;
  }
LAB_10030c788:
  pDVar6 = operator_new(0x30);
  *(int *)(pDVar6 + 0x20) = iVar15;
  *(undefined8 *)(pDVar6 + 0x28) = 0;
  *(undefined8 *)pDVar6 = 0;
  *(undefined8 *)(pDVar6 + 8) = 0;
  *(DlgTeamSetting **)(pDVar6 + 0x10) = pDVar14;
  *(DlgTeamSetting **)pDVar18 = pDVar6;
  if (**(long **)(this + 0x828) != 0) {
    *(long *)(this + 0x828) = **(long **)(this + 0x828);
  }
  FUN_10000b484(*(undefined8 *)(this + 0x830),pDVar6);
  *(long *)(this + 0x838) = *(long *)(this + 0x838) + 1;
  iVar15 = *(int *)(this + 0x84c);
LAB_10030c7d8:
  BaseMenu::SetSWFText
            ((BaseMenu *)(lVar7 + 8),lVar5,*(undefined8 *)(pDVar6 + 0x28),
             *(undefined4 *)(this + (long)iVar15 * 4 + 0x430),0,0);
  *(int *)(this + 0x844) = iVar16;
  *(int *)(this + 0x848) = iVar17;
  return;
}
